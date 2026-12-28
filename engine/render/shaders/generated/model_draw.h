// Made by tools/fledge/shaders.py from model_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::model_draw {

namespace whole {

inline constexpr const char* kVertex = R"(
struct S9_Shape {
    vec4 at;
    vec3 n;
    vec3 t;
};

struct S8_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};

struct S5_Bent {
    vec4 at;
    vec3 n;
};

struct S12_Around {
    vec3 all_;
    vec3 by_x;
    vec3 by_y;
    vec3 by_z;
};

struct S9_Instance {
    mat4x4 model;
    vec4 tint;
    vec4 team;
    vec4 draw;
    vec4 clip;
    vec4 lod;
};

struct S14_Frame {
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

struct S13_Rooms {
    vec4 head;
    mat4x4 rows_a;
    mat4x4 rows_b;
    mat4x4 rows_c;
    mat4x4 rows_d;
    mat4x4 rows_e;
    mat4x4 rows_f;
};

struct S17_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};

struct View {
    S14_Frame frame;
#if defined(NEMI_REFLECTION_PROBES) || defined(NEMI_SUN_PAGES)
    S13_Rooms rooms;
#endif
#if defined(NEMI_SUN_PAGES)
    S17_Pages pages;
#endif
};

struct S9_Material {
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
    vec3 place;
    vec3 own;
    vec3 n;
    vec2 uv;
    vec4 paint;
    vec4 tangent;
    vec4 tint;
    vec4 team;
    vec4 draw;
    vec4 lod;
    int number;
    int row;
    vec2 light_uv;
    vec3 around_all;
    vec3 around_x;
    vec3 around_y;
    vec3 around_z;
    vec3 old_place;
    vec3 old_n;
    float old_known;
};

layout(std140) uniform U0 { S9_Instance u0[NEMI_INST]; };

layout(std140) uniform U1 { View u1; };

layout(std140) uniform U2 { S9_Material u2; };

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED))
layout(std140) uniform U3 { vec4 u3[NEMI_BONES]; };
#endif

#if (defined(PROBES)) || (defined(MORPH))
#if defined(MORPH)
layout(std140) uniform U4 { vec4 u4[34]; };
#else
layout(std140) uniform U4 { vec4 u4[4]; };
#endif
#endif

#if ((defined(NEMI_OLD_POSE)) && (defined(SKINNED))) || (defined(NEMI_OLD_POSE))
layout(std140) uniform U6 { vec4 u6[246]; };
#endif

#if (defined(MORPH)) && (defined(NEMI_OLD_POSE))
layout(std140) uniform U7 { vec4 u7[34]; };
#endif

#if defined(BAKED) && !defined(SKINNED)
uniform highp sampler2D tex7;
#endif

#if (defined(MORPH)) || (defined(PROBES))
uniform highp sampler2D tex8;
#endif

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
layout(location = 4) in vec4 _p2vs_location4;
#if defined(SKINNED) || defined(BAKED) || defined(LIGHTMAP)
layout(location = 5) in vec4 _p2vs_location5;
#else
#define _p2vs_location5 vec4(0.0)
#endif
#if defined(SKINNED) || defined(BAKED) || defined(MATERIAL_PALETTE)
layout(location = 6) in vec4 _p2vs_location6;
#else
#define _p2vs_location6 vec4(0.0)
#endif
smooth out vec3 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec3 _vs2fs_location2;
smooth out vec2 _vs2fs_location3;
smooth out vec4 _vs2fs_location4;
smooth out vec4 _vs2fs_location5;
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat out vec4 _vs2fs_location6;
#else
vec4 _vs2fs_location6;
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat out vec4 _vs2fs_location7;
#else
vec4 _vs2fs_location7;
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat out vec4 _vs2fs_location8;
#else
vec4 _vs2fs_location8;
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat out vec4 _vs2fs_location9;
#else
vec4 _vs2fs_location9;
#endif
#if defined(NEMI_MESH_STAGE) && NEMI_INST > 1
flat out int _vs2fs_location10;
#else
int _vs2fs_location10;
#endif
#if defined(MATERIAL_PALETTE)
flat out int _vs2fs_location11;
#else
int _vs2fs_location11;
#endif
#if defined(LIGHTMAP)
smooth out vec2 _vs2fs_location12;
#else
vec2 _vs2fs_location12;
#endif
#if defined(PROBES)
smooth out vec3 _vs2fs_location13;
#else
vec3 _vs2fs_location13;
#endif
#if defined(PROBES)
smooth out vec3 _vs2fs_location14;
#else
vec3 _vs2fs_location14;
#endif
#if defined(PROBES)
smooth out vec3 _vs2fs_location15;
#else
vec3 _vs2fs_location15;
#endif
#if defined(PROBES)
smooth out vec3 _vs2fs_location16;
#else
vec3 _vs2fs_location16;
#endif
#if defined(NEMI_OLD_POSE)
smooth out vec3 _vs2fs_location17;
#else
vec3 _vs2fs_location17;
#endif
#if defined(NEMI_OLD_POSE)
smooth out vec3 _vs2fs_location18;
#else
vec3 _vs2fs_location18;
#endif
#if defined(NEMI_OLD_POSE)
flat out float _vs2fs_location19;
#else
float _vs2fs_location19;
#endif

int instance_of(int index_1) {
#if defined(GPU_INSTANCE_BUFFER)
    {
        return index_1;
    }
#endif
#if NEMI_INST > 1
    {
#if defined(LODFADE) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
        {
            if ((index_1 >= 256)) {
                return ((index_1 - 256) >> 6u);
            }
        }
#endif
        return index_1;
    }
#endif
    return 0;
}

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED)) || (defined(MORPH))
float part(vec4 v_1, int i_1) {
    if ((i_1 == 0)) {
        return v_1.x;
    }
    if ((i_1 == 1)) {
        return v_1.y;
    }
    if ((i_1 == 2)) {
        return v_1.z;
    }
    return v_1.w;
}
#endif

#if defined(MORPH)
ivec2 cell(int index_1, int wide_1) {
    return ivec2((index_1 - wide_1 * (index_1 / wide_1)), (index_1 / wide_1));
}
#endif

#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
vec3 turned(vec3 v_1, S8_Bones bones_1) {
    return vec3(dot(bones_1.x.xyz, v_1), dot(bones_1.y.xyz, v_1), dot(bones_1.z.xyz, v_1));
}
#endif

#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
S9_Shape moved(S9_Shape shape_1, S8_Bones bones_1) {
    vec3 p_1 = shape_1.at.xyz;
    vec3 _e20 = turned(shape_1.n, bones_1);
    vec3 _e22 = turned(shape_1.t, bones_1);
    return S9_Shape(vec4(vec3(dot(bones_1.x, vec4(p_1, 1.0)), dot(bones_1.y, vec4(p_1, 1.0)), dot(bones_1.z, vec4(p_1, 1.0))), 1.0), _e20, _e22);
}
#endif

#if (defined(BAKED) && !defined(SKINNED)) || (defined(SKINNED))
vec4 shares(vec4 weights_1) {
    return (weights_1 / vec4(max(dot(weights_1, vec4(1.0)), 1e-5)));
}
#endif

#if defined(BAKED) && !defined(SKINNED)
vec4 clip_row(highp sampler2D clips_1, int column_1, vec4 when_1) {
    vec4 _e9 = texelFetch(clips_1, ivec2(column_1, int((when_1.x + 0.5))), 0);
    vec4 _e16 = texelFetch(clips_1, ivec2(column_1, int((when_1.y + 0.5))), 0);
    return mix(_e9, _e16, when_1.z);
}
#endif

vec2 model_cover_turned(vec2 uv_1, vec4 uv_2, vec4 uv_3) {
    vec2 q_1 = (uv_1 * uv_2.zw);
    float c_1 = cos(uv_3.x);
    float s_1 = sin(uv_3.x);
    return (vec2(((c_1 * q_1.x) + (s_1 * q_1.y)), ((-(s_1) * q_1.x) + (c_1 * q_1.y))) + uv_2.xy);
}

vec3 outward(mat4x4 model_1, vec3 n_1) {
    vec3 x_1 = model_1[0].xyz;
    vec3 y_1 = model_1[1].xyz;
    vec3 z_1 = model_1[2].xyz;
    vec3 c_1 = cross(y_1, z_1);
    return ((((c_1 * n_1.x) + (cross(z_1, x_1) * n_1.y)) + (cross(x_1, y_1) * n_1.z)) * ((dot(x_1, c_1) < 0.0) ? -1.0 : 1.0));
}

#if defined(BAKED) && !defined(SKINNED)
S8_Bones bones_of_clip_buf0_(vec4 joints_1, vec4 weights_1, highp sampler2D clips_1, vec4 when_1) {
    S8_Bones b_1 = S8_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec4 _e12 = shares(weights_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e63 = k_1;
            k_1 = (_e63 + 1);
        }
        loop_init_1 = false;
        int _e16 = k_1;
        if ((_e16 < 4)) {
        } else {
            break;
        }
        {
            int _e18 = k_1;
            float _e19 = part(_e12, _e18);
            if ((_e19 > 0.0)) {
                int _e22 = k_1;
                float _e23 = part(joints_1, _e22);
                int slot_1 = int((_e23 + 0.5));
                vec4 _e31 = u3[(slot_1 / 4)];
                float _e34 = part(_e31, (slot_1 - 4 * (slot_1 / 4)));
                int at_1 = (int((_e34 + 0.5)) * 3);
                vec4 _e42 = b_1.x;
                vec4 _e43 = clip_row(clips_1, at_1, when_1);
                b_1.x = (_e42 + (_e43 * _e19));
                vec4 _e48 = b_1.y;
                vec4 _e51 = clip_row(clips_1, (at_1 + 1), when_1);
                b_1.y = (_e48 + (_e51 * _e19));
                vec4 _e56 = b_1.z;
                vec4 _e59 = clip_row(clips_1, (at_1 + 2), when_1);
                b_1.z = (_e56 + (_e59 * _e19));
            }
        }
    }
    S8_Bones _e65 = b_1;
    return _e65;
}
#endif

#if (defined(NEMI_OLD_POSE)) && (defined(SKINNED))
S8_Bones bones_of_buf1_(vec4 joints_1, vec4 weights_1) {
    S8_Bones b_1 = S8_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec4 _e10 = shares(weights_1);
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
                float _e21 = part(joints_1, _e20);
                int at_1 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b_1.x;
                vec4 _e32 = u6[at_1];
                b_1.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b_1.y;
                vec4 _e42 = u6[(at_1 + 1)];
                b_1.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b_1.z;
                vec4 _e52 = u6[(at_1 + 2)];
                b_1.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S8_Bones _e58 = b_1;
    return _e58;
}
#endif

#if (defined(MORPH)) && (defined(NEMI_OLD_POSE))
S9_Shape mixed_buf2_(S9_Shape shape_1, int vertex_1, highp sampler2D targets_1) {
    S9_Shape s_1 = S9_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int k_1 = 0;
    s_1 = shape_1;
    vec4 info_1 = u7[32];
    float _e10 = u7[33].x;
    int wide_1 = int(_e10);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e93 = k_1;
            k_1 = (_e93 + 1);
        }
        loop_init_1 = false;
        int _e15 = k_1;
        if ((_e15 < 64)) {
        } else {
            break;
        }
        {
            int _e17 = k_1;
            float _e21 = u7[33].y;
            if ((_e17 >= int(_e21))) {
                break;
            }
            int _e25 = k_1;
            vec4 _e29 = u7[(_e25 / 4)];
            int _e30 = k_1;
            float _e33 = part(_e29, (_e30 - 4 * (_e30 / 4)));
            int _e35 = k_1;
            vec4 _e41 = u7[(16 + (_e35 / 4))];
            int _e42 = k_1;
            float _e45 = part(_e41, (_e42 - 4 * (_e42 / 4)));
            int target_1 = int((_e45 + 0.5));
            if ((((target_1 < 0) || (target_1 >= int(info_1.w))) || (_e33 == 0.0))) {
                continue;
            }
            int first_1 = (int(info_1.x) + ((((target_1 * int(info_1.z)) + vertex_1) - int(info_1.y)) * 2));
            vec4 _e72 = s_1.at;
            ivec2 _e73 = cell(first_1, wide_1);
            vec4 _e75 = texelFetch(targets_1, _e73, 0);
            s_1.at = (_e72 + vec4((_e33 * _e75.xyz), 0.0));
            vec3 _e83 = s_1.n;
)"
R"(            ivec2 _e86 = cell((first_1 + 1), wide_1);
            vec4 _e88 = texelFetch(targets_1, _e86, 0);
            s_1.n = (_e83 + (_e33 * _e88.xyz));
        }
    }
    S9_Shape _e95 = s_1;
    return _e95;
}
#endif

#if defined(PROBES)
vec4 texel_buf3_(highp sampler2D probes_1, int i_1) {
    float _e5 = u4[3].w;
    int wide_1 = int(_e5);
    vec4 _e11 = texelFetch(probes_1, ivec2((i_1 - wide_1 * (i_1 / wide_1)), (i_1 / wide_1)), 0);
    return _e11;
}
#endif

#if defined(PROBES)
S12_Around with_probe_buf4_(S12_Around sum_1, highp sampler2D probes_1, ivec3 cell_var_1, float share_1) {
    vec4 _e6 = u4[2];
    ivec3 count_1 = ivec3(ivec3(_e6.xyz));
    ivec3 c_1 = min(max(cell_var_1, ivec3(0)), (count_1 - ivec3(1)));
    int i_1 = ((c_1.x + (count_1.x * (c_1.y + (count_1.y * c_1.z)))) * 3);
    vec4 _e27 = texel_buf3_(probes_1, i_1);
    vec4 _e30 = texel_buf3_(probes_1, (i_1 + 1));
    vec4 _e33 = texel_buf3_(probes_1, (i_1 + 2));
    return S12_Around((sum_1.all_ + (_e27.xyz * share_1)), (sum_1.by_x + (vec3(_e27.w, _e30.x, _e30.y) * share_1)), (sum_1.by_y + (vec3(_e30.z, _e30.w, _e33.x) * share_1)), (sum_1.by_z + (_e33.yzw * share_1)));
}
#endif

#if defined(PROBES)
S12_Around around_buf5_(highp sampler2D probes_1, vec3 place_1) {
    S12_Around sum_1 = S12_Around(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    int k_1 = 0;
    vec4 _e14 = u4[0];
    vec4 _e19 = u4[1];
    vec4 _e26 = u4[2];
    vec3 at_1 = clamp(((place_1 - _e14.xyz) * _e19.xyz), vec3(0.0), (_e26.xyz - vec3(1.0)));
#if NEMI_GIQ >= 2
    {
        vec4 _e36 = u4[2];
        vec3 low_1 = min(floor(at_1), max((_e36.xyz - vec3(2.0)), vec3(0.0)));
        vec3 t_1 = (at_1 - low_1);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e82 = k_1;
                k_1 = (_e82 + 1);
            }
            loop_init_1 = false;
            int _e49 = k_1;
            if ((_e49 < 8)) {
            } else {
                break;
            }
            {
                int _e51 = k_1;
                int _e54 = k_1;
                int _e59 = k_1;
                ivec3 o_1 = ivec3((_e51 & 1), ((_e54 >> 1u) & 1), ((_e59 >> 2u) & 1));
                vec3 w_1 = mix((vec3(1.0) - t_1), t_1, vec3(vec3(o_1)));
                S12_Around _e71 = sum_1;
                S12_Around _e80 = with_probe_buf4_(_e71, probes_1, (ivec3(ivec3(low_1)) + o_1), ((w_1.x * w_1.y) * w_1.z));
                sum_1 = _e80;
            }
        }
    }
#else
    {
        S12_Around _e84 = sum_1;
        S12_Around _e91 = with_probe_buf4_(_e84, probes_1, ivec3(ivec3((at_1 + vec3(0.5)))), 1.0);
        sum_1 = _e91;
    }
#endif
    S12_Around _e92 = sum_1;
    return _e92;
}
#endif

#if defined(SKINNED)
S8_Bones bones_of_buf6_(vec4 joints_1, vec4 weights_1) {
    S8_Bones b_1 = S8_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec4 _e10 = shares(weights_1);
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
                float _e21 = part(joints_1, _e20);
                int at_1 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b_1.x;
                vec4 _e32 = u3[at_1];
                b_1.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b_1.y;
                vec4 _e42 = u3[(at_1 + 1)];
                b_1.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b_1.z;
                vec4 _e52 = u3[(at_1 + 2)];
                b_1.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S8_Bones _e58 = b_1;
    return _e58;
}
#endif

#if defined(MORPH)
S9_Shape mixed_buf7_(S9_Shape shape_1, int vertex_1, highp sampler2D targets_1) {
    S9_Shape s_1 = S9_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int k_1 = 0;
    s_1 = shape_1;
    vec4 info_1 = u4[32];
    float _e10 = u4[33].x;
    int wide_1 = int(_e10);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e93 = k_1;
            k_1 = (_e93 + 1);
        }
        loop_init_1 = false;
        int _e15 = k_1;
        if ((_e15 < 64)) {
        } else {
            break;
        }
        {
            int _e17 = k_1;
            float _e21 = u4[33].y;
            if ((_e17 >= int(_e21))) {
                break;
            }
            int _e25 = k_1;
            vec4 _e29 = u4[(_e25 / 4)];
            int _e30 = k_1;
            float _e33 = part(_e29, (_e30 - 4 * (_e30 / 4)));
            int _e35 = k_1;
            vec4 _e41 = u4[(16 + (_e35 / 4))];
            int _e42 = k_1;
            float _e45 = part(_e41, (_e42 - 4 * (_e42 / 4)));
            int target_1 = int((_e45 + 0.5));
            if ((((target_1 < 0) || (target_1 >= int(info_1.w))) || (_e33 == 0.0))) {
                continue;
            }
            int first_1 = (int(info_1.x) + ((((target_1 * int(info_1.z)) + vertex_1) - int(info_1.y)) * 2));
            vec4 _e72 = s_1.at;
            ivec2 _e73 = cell(first_1, wide_1);
            vec4 _e75 = texelFetch(targets_1, _e73, 0);
            s_1.at = (_e72 + vec4((_e33 * _e75.xyz), 0.0));
            vec3 _e83 = s_1.n;
            ivec2 _e86 = cell((first_1 + 1), wide_1);
            vec4 _e88 = texelFetch(targets_1, _e86, 0);
            s_1.n = (_e83 + (_e33 * _e88.xyz));
        }
    }
    S9_Shape _e95 = s_1;
    return _e95;
}
#endif

vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}

vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}

vec4 row(S13_Rooms rooms_1, int i_1) {
    if ((i_1 < 4)) {
        return rooms_1.rows_a[i_1];
    }
    if ((i_1 < 8)) {
        return rooms_1.rows_b[(i_1 - 4)];
    }
    if ((i_1 < 12)) {
        return rooms_1.rows_c[(i_1 - 8)];
    }
    if ((i_1 < 16)) {
        return rooms_1.rows_d[(i_1 - 12)];
    }
    if ((i_1 < 20)) {
        return rooms_1.rows_e[(i_1 - 16)];
    }
    return rooms_1.rows_f[(i_1 - 20)];
}

void main() {
    vec3 at_1 = _p2vs_location0;
    vec3 n_1 = _p2vs_location1;
    vec2 uv_1 = _p2vs_location2;
    vec4 tangent_1 = _p2vs_location3;
    vec4 paint_1 = _p2vs_location4;
    vec4 extra_1 = _p2vs_location5;
    vec4 weights_1 = _p2vs_location6;
    uint index_in_1 = uint(gl_InstanceID);
    uint vertex_in_1 = uint(gl_VertexID);
    S9_Shape shape_1 = S9_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    vec4 place_1 = vec4(0.0);
    int row_var_1 = 0;
    vec4 lod_1 = vec4(0.0);
    int tag_1 = 0;
    vec2 light_uv_1 = vec2(0.0);
    S12_Around around_var_1 = S12_Around(vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    vec3 old_place_1 = vec3(0.0);
    vec3 old_n_1 = vec3(0.0);
    float old_known_1 = 0.0;
    S9_Shape old_1 = S9_Shape(vec4(0.0), vec3(0.0), vec3(0.0));
    int index_1 = int(index_in_1);
    int vertex_1 = int(vertex_in_1);
    View view_1 = u1;
    S9_Material material_1 = u2;
    int _e16 = instance_of(index_1);
    S9_Instance thing_1 = u0[_e16];
    mat4x4 model_1 = thing_1.model;
    vec4 eye_1 = view_1.frame.eye;
    S9_Shape whole_1 = S9_Shape(vec4(at_1, 1.0), n_1, tangent_1.xyz);
    shape_1 = whole_1;
#if defined(MORPH)
    {
        S9_Shape _e28 = shape_1;
        S9_Shape _e30 = mixed_buf7_(_e28, vertex_1, tex8);
        shape_1 = _e30;
    }
#endif
#if defined(SKINNED)
    {
        S9_Shape _e32 = shape_1;
        S8_Bones _e33 = bones_of_buf6_(extra_1, weights_1);
        S9_Shape _e34 = moved(_e32, _e33);
        shape_1 = _e34;
    }
#endif
#if defined(BAKED) && !defined(SKINNED)
    {
        S9_Shape _e36 = shape_1;
        S8_Bones _e39 = bones_of_clip_buf0_(extra_1, weights_1, tex7, thing_1.clip);
        S9_Shape _e40 = moved(_e36, _e39);
        shape_1 = _e40;
    }
#endif
#if defined(NEMI_VERTEX_GRAPH)
    {
        vec4 _e43 = shape_1.at;
        vec4 there_1 = (model_1 * _e43);
        vec2 _e47 = model_cover_turned(uv_1, material_1.uv0_, material_1.uv1_);
        vec4 _e49 = shape_1.at;
        vec3 _e59 = shape_1.n;
        vec3 _e60 = outward(model_1, _e59);
        vec4 _e67 = shape_1.at;
        vec3 _e69 = shape_1.n;
        S5_Bent _e70;
        {
            vec2 sg_uv = _e47;
            vec2 sg_uv0 = uv_1;
            vec3 sg_object = _e49.xyz;
            vec3 sg_world = there_1.xyz;
            vec3 sg_c0 = model_1[0].xyz;
            vec3 sg_c1 = model_1[1].xyz;
            vec3 sg_c2 = model_1[2].xyz;
            vec3 sg_normal = _e60;
            vec3 sg_view = (eye_1.xyz - there_1.xyz);
            vec4 sg_color = paint_1;
            float sg_time = eye_1.w;
            vec4 sg_anim = thing_1.clip;
            vec4 sg_at = _e67;
            vec3 sg_turn = _e69;
/*vertex_graph*/
            S5_Bent bent_here_1 = S5_Bent(vec4(0.0), vec3(0.0));
            bent_here_1 = S5_Bent(sg_at, sg_turn);
            bent_here_1.n = sg_turn;
            S5_Bent _e17_here = bent_here_1;
            _e70 = _e17_here;
        }
        shape_1.at = _e70.at;
        shape_1.n = _e70.n;
    }
#endif
    vec4 _e76 = shape_1.at;
    place_1 = (model_1 * _e76);
    vec3 _e80 = shape_1.n;
    vec3 _e81 = outward(model_1, _e80);
#if defined(OUTLINE) && !defined(SELECTION_MASK)
    {
        vec4 _e83 = place_1;
        place_1 = (_e83 + vec4((normalize(_e81) * thing_1.draw.z), 0.0));
    }
#endif
#if defined(MATERIAL_PALETTE)
    {
#if defined(MATERIAL_INSTANCE_PALETTE)
        {
            row_var_1 = int((thing_1.lod.z + 0.5));
        }
#else
        {
            row_var_1 = int(((weights_1.x * 255.0) + 0.5));
        }
#endif
    }
#endif
    lod_1 = thing_1.lod;
#if defined(LODFADE) && (defined(NEMI_VULKAN) || (defined(__METAL_VERSION__) && !defined(GPU_INSTANCE_BUFFER)))
    {
#if NEMI_INST > 1
        {
            tag_1 = ((index_1 >= 256) ? (index_1 & 63) : 0);
        }
#else
        {
            tag_1 = ((index_1 >= 256) ? (index_1 & 63) : index_1);
        }
#endif
        int _e123 = tag_1;
        int _e126 = tag_1;
        if (((_e123 >= 1) && (_e126 <= 34))) {
            int _e130 = tag_1;
            int _e131 = tag_1;
            int _e141 = tag_1;
            vec4 _e147 = lod_1;
            lod_1 = vec4((float((_e130 - ((_e131 < 18) ? 1 : 18))) / 16.0), ((_e141 < 18) ? 1.0 : 0.0), _e147.zw);
        }
    }
#endif
#if defined(LIGHTMAP)
    {
        light_uv_1 = ((((extra_1.xz + (extra_1.yw * 256.0)) * 1.5259022e-5) * thing_1.clip.xy) + thing_1.clip.zw);
    }
#endif
#if defined(PROBES)
    {
        vec4 _e179 = place_1;
        S12_Around _e181 = around_buf5_(tex8, _e179.xyz);
        around_var_1 = _e181;
    }
#endif
#if defined(NEMI_OLD_POSE)
    {
        float _e194 = u6[5].x;
        old_known_1 = _e194;
        float _e195 = old_known_1;
        if ((_e195 == 1.0)) {
            old_1 = whole_1;
#if defined(MORPH)
            {
                S9_Shape _e200 = old_1;
                S9_Shape _e202 = mixed_buf2_(_e200, vertex_1, tex8);
                old_1 = _e202;
            }
#endif
#if defined(SKINNED)
            {
                S9_Shape _e204 = old_1;
                S8_Bones _e208 = bones_of_buf1_((extra_1 + vec4(2.0)), weights_1);
                S9_Shape _e209 = moved(_e204, _e208);
                old_1 = _e209;
            }
#endif
#if defined(BAKED) && !defined(SKINNED)
            {
                S9_Shape _e211 = old_1;
                vec4 _e215 = u6[4];
                S8_Bones _e216 = bones_of_clip_buf0_(extra_1, weights_1, tex7, _e215);
                S9_Shape _e217 = moved(_e211, _e216);
                old_1 = _e217;
            }
#endif
            vec4 _e220 = u6[0];
            vec4 _e223 = u6[1];
)"
R"(            vec4 _e226 = u6[2];
            vec4 _e229 = u6[3];
            mat4x4 old_model_1 = mat4x4(_e220, _e223, _e226, _e229);
            vec4 _e232 = old_1.at;
            old_place_1 = (old_model_1 * _e232).xyz;
            vec3 _e236 = old_1.n;
            vec3 _e237 = outward(old_model_1, _e236);
            old_n_1 = _e237;
        }
    }
#endif
    vec4 _e240 = place_1;
    vec4 _e242 = place_1;
    vec4 _e245 = shape_1.at;
    vec2 _e249 = model_cover_turned(uv_1, material_1.uv0_, material_1.uv1_);
    vec3 _e251 = shape_1.t;
    vec4 _e261 = lod_1;
    int _e262 = row_var_1;
    vec2 _e263 = light_uv_1;
    vec3 _e265 = around_var_1.all_;
    vec3 _e267 = around_var_1.by_x;
    vec3 _e269 = around_var_1.by_y;
    vec3 _e271 = around_var_1.by_z;
    vec3 _e272 = old_place_1;
    vec3 _e273 = old_n_1;
    float _e274 = old_known_1;
    Corner _tmp_return = Corner((view_1.frame.view_projection * _e240), _e242.xyz, _e245.xyz, _e81, _e249, paint_1, vec4((model_1 * vec4(_e251, 0.0)).xyz, tangent_1.w), thing_1.tint, thing_1.team, thing_1.draw, _e261, index_1, _e262, _e263, _e265, _e267, _e269, _e271, _e272, _e273, _e274);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.place;
    _vs2fs_location1 = _tmp_return.own;
    _vs2fs_location2 = _tmp_return.n;
    _vs2fs_location3 = _tmp_return.uv;
    _vs2fs_location4 = _tmp_return.paint;
    _vs2fs_location5 = _tmp_return.tangent;
    _vs2fs_location6 = _tmp_return.tint;
    _vs2fs_location7 = _tmp_return.team;
    _vs2fs_location8 = _tmp_return.draw;
    _vs2fs_location9 = _tmp_return.lod;
    _vs2fs_location10 = _tmp_return.number;
    _vs2fs_location11 = _tmp_return.row;
    _vs2fs_location12 = _tmp_return.light_uv;
    _vs2fs_location13 = _tmp_return.around_all;
    _vs2fs_location14 = _tmp_return.around_x;
    _vs2fs_location15 = _tmp_return.around_y;
    _vs2fs_location16 = _tmp_return.around_z;
    _vs2fs_location17 = _tmp_return.old_place;
    _vs2fs_location18 = _tmp_return.old_n;
    _vs2fs_location19 = _tmp_return.old_known;
    return;
}

)";

inline constexpr const char* kFragment = R"(
struct S9_Instance {
    mat4x4 model;
    vec4 tint;
    vec4 team;
    vec4 draw;
    vec4 clip;
    vec4 lod;
};

struct S14_Frame {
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

struct S13_Rooms {
    vec4 head;
    mat4x4 rows_a;
    mat4x4 rows_b;
    mat4x4 rows_c;
    mat4x4 rows_d;
    mat4x4 rows_e;
    mat4x4 rows_f;
};

struct S17_Pages {
    vec4 right;
    vec4 up;
    vec4 sun;
    vec4 range;
    vec4 source;
    vec4 u_layout;
    mat4x4 near_levels;
    mat4x4 far_levels;
};

struct View {
    S14_Frame frame;
#if defined(NEMI_REFLECTION_PROBES) || defined(NEMI_SUN_PAGES)
    S13_Rooms rooms;
#endif
#if defined(NEMI_SUN_PAGES)
    S17_Pages pages;
#endif
};

struct S9_Material {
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
    vec3 place;
    vec3 own;
    vec3 n;
    vec2 uv;
    vec4 paint;
    vec4 tangent;
    vec4 tint;
    vec4 team;
    vec4 draw;
    vec4 lod;
    int number;
    int row;
    vec2 light_uv;
    vec3 around_all;
    vec3 around_x;
    vec3 around_y;
    vec3 around_z;
    vec3 old_place;
    vec3 old_n;
    float old_known;
};

struct S19_Page {
    vec2 uv;
    vec2 scale;
    int layer;
};

struct Ground {
    vec3 colour;
    float team;
    float alpha;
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

struct S18_SunPlace {
    vec2 uv;
    float depth;
    bool outside;
    vec2 slope;
    float footprint;
};

struct S20_Seen {
    vec2 uv;
    float depth;
};

struct S10_Lamp {
    vec3 way;
    vec3 light;
    float facing;
};

struct S10_Lobes {
    vec3 diffuse;
    vec3 shine;
};

struct S3_Shadow {
    int offset;
    int side;
    ivec2 texel;
    int resolution;
    vec3 way;
    vec3 n;
    float distance_;
    float bias;
};

struct S3_GridLamp {
    vec3 light;
    vec3 way;
    float facing;
    float shines;
};

struct S3_Lit {
    vec3 diffuse;
    vec3 shine;
    float open;
};

struct S3_Near {
    vec3 way;
    float fade;
    float distance_;
};

struct S13_Room {
    vec3 light;
    float share;
};

struct S6_Inner {
    vec4 colour;
    vec4 tint;
    vec4 depth;
    vec4 thin;
    vec4 map;
};

struct S15_Place {
    vec3 at;
    bool sky;
};

struct S15_Hit {
    vec3 colour;
    float sure;
};

struct S3_Key {
    vec3 light;
    vec3 way;
};

struct Drawn {
    vec4 shown;
    vec4 surface;
    vec4 third;
    vec4 fourth;
};

#if (defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) || defined(NEMI_MESH_STAGE)
layout(std140) uniform U0 { S9_Instance u0[NEMI_INST]; };
#endif

layout(std140) uniform U1 { View u1; };

layout(std140) uniform U2 { S9_Material u2; };

#if defined(MATERIAL_PALETTE)
layout(std140) uniform U3 { vec4 u3[NEMI_BONES]; };
#endif

#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(PROBES))) || ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(LIGHTMAP)))
#if defined(MORPH)
layout(std140) uniform U4 { vec4 u4[34]; };
#else
layout(std140) uniform U4 { vec4 u4[4]; };
#endif
#endif

layout(std140) uniform U5 { vec4 u5[83]; };

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_MODEL_ENVIRONMENT))
layout(std140) uniform U6 { vec4 u6; };
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
layout(std140) uniform U7 { vec4 u7[246]; };
#endif

#if defined(NEMI_MODEL_VT)
layout(std140) uniform U41 { vec4 u41[3]; };
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
layout(std140) uniform U43 { vec4 u43[9]; };
#endif

#if defined(NEMI_HW_SHADOW)
#if (!defined(NEMI_HW_SHADOW)) || (!(defined(NEMI_OPAQUE_UNLIT)))
uniform highp sampler2DShadow tex0;
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
uniform highp sampler2D tex0;
#endif

#endif
uniform mediump sampler2D tex1;

#if NEMI_Q >= 1
uniform mediump sampler2D tex2;
#endif

#if defined(NORMALMAP) && NEMI_Q >= 1
uniform mediump sampler2D tex3;
#endif

#if (NEMI_Q >= 2) || ((NEMI_Q >= 1) && (defined(NEMI_SUBSURFACE)))
uniform mediump sampler2D tex4;
#endif

#if NEMI_Q >= 1
uniform mediump sampler2D tex5;
#endif

uniform mediump sampler2D tex6;

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(LIGHTMAP))
uniform highp sampler2D tex7;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(LIGHTMAP))
uniform highp sampler2D tex8;
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
uniform highp sampler2D tex9;
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
uniform highp sampler2D tex10;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
uniform highp sampler2D tex11;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
uniform highp sampler2D tex12;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_MODEL_ENVIRONMENT))
uniform highp sampler2D tex13;
#endif

#if defined(VIRTUAL_ALPHA_MASK)
uniform mediump sampler2D tex15;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
uniform highp sampler2D tex24;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
uniform highp sampler2D tex25;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
uniform highp sampler2DArray tex26;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
uniform highp sampler2D tex27;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
uniform highp sampler2DArray tex28;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2D tex25;
#define tex29 tex25
#else
uniform highp sampler2D tex29;
#endif
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2DArray tex26;
#define tex30 tex26
#else
uniform highp sampler2DArray tex30;
#endif
#endif

#if defined(NEMI_HW_SHADOW)
#if (!defined(NEMI_HW_SHADOW)) || ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS)))
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2DShadow tex27;
#define tex31 tex27
#else
uniform highp sampler2DShadow tex31;
#endif
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
#if !defined(NEMI_SUN_PAGES)
uniform highp sampler2D tex27;
#define tex31 tex27
#else
uniform highp sampler2D tex31;
#endif
#endif

#endif
#if defined(NEMI_MODEL_VT)
uniform highp sampler2DArray tex41;
#endif

#if defined(NEMI_MODEL_VT)
uniform highp sampler2DArray tex42;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
uniform highp sampler2D tex43;
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
uniform highp sampler2D tex44;
#endif

smooth in vec3 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec3 _vs2fs_location2;
smooth in vec2 _vs2fs_location3;
smooth in vec4 _vs2fs_location4;
smooth in vec4 _vs2fs_location5;
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat in vec4 _vs2fs_location6;
#else
#define _vs2fs_location6 vec4(0.0)
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat in vec4 _vs2fs_location7;
#else
#define _vs2fs_location7 vec4(0.0)
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat in vec4 _vs2fs_location8;
#else
#define _vs2fs_location8 vec4(0.0)
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
flat in vec4 _vs2fs_location9;
#else
#define _vs2fs_location9 vec4(0.0)
#endif
#if defined(NEMI_MESH_STAGE) && NEMI_INST > 1
flat in int _vs2fs_location10;
#else
#define _vs2fs_location10 int(0)
#endif
#if defined(MATERIAL_PALETTE)
flat in int _vs2fs_location11;
#else
#define _vs2fs_location11 int(0)
#endif
#if defined(LIGHTMAP)
smooth in vec2 _vs2fs_location12;
#else
#define _vs2fs_location12 vec2(0.0)
#endif
#if defined(PROBES)
smooth in vec3 _vs2fs_location13;
#else
#define _vs2fs_location13 vec3(0.0)
#endif
#if defined(PROBES)
smooth in vec3 _vs2fs_location14;
#else
#define _vs2fs_location14 vec3(0.0)
#endif
#if defined(PROBES)
smooth in vec3 _vs2fs_location15;
#else
#define _vs2fs_location15 vec3(0.0)
#endif
#if defined(PROBES)
smooth in vec3 _vs2fs_location16;
#else
#define _vs2fs_location16 vec3(0.0)
#endif
#if defined(NEMI_OLD_POSE)
smooth in vec3 _vs2fs_location17;
#else
#define _vs2fs_location17 vec3(0.0)
#endif
#if defined(NEMI_OLD_POSE)
smooth in vec3 _vs2fs_location18;
#else
#define _vs2fs_location18 vec3(0.0)
#endif
#if defined(NEMI_OLD_POSE)
flat in float _vs2fs_location19;
#else
#define _vs2fs_location19 float(0.0)
#endif
layout(location = 0) out vec4 _fs2p_location0;
#if NEMI_SURFACES >= 1
layout(location = 1) out vec4 _fs2p_location1;
#endif
#if NEMI_SURFACES >= 2
layout(location = 2) out vec4 _fs2p_location2;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
layout(location = 3) out vec4 _fs2p_location3;
#endif

#if (NEMI_Q >= 1) && (defined(NEMI_SUBSURFACE))
float part(vec4 v_1, int i_1) {
    if ((i_1 == 0)) {
        return v_1.x;
    }
    if ((i_1 == 1)) {
        return v_1.y;
    }
    if ((i_1 == 2)) {
        return v_1.z;
    }
    return v_1.w;
}
#endif

#if NEMI_HDR
#if (defined(DRAW_CALL_VIEW)) || (STUDIO_DEBUG_VIEW == 10) || (defined(OUTLINE))
vec3 encode(vec3 c_1) {
    {
        return max(c_1, vec3(0.0));
    }
}
#endif

#endif
#if !NEMI_HDR
#if (defined(DRAW_CALL_VIEW)) || (STUDIO_DEBUG_VIEW == 10) || (defined(OUTLINE))
vec3 encode(vec3 c_1) {
    return sqrt(c_1);
}
#endif

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) || (defined(LODFADE))
float pattern(vec2 pixel_1) {
    int x_1 = int(floor(pixel_1.x));
    int y_1 = int(floor(pixel_1.y));
    return ((float(((((((x_1 ^ y_1) & 1) * 8) + ((y_1 & 1) * 4)) + ((x_1 ^ y_1) & 2)) + ((y_1 >> 1u) & 1))) + 0.5) / 16.0);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
bool aperture(vec2 pixel_1, vec3 place_1, vec4 reveal_1, vec4 axis_var_1) {
    if ((reveal_1.w <= 0.0)) {
        return false;
    }
    vec3 delta_1 = (place_1 - reveal_1.xyz);
    float z_1 = dot(delta_1, axis_var_1.xyz);
    float radius_1 = (reveal_1.w * max(0.01, (1.0 - (z_1 * axis_var_1.w))));
    float radial_1 = length((delta_1 - (axis_var_1.xyz * z_1)));
    float _e33 = pattern(pixel_1);
    return (((1.0 - smoothstep((radius_1 * 0.48), radius_1, radial_1)) * smoothstep(0.04, 0.24, z_1)) > _e33);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float hash(vec3 at_1) {
    vec3 p_1 = (fract(((at_1 * 0.3183099) + vec3(0.1))) * 17.0);
    return fract((((p_1.x * p_1.y) * p_1.z) * ((p_1.x + p_1.y) + p_1.z)));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float noise(vec3 x_1) {
    vec3 i_1 = floor(x_1);
    vec3 g_1 = fract(x_1);
    vec3 f_1 = ((g_1 * g_1) * (vec3(3.0) - (2.0 * g_1)));
    float _e10 = hash(i_1);
    float _e16 = hash((i_1 + vec3(1.0, 0.0, 0.0)));
    float _e24 = hash((i_1 + vec3(0.0, 1.0, 0.0)));
    float _e30 = hash((i_1 + vec3(1.0, 1.0, 0.0)));
    float _e40 = hash((i_1 + vec3(0.0, 0.0, 1.0)));
    float _e46 = hash((i_1 + vec3(1.0, 0.0, 1.0)));
    float _e54 = hash((i_1 + vec3(0.0, 1.0, 1.0)));
)"
R"(    float _e60 = hash((i_1 + vec3(1.0, 1.0, 1.0)));
    return mix(mix(mix(_e10, _e16, f_1.x), mix(_e24, _e30, f_1.x), f_1.y), mix(mix(_e40, _e46, f_1.x), mix(_e54, _e60, f_1.x), f_1.y), f_1.z);
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
bool is_small(float x_1) {
    return (abs(x_1) <= 100000000.0);
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
bool are_small(vec2 v_1) {
    bool local_1 = false;
    bool _e2 = is_small(v_1.x);
    if (_e2) {
        bool _e6 = is_small(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    return _e8;
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
float way_of(float x_1, int mode_1) {
    if ((mode_1 == 0)) {
        return (((x_1 > 0.0) && (x_1 < 1.0)) ? 1.0 : 0.0);
    }
    return (((mode_1 == 2) && (fract((x_1 * 0.5)) >= 0.5)) ? -1.0 : 1.0);
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
vec4 colour_of(highp sampler2DArray atlas_1, S19_Page page_1, vec2 x_step_1, vec2 y_step_1, vec4 other_1) {
    if ((page_1.layer < 0)) {
        return other_1;
    }
    vec4 _e15 = textureGrad(atlas_1, vec3(page_1.uv, page_1.layer), (x_step_1 * page_1.scale), (y_step_1 * page_1.scale));
    return _e15;
}
#endif

#if defined(NEMI_MODEL_VT)
float wrapped(float x_1, int mode_1) {
    if ((mode_1 == 1)) {
        return fract(x_1);
    }
    if ((mode_1 == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}
#endif

#if defined(NEMI_MODEL_VT)
S19_Page page_of(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, ivec2 modes_1) {
    bool local_1 = false;
    S19_Page none_1 = S19_Page(vec2(0.5), vec2(0.0), -1);
    ivec2 tiles_1 = ivec2(uvec2(textureSize(table_1, 0).xy));
    if (!((layer_1 < 0))) {
        local_1 = (layer_1 >= int(uint(textureSize(table_1, 0).z)));
    } else {
        local_1 = true;
    }
    bool _e23 = local_1;
    if (((_e23 || (tiles_1.x <= 0)) || (tiles_1.y <= 0))) {
        return none_1;
    }
    float _e34 = wrapped(uv_1.x, modes_1.x);
    float _e37 = wrapped(uv_1.y, modes_1.y);
    vec2 at_1 = clamp(vec2(_e34, _e37), vec2(0.0), vec2(0.99999994));
    vec4 found_1 = texelFetch(table_1, ivec3(min(max(ivec2(ivec2((at_1 * vec2(vec2(tiles_1))))), ivec2(0)), (tiles_1 - ivec2(1))), layer_1), 0);
    ivec4 number_var_1 = ivec4(ivec4(floor(((found_1 * 255.0) + vec4(0.5)))));
    if ((number_var_1.w < 128)) {
        return none_1;
    }
    int place_1 = (number_var_1.x + (256 * number_var_1.y));
    ivec2 texels_1 = ivec2(uvec2(textureSize(atlas_1, 0).xy));
    if ((((place_1 >= int(uint(textureSize(atlas_1, 0).z))) || (texels_1.x <= 0)) || (texels_1.y <= 0))) {
        return none_1;
    }
    vec2 across_1 = (vec2(vec2(tiles_1)) / vec2(exp2(float(number_var_1.z))));
    vec2 edge_1 = (vec2(((rim_1 > 0.0) ? rim_1 : 0.5)) / vec2(vec2(texels_1)));
    if (((edge_1.x >= 0.5) || (edge_1.y >= 0.5))) {
        return none_1;
    }
    return S19_Page(mix(edge_1, (vec2(1.0) - edge_1), fract((at_1 * across_1))), ((vec2(1.0) - (2.0 * edge_1)) * across_1), place_1);
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
vec4 between_levels(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, vec4 other_1, vec2 x_step_1, vec2 y_step_1, float level_1, int levels_1, ivec2 modes_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool _e12 = are_small(uv_1);
    if (!(!(_e12))) {
        bool _e17 = are_small(x_step_1);
        local_1 = !(_e17);
    } else {
        local_1 = true;
    }
    bool _e20 = local_1;
    if (!(_e20)) {
        bool _e24 = are_small(y_step_1);
        local_2 = !(_e24);
    } else {
        local_2 = true;
    }
    bool _e27 = local_2;
    if (!(_e27)) {
        bool _e31 = is_small(rim_1);
        local_3 = !(_e31);
    } else {
        local_3 = true;
    }
    bool _e34 = local_3;
    if (!(_e34)) {
        bool _e38 = is_small(level_1);
        local_4 = !(_e38);
    } else {
        local_4 = true;
    }
    bool _e41 = local_4;
    if (_e41) {
        return other_1;
    }
    int all_1 = int(uint(textureSize(table_1, 0).z));
    if (((((levels_1 < 1) || (levels_1 > 30)) || (layer_1 < 0)) || (all_1 < levels_1))) {
        return other_1;
    }
    if (((layer_1 >= (all_1 / levels_1)) || ((all_1 - levels_1 * (all_1 / levels_1)) != 0))) {
        return other_1;
    }
    float l_1 = clamp(level_1, 0.0, float((levels_1 - 1)));
    int fine_1 = int(floor(l_1));
    int coarse_1 = min((fine_1 + 1), (levels_1 - 1));
    float _e74 = way_of(uv_1.x, modes_1.x);
    float _e77 = way_of(uv_1.y, modes_1.y);
    vec2 way_1 = vec2(_e74, _e77);
    S19_Page _e81 = page_of(atlas_1, table_1, uv_1, ((layer_1 * levels_1) + fine_1), rim_1, modes_1);
    vec4 _e84 = colour_of(atlas_1, _e81, (x_step_1 * way_1), (y_step_1 * way_1), other_1);
    if ((coarse_1 == fine_1)) {
        return _e84;
    }
    S19_Page _e88 = page_of(atlas_1, table_1, uv_1, ((layer_1 * levels_1) + coarse_1), rim_1, modes_1);
    vec4 _e91 = colour_of(atlas_1, _e88, (x_step_1 * way_1), (y_step_1 * way_1), other_1);
    return mix(_e84, _e91, (l_1 - float(fine_1)));
}
#endif

#if (defined(NEMI_MODEL_VT)) && (defined(NEMI_MODEL_VT_LEVELS))
vec4 along_pixel(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, vec4 other_1, vec2 x_step_1, vec2 y_step_1, vec2 texels_1, float bias_1, int levels_1, int most_1, ivec2 modes_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    vec4 sum_1 = vec4(0.0);
    int i_1 = 0;
    bool _e14 = are_small(uv_1);
    if (!(!(_e14))) {
        bool _e19 = are_small(x_step_1);
        local_1 = !(_e19);
    } else {
        local_1 = true;
    }
    bool _e22 = local_1;
    if (!(_e22)) {
        bool _e26 = are_small(y_step_1);
        local_2 = !(_e26);
    } else {
        local_2 = true;
    }
    bool _e29 = local_2;
    if (!(_e29)) {
        bool _e33 = are_small(texels_1);
        local_3 = !(_e33);
    } else {
        local_3 = true;
    }
    bool _e36 = local_3;
    if (!(_e36)) {
        bool _e40 = is_small(bias_1);
        local_4 = !(_e40);
    } else {
        local_4 = true;
    }
    bool _e43 = local_4;
    if (!(_e43)) {
        bool _e47 = is_small(rim_1);
        local_5 = !(_e47);
    } else {
        local_5 = true;
    }
    bool _e50 = local_5;
    if (_e50) {
        return other_1;
    }
    vec2 all_1 = max(texels_1, vec2(1.0));
    float x_1 = length((x_step_1 * all_1));
    float y_1 = length((y_step_1 * all_1));
    float long_1 = max(x_1, y_1);
    float short_1 = max(1.0, min(x_1, y_1));
    int count_1 = int(min(float(min(max(most_1, 1), 8)), max(1.0, ceil((long_1 / short_1)))));
    float part_var_1 = float(count_1);
    vec2 steps_1 = ((x_1 >= y_1) ? x_step_1 : y_step_1);
    float level_1 = max(0.0, (log2(max(max(short_1, (long_1 / part_var_1)), 1.0)) + bias_1));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e114 = i_1;
            i_1 = (_e114 + 1);
        }
        loop_init_1 = false;
        int _e89 = i_1;
        if ((_e89 < 8)) {
        } else {
            break;
        }
        {
            int _e91 = i_1;
            if ((_e91 >= count_1)) {
                break;
            }
            int _e93 = i_1;
            vec2 at_1 = (uv_1 + ((((float(_e93) + 0.5) / part_var_1) - 0.5) * steps_1));
            vec4 _e102 = sum_1;
            vec4 _e111 = between_levels(atlas_1, table_1, at_1, layer_1, rim_1, other_1, ((x_1 >= y_1) ? (x_step_1 / vec2(part_var_1)) : x_step_1), ((x_1 >= y_1) ? y_step_1 : (y_step_1 / vec2(part_var_1))), level_1, levels_1, modes_1);
            sum_1 = (_e102 + _e111);
        }
    }
    vec4 _e116 = sum_1;
    return (_e116 / vec4(part_var_1));
}
#endif

#if (!defined(NEMI_MODEL_VT_LEVELS)) && (defined(NEMI_MODEL_VT))
vec4 colour_at(highp sampler2DArray atlas_1, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, vec4 other_1, ivec2 modes_1) {
    S19_Page _e8 = page_of(atlas_1, table_1, uv_1, layer_1, rim_1, modes_1);
    vec4 found_1 = texture(atlas_1, vec3(_e8.uv, max(_e8.layer, 0)));
    return ((_e8.layer >= 0) ? found_1 : other_1);
}
#endif

#if NEMI_HDR
vec3 from_srgb(vec3 display_1) {
    vec3 c_1 = max(display_1, vec3(0.0));
    vec3 low_1 = (c_1 / vec3(12.92));
    vec3 high_1 = pow(((c_1 + vec3(0.055)) / vec3(1.055)), vec3(2.4));
    return vec3(((c_1.x <= 0.04045) ? low_1.x : high_1.x), ((c_1.y <= 0.04045) ? low_1.y : high_1.y), ((c_1.z <= 0.04045) ? low_1.z : high_1.z));
}

vec3 light_of(vec3 c_1) {
    {
        vec3 _e1 = from_srgb(c_1);
        return _e1;
    }
}

#endif
#if !NEMI_HDR
vec3 light_of(vec3 c_1) {
    return (c_1 * ((c_1 * ((c_1 * 0.30530602) + vec3(0.6821711))) + vec3(0.012522878)));
}

#endif
bool flag(S9_Material material_1, int bit_1) {
    int _e5 = (int(material_1.misc.w) / bit_1);
    return ((_e5 - 2 * (_e5 / 2)) == 1);
}

float brightness(vec3 c_1) {
    return dot(c_1, vec3(0.2126, 0.7152, 0.0722));
}

Ground in_team(vec4 base_1, float picture_alpha_1, float own_alpha_1, float row_alpha_1, float mask_1, vec3 team_1, int mode_1, float strength_1) {
    float much_1 = 0.0;
    float k_1 = 0.0;
    float alpha_1 = 0.0;
    if ((mode_1 == 1)) {
        return Ground(mix(base_1.xyz, (base_1.xyz * team_1), strength_1), strength_1, base_1.w);
    }
    if ((mode_1 < 1)) {
        return Ground(base_1.xyz, 0.0, base_1.w);
    }
    float _e23 = brightness(base_1.xyz);
    float shade_1 = min((0.5 + (_e23 * 1.5)), 1.0);
    much_1 = mask_1;
    k_1 = shade_1;
    alpha_1 = base_1.w;
    if ((mode_1 == 3)) {
        much_1 = (1.0 - picture_alpha_1);
        k_1 = 1.0;
        alpha_1 = row_alpha_1;
    }
    if ((mode_1 > 3)) {
        much_1 = (1.0 - own_alpha_1);
        alpha_1 = (row_alpha_1 * picture_alpha_1);
    }
    float _e44 = much_1;
    float w_1 = clamp((_e44 * strength_1), 0.0, 1.0);
    float _e50 = k_1;
    float _e53 = alpha_1;
    return Ground(mix(base_1.xyz, (team_1 * _e50), w_1), w_1, _e53);
}

#if !(defined(NEMI_OPAQUE_UNLIT))
float chance(float cell_var_1, float more_1) {
    return fract((sin(((cell_var_1 * 12.9898) + more_1)) * 43758.547));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float hair_cover(float mode_1, vec2 uv_1, vec3 own_1, vec3 n_1, vec3 tangent_1) {
    if ((mode_1 > 5.5)) {
        float _e8 = fwidth(uv_1.x);
        float share_1 = min(1.0, (0.060625 / max(_e8, 0.0001)));
        return mix(share_1, 1.0, smoothstep(0.93, 0.95, uv_1.y));
    }
    if ((mode_1 > 3.5)) {
        float across_1 = (uv_1.x * 210.0);
        float band_var_1 = fract((uv_1.y * 6.0));
        float _e37 = chance(floor(across_1), (floor((uv_1.y * 6.0)) * 4.1));
        float long_1 = (0.35 + (0.5 * fract((_e37 * 7.31))));
        float t_1 = clamp(((band_var_1 - 0.08) / long_1), 0.0, 1.0);
        float x_1 = (fract((across_1 + (((t_1 * t_1) * (_e37 - 0.5)) * 0.8))) - 0.5);
        float _e61 = fwidth(across_1);
        float wide_1 = max(_e61, 0.0001);
        float half_1 = (0.1 * (1.0 - (0.7 * t_1)));
        float strand_1 = (1.0 - smoothstep(half_1, (half_1 + wide_1), abs(x_1)));
        return mix((((strand_1 * step(0.3, _e37)) * step(band_var_1, (0.08 + long_1))) * step(0.08, band_var_1)), 0.25, smoothstep(0.5, 1.5, wide_1));
    }
    vec3 t_2 = normalize(tangent_1);
    vec3 b_1 = normalize((cross(normalize(n_1), t_2) + vec3(1e-6)));
    float across_2 = (dot(own_1, b_1) * 650.0);
    float cell_var_1 = floor(across_2);
    float _e114 = chance(cell_var_1, (floor(((dot(own_1, t_2) * 35.0) + (fract((sin(cell_var_1) * 43.7)) * 3.0))) * 78.233));
    float _e115 = fwidth(across_2);
    float wide_2 = max(_e115, 0.0001);
)"
R"(    float strand_2 = (1.0 - smoothstep(0.35, (0.35 + wide_2), abs((fract(across_2) - 0.5))));
    return mix((strand_2 * step(0.22, _e114)), 0.3, smoothstep(0.35, 1.0, wide_2));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 snowed(vec3 base_1, vec3 n_1, vec3 place_1, vec4 snow_1, bool leaves_1) {
    float mask_1 = 0.0;
    float green_1 = sqrt(max(base_1.y, 0.0));
    mask_1 = smoothstep(0.04, 0.69, ((n_1.y + (green_1 * 0.62)) - 0.23));
    if (leaves_1) {
        float _e19 = mask_1;
        mask_1 = max(_e19, (0.68 * smoothstep(0.045, 0.27, green_1)));
    }
    float wind_1 = ((0.5 + (0.24 * sin(((0.91 * place_1.x) + (0.54 * place_1.z))))) + (0.16 * sin(((place_1.z * 2.31) - (place_1.x * 1.6)))));
    float _e51 = noise((place_1 * 1.73));
    float deposit_1 = ((snow_1.x + (0.29 * (wind_1 - 0.5))) + (0.42 * (_e51 - 0.5)));
    float coat_1 = (smoothstep(0.02, 0.81, deposit_1) * smoothstep(0.0, 0.16, snow_1.x));
    vec3 _e88 = light_of(clamp((vec3(0.754, 0.848, 0.926) * ((0.88 + (0.21 * _e51)) + (0.13 * green_1))), vec3(0.0), vec3(1.0)));
    float _e89 = mask_1;
    return mix(base_1, _e88, clamp(((_e89 * coat_1) * snow_1.y), 0.0, 1.0));
}
#endif

#if (NEMI_SURFACES >= 1) || ((NEMI_SURFACES == 5 && !defined(MATERIAL_INSTANCE_PALETTE)) && (NEMI_SURFACES >= 3 && NEMI_HDR && defined(NEMI_ORDINARY) && !defined(LIGHTMAP) && !defined(PROBES)) && (defined(NEMI_OLD_POSE)))
vec2 on_eight(vec3 v_1) {
    vec3 n_1 = (v_1 / vec3(max(((abs(v_1.x) + abs(v_1.y)) + abs(v_1.z)), 1e-8)));
    if ((n_1.z >= 0.0)) {
        return n_1.xy;
    }
    return ((vec2(1.0) - abs(n_1.yx)) * vec2(((n_1.x >= 0.0) ? 1.0 : -1.0), ((n_1.y >= 0.0) ? 1.0 : -1.0)));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 map_place(mat4x4 projection_1, vec4 shadow_1, vec3 place_1) {
    vec4 clip_1 = (projection_1 * vec4(place_1, 1.0));
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    return vec3(uv_1.x, ((shadow_1.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y), ((p_1.z * shadow_1.y) + shadow_1.z));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
bool is_outside(vec3 p_1) {
    return (((((p_1.x <= 0.0) || (p_1.x >= 1.0)) || (p_1.y <= 0.0)) || (p_1.y >= 1.0)) || (p_1.z >= 1.0));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 first_row(mat4x4 m_1) {
    return vec3(m_1[0].x, m_1[1].x, m_1[2].x);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 third_row(mat4x4 m_1) {
    return vec3(m_1[0].z, m_1[1].z, m_1[2].z);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec2 plane_slope(S14_Frame frame_1, vec3 n_1) {
    vec3 _e3 = first_row(frame_1.sun_projection);
    vec3 ax_1 = (0.5 * _e3);
    mat4x4 m_1 = frame_1.sun_projection;
    vec3 up_1 = (0.5 * vec3(m_1[0].y, m_1[1].y, m_1[2].y));
    vec3 ay_1 = ((frame_1.shadow.x > 0.5) ? -(up_1) : up_1);
    vec3 _e25 = third_row(frame_1.sun_projection);
    vec3 az_1 = (frame_1.shadow.y * _e25);
    float turned_var_1 = dot(n_1, az_1);
    if ((abs(turned_var_1) > 1e-8)) {
        return ((-(vec2((dot(n_1, ax_1) / max(dot(ax_1, ax_1), 1e-12)), (dot(n_1, ay_1) / max(dot(ay_1, ay_1), 1e-12)))) * dot(az_1, az_1)) / vec2(turned_var_1));
    }
    return vec2(0.0);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float depth_in_metre(S14_Frame frame_1) {
    vec3 _e2 = third_row(frame_1.sun_projection);
    return (length(_e2) * frame_1.shadow.y);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float uv_in_metre(S14_Frame frame_1) {
    vec3 _e2 = first_row(frame_1.sun_projection);
    return (0.5 * length(_e2));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
S18_SunPlace sun_place(S14_Frame frame_1, vec3 place_1, vec3 n_1, bool flat_1) {
    float off_1 = 0.0;
    vec2 slope_1 = vec2(0.0);
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    off_1 = frame_1.quality.w;
#if defined(SKINNED) || defined(BAKED)
    {
        if ((frame_1.quality.y < 1.5)) {
            float _e21 = off_1;
            off_1 = (_e21 * clamp(((frame_1.quality.z / max(frame_1.shadow.w, 1e-7)) * 0.15), 1.0, 4.0));
        }
    }
#endif
    float _e37 = off_1;
    vec3 _e43 = map_place(frame_1.sun_projection, frame_1.shadow, (place_1 + ((n_1 * _e37) * (0.35 + back_1))));
    bool _e44 = is_outside(_e43);
    S18_SunPlace simple_1 = S18_SunPlace(_e43.xy, _e43.z, _e44, vec2(0.0), 1.0);
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return simple_1;
    }
#endif
    if (((frame_1.quality.x < 2.0) || (frame_1.quality.y < 0.5))) {
        return simple_1;
    }
    vec2 dx_1 = dFdx(_e43.xy);
    vec2 dy_1 = dFdy(_e43.xy);
    float zx_1 = dFdx(_e43.z);
    float zy_1 = dFdy(_e43.z);
    float det_1 = ((dx_1.x * dy_1.y) - (dx_1.y * dy_1.x));
    slope_1 = ((abs(det_1) > 1e-10) ? (vec2(((dy_1.y * zx_1) - (dx_1.y * zy_1)), ((dx_1.x * zy_1) - (dy_1.x * zx_1))) / vec2(det_1)) : vec2(0.0));
#if defined(SKINNED) || defined(BAKED)
    {
        if ((frame_1.quality.y < 1.5)) {
            slope_1 = vec2(0.0);
        }
    }
#endif
    if (flat_1) {
        vec2 _e103 = plane_slope(frame_1, n_1);
        slope_1 = _e103;
    }
    float _e104 = depth_in_metre(frame_1);
    float _e107 = uv_in_metre(frame_1);
    float steepest_1 = ((2.0 * _e104) / max(_e107, 1e-6));
    vec2 _e111 = slope_1;
    float steep_1 = length(_e111);
    if ((steep_1 > steepest_1)) {
        vec2 _e114 = slope_1;
        slope_1 = (_e114 * (steepest_1 / steep_1));
    }
    vec2 _e119 = slope_1;
    return S18_SunPlace(_e43.xy, _e43.z, _e44, _e119, max(length(dx_1), length(dy_1)));
}
#endif

#if defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_depth(highp sampler2DShadow sun_map_1, vec2 uv_1) {
    {
        return 1.0;
    }
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1) {
    {
        vec4 _e4 = vec4(texture(sun_map_1, vec3(uv_1, depth_1)));
        return _e4.x;
    }
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_depth(highp sampler2D sun_map_1, vec2 uv_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sun_map_1, 0).xy));
    vec4 _e18 = texelFetch(sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e18.x;
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float compared(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    vec2 base_1 = ((floor(p_1) + vec2(0.5)) / all_1);
    vec2 t_1 = (vec2(1.0) / all_1);
    float _e20 = sun_depth(sun_map_1, base_1);
    float _e26 = sun_depth(sun_map_1, (base_1 + vec2(t_1.x, 0.0)));
    float _e34 = sun_depth(sun_map_1, (base_1 + vec2(0.0, t_1.y)));
    float _e37 = sun_depth(sun_map_1, (base_1 + t_1));
    return mix(mix(step(depth_1, _e20), step(depth_1, _e26), f_1.x), mix(step(depth_1, _e34), step(depth_1, _e37), f_1.x), f_1.y);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1) {
    float _e5 = compared(sun_map_1, uv_1, depth_1);
    return _e5;
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
vec2 disk(int i_1) {
    vec4 row_var_1 = vec4(0.0);
    int two_1 = (i_1 / 2);
    if ((two_1 < 4)) {
        row_var_1 = mat4x4(vec4(-0.613, 0.617, 0.17, -0.04), vec4(-0.299, 0.791, 0.645, 0.493), vec4(-0.651, 0.717, 0.421, 0.027), vec4(-0.817, -0.271, -0.705, -0.668))[two_1];
    } else {
        if ((two_1 < 8)) {
            row_var_1 = mat4x4(vec4(0.977, -0.108, 0.063, -0.233), vec4(0.346, -0.894, -0.272, 0.416), vec4(-0.025, 0.919, -0.389, -0.144), vec4(0.733, -0.627, 0.282, 0.512))[(two_1 - 4)];
        } else {
            row_var_1 = mat4x4(vec4(-0.9, 0.16, 0.88, 0.25), vec4(-0.48, -0.86, 0.49, 0.86), vec4(-0.08, -0.98, 0.97, -0.36), vec4(-0.96, -0.36, 0.41, -0.73))[(two_1 - 8)];
        }
    }
    vec4 _e80 = row_var_1;
    vec4 _e82 = row_var_1;
    return (((i_1 - 2 * (i_1 / 2)) == 1) ? _e82.zw : _e80.xy);
}
#endif

#if defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
vec2 before_surface(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        return vec2(0.0);
    }
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float plane_compare(highp sampler2DShadow sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    {
        float _e5 = sun_compare(sun_map_1, uv_1, depth_1);
        return _e5;
    }
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_light(S14_Frame frame_1, highp sampler2DShadow sun_map_1, S18_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        float _e17 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e17;
    }
#endif
    if ((frame_1.quality.x < 0.9)) {
        float _e24 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e24);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e32 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e32;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e71 = i_1;
                i_1 = (_e71 + 1);
            }
            loop_init_1 = false;
            int _e45 = i_1;
            if ((_e45 < 4)) {
            } else {
                break;
            }
            {
                int _e47 = i_1;
                int _e51 = i_1;
                float _e59 = r_1;
                vec2 o_2 = ((vec2(float((_e47 - 2 * (_e47 / 2))), float((_e51 / 2))) - vec2(0.5)) * _e59);
                float _e61 = few_1;
                float _e68 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e61 + _e68);
            }
        }
        float _e73 = few_1;
        return (_e73 * 0.25);
    }
    float texel_var_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_var_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_var_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e156 = i_2;
                i_2 = (_e156 + 1);
            }
            loop_init_2 = false;
            int _e95 = i_2;
            if ((_e95 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e100 = i_2;
                if ((_e100 >= 0)) {
                    int _e103 = i_2;
                    vec2 _e104 = disk(_e103);
                    o_1 = (_e104 * search_1);
                }
                if (large_1) {
                    vec2 _e106 = found_1;
                    vec2 _e108 = o_1;
                    vec2 _e112 = o_1;
                    vec2 _e116 = before_surface(sun_map_1, (at_1.uv + _e108), (at_1.depth + dot(at_1.slope, _e112)), at_1.slope);
                    found_1 = (_e106 + _e116);
                } else {
                    vec2 _e119 = o_1;
                    tap_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_1;
                        tap_1 = clamp(((floor((_e122 / vec2(texel_var_1))) + vec2(0.5)) * texel_var_1), vec2((0.5 * texel_var_1)), vec2((1.0 - (0.5 * texel_var_1))));
                    }
                    vec2 _e141 = tap_1;
                    vec2 _e146 = tap_1;
                    float _e147 = sun_depth(sun_map_1, _e146);
)"
R"(                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e141 - at_1.uv))) - _e147);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e151 = found_1;
                        found_1 = (_e151 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e159 = found_1.y;
        if (((_e159 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e168 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e168;
            }
            return 1.0;
        }
        float _e171 = found_1.x;
        float _e173 = found_1.y;
        float _e177 = depth_in_metre(frame_1);
        float _e183 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e171 / max(_e173, 1.0)) / max(_e177, 1e-6)) * 0.05) * _e183);
        float _e185 = r_1;
        float _e191 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_var_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_var_1))) {
            float _e205 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e205;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e211 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e211);
        float _e213 = r_1;
        float _e214 = r_1;
        r_1 = sqrt(((_e213 * _e214) + (inside_1 * inside_1)));
    }
    float part_var_1 = fract(frame_1.quality.x);
    if ((part_var_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e298 = i_3;
                i_3 = (_e298 + 1);
            }
            loop_init_3 = false;
            int _e248 = i_3;
            if ((_e248 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e250 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e250 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e264 = way_1;
                float _e267 = r_1;
                vec2 o_3 = ((_e264 * sqrt(square_1)) * _e267);
                float _e269 = total_1;
                float _e276 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e269 + _e276);
                float _e279 = way_1.x;
                float _e283 = way_1.y;
                float _e288 = way_1.x;
                float _e292 = way_1.y;
                way_1 = vec2(((_e279 * turn_2.x) - (_e283 * turn_2.y)), ((_e288 * turn_2.y) + (_e292 * turn_2.x)));
            }
        }
        float _e300 = total_1;
        return (_e300 / float(i_end_1));
    }
    float _e309 = r_1;
    if (((part_var_1 <= 0.6) && (_e309 >= (texel_var_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e379 = i_4;
            i_4 = (_e379 + 1);
        }
        loop_init_4 = false;
        int _e344 = i_4;
        if ((_e344 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e346 = i_4;
            vec2 _e347 = disk(_e346);
            float _e350 = turn_1.x;
            float _e354 = turn_1.y;
            float _e359 = turn_1.y;
            float _e363 = turn_1.x;
            float _e367 = r_1;
            vec2 o_4 = (vec2(((_e347.x * _e350) - (_e347.y * _e354)), ((_e347.x * _e359) + (_e347.y * _e363))) * _e367);
            float _e369 = lit_1;
            float _e376 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e369 + _e376);
        }
    }
    float _e381 = lit_1;
    return (_e381 / float(count_1));
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
vec2 before_surface(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    vec2 sums_1 = vec2(0.0);
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e75 = i_1;
            i_1 = (_e75 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            float _e50 = sun_depth(sun_map_1, tap_1);
            float gap_1 = ((depth_1 + dot(slope_1, (tap_1 - uv_1))) - _e50);
            float hidden_1 = smoothstep(0.0, max(2e-6, (0.25 * dot(abs(slope_1), (vec2(1.0) / all_1)))), gap_1);
            vec2 _e63 = sums_1;
            sums_1 = (_e63 + (((weight_1.x * weight_1.y) * hidden_1) * vec2(max(gap_1, 0.0), 1.0)));
        }
    }
    vec2 _e77 = sums_1;
    return _e77;
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float plane_compare(highp sampler2D sun_map_1, vec2 uv_1, float depth_1, vec2 slope_1) {
    float lit_1 = 0.0;
    int i_1 = 0;
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(sun_map_1, 0).xy))));
    vec2 p_1 = ((uv_1 * all_1) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e59 = i_1;
            i_1 = (_e59 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 4)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e26 = i_1;
            vec2 corner_1 = vec2(float((_e22 - 2 * (_e22 / 2))), float((_e26 / 2)));
            vec2 tap_1 = ((clamp((floor(p_1) + corner_1), vec2(0.0), (all_1 - vec2(1.0))) + vec2(0.5)) / all_1);
            vec2 weight_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            float _e47 = lit_1;
            float _e54 = sun_depth(sun_map_1, tap_1);
            lit_1 = (_e47 + ((weight_1.x * weight_1.y) * step((depth_1 + dot(slope_1, (tap_1 - uv_1))), _e54)));
        }
    }
    float _e61 = lit_1;
    return _e61;
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float sun_light(S14_Frame frame_1, highp sampler2D sun_map_1, S18_SunPlace at_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float r_1 = 0.0;
    float few_1 = 0.0;
    int i_1 = 0;
    vec2 found_1 = vec2(0.0);
    int i_2 = -1;
    vec2 o_1 = vec2(0.0);
    vec2 tap_1 = vec2(0.0);
    vec2 way_1 = vec2(1.0, 0.0);
    float total_1 = 0.0;
    int i_3 = 0;
    vec2 turn_1 = vec2(1.0, 0.0);
    float lit_1 = 0.0;
    int i_4 = 0;
    if (((frame_1.quality.y < 0.5) || at_1.outside)) {
        return 1.0;
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        float _e17 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e17;
    }
#endif
    if ((frame_1.quality.x < 0.9)) {
        float _e24 = sun_depth(sun_map_1, at_1.uv);
        return step(at_1.depth, _e24);
    }
    if ((frame_1.quality.x < 2.0)) {
        float _e32 = sun_compare(sun_map_1, at_1.uv, at_1.depth);
        return _e32;
    }
    r_1 = frame_1.quality.z;
    if ((frame_1.quality.x < 5.0)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e71 = i_1;
                i_1 = (_e71 + 1);
            }
            loop_init_1 = false;
            int _e45 = i_1;
            if ((_e45 < 4)) {
            } else {
                break;
            }
            {
                int _e47 = i_1;
                int _e51 = i_1;
                float _e59 = r_1;
                vec2 o_2 = ((vec2(float((_e47 - 2 * (_e47 / 2))), float((_e51 / 2))) - vec2(0.5)) * _e59);
                float _e61 = few_1;
                float _e68 = sun_compare(sun_map_1, (at_1.uv + o_2), (at_1.depth + dot(at_1.slope, o_2)));
                few_1 = (_e61 + _e68);
            }
        }
        float _e73 = few_1;
        return (_e73 * 0.25);
    }
    float texel_var_1 = frame_1.shadow.w;
    if ((frame_1.quality.y > 1.5)) {
        bool large_1 = (flat_1 && (at_1.footprint < texel_var_1));
        float _e85 = r_1;
        float search_1 = min(_e85, (texel_var_1 * 6.0));
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e156 = i_2;
                i_2 = (_e156 + 1);
            }
            loop_init_2 = false;
            int _e95 = i_2;
            if ((_e95 < 16)) {
            } else {
                break;
            }
            {
                o_1 = vec2(0.0);
                int _e100 = i_2;
                if ((_e100 >= 0)) {
                    int _e103 = i_2;
                    vec2 _e104 = disk(_e103);
                    o_1 = (_e104 * search_1);
                }
                if (large_1) {
                    vec2 _e106 = found_1;
                    vec2 _e108 = o_1;
                    vec2 _e112 = o_1;
                    vec2 _e116 = before_surface(sun_map_1, (at_1.uv + _e108), (at_1.depth + dot(at_1.slope, _e112)), at_1.slope);
                    found_1 = (_e106 + _e116);
                } else {
                    vec2 _e119 = o_1;
                    tap_1 = (at_1.uv + _e119);
                    if (flat_1) {
                        vec2 _e122 = tap_1;
                        tap_1 = clamp(((floor((_e122 / vec2(texel_var_1))) + vec2(0.5)) * texel_var_1), vec2((0.5 * texel_var_1)), vec2((1.0 - (0.5 * texel_var_1))));
                    }
                    vec2 _e141 = tap_1;
                    vec2 _e146 = tap_1;
                    float _e147 = sun_depth(sun_map_1, _e146);
                    float gap_1 = ((at_1.depth + dot(at_1.slope, (_e141 - at_1.uv))) - _e147);
                    if ((gap_1 > 1e-6)) {
                        vec2 _e151 = found_1;
                        found_1 = (_e151 + vec2(gap_1, 1.0));
                    }
                }
            }
        }
        float _e159 = found_1.y;
        if (((_e159 == 0.0) && (soft_1 <= 0.0))) {
            if (flat_1) {
                float _e168 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
                return _e168;
            }
            return 1.0;
        }
        float _e171 = found_1.x;
        float _e173 = found_1.y;
        float _e177 = depth_in_metre(frame_1);
        float _e183 = uv_in_metre(frame_1);
        float half_shade_1 = ((((_e171 / max(_e173, 1.0)) / max(_e177, 1e-6)) * 0.05) * _e183);
        float _e185 = r_1;
        float _e191 = r_1;
        r_1 = min(clamp(half_shade_1, min(_e185, (texel_var_1 * (large_1 ? 1.5 : 0.5))), _e191), search_1);
        float _e199 = r_1;
        if ((((flat_1 && !(large_1)) && (soft_1 <= 0.0)) && (_e199 <= texel_var_1))) {
            float _e205 = plane_compare(sun_map_1, at_1.uv, at_1.depth, at_1.slope);
            return _e205;
        }
    }
    if ((soft_1 > 0.0)) {
        float _e211 = uv_in_metre(frame_1);
        float inside_1 = (clamp(soft_1, 0.0, 1.0) * _e211);
        float _e213 = r_1;
        float _e214 = r_1;
        r_1 = sqrt(((_e213 * _e214) + (inside_1 * inside_1)));
    }
    float part_var_1 = fract(frame_1.quality.x);
    if ((part_var_1 <= 0.25)) {
        int i_end_1 = ((frame_1.quality.x > 16.0) ? 128 : 64);
)"
R"(        vec2 turn_2 = ((i_end_1 == 128) ? vec2(-0.7373689, 0.6754903) : vec2(0.0874257, -0.996171));
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e298 = i_3;
                i_3 = (_e298 + 1);
            }
            loop_init_3 = false;
            int _e248 = i_3;
            if ((_e248 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e250 = i_3;
                float square_1 = (1.0 - sqrt((1.0 - ((float((_e250 * (128 / i_end_1))) + 0.5) / 128.0))));
                vec2 _e264 = way_1;
                float _e267 = r_1;
                vec2 o_3 = ((_e264 * sqrt(square_1)) * _e267);
                float _e269 = total_1;
                float _e276 = sun_compare(sun_map_1, (at_1.uv + o_3), (at_1.depth + dot(at_1.slope, o_3)));
                total_1 = (_e269 + _e276);
                float _e279 = way_1.x;
                float _e283 = way_1.y;
                float _e288 = way_1.x;
                float _e292 = way_1.y;
                way_1 = vec2(((_e279 * turn_2.x) - (_e283 * turn_2.y)), ((_e288 * turn_2.y) + (_e292 * turn_2.x)));
            }
        }
        float _e300 = total_1;
        return (_e300 / float(i_end_1));
    }
    float _e309 = r_1;
    if (((part_var_1 <= 0.6) && (_e309 >= (texel_var_1 * 3.2)))) {
        float angle_1 = (6.2831855 * fract(((52.982918 * fract(dot(pixel_1, vec2(0.06711056, 0.00583715)))) + (floor((frame_1.eye.w * 60.0)) * 0.618034))));
        turn_1 = vec2(cos(angle_1), sin(angle_1));
    }
    int count_1 = int(frame_1.quality.x);
    int i_end_2 = min(count_1, 24);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e379 = i_4;
            i_4 = (_e379 + 1);
        }
        loop_init_4 = false;
        int _e344 = i_4;
        if ((_e344 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e346 = i_4;
            vec2 _e347 = disk(_e346);
            float _e350 = turn_1.x;
            float _e354 = turn_1.y;
            float _e359 = turn_1.y;
            float _e363 = turn_1.x;
            float _e367 = r_1;
            vec2 o_4 = (vec2(((_e347.x * _e350) - (_e347.y * _e354)), ((_e347.x * _e359) + (_e347.y * _e363))) * _e367);
            float _e369 = lit_1;
            float _e376 = sun_compare(sun_map_1, (at_1.uv + o_4), (at_1.depth + dot(at_1.slope, o_4)));
            lit_1 = (_e369 + _e376);
        }
    }
    float _e381 = lit_1;
    return (_e381 / float(count_1));
}
#endif

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float far_depth(highp sampler2D far_sun_map_1, ivec2 all_1, vec2 uv_1) {
    vec4 _e16 = texelFetch(far_sun_map_1, min(max(ivec2(ivec2(floor((uv_1 * vec2(vec2(all_1)))))), ivec2(0)), (all_1 - ivec2(1))), 0);
    return _e16.x;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float far_compare(highp sampler2D far_sun_map_1, ivec2 all_1, vec2 uv_1, float depth_1) {
    vec2 p_1 = ((uv_1 * vec2(vec2(all_1))) - vec2(0.5));
    vec2 f_1 = fract(p_1);
    vec2 base_1 = ((floor(p_1) + vec2(0.5)) / vec2(vec2(all_1)));
    vec2 t_1 = (vec2(1.0) / vec2(vec2(all_1)));
    float _e23 = far_depth(far_sun_map_1, all_1, base_1);
    float _e29 = far_depth(far_sun_map_1, all_1, (base_1 + vec2(t_1.x, 0.0)));
    float _e37 = far_depth(far_sun_map_1, all_1, (base_1 + vec2(0.0, t_1.y)));
    float _e40 = far_depth(far_sun_map_1, all_1, (base_1 + t_1));
    return mix(mix(step(depth_1, _e23), step(depth_1, _e29), f_1.x), mix(step(depth_1, _e37), step(depth_1, _e40), f_1.x), f_1.y);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float from_middle(vec2 uv_1) {
    return (max(abs((uv_1.x - 0.5)), abs((uv_1.y - 0.5))) * 2.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float far_sun_light(S14_Frame frame_1, highp sampler2D far_sun_map_1, vec3 place_1, vec3 n_1) {
    float lit_1 = 0.0;
    int i_1 = 0;
    if ((frame_1.far_sun.x < 0.5)) {
        return 1.0;
    }
    float back_1 = (1.0 - clamp(dot(n_1, normalize(frame_1.sun.xyz)), 0.0, 1.0));
    vec3 _e27 = map_place(frame_1.far_sun_projection, frame_1.shadow, (place_1 + ((n_1 * frame_1.far_sun.w) * (0.35 + back_1))));
    float depth_1 = (_e27.z - frame_1.far_sun.y);
    bool _e34 = is_outside(vec3(_e27.xy, depth_1));
    if (_e34) {
        return 1.0;
    }
    ivec2 all_1 = ivec2(uvec2(textureSize(far_sun_map_1, 0).xy));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e56 = i_1;
            i_1 = (_e56 + 1);
        }
        loop_init_1 = false;
        int _e43 = i_1;
        if ((_e43 < 8)) {
        } else {
            break;
        }
        {
            float _e45 = lit_1;
            int _e47 = i_1;
            vec2 _e48 = disk(_e47);
            float _e53 = far_compare(far_sun_map_1, all_1, (_e27.xy + (_e48 * frame_1.far_sun.z)), depth_1);
            lit_1 = (_e45 + _e53);
        }
    }
    float _e58 = lit_1;
    float _e62 = from_middle(_e27.xy);
    return mix((_e58 * 0.125), 1.0, smoothstep(0.85, 1.0, _e62));
}
#endif

#if defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float whole_sun_light(S14_Frame frame_1, highp sampler2DShadow sun_map_1, highp sampler2D far_sun_map_1, S18_SunPlace at_1, vec3 place_1, vec3 n_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float _e10 = sun_light(frame_1, sun_map_1, at_1, pixel_1, soft_1, flat_1);
    if ((frame_1.far_sun.x < 0.5)) {
        return _e10;
    }
    if (((frame_1.quality.y >= 0.5) && at_1.outside)) {
        float _e21 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return _e21;
    }
    if ((frame_1.quality.y < 0.5)) {
        return _e10;
    }
    float _e27 = from_middle(at_1.uv);
    float w_1 = smoothstep(0.9, 1.0, _e27);
    if ((w_1 > 0.0)) {
        float _e33 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return mix(_e10, _e33, w_1);
    }
    return _e10;
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
float whole_sun_light(S14_Frame frame_1, highp sampler2D sun_map_1, highp sampler2D far_sun_map_1, S18_SunPlace at_1, vec3 place_1, vec3 n_1, vec2 pixel_1, float soft_1, bool flat_1) {
    float _e10 = sun_light(frame_1, sun_map_1, at_1, pixel_1, soft_1, flat_1);
    if ((frame_1.far_sun.x < 0.5)) {
        return _e10;
    }
    if (((frame_1.quality.y >= 0.5) && at_1.outside)) {
        float _e21 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return _e21;
    }
    if ((frame_1.quality.y < 0.5)) {
        return _e10;
    }
    float _e27 = from_middle(at_1.uv);
    float w_1 = smoothstep(0.9, 1.0, _e27);
    if ((w_1 > 0.0)) {
        float _e33 = far_sun_light(frame_1, far_sun_map_1, place_1, n_1);
        return mix(_e10, _e33, w_1);
    }
    return _e10;
}
#endif

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
bool is_finite(float x_1) {
    return (abs(x_1) <= 3.4e38);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
bool are_finite(vec4 v_1) {
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e2 = is_finite(v_1.x);
    if (_e2) {
        bool _e6 = is_finite(v_1.y);
        local_1 = _e6;
    } else {
        local_1 = false;
    }
    bool _e8 = local_1;
    if (_e8) {
        bool _e12 = is_finite(v_1.z);
        local_2 = _e12;
    } else {
        local_2 = false;
    }
    bool _e14 = local_2;
    if (_e14) {
        bool _e18 = is_finite(v_1.w);
        local_3 = _e18;
    } else {
        local_3 = false;
    }
    bool _e20 = local_3;
    return _e20;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
vec3 as_light(S17_Pages pages_1, vec3 place_1) {
    return vec3(dot(pages_1.right.xyz, place_1), dot(pages_1.up.xyz, place_1), dot(pages_1.sun.xyz, place_1));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float largest_texel(float distance_1) {
    if ((distance_1 <= 50.0)) {
        return 0.02;
    }
    if ((distance_1 <= 400.0)) {
        return (0.02 + ((distance_1 - 50.0) * 0.000114285715));
    }
    return (0.06 * (distance_1 / 400.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
vec4 level_of(S17_Pages pages_1, int i_1) {
    if ((i_1 < 4)) {
        return pages_1.near_levels[i_1];
    }
    return pages_1.far_levels[(i_1 - 4)];
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
bool is_inside(vec2 p_1, float edge_1) {
    return ((((p_1.x >= edge_1) && (p_1.y >= edge_1)) && (p_1.x < (128.0 - edge_1))) && (p_1.y < (128.0 - edge_1)));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
int choose_level(S17_Pages pages_1, vec2 q_1, float distance_1, float footprint_1) {
    int first_1 = -1;
    int best_1 = -1;
    int i_1 = 0;
    bool _e5 = are_finite(vec4(q_1, distance_1, footprint_1));
    if (((!(_e5) || (distance_1 < 0.0)) || (footprint_1 < 0.0))) {
        return -1;
    }
    float _e14 = largest_texel(distance_1);
    float wanted_1 = min(footprint_1, _e14);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e43 = i_1;
            i_1 = (_e43 + 1);
        }
        loop_init_1 = false;
        int _e23 = i_1;
        if ((_e23 < 8)) {
        } else {
            break;
        }
        {
            int _e25 = i_1;
            vec4 _e26 = level_of(pages_1, _e25);
            bool _e34 = is_inside((floor((q_1 / vec2(_e26.z))) - _e26.xy), 1.0);
            if (_e34) {
                int _e35 = first_1;
                if ((_e35 < 0)) {
                    int _e38 = i_1;
                    first_1 = _e38;
                }
                if ((_e26.w <= wanted_1)) {
                    int _e41 = i_1;
                    best_1 = _e41;
                }
            }
        }
    }
    int _e45 = best_1;
    int _e46 = first_1;
    int _e47 = best_1;
    return ((_e47 < 0) ? _e46 : _e45);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
vec2 surface_slope(S17_Pages pages_1, vec3 n_1) {
    float range_1 = (pages_1.range.y - pages_1.range.x);
    float facing_1 = dot(n_1, pages_1.sun.xyz);
    if (((abs(facing_1) < 1e-7) || (range_1 <= 0.0))) {
        return vec2(0.0);
    }
    vec2 slope_1 = ((vec2(dot(n_1, pages_1.right.xyz), dot(n_1, pages_1.up.xyz)) / vec2(facing_1)) / vec2(range_1));
    float steep_1 = length(slope_1);
    bool _e30 = is_finite(steep_1);
    if (!(_e30)) {
        return vec2(0.0);
    }
    return (slope_1 * min(1.0, ((2.0 / range_1) / max(steep_1, 1e-12))));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
int page_place(S17_Pages pages_1, ivec2 page_1, int level_1, highp sampler2DArray table_1) {
    vec4 _e4 = level_of(pages_1, level_1);
    bool _e10 = is_inside((vec2(vec2(page_1)) - _e4.xy), 0.0);
    if (!(_e10)) {
        return -1;
    }
    vec4 _e21 = texelFetch(table_1, ivec3(ivec2((page_1.x & 127), (page_1.y & 127)), level_1), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e21 * 255.0) + vec4(0.5)))));
    int place_1 = (entry_1.x + (256 * entry_1.y));
    if ((((entry_1.w < 128) || (entry_1.z != 0)) || (place_1 >= int(pages_1.u_layout.z)))) {
        return -1;
    }
    return place_1;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float stored(S17_Pages pages_1, ivec2 texel_var_1, int place_1, highp sampler2D picture_1) {
    int columns_1 = int(pages_1.u_layout.x);
    int rows_1 = int(pages_1.u_layout.y);
    if (((columns_1 < 1) || (rows_1 < 1))) {
        return -1.0;
    }
)"
R"(    int row_var_1 = (place_1 / columns_1);
    int y_1 = ((pages_1.u_layout.w > 0.5) ? (((row_var_1 * 128) + 127) - texel_var_1.y) : ((((rows_1 - 1) - row_var_1) * 128) + texel_var_1.y));
    vec4 _e42 = texelFetch(picture_1, ivec2((((place_1 - columns_1 * (place_1 / columns_1)) * 128) + texel_var_1.x), y_1), 0);
    float z_1 = _e42.x;
    return (((z_1 >= 0.0) && (z_1 <= 1.0)) ? z_1 : -1.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float filtered(S17_Pages pages_1, vec2 q_1, float depth_1, vec2 slope_1, int level_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    int places_1[4] = int[4](-2, -2, -2, -2);
    int moving_places_1[4] = int[4](-2, -2, -2, -2);
    float sum_1 = 0.0;
    float all_1 = 0.0;
    int i_1 = 0;
    float z_1 = 0.0;
    if ((((pages_1.source.w == 1.0) != (split_1)) || (pages_1.source.w != floor(pages_1.source.w)))) {
        return -1.0;
    }
    vec4 _e25 = level_of(pages_1, level_1);
    bool _e33 = is_inside((floor((q_1 / vec2(_e25.z))) - _e25.xy), 1.0);
    if ((!(_e33) || !(((depth_1 >= 0.0) && (depth_1 <= 1.0))))) {
        return -1.0;
    }
    vec2 middle_1 = ((q_1 / vec2(_e25.w)) - vec2(0.5));
    if (!(((abs(middle_1.x) <= 4194300.0) && (abs(middle_1.y) <= 4194300.0)))) {
        return -1.0;
    }
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    ivec2 first_1 = (base_1 - ivec2(1));
    ivec2 page_1 = ivec2(ivec2(floor((vec2(vec2(first_1)) / vec2(128.0)))));
    ivec2 start_1 = (first_1 - (page_1 * 128));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e193 = i_1;
            i_1 = (_e193 + 1);
        }
        loop_init_1 = false;
        int _e96 = i_1;
        if ((_e96 < 16)) {
        } else {
            break;
        }
        {
            int _e98 = i_1;
            int _e101 = i_1;
            ivec2 by_1 = ivec2((_e98 - 4 * (_e98 / 4)), (_e101 / 4));
            vec2 off_1 = (vec2(vec2(((base_1 + by_1) - ivec2(1)))) - middle_1);
            vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs(off_1)));
            float a_1 = (w_1.x * w_1.y);
            if ((a_1 <= 0.0001)) {
                continue;
            }
            ivec2 at_1 = (start_1 + by_1);
            ivec2 next_1 = (at_1 / ivec2(128));
            int key_1 = (next_1.x + (2 * next_1.y));
            int _e134 = places_1[key_1];
            if ((_e134 == -2)) {
                int _e139 = page_place(pages_1, (page_1 + next_1), level_1, table_1);
                places_1[key_1] = _e139;
                int _e141 = places_1[key_1];
                if ((_e141 < 0)) {
                    return -1.0;
                }
            }
            int _e149 = places_1[key_1];
            float _e150 = stored(pages_1, (at_1 - (next_1 * 128)), _e149, picture_1);
            z_1 = _e150;
            float _e152 = z_1;
            if ((_e152 < 0.0)) {
                return -1.0;
            }
            if ((split_1)) {
                int _e159 = moving_places_1[key_1];
                if ((_e159 == -2)) {
                    int _e164 = page_place(pages_1, (page_1 + next_1), level_1, moving_table_1);
                    moving_places_1[key_1] = _e164;
                    int _e166 = moving_places_1[key_1];
                    if ((_e166 < 0)) {
                        return -1.0;
                    }
                }
                int _e174 = moving_places_1[key_1];
                float _e175 = stored(pages_1, (at_1 - (next_1 * 128)), _e174, moving_1);
                if ((_e175 < 0.0)) {
                    return -1.0;
                }
                float _e179 = z_1;
                z_1 = min(_e179, _e175);
            }
            float _e181 = sum_1;
            float _e186 = z_1;
            sum_1 = (_e181 + (step((depth_1 + dot(slope_1, (off_1 * _e25.w))), _e186) * a_1));
            float _e190 = all_1;
            all_1 = (_e190 + a_1);
        }
    }
    float _e195 = sum_1;
    float _e196 = all_1;
    float _e200 = all_1;
    return ((_e200 > 0.0) ? (_e195 / max(_e196, 0.0001)) : -1.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float visible(S17_Pages pages_1, vec3 place_1, vec3 n_1, float distance_1, float footprint_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    bool local_1 = false;
    bool local_2 = false;
    int i_1 = 0;
    float long_1 = length(n_1);
    float range_1 = (pages_1.range.y - pages_1.range.x);
    if (!((pages_1.range.w < 0.5))) {
        bool _e24 = are_finite(vec4(place_1, footprint_1));
        local_1 = !(_e24);
    } else {
        local_1 = true;
    }
    bool _e27 = local_1;
    if (!(_e27)) {
        bool _e31 = is_finite(long_1);
        local_2 = !(_e31);
    } else {
        local_2 = true;
    }
    bool _e34 = local_2;
    if ((_e34 || !(((long_1 > 1e-7) && (range_1 > 0.0))))) {
        return -1.0;
    }
    vec3 normal_1 = (n_1 / vec3(long_1));
    vec3 _e45 = as_light(pages_1, place_1);
    if (((_e45.z < pages_1.range.x) || (_e45.z > pages_1.range.y))) {
        return -1.0;
    }
    int _e57 = choose_level(pages_1, _e45.xy, distance_1, footprint_1);
    if ((_e57 < 0)) {
        return -1.0;
    }
    vec2 _e61 = surface_slope(pages_1, normal_1);
    float back_1 = (1.0 - clamp(dot(normal_1, pages_1.sun.xyz), 0.0, 1.0));
    int i_end_1 = min((_e57 + 3), 8);
    i_1 = _e57;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e104 = i_1;
            i_1 = (_e104 + 1);
        }
        loop_init_1 = false;
        int _e75 = i_1;
        if ((_e75 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e77 = i_1;
            vec4 _e78 = level_of(pages_1, _e77);
            float texel_var_1 = _e78.w;
            vec3 _e88 = as_light(pages_1, (place_1 + (normal_1 * ((texel_var_1 * pages_1.range.z) * (0.35 + back_1)))));
            int _e99 = i_1;
            float _e100 = filtered(pages_1, _e88.xy, (((pages_1.range.y - _e88.z) / range_1) - ((0.25 * texel_var_1) / range_1)), _e61, _e99, picture_1, table_1, split_1, moving_1, moving_table_1);
            if ((_e100 >= 0.0)) {
                return _e100;
            }
        }
    }
    return -1.0;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
vec4 from_screen(S17_Pages pages_1, mat4x4 from_clip_1, vec2 uv_1, float depth_1) {
    return (from_clip_1 * vec4(((uv_1 * 2.0) - vec2(1.0)), ((pages_1.source.z > 0.5) ? depth_1 : ((2.0 * depth_1) - 1.0)), 1.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float pixel_size(S17_Pages pages_1, S14_Frame frame_1, vec3 place_1) {
    bool local_1 = false;
    bool local_2 = false;
    if (((pages_1.source.x < 1.0) || (pages_1.source.y < 1.0))) {
        return -1.0;
    }
    vec4 clip_1 = (frame_1.view_projection * vec4(place_1, 1.0));
    bool _e17 = are_finite(clip_1);
    if ((!(_e17) || (clip_1.w <= 1e-8))) {
        return -1.0;
    }
    vec3 p_1 = (clip_1.xyz / vec3(clip_1.w));
    vec2 uv_1 = ((p_1.xy * 0.5) + vec2(0.5));
    float depth_1 = ((pages_1.source.z > 0.5) ? p_1.z : ((p_1.z * 0.5) + 0.5));
    if (!(((depth_1 >= 0.0) && (depth_1 < 1.0)))) {
        return -1.0;
    }
    vec4 _e53 = from_screen(pages_1, frame_1.from_clip, uv_1, depth_1);
    vec4 _e62 = from_screen(pages_1, frame_1.from_clip, (uv_1 + vec2((1.0 / pages_1.source.x), 0.0)), depth_1);
    vec4 _e71 = from_screen(pages_1, frame_1.from_clip, (uv_1 + vec2(0.0, (1.0 / pages_1.source.y))), depth_1);
    bool _e72 = are_finite(_e53);
    if (!(!(_e72))) {
        bool _e77 = are_finite(_e62);
        local_1 = !(_e77);
    } else {
        local_1 = true;
    }
    bool _e80 = local_1;
    if (!(_e80)) {
        bool _e84 = are_finite(_e71);
        local_2 = !(_e84);
    } else {
        local_2 = true;
    }
    bool _e87 = local_2;
    if ((_e87 || (min(min(_e53.w, _e62.w), _e71.w) <= 1e-8))) {
        return -1.0;
    }
    vec3 _e101 = as_light(pages_1, (_e53.xyz / vec3(_e53.w)));
    vec2 q_1 = _e101.xy;
    vec3 _e107 = as_light(pages_1, (_e62.xyz / vec3(_e62.w)));
    vec3 _e115 = as_light(pages_1, (_e71.xyz / vec3(_e71.w)));
    return max(length((_e107.xy - q_1)), length((_e115.xy - q_1)));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
float page_light(S17_Pages pages_1, S14_Frame frame_1, vec3 place_1, vec3 n_1, float other_1, highp sampler2D picture_1, highp sampler2DArray table_1, bool split_1, highp sampler2D moving_1, highp sampler2DArray moving_table_1) {
    if (((frame_1.quality.y < 0.5) || (pages_1.range.w < 0.5))) {
        return other_1;
    }
    float _e23 = pixel_size(pages_1, frame_1, place_1);
    float _e24 = visible(pages_1, place_1, n_1, length((place_1 - frame_1.eye.xyz)), _e23, picture_1, table_1, split_1, moving_1, moving_table_1);
    return ((_e24 >= 0.0) ? _e24 : other_1);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float height(S14_Frame frame_1, highp sampler2D heights_1, vec2 place_1) {
    vec2 uv_1 = ((place_1 - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return (frame_1.field_height.x - 10000.0);
    }
    vec4 t_1 = textureLod(heights_1, vec2(uv_1), 0.0);
    return (frame_1.field_height.x + ((frame_1.field_height.y * ((t_1.x * 65280.0) + (t_1.y * 255.0))) / 65535.0));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float hill_shadow(S14_Frame frame_1, highp sampler2D heights_1, vec3 place_1) {
    float d_1 = 0.6;
    float dark_1 = 0.0;
    int i_1 = 0;
    if ((frame_1.field_height.y <= 0.0)) {
        return 1.0;
    }
    vec2 uv_1 = ((place_1.xz - frame_1.field.xy) * frame_1.field.zw);
    if (((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0))) {
        return 1.0;
    }
    vec3 sun_1 = normalize(frame_1.sun.xyz);
    float across_1 = length(sun_1.xz);
    if (((sun_1.y <= 0.02) || (across_1 < 0.05))) {
        return 1.0;
    }
    vec2 way_1 = (sun_1.xz / vec2(across_1));
    float rise_1 = (sun_1.y / across_1);
    float grow_1 = pow((frame_1.field_height.z / 0.6), 0.05);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e90 = i_1;
            i_1 = (_e90 + 1);
        }
        loop_init_1 = false;
        int _e62 = i_1;
        if ((_e62 < 20)) {
        } else {
            break;
        }
        {
            float _e65 = d_1;
            float _e68 = height(frame_1, heights_1, (place_1.xz + (way_1 * _e65)));
            float _e73 = d_1;
            float over_1 = (_e68 - ((place_1.y + frame_1.screen_rays.w) + (rise_1 * _e73)));
            float _e77 = dark_1;
            float _e78 = d_1;
            dark_1 = max(_e77, (over_1 / (_e78 * frame_1.field_height.w)));
            float _e84 = dark_1;
            if ((_e84 >= 1.0)) {
                break;
            }
            float _e87 = d_1;
            d_1 = (_e87 * grow_1);
        }
    }
    float _e92 = dark_1;
    return (1.0 - clamp(_e92, 0.0, 1.0));
}
#endif

#if NEMI_HDR
vec3 decode(vec3 c_1) {
    {
        vec3 _e1 = from_srgb(c_1);
        return _e1;
    }
}

#endif
#if !NEMI_HDR
vec3 decode(vec3 c_1) {
    return (c_1 * c_1);
}

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
bool local_pages_is_finite(vec3 v_1) {
    return (max(max(abs(v_1.x), abs(v_1.y)), abs(v_1.z)) <= 3.4e38);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
int side_of(vec3 d_1) {
    vec3 a_1 = abs(d_1);
    bool _e2 = local_pages_is_finite(d_1);
    if ((!(_e2) || (max(max(a_1.x, a_1.y), a_1.z) <= 0.0))) {
        return -1;
    }
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return ((d_1.x >= 0.0) ? 0 : 1);
    }
    if ((a_1.y >= a_1.z)) {
)"
R"(        return ((d_1.y >= 0.0) ? 2 : 3);
    }
    return ((d_1.z >= 0.0) ? 4 : 5);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float local_pages_stored(vec4 u_layout_1, int layer_1, ivec2 texel_var_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    if (((((((layer_1 < 0) || (layer_1 >= 16)) || (texel_var_1.x < 0)) || (texel_var_1.y < 0)) || (texel_var_1.x >= 16384)) || (texel_var_1.y >= 16384))) {
        return -1.0;
    }
    ivec2 page_1 = (texel_var_1 / ivec2(128));
    ivec2 inside_1 = (texel_var_1 - (page_1 * 128));
    vec4 _e34 = texelFetch(table_1, ivec3(page_1, layer_1), 0);
    ivec4 entry_1 = ivec4(ivec4(floor(((_e34 * 255.0) + vec4(0.5)))));
    int place_1 = (entry_1.x + (entry_1.y * 256));
    int columns_1 = int(u_layout_1.x);
    int all_1 = int(u_layout_1.y);
    if (((((((columns_1 < 1) || (all_1 < 1)) || (entry_1.w < 128)) || (entry_1.z != 0)) || (place_1 >= int(u_layout_1.z))) || (place_1 >= (columns_1 * all_1)))) {
        return -1.0;
    }
    int top_1 = (place_1 / columns_1);
    vec4 _e98 = texelFetch(atlas_1, ivec2((((place_1 - columns_1 * (place_1 / columns_1)) * 128) + inside_1.x), ((u_layout_1.w > 0.5) ? (((top_1 * 128) + 127) - inside_1.y) : ((((all_1 - 1) - top_1) * 128) + inside_1.y))), 0);
    float z_1 = _e98.x;
    if (((z_1 >= 0.0) && (z_1 <= 1.0))) {
        return z_1;
    }
    return -1.0;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float shine_of(vec3 n_1, vec3 way_1, vec3 eye_1, float power_1) {
    vec3 h_1 = (way_1 + eye_1);
    float square_1 = dot(h_1, h_1);
    if ((square_1 <= 1e-8)) {
        return 0.0;
    }
    return pow(max(dot(n_1, (h_1 / vec3(sqrt(square_1)))), 0.0), power_1);
}
#endif

#if !defined(NEMI_NO_LIGHT_GRID)
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) || (((defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) || defined(NEMI_MESH_STAGE)) && (NEMI_INST > 1))
vec4 number(highp sampler2D light_map_1, int width_1, int i_1) {
    vec4 _e7 = texelFetch(light_map_1, ivec2((i_1 - width_1 * (i_1 / width_1)), (i_1 / width_1)), 0);
    return _e7;
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 axis(int i_1) {
    return vec3(((i_1 == 0) ? 1.0 : 0.0), ((i_1 == 1) ? 1.0 : 0.0), ((i_1 == 2) ? 1.0 : 0.0));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
bool inside_grid(vec3 cell_var_1, vec3 cells_1) {
    return ((((((cell_var_1.x >= 0.0) && (cell_var_1.y >= 0.0)) && (cell_var_1.z >= 0.0)) && (cell_var_1.x < cells_1.x)) && (cell_var_1.y < cells_1.y)) && (cell_var_1.z < cells_1.z));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
int cell_number(vec3 cell_var_1, vec3 cells_1) {
    return int((cell_var_1.x + (cells_1.x * (cell_var_1.y + (cells_1.y * cell_var_1.z)))));
}
#endif

#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_NO_LIGHT_GRID)) && (!defined(NEMI_PAGE_LAMPS))
bool lamp_light_flag(float flags_1, int bit_1) {
    int _e3 = (int(flags_1) / bit_1);
    return ((_e3 - 2 * (_e3 / 2)) == 1);
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 cube_side(vec3 v_1) {
    vec3 a_1 = abs(v_1);
    if (((a_1.x >= a_1.y) && (a_1.x >= a_1.z))) {
        return vec3(((v_1.x > 0.0) ? 0.0 : 1.0), (vec2(((v_1.x > 0.0) ? -(v_1.z) : v_1.z), v_1.y) / vec2(a_1.x)));
    }
    if ((a_1.y >= a_1.z)) {
        return vec3(((v_1.y > 0.0) ? 2.0 : 3.0), (vec2(v_1.x, ((v_1.y > 0.0) ? -(v_1.z) : v_1.z)) / vec2(a_1.y)));
    }
    return vec3(((v_1.z > 0.0) ? 4.0 : 5.0), (vec2(((v_1.z > 0.0) ? v_1.x : -(v_1.x)), v_1.y) / vec2(a_1.z)));
}
#endif

#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_NO_LIGHT_GRID)) && (!defined(NEMI_PAGE_LAMPS))
float probe_sees(vec4 plane_1, vec3 q_1, float distance_1) {
    float square_1 = dot(plane_1.yzw, plane_1.yzw);
    float ratio_1 = dot(plane_1.yzw, q_1);
    if (((ratio_1 > 0.0) && ((ratio_1 * ratio_1) > (((0.0001 * square_1) * distance_1) * distance_1)))) {
        return ((ratio_1 <= (1.0 + (0.03 * sqrt(square_1)))) ? 1.0 : 0.0);
    }
    return (((distance_1 - 0.03) <= plane_1.x) ? 1.0 : 0.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_NO_LIGHT_GRID)) && (!defined(NEMI_PAGE_LAMPS))
float probe_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 q_1, float distance_1, bool moments_1) {
    float plain_1 = 0.0;
    vec2 both_1 = vec2(0.0);
    int i_1 = 0;
    vec3 _e6 = cube_side(q_1);
    vec2 texel_var_1 = ((((_e6.yz * 0.5) + vec2(0.5)) * 4.0) - vec2(0.5));
    vec2 f_1 = fract(texel_var_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e80 = i_1;
            i_1 = (_e80 + 1);
        }
        loop_init_1 = false;
        int _e27 = i_1;
        if ((_e27 < 4)) {
        } else {
            break;
        }
        {
            int _e29 = i_1;
            int _e33 = i_1;
            vec2 corner_1 = vec2(float((_e29 - 2 * (_e29 / 2))), float((_e33 / 2)));
            ivec2 p_1 = ivec2(ivec2(clamp((floor(texel_var_1) + corner_1), vec2(0.0), vec2(3.0))));
            vec2 w_1 = mix((vec2(1.0) - f_1), f_1, corner_1);
            vec4 _e64 = number(light_map_1, width_1, ((((offset_1 + 4) + (int(_e6.x) * 16)) + (p_1.y * 4)) + p_1.x));
            if (moments_1) {
                vec2 _e65 = both_1;
                both_1 = (_e65 + (_e64.xy * (w_1.x * w_1.y)));
            } else {
                float _e72 = plain_1;
                float _e76 = probe_sees(_e64, q_1, distance_1);
                plain_1 = (_e72 + ((w_1.x * w_1.y) * _e76));
            }
        }
    }
    if (!(moments_1)) {
        float _e83 = plain_1;
        return _e83;
    }
    float _e85 = both_1.x;
    if ((distance_1 <= _e85)) {
        return 1.0;
    }
    float _e89 = both_1.y;
    float _e91 = both_1.x;
    float _e93 = both_1.x;
    float spread_1 = max((_e89 - (_e91 * _e93)), 0.0001);
    float _e99 = both_1.x;
    float more_1 = (distance_1 - _e99);
    float part_var_1 = (spread_1 / (spread_1 + (more_1 * more_1)));
    return ((part_var_1 * part_var_1) * part_var_1);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_NO_LIGHT_GRID)) && (!defined(NEMI_PAGE_LAMPS))
vec3 three_dots(highp sampler2D light_map_1, int width_1, int i_1, vec4 n_1) {
    vec4 _e4 = number(light_map_1, width_1, i_1);
    vec4 _e8 = number(light_map_1, width_1, (i_1 + 1));
    vec4 _e12 = number(light_map_1, width_1, (i_1 + 2));
    return vec3(dot(_e4, n_1), dot(_e8, n_1), dot(_e12, n_1));
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 cube_way(int side_1, vec2 c_1) {
    if ((side_1 == 0)) {
        return vec3(1.0, c_1.y, -(c_1.x));
    }
    if ((side_1 == 1)) {
        return vec3(-1.0, c_1.y, c_1.x);
    }
    if ((side_1 == 2)) {
        return vec3(c_1.x, 1.0, -(c_1.y));
    }
    if ((side_1 == 3)) {
        return vec3(c_1.x, -1.0, c_1.y);
    }
    if ((side_1 == 4)) {
        return vec3(c_1.x, c_1.y, 1.0);
    }
    return vec3(-(c_1.x), c_1.y, -1.0);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
ivec3 cube_texel(int resolution_1, int side_1, ivec2 texel_var_1) {
    if (((((texel_var_1.x >= 0) && (texel_var_1.y >= 0)) && (texel_var_1.x < resolution_1)) && (texel_var_1.y < resolution_1))) {
        return ivec3(side_1, texel_var_1);
    }
    vec3 _e30 = cube_way(side_1, ((((vec2(vec2(texel_var_1)) + vec2(0.5)) * 2.0) / vec2(float(resolution_1))) - vec2(1.0)));
    vec3 _e31 = cube_side(_e30);
    return ivec3(int(_e31.x), min(max(ivec2(ivec2(floor((((_e31.yz * 0.5) + vec2(0.5)) * float(resolution_1))))), ivec2(0)), ivec2((resolution_1 - 1))));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
int cube_place(S3_Shadow s_1, ivec3 at_1) {
    return ((((s_1.offset + 1) + ((at_1.x * s_1.resolution) * s_1.resolution)) + (at_1.z * s_1.resolution)) + at_1.y);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float cube_lit(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1) {
    float depth_1 = 0.0;
    ivec3 _e8 = cube_texel(s_1.resolution, s_1.side, (s_1.texel + by_1));
    int _e9 = cube_place(s_1, _e8);
    vec4 _e10 = number(light_map_1, width_1, _e9);
    vec3 _e27 = cube_way(_e8.x, ((((vec2(vec2(_e8.yz)) + vec2(0.5)) * 2.0) / vec2(float(s_1.resolution))) - vec2(1.0)));
    vec3 ray_1 = normalize(_e27);
    float here_1 = dot(_e10.yzw, s_1.way);
    float there_1 = dot(_e10.yzw, ray_1);
    depth_1 = _e10.x;
    if ((((abs(dot(_e10.yzw, s_1.n)) > 0.8) && (abs(here_1) > 0.01)) && ((here_1 * there_1) > 0.0))) {
        float _e50 = depth_1;
        depth_1 = (_e50 * clamp((there_1 / here_1), 0.5, 2.0));
    }
    float _e59 = depth_1;
    return (((s_1.distance_ - s_1.bias) <= _e59) ? 1.0 : 0.0);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float cube_smooth(highp sampler2D light_map_1, int width_1, S3_Shadow s_1, ivec2 by_1, vec2 f_1) {
    float _e5 = cube_lit(light_map_1, width_1, s_1, by_1);
    float _e10 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 0)));
    float _e17 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(0, 1)));
    float _e22 = cube_lit(light_map_1, width_1, s_1, (by_1 + ivec2(1, 1)));
    return mix(mix(_e5, _e10, f_1.x), mix(_e17, _e22, f_1.x), f_1.y);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float spline(float x_1) {
    float a_1 = abs(x_1);
    if ((a_1 < 1.0)) {
        return ((0.6666667 - (a_1 * a_1)) + (((0.5 * a_1) * a_1) * a_1));
    }
    return ((a_1 < 2.0) ? ((((2.0 - a_1) * (2.0 - a_1)) * (2.0 - a_1)) / 6.0) : 0.0);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float cube_shadow(highp sampler2D light_map_1, int width_1, int offset_1, vec3 from_1, vec3 n_1, float facing_1, int most_1) {
    int taps_1 = 0;
    float lit_1 = 0.0;
    int j_1 = 0;
    int i_1 = 0;
    float spread_1 = 1.0;
    vec2 before_1 = vec2(0.0);
    int j_2 = -1;
    int i_2 = 0;
    vec2 sum_1 = vec2(0.0);
    int k_1 = 0;
    int j_3 = 0;
    int i_3 = 0;
    if ((offset_1 <= 0)) {
        return 1.0;
    }
    vec4 _e10 = number(light_map_1, width_1, offset_1);
    int resolution_1 = int(_e10.x);
    float texel_var_1 = ((2.0 * length(from_1)) / float(resolution_1));
    vec3 p_1 = (from_1 + (n_1 * (texel_var_1 * (0.5 + (1.5 * sqrt(max((1.0 - (facing_1 * facing_1)), 0.0)))))));
    float distance_1 = length(p_1);
    vec3 way_1 = (p_1 / vec3(max(distance_1, 1e-6)));
    taps_1 = most_1;
    if ((_e10.y < 0.0)) {
        int _e40 = taps_1;
        taps_1 = min(_e40, 4);
    }
    vec3 _e43 = cube_side(way_1);
    vec2 t_1 = ((((_e43.yz * 0.5) + vec2(0.5)) * float(resolution_1)) - vec2(0.5));
    vec2 f_1 = (t_1 - floor(t_1));
    ivec2 base_1 = ivec2(ivec2(floor(t_1)));
    S3_Shadow s_1 = S3_Shadow(offset_1, int(_e43.x), base_1, resolution_1, way_1, n_1, distance_1, (abs(_e10.y) + ((texel_var_1 * 0.5) * (1.0 - facing_1))));
    int _e71 = taps_1;
    if ((_e71 <= 1)) {
        float _e76 = cube_smooth(light_map_1, width_1, s_1, ivec2(0), f_1);
        return _e76;
    }
    int _e79 = taps_1;
    if ((_e79 < 6)) {
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e134 = j_1;
                j_1 = (_e134 + 1);
            }
            loop_init_1 = false;
            int _e85 = j_1;
            if ((_e85 < 4)) {
            } else {
                break;
            }
            {
                int _e88 = j_1;
                int _e96 = j_1;
                float y_1 = ((_e96 == 0) ? (1.0 - f_1.y) : ((_e88 == 3) ? f_1.y : 1.0));
                i_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e131 = i_1;
                        i_1 = (_e131 + 1);
                    }
                    loop_init_2 = false;
                    int _e103 = i_1;
                    if ((_e103 < 4)) {
                    } else {
                        break;
                    }
                    {
                        int _e106 = i_1;
                        int _e114 = i_1;
)"
R"(                        float x_1 = ((_e114 == 0) ? (1.0 - f_1.x) : ((_e106 == 3) ? f_1.x : 1.0));
                        float _e118 = lit_1;
                        int _e120 = i_1;
                        int _e123 = j_1;
                        float _e127 = cube_lit(light_map_1, width_1, s_1, ivec2((_e120 - 1), (_e123 - 1)));
                        lit_1 = (_e118 + ((x_1 * y_1) * _e127));
                    }
                }
            }
        }
        float _e136 = lit_1;
        return (_e136 / 9.0);
    }
    float source_1 = fract(_e10.x);
    if ((source_1 > 0.0)) {
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                int _e178 = j_2;
                j_2 = (_e178 + 1);
            }
            loop_init_3 = false;
            int _e151 = j_2;
            if ((_e151 < 3)) {
            } else {
                break;
            }
            {
                i_2 = -1;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        int _e175 = i_2;
                        i_2 = (_e175 + 1);
                    }
                    loop_init_4 = false;
                    int _e156 = i_2;
                    if ((_e156 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e159 = i_2;
                        int _e160 = j_2;
                        ivec3 _e163 = cube_texel(resolution_1, s_1.side, (base_1 + ivec2(_e159, _e160)));
                        int _e164 = cube_place(s_1, _e163);
                        vec4 _e165 = number(light_map_1, width_1, _e164);
                        float d_1 = _e165.x;
                        if ((d_1 < (distance_1 - s_1.bias))) {
                            vec2 _e170 = before_1;
                            before_1 = (_e170 + vec2(d_1, 1.0));
                        }
                    }
                }
            }
        }
        float _e181 = before_1.y;
        if ((_e181 > 0.0)) {
            float _e185 = before_1.x;
            float _e187 = before_1.y;
            float caster_1 = (_e185 / _e187);
            spread_1 = clamp((((source_1 * (distance_1 - caster_1)) / max(caster_1, 0.001)) / max((texel_var_1 * 1.5), 1e-6)), 1.0, 2.0);
        }
    }
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e232 = k_1;
            k_1 = (_e232 + 1);
        }
        loop_init_5 = false;
        int _e208 = k_1;
        if ((_e208 < 6)) {
        } else {
            break;
        }
        {
            vec2 _e210 = sum_1;
            int _e211 = k_1;
            float _e219 = spline(((float((_e211 - 2)) - f_1.x) / 1.5));
            int _e220 = k_1;
            float _e228 = spline(((float((_e220 - 2)) - f_1.y) / 1.5));
            sum_1 = (_e210 + vec2(_e219, _e228));
        }
    }
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e310 = j_3;
            j_3 = (_e310 + 1);
        }
        loop_init_6 = false;
        int _e237 = j_3;
        if ((_e237 < 6)) {
        } else {
            break;
        }
        {
            int _e239 = j_3;
            float _e247 = spline(((float((_e239 - 2)) - f_1.y) / 1.5));
            i_3 = 0;
            bool loop_init_7 = true;
            while(true) {
                if (!loop_init_7) {
                    int _e307 = i_3;
                    i_3 = (_e307 + 1);
                }
                loop_init_7 = false;
                int _e251 = i_3;
                if ((_e251 < 6)) {
                } else {
                    break;
                }
                {
                    int _e253 = i_3;
                    float _e261 = spline(((float((_e253 - 2)) - f_1.x) / 1.5));
                    if (((_e247 > 0.0) && (_e261 > 0.0))) {
                        float _e267 = spread_1;
                        if ((_e267 <= 1.0)) {
                            float _e270 = lit_1;
                            int _e272 = i_3;
                            int _e275 = j_3;
                            float _e279 = cube_lit(light_map_1, width_1, s_1, ivec2((_e272 - 2), (_e275 - 2)));
                            lit_1 = (_e270 + ((_e261 * _e247) * _e279));
                        } else {
                            int _e282 = i_3;
                            int _e286 = j_3;
                            float _e292 = spread_1;
                            vec2 q_1 = (t_1 + ((vec2(float((_e282 - 2)), float((_e286 - 2))) - f_1) * _e292));
                            float _e295 = lit_1;
                            float _e303 = cube_smooth(light_map_1, width_1, s_1, (ivec2(ivec2(floor(q_1))) - base_1), (q_1 - floor(q_1)));
                            lit_1 = (_e295 + ((_e261 * _e247) * _e303));
                        }
                    }
                }
            }
        }
    }
    float _e312 = lit_1;
    float _e314 = sum_1.x;
    float _e316 = sum_1.y;
    return (_e312 / max((_e314 * _e316), 1e-6));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_MODEL_ENVIRONMENT))
vec3 band(highp sampler2D sky_1, vec4 how_1, vec3 way_1, float number_var_1) {
    float u_1 = fract((((atan(way_1.z, way_1.x) / 6.2831855) + 0.5) + (how_1.x / 6.2831855)));
    float v_1 = (acos(clamp(way_1.y, -1.0, 1.0)) / 3.1415927);
    vec4 _e44 = textureLod(sky_1, vec2(vec2(((1.0 + (u_1 * 128.0)) / 130.0), ((((number_var_1 * 66.0) + 1.0) + (v_1 * 64.0)) / float(ivec2(uvec2(textureSize(sky_1, 0).xy)).y)))), 0.0);
    return (_e44.xyz * how_1.y);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
ivec3 probe_boxes_axis(int i_1) {
    return ivec3(((i_1 == 0) ? 1 : 0), ((i_1 == 1) ? 1 : 0), ((i_1 == 2) ? 1 : 0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
vec3 probe_light(highp sampler2D probes_1, int first_1, vec4 n_1) {
    int row_var_1 = (first_1 / 128);
    int x_1 = ((first_1 - 128 * (first_1 / 128)) * 3);
    vec4 _e11 = texelFetch(probes_1, ivec2(x_1, row_var_1), 0);
    vec4 _e17 = texelFetch(probes_1, ivec2((x_1 + 1), row_var_1), 0);
    vec4 _e23 = texelFetch(probes_1, ivec2((x_1 + 2), row_var_1), 0);
    return max(vec3(dot(_e11, n_1), dot(_e17, n_1), dot(_e23, n_1)), vec3(0.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_MODEL_ENVIRONMENT))
vec2 sky_picture_thrown_back(highp sampler2D sky_1, float facing_1, float rough_1, vec2 other_1) {
    ivec2 all_1 = ivec2(uvec2(textureSize(sky_1, 0).xy));
    vec4 _e27 = textureLod(sky_1, vec2(vec2(((1.0 + (clamp(facing_1, 0.0, 1.0) * 128.0)) / 130.0), ((331.0 + (clamp(rough_1, 0.0, 1.0) * 128.0)) / 460.0))), 0.0);
    vec2 found_1 = _e27.xy;
    return (((all_1.x == 130) && (all_1.y == 460)) ? found_1 : other_1);
}
#endif

#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))) || (defined(MATERIAL_PALETTE))
vec4 row(S13_Rooms rooms_1, int i_1) {
    if ((i_1 < 4)) {
        return rooms_1.rows_a[i_1];
    }
    if ((i_1 < 8)) {
        return rooms_1.rows_b[(i_1 - 4)];
    }
    if ((i_1 < 12)) {
        return rooms_1.rows_c[(i_1 - 8)];
    }
    if ((i_1 < 16)) {
        return rooms_1.rows_d[(i_1 - 12)];
    }
    if ((i_1 < 20)) {
        return rooms_1.rows_e[(i_1 - 16)];
    }
    return rooms_1.rows_f[(i_1 - 20)];
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
float share_of(vec3 place_1, vec3 low_1, vec3 high_1, float edge_1) {
    float off_1 = length(max(max((low_1 - place_1), (place_1 - high_1)), vec3(0.0)));
    if ((off_1 <= 0.0)) {
        return 1.0;
    }
    if ((edge_1 <= 0.0)) {
        return 0.0;
    }
    return clamp((1.0 - (off_1 / edge_1)), 0.0, 1.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
float not_zero(float x_1) {
    return ((abs(x_1) < 1e-6) ? ((x_1 < 0.0) ? -1e-6 : 1e-6) : x_1);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
vec3 room_probes_band(vec4 head_1, highp sampler2D pictures_1, vec3 way_1, float number_var_1, float picture_1) {
    vec2 at_1 = vec2(fract(((atan(way_1.z, way_1.x) / 6.2831855) + 0.5)), (acos(clamp(way_1.y, -1.0, 1.0)) / 3.1415927));
    float line_1 = floor(((picture_1 + 0.5) / head_1.y));
    vec2 texel_var_1 = vec2(((((picture_1 - (line_1 * head_1.y)) * 130.0) + 1.0) + (at_1.x * 128.0)), ((((line_1 * 264.0) + (number_var_1 * 66.0)) + 1.0) + (at_1.y * 64.0)));
    vec4 _e53 = textureLod(pictures_1, vec2((texel_var_1 * head_1.zw)), 0.0);
    return _e53.xyz;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
S13_Room seen(S13_Rooms rooms_1, highp sampler2D pictures_1, vec3 place_1, vec3 ray_1, float rough_1) {
    S13_Room room_1 = S13_Room(vec3(0.0), 0.0);
    int i_1 = 0;
    float at_1 = (clamp(rough_1, 0.0, 1.0) * 3.0);
    float fine_1 = floor(at_1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e132 = i_1;
            i_1 = (_e132 + 1);
        }
        loop_init_1 = false;
        int _e20 = i_1;
        if ((_e20 < 8)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            float _e30 = room_1.share;
            if (((_e22 >= int((rooms_1.head.x + 0.5))) || (_e30 >= 1.0))) {
                break;
            }
            int _e34 = i_1;
            vec4 _e37 = row(rooms_1, (_e34 * 3));
            int _e38 = i_1;
            vec4 _e43 = row(rooms_1, ((_e38 * 3) + 1));
            int _e44 = i_1;
            vec4 _e49 = row(rooms_1, ((_e44 * 3) + 2));
            float _e53 = share_of(place_1, _e37.xyz, _e43.xyz, _e43.w);
            float _e55 = room_1.share;
            float w_1 = (_e53 * (1.0 - _e55));
            if ((w_1 <= 0.0)) {
                continue;
            }
            vec3 low_1 = _e37.xyz;
            vec3 high_1 = _e43.xyz;
            vec3 taken_1 = _e49.xyz;
            float _e65 = not_zero(ray_1.x);
            float _e67 = not_zero(ray_1.y);
            float _e69 = not_zero(ray_1.z);
            vec3 r_1 = vec3(_e65, _e67, _e69);
            vec3 far_1 = max(((high_1 - place_1) / r_1), ((low_1 - place_1) / r_1));
            vec3 to_1 = ((place_1 + (ray_1 * max(min(min(far_1.x, far_1.y), far_1.z), 0.0))) - taken_1);
            float long_1 = length(to_1);
            vec3 way_1 = ((long_1 > 1e-5) ? (to_1 / vec3(max(long_1, 1e-5))) : ray_1);
            float a_1 = clamp(rough_1, 0.0, 1.0);
            vec3 mixed_1 = (way_1 + ((ray_1 - way_1) * (a_1 * a_1)));
            float size_1 = length(mixed_1);
            vec3 way_2 = ((size_1 > 1e-6) ? (mixed_1 / vec3(max(size_1, 1e-6))) : ray_1);
            vec3 _e111 = room_probes_band(rooms_1.head, pictures_1, way_2, fine_1, _e49.w);
            vec3 _e118 = room_probes_band(rooms_1.head, pictures_1, way_2, min((fine_1 + 1.0), 3.0), _e49.w);
            vec3 light_1 = mix(_e111, _e118, (at_1 - fine_1));
            vec3 _e123 = room_1.light;
            room_1.light = (_e123 + (light_1 * (_e37.w * w_1)));
            float _e129 = room_1.share;
            room_1.share = (_e129 + w_1);
        }
    }
    float _e135 = room_1.share;
    if ((_e135 > 0.0)) {
        vec3 _e140 = room_1.light;
        float _e142 = room_1.share;
        room_1.light = (_e140 / vec3(_e142));
    }
    S13_Room _e145 = room_1;
    return _e145;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
vec3 through(S6_Inner inner_1, vec3 way_1, vec3 eye_1, float facing_1) {
    vec3 left_1 = vec3(0.0);
    left_1 = inner_1.tint.xyz;
    float g_1 = inner_1.thin.z;
    if ((g_1 != 0.0)) {
        float k_1 = ((1.0 + (g_1 * g_1)) - ((2.0 * g_1) * dot(-(way_1), eye_1)));
        vec3 _e20 = left_1;
        left_1 = (_e20 * min(((1.0 - (g_1 * g_1)) / (k_1 * sqrt(k_1))), 16.0));
)"
R"(    }
    if ((inner_1.thin.w > 1.0001)) {
        float edge_1 = ((inner_1.thin.w - 1.0) / (inner_1.thin.w + 1.0));
        float straight_1 = (edge_1 * edge_1);
        vec3 _e44 = left_1;
        left_1 = (_e44 * (1.0 - (straight_1 + ((1.0 - straight_1) * pow((1.0 - clamp(facing_1, 0.0, 1.0)), 5.0)))));
    }
    vec3 _e59 = left_1;
    return _e59;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
float around_edge(S6_Inner inner_1) {
    return clamp(inner_1.tint.w, 0.0, 1.0);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
float from_behind(S6_Inner inner_1, vec3 n_1, vec3 way_1) {
    float _e7 = around_edge(inner_1);
    return pow(max(dot(-(n_1), way_1), 0.0), ((inner_1.thin.y > 0.0) ? inner_1.thin.y : mix(8.0, 2.0, _e7)));
}
#endif

#if defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
float way_through(S14_Frame frame_1, highp sampler2DShadow sun_map_1, vec3 place_1, float most_1) {
    vec3 _e6 = map_place(frame_1.sun_projection, frame_1.shadow, place_1);
    bool _e7 = is_outside(_e6);
    if ((_e7 || (_e6.z <= 0.0))) {
        return -1.0;
    }
    float _e14 = sun_depth(sun_map_1, _e6.xy);
    float _e17 = depth_in_metre(frame_1);
    float path_1 = ((_e6.z - _e14) / max(_e17, 1e-6));
    return ((((_e14 < 0.9999) && (path_1 > 0.0001)) && (path_1 < most_1)) ? path_1 : -1.0);
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if !(defined(NEMI_OPAQUE_UNLIT))
float way_through(S14_Frame frame_1, highp sampler2D sun_map_1, vec3 place_1, float most_1) {
    vec3 _e6 = map_place(frame_1.sun_projection, frame_1.shadow, place_1);
    bool _e7 = is_outside(_e6);
    if ((_e7 || (_e6.z <= 0.0))) {
        return -1.0;
    }
    float _e14 = sun_depth(sun_map_1, _e6.xy);
    float _e17 = depth_in_metre(frame_1);
    float path_1 = ((_e6.z - _e14) / max(_e17, 1e-6));
    return ((((_e14 < 0.9999) && (path_1 > 0.0001)) && (path_1 < most_1)) ? path_1 : -1.0);
}
#endif

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
bool model_inner_flag(S6_Inner inner_1, int bit_1) {
    int _e5 = (int(inner_1.map.w) / bit_1);
    return ((_e5 - 2 * (_e5 / 2)) == 1);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
vec3 from_lamp(S6_Inner inner_1, vec3 n_1, vec3 way_1, vec3 eye_1, float sheet_1, float depth_1, vec3 tint_1) {
    vec3 sum_1 = vec3(0.0);
    float behind_1 = max(-(dot(n_1, way_1)), 0.0);
    if ((behind_1 <= 0.0)) {
        return vec3(0.0);
    }
    sum_1 = vec3((sheet_1 * behind_1));
    if ((inner_1.colour.w > 0.0)) {
        vec3 passes_1 = ((inner_1.depth.w > 0.0) ? exp(((-(inner_1.depth.xyz) * depth_1) / vec3(max(inner_1.depth.w, 1e-6)))) : vec3(1.0));
        vec3 _e40 = sum_1;
        float _e41 = from_behind(inner_1, n_1, way_1);
        sum_1 = (_e40 + ((tint_1 * ((_e41 * inner_1.map.x) * inner_1.colour.w)) * passes_1));
    }
    vec3 _e51 = sum_1;
    vec3 _e55 = through(inner_1, way_1, eye_1, max(dot(n_1, eye_1), 0.0001));
    return (_e51 * _e55);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
float along(float long_1, float t_1, float k_1, float k_2) {
    return (((long_1 * t_1) * k_2) / max(mix(k_1, k_2, t_1), 1e-8));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
vec2 picture_uv(S14_Frame frame_1, vec2 uv_1) {
    return vec2(uv_1.x, ((frame_1.shadow.x > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
S15_Place place_seen(S14_Frame frame_1, highp sampler2D depths_1, vec2 uv_1) {
    vec2 _e4 = picture_uv(frame_1, uv_1);
    vec4 _e6 = textureLod(depths_1, vec2(_e4), 0.0);
    float depth_1 = _e6.x;
    vec4 w_1 = (frame_1.from_clip * vec4(((uv_1 * 2.0) - vec2(1.0)), ((depth_1 - frame_1.shadow.z) / frame_1.shadow.y), 1.0));
    return S15_Place((w_1.xyz / vec3(w_1.w)), (depth_1 >= 0.9999));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
float screen_rays_brightness(vec3 c_1) {
    return dot(c_1, vec3(0.2126, 0.7152, 0.0722));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
vec3 limited(vec3 c_1, float most_1) {
    float _e2 = screen_rays_brightness(c_1);
    if ((_e2 > most_1)) {
        return (c_1 * (most_1 / _e2));
    }
    return c_1;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
vec3 colour_seen(S14_Frame frame_1, highp sampler2D colours_1, vec2 uv_1) {
    vec2 _e9 = picture_uv(frame_1, clamp(uv_1, vec2(0.0), vec2(1.0)));
    vec4 _e11 = textureLod(colours_1, vec2(_e9), 0.0);
    vec3 _e17 = limited(max(_e11.xyz, vec3(0.0)), 32.0);
    return _e17;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
vec3 soft_colour(S14_Frame frame_1, highp sampler2D colours_1, vec2 uv_1, vec2 pixel_1) {
    vec3 _e6 = colour_seen(frame_1, colours_1, (uv_1 + pixel_1));
    vec3 _e8 = colour_seen(frame_1, colours_1, (uv_1 - pixel_1));
    vec3 _e15 = colour_seen(frame_1, colours_1, (uv_1 + vec2(pixel_1.x, -(pixel_1.y))));
    vec3 _e22 = colour_seen(frame_1, colours_1, (uv_1 + vec2(-(pixel_1.x), pixel_1.y)));
    return (0.25 * (((_e6 + _e8) + _e15) + _e22));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
S15_Hit reflected(S14_Frame frame_1, highp sampler2D colours_1, highp sampler2D depths_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, bool water_1) {
    float long_1 = 0.0;
    float end_1 = 1.0;
    float last_t_1 = 0.0;
    float last_z_1 = 0.0;
    bool front_1 = true;
    int i_1 = 0;
    float low_1 = 0.0;
    float high_1 = 0.0;
    int k_1 = 0;
    float sure_1 = 0.0;
    vec3 c_1 = vec3(0.0);
    vec3 sum_1 = vec3(0.0);
    int k_2 = 0;
    S15_Hit none_1 = S15_Hit(vec3(0.0), 0.0);
    if ((frame_1.view.w < 0.5)) {
        return none_1;
    }
    vec3 ray_1 = reflect(-(eye_1), n_1);
    if ((water_1 && (ray_1.y <= 0.01))) {
        return none_1;
    }
    vec3 ahead_1 = frame_1.view.xyz;
    long_1 = frame_1.screen_rays.x;
    float rise_1 = dot(ray_1, ahead_1);
    float z_1 = dot((place_1 - frame_1.eye.xyz), ahead_1);
    if ((rise_1 < -0.0001)) {
        float _e36 = long_1;
        long_1 = min(_e36, ((max((z_1 - 0.05), 0.0) / -(rise_1)) * 0.98));
    }
    float _e46 = long_1;
    if ((_e46 < 0.001)) {
        return none_1;
    }
    vec4 c_2 = (frame_1.view_projection * vec4(place_1, 1.0));
    float _e54 = long_1;
    vec4 c_3 = (frame_1.view_projection * vec4((place_1 + (ray_1 * _e54)), 1.0));
    if (((c_2.w <= 1e-6) || (c_3.w <= 1e-6))) {
        return none_1;
    }
    float k_3 = (1.0 / c_2.w);
    float k_4 = (1.0 / c_3.w);
    vec2 s_1 = (((c_2.xy * k_3) * 0.5) + vec2(0.5));
    vec2 way_1 = ((((c_3.xy * k_4) * 0.5) + vec2(0.5)) - s_1);
    if ((way_1.x > 1e-6)) {
        float _e93 = end_1;
        end_1 = min(_e93, ((1.0 - s_1.x) / way_1.x));
    } else {
        if ((way_1.x < -1e-6)) {
            float _e103 = end_1;
            end_1 = min(_e103, (-(s_1.x) / way_1.x));
        }
    }
    if ((way_1.y > 1e-6)) {
        float _e112 = end_1;
        end_1 = min(_e112, ((1.0 - s_1.y) / way_1.y));
    } else {
        if ((way_1.y < -1e-6)) {
            float _e122 = end_1;
            end_1 = min(_e122, (-(s_1.y) / way_1.y));
        }
    }
    vec2 all_1 = vec2(vec2(ivec2(uvec2(textureSize(depths_1, 0).xy))));
    float _e134 = end_1;
    float pixels_1 = (length((way_1 * all_1)) * max(_e134, 0.0));
    if ((pixels_1 < 2.0)) {
        return none_1;
    }
    float steps_1 = clamp(ceil((pixels_1 * 0.5)), 4.0, clamp(floor(frame_1.screen_rays.z), 4.0, 64.0));
    float _e151 = end_1;
    float step_long_1 = (_e151 / steps_1);
    float turn_1 = (fract(frame_1.screen_rays.z) * 64.0);
    float offset_1 = fract((52.982918 * fract(dot((floor((s_1 * all_1)) + vec2((turn_1 * 5.588238))), vec2(0.06711056, 0.00583715)))));
    last_z_1 = z_1;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e432 = i_1;
            i_1 = (_e432 + 1);
        }
        loop_init_1 = false;
        int _e180 = i_1;
        if ((_e180 < 64)) {
        } else {
            break;
        }
        {
            int _e182 = i_1;
            if ((float(_e182) >= steps_1)) {
                break;
            }
            int _e185 = i_1;
            float t_1 = (((float(_e185) + 1.0) - offset_1) * step_long_1);
            float _e191 = long_1;
            float _e192 = along(_e191, t_1, k_3, k_4);
            float z_2 = dot(((place_1 + (ray_1 * _e192)) - frame_1.eye.xyz), ahead_1);
            S15_Place _e201 = place_seen(frame_1, depths_1, (s_1 + (way_1 * t_1)));
            float behind_1 = (z_2 - dot((_e201.at - frame_1.eye.xyz), ahead_1));
            if (((_e201.sky || (water_1 && (_e201.at.y <= (place_1.y + 0.02)))) || (behind_1 <= 0.0))) {
                front_1 = true;
                last_t_1 = t_1;
                last_z_1 = z_2;
                continue;
            }
            bool _e221 = front_1;
            if (_e221) {
                float _e222 = last_t_1;
                low_1 = _e222;
                high_1 = t_1;
                k_1 = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e251 = k_1;
                        k_1 = (_e251 + 1);
                    }
                    loop_init_2 = false;
                    int _e228 = k_1;
                    if ((_e228 < 6)) {
                    } else {
                        break;
                    }
                    {
                        float _e230 = low_1;
                        float _e231 = high_1;
                        float middle_1 = (0.5 * (_e230 + _e231));
                        float _e235 = long_1;
                        float _e236 = along(_e235, middle_1, k_3, k_4);
                        vec3 q_1 = (place_1 + (ray_1 * _e236));
                        S15_Place _e241 = place_seen(frame_1, depths_1, (s_1 + (way_1 * middle_1)));
                        if ((!(_e241.sky) && (dot((q_1 - _e241.at), ahead_1) > 0.0))) {
                            high_1 = middle_1;
                        } else {
                            low_1 = middle_1;
                        }
                    }
                }
                float _e253 = long_1;
                float _e254 = high_1;
                float _e255 = along(_e253, _e254, k_3, k_4);
                vec3 hit_1 = (place_1 + (ray_1 * _e255));
                float _e258 = high_1;
                vec2 uv_1 = (s_1 + (way_1 * _e258));
                S15_Place _e261 = place_seen(frame_1, depths_1, uv_1);
                float gap_1 = dot((hit_1 - _e261.at), ahead_1);
                float _e267 = last_z_1;
                float thick_1 = (frame_1.screen_rays.y + (abs((z_2 - _e267)) * 0.03125));
                float over_1 = dot((_e261.at - place_1), n_1);
                float least_1 = (0.002 + (0.001 * z_1));
                if (((!(_e261.sky) && (gap_1 < thick_1)) && (over_1 > least_1))) {
                    vec2 e_1 = min(uv_1, (vec2(1.0) - uv_1));
                    sure_1 = (smoothstep(0.0, 0.08, min(e_1.x, e_1.y)) * (1.0 - smoothstep(0.7, 1.0, (_e255 / frame_1.screen_rays.x))));
                    float _e306 = sure_1;
                    sure_1 = (_e306 * ((1.0 - smoothstep((thick_1 - (0.85 * frame_1.screen_rays.y)), thick_1, gap_1)) * smoothstep(least_1, ((4.0 * least_1) + 0.03), over_1)));
                    vec3 _e325 = soft_colour(frame_1, colours_1, uv_1, (vec2(0.75) / all_1));
                    c_1 = _e325;
                    float cone_1 = (((rough_1 * rough_1) * _e255) * 0.5);
                    if ((cone_1 > 0.001)) {
                        vec3 side_1 = normalize(cross(ahead_1, ((abs(ahead_1.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0))));
                        vec4 cs_1 = (frame_1.view_projection * vec4((hit_1 + (side_1 * cone_1)), 1.0));
)"
R"(                        float whole_1 = length(((((cs_1.xy / vec2(max(cs_1.w, 1e-6))) * 0.5) + vec2(0.5)) - uv_1));
                        float radius_1 = min(whole_1, 0.03);
                        if ((whole_1 > 0.03)) {
                            float _e371 = sure_1;
                            sure_1 = (_e371 * ((0.03 / whole_1) * (0.03 / whole_1)));
                        }
                        if ((radius_1 > (1.5 / all_1.x))) {
                            vec3 _e382 = c_1;
                            float _e383 = screen_rays_brightness(_e382);
                            float most_1 = max((2.0 * _e383), 0.3);
                            float begin_1 = (offset_1 * 6.2831855);
                            vec3 _e390 = c_1;
                            sum_1 = (_e390 * 2.0);
                            k_2 = 0;
                            bool loop_init_3 = true;
                            while(true) {
                                if (!loop_init_3) {
                                    int _e422 = k_2;
                                    k_2 = (_e422 + 1);
                                }
                                loop_init_3 = false;
                                int _e397 = k_2;
                                if ((_e397 < 8)) {
                                } else {
                                    break;
                                }
                                {
                                    int _e399 = k_2;
                                    float angle_1 = (begin_1 + (float(_e399) * 2.3999631));
                                    int _e404 = k_2;
                                    float r_1 = (radius_1 * sqrt(((float(_e404) + 0.5) / 8.0)));
                                    vec3 _e412 = sum_1;
                                    vec3 _e418 = colour_seen(frame_1, colours_1, (uv_1 + (vec2(cos(angle_1), sin(angle_1)) * r_1)));
                                    vec3 _e419 = limited(_e418, most_1);
                                    sum_1 = (_e412 + _e419);
                                }
                            }
                            vec3 _e424 = sum_1;
                            c_1 = (_e424 * 0.1);
                        }
                    }
                    vec3 _e427 = c_1;
                    float _e428 = sure_1;
                    return S15_Hit(_e427, _e428);
                }
            }
            front_1 = false;
            last_t_1 = t_1;
            last_z_1 = z_2;
        }
    }
    return none_1;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1)
vec3 gathered(vec3 sun_1, vec3 sun_way_1, S3_Key lamp_1, vec2 at_1, vec3 n_1, vec4 tangent_1) {
    float r_1 = length(at_1);
    if ((r_1 >= 1.0)) {
        return vec3(0.0);
    }
    vec3 t_1 = normalize((tangent_1.xyz - (n_1 * dot(n_1, tangent_1.xyz))));
    vec3 b_1 = (cross(n_1, t_1) * tangent_1.w);
    vec2 s_1 = vec2(dot(sun_way_1, t_1), dot(sun_way_1, b_1));
    vec2 l_1 = vec2(dot(lamp_1.way, t_1), dot(lamp_1.way, b_1));
    float iris_1 = ((1.0 - smoothstep(0.75, 1.0, r_1)) * smoothstep(0.15, 0.4, r_1));
    return (((((sun_1 * clamp(-(dot(s_1, at_1)), 0.0, 1.0)) * max(dot(n_1, sun_way_1), 0.0)) + ((lamp_1.light * clamp(-(dot(l_1, at_1)), 0.0, 1.0)) * max(dot(n_1, lamp_1.way), 0.0))) * iris_1) * 1.4);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float hair_light(vec3 t_1, vec3 n_1, vec3 way_1) {
    float along_var_1 = dot(t_1, way_1);
    return mix(max(((dot(n_1, way_1) + 0.5) / 1.5), 0.0), (sqrt(max((1.0 - (along_var_1 * along_var_1)), 0.0)) * 0.8), 0.45);
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
vec3 hair_shine(vec3 t_1, vec3 n_1, vec3 way_1, vec3 eye_1, vec3 base_1, float wide_1) {
    vec3 half_1 = normalize((way_1 + eye_1));
    float c_1 = dot(normalize((t_1 + (n_1 * 0.1))), half_1);
    float c_2 = dot(normalize((t_1 - (n_1 * 0.14))), half_1);
    float s_1 = sqrt(max((1.0 - (c_1 * c_1)), 0.0));
    float s_2 = sqrt(max((1.0 - (c_2 * c_2)), 0.0));
    vec3 hue_1 = (base_1 / vec3(max(max(base_1.x, base_1.y), max(base_1.z, 0.0001))));
    float along_var_1 = dot(t_1, way_1);
    vec3 front_1 = (vec3((pow(s_1, mix(60.0, 280.0, (1.0 - wide_1))) * 0.16)) + ((mix(vec3(1.0), hue_1, 0.6) * pow(s_2, mix(14.0, 64.0, (1.0 - wide_1)))) * 0.07));
    vec3 back_1 = (((mix(base_1, hue_1, 0.5) * pow(max(dot(-(way_1), eye_1), 0.0), 6.0)) * sqrt(max((1.0 - (along_var_1 * along_var_1)), 0.0))) * 0.45);
    return ((front_1 * smoothstep(-0.2, 0.4, dot(n_1, way_1))) + back_1);
}
#endif

#if NEMI_SURFACES >= 3 && NEMI_HDR && defined(NEMI_ORDINARY) && !defined(LIGHTMAP) && !defined(PROBES)
bool is_light(vec3 v_1) {
    return ((((((v_1.x >= 0.0) && (v_1.y >= 0.0)) && (v_1.z >= 0.0)) && (v_1.x <= 65504.0)) && (v_1.y <= 65504.0)) && (v_1.z <= 65504.0));
}
#endif

#if NEMI_HDR
vec3 tone(vec3 c_1, bool map_1) {
    {
        return max(c_1, vec3(0.0));
    }
}

#endif
#if !NEMI_HDR
vec3 tone(vec3 c_1, bool map_1) {
    if (map_1) {
        return clamp(((c_1 * ((2.51 * c_1) + vec3(0.03))) / ((c_1 * ((2.43 * c_1) + vec3(0.59))) + vec3(0.14))), vec3(0.0), vec3(1.0));
    }
    return clamp(c_1, vec3(0.0), vec3(1.0));
}

#endif
float night_glow_buf0_() {
    float _e3 = u5[1].w;
    return _e3;
}

#if !(defined(NEMI_OPAQUE_UNLIT))
S3_Near near_lamp_buf1_(int i_1, vec3 place_1) {
    float fade_1 = 0.0;
    vec4 _e6 = u5[(5 + i_1)];
    vec3 to_1 = (_e6.xyz - place_1);
    float square_1 = dot(to_1, to_1);
    float radius_1 = u5[(5 + i_1)].w;
    float left_1 = clamp((1.0 - (square_1 / (radius_1 * radius_1))), 0.0, 1.0);
    fade_1 = (left_1 * left_1);
    vec3 way_1 = (to_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    vec4 spot_1 = u5[(26 + i_1)];
    if ((spot_1.w > -1.5)) {
        float _e45 = u5[(13 + i_1)].w;
        float cone_1 = smoothstep(spot_1.w, _e45, dot(-(way_1), spot_1.xyz));
        float _e50 = fade_1;
        fade_1 = ((_e50 * cone_1) * cone_1);
    }
    float _e53 = fade_1;
    return S3_Near(way_1, _e53, sqrt(square_1));
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
S3_GridLamp grid_lamp_buf2_(highp sampler2D light_map_1, int width_1, int at_1, vec3 place_1, vec3 n_1, bool inside_1, int taps_1) {
    S3_GridLamp lamp_1 = S3_GridLamp(vec3(0.0), vec3(0.0), 0.0, 0.0);
    float emits_1 = 1.0;
    lamp_1 = S3_GridLamp(vec3(0.0), n_1, 0.0, 1.0);
    vec4 _e13 = number(light_map_1, width_1, at_1);
    vec3 delta_1 = (_e13.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if ((square_1 >= (_e13.w * _e13.w))) {
        S3_GridLamp _e21 = lamp_1;
        return _e21;
    }
    vec3 way_1 = (delta_1 * (1.0 / sqrt(max(square_1, 1e-6))));
    float facing_1 = dot(n_1, way_1);
    if ((!(inside_1) && (facing_1 <= 0.0))) {
        S3_GridLamp _e33 = lamp_1;
        return _e33;
    }
    float fade_1 = (1.0 - (square_1 / (_e13.w * _e13.w)));
    vec4 _e42 = number(light_map_1, width_1, (at_1 + 1));
    if ((_e42.w > 0.0)) {
        vec4 _e50 = number(light_map_1, width_1, int(_e42.w));
        if ((_e50.z > 0.5)) {
            lamp_1.shines = 0.0;
            vec4 _e58 = number(light_map_1, width_1, int(_e50.w));
            emits_1 = max(dot(_e58.xyz, -(way_1)), 0.0);
        }
    }
    float _e64 = emits_1;
    if ((_e64 <= 0.0)) {
        S3_GridLamp _e67 = lamp_1;
        return _e67;
    }
    float _e79 = cube_shadow(light_map_1, width_1, int(_e42.w), -(delta_1), ((facing_1 < 0.0) ? -(n_1) : n_1), (inside_1 ? max(abs(facing_1), 0.05) : facing_1), taps_1);
    vec4 _e84 = u5[23];
    float _e93 = emits_1;
    lamp_1.light = ((((_e42.xyz * _e84.xyz) * ((fade_1 * fade_1) / (1.0 + square_1))) * _e79) * _e93);
    lamp_1.way = way_1;
    lamp_1.facing = facing_1;
    S3_GridLamp _e97 = lamp_1;
    return _e97;
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if !(defined(NEMI_OPAQUE_UNLIT))
bool has_grid_buf3_() {
    {
        return false;
    }
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if !(defined(NEMI_OPAQUE_UNLIT))
bool has_grid_buf3_() {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    float _e6 = u5[22].x;
    return (_e6 > 0.0);
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
S3_Key key_light_buf4_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
    vec3 sum_1 = vec3(0.0);
    vec3 way_1 = vec3(0.0);
    int i_1 = 0;
    int i_2 = 0;
    vec3 bright_1 = vec3(0.2126, 0.7152, 0.0722);
    bool _e13 = has_grid_buf3_();
    if (_e13) {
        vec4 _e16 = u5[21];
        float _e22 = u5[21].w;
        vec3 cell_var_1 = floor(((place_1 - _e16.xyz) * _e22));
        vec4 _e27 = u5[22];
        bool _e29 = inside_grid(cell_var_1, _e27.xyz);
        if (!(_e29)) {
            vec3 _e31 = sum_1;
            return S3_Key(_e31, n_1);
        }
        float _e36 = u5[22].w;
        int width_1 = int(_e36);
        vec4 _e40 = u5[22];
        int _e42 = cell_number(cell_var_1, _e40.xyz);
        vec4 _e43 = number(light_map_1, width_1, _e42);
        int i_end_1 = int(_e43.y);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e69 = i_1;
                i_1 = (_e69 + 1);
            }
            loop_init_1 = false;
            int _e48 = i_1;
            if ((_e48 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e52 = i_1;
                S3_GridLamp _e58 = grid_lamp_buf2_(light_map_1, width_1, (int(_e43.x) + (_e52 * 2)), place_1, n_1, true, 4);
                vec3 _e59 = sum_1;
                sum_1 = (_e59 + _e58.light);
                vec3 _e62 = way_1;
                way_1 = (_e62 + (_e58.way * dot(_e58.light, bright_1)));
            }
        }
    } else {
        float _e74 = u5[1].x;
        int i_end_2 = min(int(_e74), 8);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e101 = i_2;
                i_2 = (_e101 + 1);
            }
            loop_init_2 = false;
            int _e80 = i_2;
            if ((_e80 < i_end_2)) {
            } else {
                break;
            }
            {
                int _e82 = i_2;
                S3_Near _e83 = near_lamp_buf1_(_e82, place_1);
                int _e85 = i_2;
                vec4 _e89 = u5[(13 + _e85)];
                vec3 light_1 = (_e89.xyz * _e83.fade);
                vec3 _e93 = sum_1;
                sum_1 = (_e93 + light_1);
                vec3 _e95 = way_1;
                way_1 = (_e95 + (_e83.way * dot(light_1, bright_1)));
            }
        }
    }
    vec3 _e103 = way_1;
    vec3 _e104 = way_1;
    bool some_1 = (dot(_e103, _e104) > 1e-12);
    vec3 _e108 = sum_1;
    vec3 _e109 = way_1;
    vec3 _e110 = way_1;
    vec3 _e111 = way_1;
    return S3_Key(_e108, (some_1 ? (_e109 / vec3(sqrt(max(dot(_e110, _e111), 1e-12)))) : n_1));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1)
vec3 lamps_in_eye_buf5_(vec3 place_1, vec3 n_1, vec3 eye_1, float power_1) {
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    float _e10 = u5[1].x;
    int i_end_1 = min(int(_e10), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e55 = i_1;
            i_1 = (_e55 + 1);
        }
        loop_init_1 = false;
        int _e16 = i_1;
        if ((_e16 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e18 = i_1;
            S3_Near _e19 = near_lamp_buf1_(_e18, place_1);
            vec3 half_1 = (_e19.way + eye_1);
            float shine_1 = pow(clamp((dot(n_1, half_1) / sqrt(max(dot(half_1, half_1), 1e-6))), 0.0, 1.0), power_1);
            vec3 _e32 = sum_1;
            int _e34 = i_1;
            vec4 _e38 = u5[(13 + _e34)];
            sum_1 = (_e32 + (_e38.xyz * ((((_e19.fade * shine_1) * (power_1 + 8.0)) * 0.125) * max(dot(n_1, _e19.way), 0.0))));
        }
    }
    vec3 _e57 = sum_1;
    return _e57;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
)"
R"(vec4 box_light_buf6_(highp sampler2D probes_1, int box_1, vec3 place_1, vec3 n_1) {
    int last_1 = 0;
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    ivec3 by_1 = ivec3(0);
    float w_1 = 0.0;
    vec4 corner_1 = u43[(box_1 * 3)];
    vec4 all_1 = u43[((box_1 * 3) + 1)];
    vec4 turned_var_1 = u43[((box_1 * 3) + 2)];
    vec3 at_1 = (((place_1 - corner_1.xyz) * corner_1.w) - vec3(0.5));
    float low_1 = min(min(at_1.x, at_1.y), at_1.z);
    vec3 left_1 = ((all_1.xyz - vec3(0.5)) - at_1);
    float high_1 = min(min(left_1.x, left_1.y), left_1.z);
    if (((low_1 < -0.5) || (high_1 < 0.0))) {
        return vec4(0.0);
    }
    float edge_1 = min((low_1 + 0.5), high_1);
    vec3 inside_1 = clamp(at_1, vec3(0.0), (all_1.xyz - vec3(1.0)));
    ivec3 base_1 = ivec3(ivec3(floor(inside_1)));
    vec3 f_1 = fract(inside_1);
    int first_1 = ((f_1.x >= f_1.y) ? ((f_1.x >= f_1.z) ? 0 : 2) : ((f_1.y >= f_1.z) ? 1 : 2));
    last_1 = ((f_1.x <= f_1.y) ? ((f_1.x <= f_1.z) ? 0 : 2) : ((f_1.y <= f_1.z) ? 1 : 2));
    int _e99 = last_1;
    if ((first_1 == _e99)) {
        int _e102 = (first_1 + 2);
        last_1 = (_e102 - 3 * (_e102 / 3));
    }
    ivec3 _e105 = probe_boxes_axis(first_1);
    int _e106 = last_1;
    ivec3 _e107 = probe_boxes_axis(_e106);
    ivec3 two_1 = ((ivec3(1) - _e105) - _e107);
    vec3 parts_1 = vec3(dot(f_1, vec3(vec3(_e105))), dot(f_1, vec3(vec3(two_1))), dot(f_1, vec3(vec3(_e107))));
    ivec3 count_1 = ivec3(ivec3(all_1.xyz));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e204 = i_1;
            i_1 = (_e204 + 1);
        }
        loop_init_1 = false;
        int _e131 = i_1;
        if ((_e131 < 4)) {
        } else {
            break;
        }
        {
            by_1 = ivec3(0);
            w_1 = (1.0 - parts_1.x);
            int _e140 = i_1;
            if ((_e140 == 1)) {
                by_1 = _e105;
                w_1 = (parts_1.x - parts_1.y);
            }
            int _e146 = i_1;
            if ((_e146 == 2)) {
                by_1 = (_e105 + two_1);
                w_1 = (parts_1.y - parts_1.z);
            }
            int _e153 = i_1;
            if ((_e153 == 3)) {
                by_1 = ivec3(1);
                w_1 = parts_1.z;
            }
            float _e159 = w_1;
            if ((_e159 <= 0.0)) {
                continue;
            }
            ivec3 _e162 = by_1;
            ivec3 c_1 = (min(max((base_1 + _e162), ivec3(0)), (count_1 - ivec3(1))) + ivec3(ivec3(turned_var_1.xyz)));
            int _e174 = c_1.x;
            int _e175 = count_1.x;
            int _e177 = c_1.y;
            int _e178 = count_1.y;
            int _e180 = c_1.z;
            int _e181 = count_1.z;
            ivec3 slot_1 = ivec3((_e174 - _e175 * (_e174 / _e175)), (_e177 - _e178 * (_e177 / _e178)), (_e180 - _e181 * (_e180 / _e181)));
            vec3 _e184 = sum_1;
            float _e185 = w_1;
            vec3 _e200 = probe_light(probes_1, ((int(all_1.w) + slot_1.x) + (count_1.x * (slot_1.y + (count_1.y * slot_1.z)))), vec4(1.0, n_1));
            sum_1 = (_e184 + (_e185 * _e200));
        }
    }
    vec3 _e206 = sum_1;
    return vec4(_e206, clamp((edge_1 * 2.0), 0.0, 1.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
vec3 boxes_light_buf7_(highp sampler2D probes_1, vec3 place_1, vec3 n_1) {
    vec3 sum_1 = vec3(0.0);
    float rest_1 = 1.0;
    int box_1 = 0;
    float _e11 = u43[2].w;
    int box_end_1 = min(max(int(_e11), 1), 3);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e38 = box_1;
            box_1 = (_e38 + 1);
        }
        loop_init_1 = false;
        int _e18 = box_1;
        if ((_e18 < box_end_1)) {
        } else {
            break;
        }
        {
            float _e20 = rest_1;
            if ((_e20 <= 0.0)) {
                break;
            }
            int _e23 = box_1;
            vec4 _e24 = box_light_buf6_(probes_1, _e23, place_1, n_1);
            vec3 _e25 = sum_1;
            float _e26 = rest_1;
            sum_1 = (_e25 + ((_e26 * _e24.w) * _e24.xyz));
            float _e32 = rest_1;
            rest_1 = (_e32 * (1.0 - _e24.w));
        }
    }
    vec3 _e40 = sum_1;
    return _e40;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUBSURFACE))
vec3 from_lamps_buf8_(S6_Inner inner_1, highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float sheet_1, float depth_1, vec3 tint_1) {
    vec3 sum_1 = vec3(0.0);
    int i_1 = 0;
    int i_2 = 0;
    bool _e11 = has_grid_buf3_();
    if (_e11) {
        vec4 _e14 = u5[21];
        float _e20 = u5[21].w;
        vec3 cell_var_1 = floor(((place_1 - _e14.xyz) * _e20));
        vec4 _e25 = u5[22];
        bool _e27 = inside_grid(cell_var_1, _e25.xyz);
        if (!(_e27)) {
            vec3 _e29 = sum_1;
            return _e29;
        }
        float _e33 = u5[22].w;
        int width_1 = int(_e33);
        vec4 _e37 = u5[22];
        int _e39 = cell_number(cell_var_1, _e37.xyz);
        vec4 _e40 = number(light_map_1, width_1, _e39);
        int i_end_1 = int(_e40.y);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e67 = i_1;
                i_1 = (_e67 + 1);
            }
            loop_init_1 = false;
            int _e45 = i_1;
            if ((_e45 < i_end_1)) {
            } else {
                break;
            }
            {
                int _e49 = i_1;
                S3_GridLamp _e56 = grid_lamp_buf2_(light_map_1, width_1, (int(_e40.x) + (_e49 * 2)), place_1, -(n_1), false, 1);
                if ((_e56.facing <= 0.0)) {
                    continue;
                }
                vec3 _e60 = sum_1;
                vec3 _e63 = from_lamp(inner_1, n_1, _e56.way, eye_1, sheet_1, depth_1, tint_1);
                sum_1 = (_e60 + (_e56.light * _e63));
            }
        }
        vec3 _e69 = sum_1;
        return _e69;
    }
    float _e73 = u5[1].x;
    int i_end_2 = min(int(_e73), 8);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e103 = i_2;
            i_2 = (_e103 + 1);
        }
        loop_init_2 = false;
        int _e79 = i_2;
        if ((_e79 < i_end_2)) {
        } else {
            break;
        }
        {
            int _e81 = i_2;
            S3_Near _e82 = near_lamp_buf1_(_e81, place_1);
            if ((_e82.fade <= 0.0)) {
                continue;
            }
            vec3 _e86 = sum_1;
            int _e88 = i_2;
            vec4 _e92 = u5[(13 + _e88)];
            vec3 _e99 = from_lamp(inner_1, n_1, _e82.way, eye_1, sheet_1, depth_1, tint_1);
            sum_1 = (_e86 + ((_e92.xyz * (_e82.fade * 0.6)) * _e99));
        }
    }
    vec3 _e105 = sum_1;
    return _e105;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
vec2 map_uv_buf9_(vec2 place_1) {
    vec4 _e3 = u5[0];
    float _e9 = u5[0].z;
    vec2 uv_1 = ((place_1 - _e3.xy) * _e9);
    float _e19 = u5[1].z;
    return vec2(uv_1.x, ((_e19 > 0.5) ? (1.0 - uv_1.y) : uv_1.y));
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
S3_Lit grid_light_buf11_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    {
        return S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    }
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
vec4 bounced_buf10_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1) {
    bool local_1 = false;
    int last_1 = 0;
    vec4 sum_1 = vec4(0.0);
    float total_1 = 0.0;
    vec4 all_1 = vec4(0.0);
    float all_total_1 = 0.0;
    int i_1 = 0;
    vec3 corner_1 = vec3(0.0);
    float weight_1 = 0.0;
    float space_1 = 0.0;
    float seen_var_1 = 0.0;
    float v_1 = 0.0;
    vec3 value_1 = vec3(0.0);
    bool local_2 = false;
    bool local_3 = false;
    float sky_1 = 0.0;
    vec4 result_1 = vec4(0.0);
    vec4 other_1 = vec4(0.0);
    bool local_4 = false;
    float _e6 = u5[22].w;
    int width_1 = int(_e6);
    float _e11 = u5[23].w;
    if (!((_e11 < 0.5))) {
        vec4 _e18 = number(light_map_1, width_1, 0);
        local_1 = (_e18.z <= 0.0);
    } else {
        local_1 = true;
    }
    bool _e23 = local_1;
    if (_e23) {
        return vec4(0.0, 0.0, 0.0, 1.0);
    }
    vec4 grid_1 = u5[21];
    vec4 _e34 = u5[22];
    vec3 cells_1 = _e34.xyz;
    vec3 at_1 = (((place_1 - grid_1.xyz) * grid_1.w) - vec3(0.5));
    vec3 f_1 = fract(at_1);
    float _e47 = u5[23].w;
    bool phone_1 = (_e47 < 1.5);
    int first_1 = ((f_1.x >= f_1.y) ? ((f_1.x >= f_1.z) ? 0 : 2) : ((f_1.y >= f_1.z) ? 1 : 2));
    last_1 = ((f_1.x <= f_1.y) ? ((f_1.x <= f_1.z) ? 0 : 2) : ((f_1.y <= f_1.z) ? 1 : 2));
    int _e83 = last_1;
    if ((first_1 == _e83)) {
        int _e86 = (first_1 + 2);
        last_1 = (_e86 - 3 * (_e86 / 3));
    }
    int _e91 = last_1;
    int middle_1 = ((3 - first_1) - _e91);
    vec3 _e93 = axis(first_1);
    vec3 _e94 = axis(middle_1);
    int _e95 = last_1;
    vec3 _e96 = axis(_e95);
    vec3 parts_1 = vec3(dot(f_1, _e93), dot(f_1, _e94), dot(f_1, _e96));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e396 = i_1;
            i_1 = (_e396 + 1);
        }
        loop_init_1 = false;
        int _e114 = i_1;
        if ((_e114 < 8)) {
        } else {
            break;
        }
        {
            int _e116 = i_1;
            float _e120 = total_1;
            if (((phone_1 && (_e116 == 4)) && (_e120 >= 0.05))) {
                break;
            }
            int _e124 = i_1;
            int _e128 = i_1;
            int _e130 = (_e128 / 2);
            int _e134 = i_1;
            corner_1 = vec3(float((_e124 - 2 * (_e124 / 2))), float((_e130 - 2 * (_e130 / 2))), float((_e134 / 4)));
            weight_1 = 0.0;
            if (phone_1) {
                int _e142 = i_1;
                if ((_e142 == 0)) {
                    corner_1 = vec3(0.0);
                    weight_1 = (1.0 - parts_1.x);
                }
                int _e150 = i_1;
                if ((_e150 == 1)) {
                    corner_1 = _e93;
                    weight_1 = (parts_1.x - parts_1.y);
                }
                int _e156 = i_1;
                if ((_e156 == 2)) {
                    corner_1 = (_e93 + _e94);
                    weight_1 = (parts_1.y - parts_1.z);
                }
                int _e163 = i_1;
                if ((_e163 == 3)) {
                    corner_1 = ((_e93 + _e94) + _e96);
                    weight_1 = parts_1.z;
                }
                int _e169 = i_1;
                if ((_e169 == 4)) {
                    corner_1 = _e96;
                }
                int _e172 = i_1;
                if ((_e172 == 5)) {
                    corner_1 = _e94;
                }
                int _e175 = i_1;
                if ((_e175 == 6)) {
                    corner_1 = (_e93 + _e96);
                }
                int _e179 = i_1;
                if ((_e179 == 7)) {
                    corner_1 = (_e94 + _e96);
                }
            }
            vec3 _e184 = corner_1;
            vec3 cell_var_1 = (floor(at_1) + _e184);
            vec3 _e189 = corner_1;
            vec3 w_1 = mix((vec3(1.0) - f_1), f_1, _e189);
            space_1 = ((w_1.x * w_1.y) * w_1.z);
            if (!(phone_1)) {
                float _e198 = space_1;
                weight_1 = _e198;
            }
            bool _e199 = inside_grid(cell_var_1, cells_1);
            float _e201 = weight_1;
            float _e202 = space_1;
            if ((!(_e199) || (max(_e201, _e202) <= 1e-6))) {
                continue;
            }
            int _e207 = cell_number(cell_var_1, cells_1);
            vec4 _e208 = number(light_map_1, width_1, _e207);
            int offset_1 = int(_e208.z);
            if ((offset_1 <= 0)) {
)"
R"(                continue;
            }
            vec3 delta_1 = (place_1 - (grid_1.xyz + ((cell_var_1 + vec3(0.5)) / vec3(grid_1.w))));
            float distance_1 = length(delta_1);
            seen_var_1 = 1.0;
            bool _e227 = lamp_light_flag(_e208.w, 16);
            if (_e227) {
                vec3 to_probe_1 = ((distance_1 > 1e-5) ? (-(delta_1) / vec3(max(distance_1, 1e-5))) : n_1);
                float facing_1 = ((0.5 * dot(to_probe_1, n_1)) + 0.5);
                vec3 off_1 = (delta_1 + (n_1 * (0.24 / grid_1.w)));
                float reach_1 = length(off_1);
                v_1 = 1.0;
                if ((reach_1 > 1e-5)) {
                    float _e252 = probe_shadow(light_map_1, width_1, offset_1, off_1, reach_1, true);
                    v_1 = max(_e252, 0.05);
                }
                float _e255 = v_1;
                if ((_e255 < 0.2)) {
                    float _e258 = v_1;
                    float _e259 = v_1;
                    float _e261 = v_1;
                    v_1 = (((_e258 * _e259) * _e261) * 25.0);
                }
                float _e268 = v_1;
                seen_var_1 = (((facing_1 * facing_1) + 0.2) * _e268);
            } else {
                if ((distance_1 > 1e-5)) {
                    float _e273 = probe_shadow(light_map_1, width_1, offset_1, delta_1, distance_1, false);
                    seen_var_1 = _e273;
                }
            }
            float _e274 = weight_1;
            float _e275 = seen_var_1;
            weight_1 = (_e274 * _e275);
            float _e277 = space_1;
            float _e278 = seen_var_1;
            space_1 = (_e277 * _e278);
            float _e280 = weight_1;
            float _e281 = space_1;
            if ((max(_e280, _e281) <= 0.0)) {
                continue;
            }
            vec4 side_1 = vec4(1.0, n_1);
            value_1 = vec3(0.0);
            bool _e292 = lamp_light_flag(_e208.w, 1);
            if (_e292) {
                vec3 _e293 = three_dots(light_map_1, width_1, offset_1, side_1);
                vec4 _e296 = u5[23];
                value_1 = (_e293 * _e296.xyz);
            }
            bool _e301 = lamp_light_flag(_e208.w, 2);
            if (_e301) {
                vec4 _e306 = u5[24];
                vec4 _e310 = u5[24];
                local_2 = (dot(_e306.xyz, _e310.xyz) > 0.0);
            } else {
                local_2 = false;
            }
            bool _e316 = local_2;
            if (_e316) {
                vec3 _e317 = value_1;
                vec3 _e320 = three_dots(light_map_1, width_1, (offset_1 + 100), side_1);
                vec4 _e323 = u5[24];
                value_1 = (_e317 + (_e320 * _e323.xyz));
            }
            bool _e329 = lamp_light_flag(_e208.w, 4);
            if (_e329) {
                vec4 _e334 = u5[25];
                vec4 _e338 = u5[25];
                local_3 = (dot(_e334.xyz, _e338.xyz) > 0.0);
            } else {
                local_3 = false;
            }
            bool _e344 = local_3;
            if (_e344) {
                vec3 _e345 = value_1;
                vec3 _e348 = three_dots(light_map_1, width_1, (offset_1 + 103), side_1);
                vec4 _e351 = u5[25];
                value_1 = (_e345 + (_e348 * _e351.xyz));
            }
            sky_1 = 0.0;
            bool _e359 = lamp_light_flag(_e208.w, 8);
            if (_e359) {
                vec4 _e362 = number(light_map_1, width_1, (offset_1 + 106));
                sky_1 = clamp((dot(_e362, side_1) / max(0.1, (0.5 + (0.5 * n_1.y)))), 0.0, 1.0);
            }
            vec3 _e375 = value_1;
            float _e379 = sky_1;
            vec4 light_1 = vec4(max(_e375, vec3(0.0)), _e379);
            vec4 _e381 = sum_1;
            float _e382 = weight_1;
            sum_1 = (_e381 + (light_1 * _e382));
            float _e385 = total_1;
            float _e386 = weight_1;
            total_1 = (_e385 + _e386);
            if (phone_1) {
                vec4 _e388 = all_1;
                float _e389 = space_1;
                all_1 = (_e388 + (light_1 * _e389));
                float _e392 = all_total_1;
                float _e393 = space_1;
                all_total_1 = (_e392 + _e393);
            }
        }
    }
    float _e401 = total_1;
    if ((_e401 > 1e-5)) {
        vec4 _e404 = sum_1;
        float _e405 = total_1;
        result_1 = (_e404 / vec4(_e405));
    }
    float _e408 = total_1;
    if ((phone_1 && (_e408 < 0.05))) {
        float _e415 = all_total_1;
        if ((_e415 > 1e-5)) {
            vec4 _e418 = all_1;
            float _e419 = all_total_1;
            other_1 = (_e418 / vec4(_e419));
        }
        vec4 _e422 = other_1;
        vec4 _e423 = result_1;
        float _e424 = total_1;
        result_1 = mix(_e422, _e423, smoothstep(0.005, 0.05, _e424));
    }
    vec4 _e430 = number(light_map_1, width_1, 0);
    bool _e433 = lamp_light_flag(_e430.w, 8);
    if (_e433) {
        bool _e440 = inside_grid(((place_1 - grid_1.xyz) * grid_1.w), cells_1);
        local_4 = _e440;
    } else {
        local_4 = false;
    }
    bool known_1 = local_4;
    vec4 _e443 = result_1;
    float _e446 = result_1.w;
    return vec4(_e443.xyz, (known_1 ? _e446 : 1.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
S3_Lit grid_light_buf11_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    vec4 _e7 = bounced_buf10_(light_map_1, place_1, n_1);
    lit_1 = S3_Lit((_e7.xyz * bounce_1), vec3(0.0), _e7.w);
    vec4 _e17 = u5[21];
    float _e23 = u5[21].w;
    vec3 cell_var_1 = floor(((place_1 - _e17.xyz) * _e23));
    vec4 _e28 = u5[22];
    bool _e30 = inside_grid(cell_var_1, _e28.xyz);
    if (!(_e30)) {
        S3_Lit _e32 = lit_1;
        return _e32;
    }
    float _e36 = u5[22].w;
    int width_1 = int(_e36);
    vec4 _e40 = u5[22];
    int _e42 = cell_number(cell_var_1, _e40.xyz);
    vec4 _e43 = number(light_map_1, width_1, _e42);
    float power_1 = mix(8.0, 256.0, ((1.0 - rough_1) * (1.0 - rough_1)));
    int i_end_1 = int(_e43.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e106 = i_1;
            i_1 = (_e106 + 1);
        }
        loop_init_1 = false;
        int _e56 = i_1;
        if ((_e56 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e60 = i_1;
            S3_GridLamp _e66 = grid_lamp_buf2_(light_map_1, width_1, (int(_e43.x) + (_e60 * 2)), place_1, n_1, false, 6);
            if ((_e66.facing <= 0.0)) {
                continue;
            }
            vec3 between_1 = (_e66.way + eye_1);
            vec3 half_1 = (between_1 * (1.0 / sqrt(max(dot(between_1, between_1), 1e-6))));
            vec3 _e81 = lit_1.diffuse;
            lit_1.diffuse = (_e81 + (_e66.light * _e66.facing));
            vec3 _e88 = lit_1.shine;
            lit_1.shine = (_e88 + ((_e66.light * (((_e66.facing * pow(max(dot(n_1, half_1), 0.0), power_1)) * (power_1 + 8.0)) * 0.04)) * _e66.shines));
        }
    }
    S3_Lit _e108 = lit_1;
    return _e108;
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
float room_distance_buf12_(int row_var_1, vec3 place_1) {
    vec4 turn_1 = u5[(row_var_1 + 3)];
    vec4 _e9 = u5[row_var_1];
    vec3 q_1 = (place_1 - _e9.xyz);
    vec4 _e33 = u5[(row_var_1 + 1)];
    return length(max((abs(vec3(((q_1.x * turn_1.x) + (q_1.z * turn_1.y)), q_1.y, ((q_1.z * turn_1.x) - (q_1.x * turn_1.y)))) - _e33.xyz), vec3(0.0)));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
float room_least_buf13_(vec3 place_1) {
    float least_1 = 0.0;
    int i_1 = 0;
    float _e6 = u5[34].x;
    int i_end_1 = min(int(_e6), 12);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e44 = i_1;
            i_1 = (_e44 + 1);
        }
        loop_init_1 = false;
        int _e12 = i_1;
        if ((_e12 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e14 = i_1;
            int row_var_1 = (35 + (_e14 * 4));
            float much_1 = u5[(row_var_1 + 3)].z;
            if ((much_1 > 0.0)) {
                float _e27 = least_1;
                float _e33 = u5[(row_var_1 + 1)].w;
                float _e36 = room_distance_buf12_(row_var_1, place_1);
                least_1 = max(_e27, (much_1 * (1.0 - smoothstep(0.0, max(_e33, 0.001), _e36))));
            }
        }
    }
    float _e46 = least_1;
    return _e46;
}
#endif

#if !(defined(NEMI_OPAQUE_UNLIT))
float room_open_buf14_(vec3 place_1, vec3 n_1) {
    float open_1 = 1.0;
    int i_1 = 0;
    float inside_1 = 0.0;
    float _e7 = u5[34].x;
    int i_end_1 = min(int(_e7), 12);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e82 = i_1;
            i_1 = (_e82 + 1);
        }
        loop_init_1 = false;
        int _e13 = i_1;
        if ((_e13 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e15 = i_1;
            int row_var_1 = (35 + (_e15 * 4));
            float _e25 = u5[(row_var_1 + 1)].w;
            float _e28 = room_distance_buf12_(row_var_1, place_1);
            float w_1 = (1.0 - smoothstep(0.0, max(_e25, 0.001), _e28));
            if ((w_1 <= 0.0)) {
                continue;
            }
            float _e38 = u5[row_var_1].w;
            inside_1 = _e38;
            vec4 door_1 = u5[(row_var_1 + 2)];
            if ((door_1.w > 0.0)) {
                vec3 way_1 = (door_1.xyz - place_1);
                float r_1 = length(way_1);
                float near_1 = (1.0 - smoothstep(0.0, door_1.w, r_1));
                float facing_1 = (0.5 + (0.5 * ((r_1 > 0.0001) ? (dot(n_1, way_1) / max(r_1, 0.0001)) : 1.0)));
                float _e68 = inside_1;
                float _e69 = inside_1;
                inside_1 = (_e68 + ((((1.0 - _e69) * near_1) * near_1) * facing_1));
            }
            float _e76 = open_1;
            float _e77 = inside_1;
            open_1 = min(_e76, mix(1.0, _e77, w_1));
        }
    }
    float _e84 = open_1;
    return _e84;
}
#endif

#if defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
S3_Lit lamp_light_material_light_buf15_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit from_grid_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    float _e7 = room_open_buf14_(place_1, n_1);
    float _e8 = room_least_buf13_(place_1);
    bool _e9 = has_grid_buf3_();
    if (_e9) {
        S3_Lit _e10 = grid_light_buf11_(place_1, n_1, eye_1, rough_1, bounce_1);
        from_grid_1 = _e10;
        float _e14 = from_grid_1.open;
        from_grid_1.open = max((_e14 * _e7), _e8);
        S3_Lit _e17 = from_grid_1;
        return _e17;
    }
    lit_1 = S3_Lit(vec3(0.0), vec3(0.0), max(_e7, _e8));
    float gloss_1 = (1.0 - rough_1);
    float _e30 = u5[0].w;
    if ((_e30 > 0.5)) {
        vec2 _e34 = map_uv_buf9_(place_1.xz);
        vec2 edge_1 = min(_e34, (vec2(1.0) - _e34));
        float _e42 = u5[1].y;
        float fade_1 = (_e42 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0));
        vec4 _e54 = textureLod(light_map_1, vec2(_e34), 0.0);
        lit_1.diffuse = ((_e54.xyz * fade_1) * (0.4 + (0.3 * max(n_1.y, 0.0))));
        float _e68 = u5[4].x;
        if (((_e68 > 0.5) && (gloss_1 > 0.35))) {
            vec3 r_1 = reflect(-(eye_1), n_1);
            vec2 _e88 = map_uv_buf9_((place_1.xz + (r_1.xz * (1.0 + (2.0 * max(r_1.y, 0.0))))));
            vec4 _e90 = textureLod(light_map_1, vec2(_e88), 0.0);
            lit_1.shine = (_e90.xyz * ((fade_1 * (gloss_1 - 0.35)) * 1.6));
        }
    }
    float power_1 = mix(8.0, 256.0, (gloss_1 * gloss_1));
    float _e105 = u5[1].x;
)"
R"(    int i_end_1 = min(int(_e105), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e165 = i_1;
            i_1 = (_e165 + 1);
        }
        loop_init_1 = false;
        int _e111 = i_1;
        if ((_e111 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e113 = i_1;
            S3_Near _e114 = near_lamp_buf1_(_e113, place_1);
            float facing_1 = max(dot(n_1, _e114.way), 0.0);
            vec3 _e121 = lit_1.diffuse;
            int _e123 = i_1;
            vec4 _e127 = u5[(13 + _e123)];
            lit_1.diffuse = (_e121 + (_e127.xyz * ((_e114.fade * (facing_1 - 0.5)) * 0.6)));
            vec3 _e139 = lit_1.shine;
            int _e141 = i_1;
            vec4 _e145 = u5[(13 + _e141)];
            lit_1.shine = (_e139 + (_e145.xyz * (_e114.fade * (((facing_1 * pow(max(dot(n_1, normalize((_e114.way + eye_1))), 0.0), power_1)) * (power_1 + 8.0)) * 0.04))));
        }
    }
    vec3 _e169 = lit_1.diffuse;
    lit_1.diffuse = max(_e169, vec3(0.0));
    S3_Lit _e173 = lit_1;
    return _e173;
}
#endif

#endif
#if !defined(NEMI_NO_LIGHT_GRID)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
S3_Lit lamp_light_material_light_buf15_(highp sampler2D light_map_1, vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, float bounce_1) {
    S3_Lit from_grid_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    S3_Lit lit_1 = S3_Lit(vec3(0.0), vec3(0.0), 0.0);
    int i_1 = 0;
    float _e7 = room_open_buf14_(place_1, n_1);
    float _e8 = room_least_buf13_(place_1);
    bool _e9 = has_grid_buf3_();
    if (_e9) {
        S3_Lit _e10 = grid_light_buf11_(light_map_1, place_1, n_1, eye_1, rough_1, bounce_1);
        from_grid_1 = _e10;
        float _e14 = from_grid_1.open;
        from_grid_1.open = max((_e14 * _e7), _e8);
        S3_Lit _e17 = from_grid_1;
        return _e17;
    }
    lit_1 = S3_Lit(vec3(0.0), vec3(0.0), max(_e7, _e8));
    float gloss_1 = (1.0 - rough_1);
    float _e30 = u5[0].w;
    if ((_e30 > 0.5)) {
        vec2 _e34 = map_uv_buf9_(place_1.xz);
        vec2 edge_1 = min(_e34, (vec2(1.0) - _e34));
        float _e42 = u5[1].y;
        float fade_1 = (_e42 * clamp((min(edge_1.x, edge_1.y) * 7.0), 0.0, 1.0));
        vec4 _e54 = textureLod(light_map_1, vec2(_e34), 0.0);
        lit_1.diffuse = ((_e54.xyz * fade_1) * (0.4 + (0.3 * max(n_1.y, 0.0))));
        float _e68 = u5[4].x;
        if (((_e68 > 0.5) && (gloss_1 > 0.35))) {
            vec3 r_1 = reflect(-(eye_1), n_1);
            vec2 _e88 = map_uv_buf9_((place_1.xz + (r_1.xz * (1.0 + (2.0 * max(r_1.y, 0.0))))));
            vec4 _e90 = textureLod(light_map_1, vec2(_e88), 0.0);
            lit_1.shine = (_e90.xyz * ((fade_1 * (gloss_1 - 0.35)) * 1.6));
        }
    }
    float power_1 = mix(8.0, 256.0, (gloss_1 * gloss_1));
    float _e105 = u5[1].x;
    int i_end_1 = min(int(_e105), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e165 = i_1;
            i_1 = (_e165 + 1);
        }
        loop_init_1 = false;
        int _e111 = i_1;
        if ((_e111 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e113 = i_1;
            S3_Near _e114 = near_lamp_buf1_(_e113, place_1);
            float facing_1 = max(dot(n_1, _e114.way), 0.0);
            vec3 _e121 = lit_1.diffuse;
            int _e123 = i_1;
            vec4 _e127 = u5[(13 + _e123)];
            lit_1.diffuse = (_e121 + (_e127.xyz * ((_e114.fade * (facing_1 - 0.5)) * 0.6)));
            vec3 _e139 = lit_1.shine;
            int _e141 = i_1;
            vec4 _e145 = u5[(13 + _e141)];
            lit_1.shine = (_e139 + (_e145.xyz * (_e114.fade * (((facing_1 * pow(max(dot(n_1, normalize((_e114.way + eye_1))), 0.0), power_1)) * (power_1 + 8.0)) * 0.04))));
        }
    }
    vec3 _e169 = lit_1.diffuse;
    lit_1.diffuse = max(_e169, vec3(0.0));
    S3_Lit _e173 = lit_1;
    return _e173;
}
#endif

#endif
#if defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float spot_light_buf16_(vec3 place_1, highp sampler2DShadow sun_map_spot_1) {
    vec4 _e5 = u7[0];
    vec4 _e10 = u7[1];
    vec4 _e16 = u7[2];
    vec4 _e22 = u7[3];
    vec4 h_1 = ((((_e5 * place_1.x) + (_e10 * place_1.y)) + (_e16 * place_1.z)) + _e22);
    if (!((h_1.w > 0.0))) {
        return 1.0;
    }
    vec3 q_1 = (h_1.xyz / vec3(h_1.w));
    vec4 how_1 = u7[4];
    vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
    vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
    float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
    if ((((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0)) || !(((d_1 >= 0.0) && (d_1 <= 1.0))))) {
        return 1.0;
    }
    float t_1 = (how_1.w * 1.5);
    float _e89 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
    float _e93 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
    float _e98 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
    float _e102 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, t_1)), d_1);
    return (0.25 * (((_e89 + _e93) + _e98) + _e102));
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float spot_light_buf16_(vec3 place_1, highp sampler2D sun_map_spot_1) {
    vec4 _e5 = u7[0];
    vec4 _e10 = u7[1];
    vec4 _e16 = u7[2];
    vec4 _e22 = u7[3];
    vec4 h_1 = ((((_e5 * place_1.x) + (_e10 * place_1.y)) + (_e16 * place_1.z)) + _e22);
    if (!((h_1.w > 0.0))) {
        return 1.0;
    }
    vec3 q_1 = (h_1.xyz / vec3(h_1.w));
    vec4 how_1 = u7[4];
    vec2 at_1 = ((q_1.xy * 0.5) + vec2(0.5));
    vec2 uv_1 = vec2(at_1.x, ((how_1.z > 0.5) ? (1.0 - at_1.y) : at_1.y));
    float d_1 = (((q_1.z * how_1.x) + how_1.y) - 0.0015);
    if ((((((uv_1.x < 0.0) || (uv_1.y < 0.0)) || (uv_1.x > 1.0)) || (uv_1.y > 1.0)) || !(((d_1 >= 0.0) && (d_1 <= 1.0))))) {
        return 1.0;
    }
    float t_1 = (how_1.w * 1.5);
    float _e89 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), -(t_1))), d_1);
    float _e93 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, -(t_1))), d_1);
    float _e98 = sun_compare(sun_map_spot_1, (uv_1 + vec2(-(t_1), t_1)), d_1);
    float _e102 = sun_compare(sun_map_spot_1, (uv_1 + vec2(t_1, t_1)), d_1);
    return (0.25 * (((_e89 + _e93) + _e98) + _e102));
}
#endif

#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
S20_Seen seen_from_buf17_(int side_1, vec3 d_1) {
    bool local_1 = false;
    vec4 lens_1 = u7[(side_1 + 3)];
    vec4 _e11 = u7[(side_1 + 2)];
    float z_1 = dot(_e11.xyz, d_1);
    S20_Seen none_1 = S20_Seen(vec2(0.0), -1.0);
    if (!((lens_1.w < 0.0))) {
        local_1 = !((((((z_1 >= lens_1.x) && (z_1 <= lens_1.y)) && (lens_1.x > 0.0)) && (lens_1.y > lens_1.x)) && (lens_1.z > 0.0)));
    } else {
        local_1 = true;
    }
    bool _e43 = local_1;
    if (_e43) {
        return none_1;
    }
    vec4 _e46 = u7[side_1];
    vec4 _e53 = u7[(side_1 + 1)];
    vec2 uv_1 = (((vec2(dot(_e46.xyz, d_1), dot(_e53.xyz, d_1)) / vec2((z_1 * lens_1.z))) * 0.5) + vec2(0.5));
    float depth_1 = ((lens_1.y / (lens_1.y - lens_1.x)) * (1.0 - (lens_1.x / z_1)));
    bool _e77 = local_pages_is_finite(vec3(uv_1, depth_1));
    if (!(_e77)) {
        return none_1;
    }
    return S20_Seen(uv_1, max(depth_1, 0.0));
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float local_pages_visible_buf18_(int first_1, vec3 place_1, float bias_1, highp sampler2D atlas_1, highp sampler2DArray table_1) {
    bool local_1 = false;
    int side_1 = 0;
    float result_1 = 0.0;
    float weight_1 = 0.0;
    int y_1 = -1;
    int x_1 = 0;
    ivec2 tap_1 = ivec2(0);
    int target_1 = 0;
    float compare_1 = 0.0;
    vec4 lamp_1 = u7[first_1];
    vec4 u_layout_1 = u7[(first_1 + 1)];
    if (!(((lamp_1.w != 1.0) && (lamp_1.w != 2.0)))) {
        bool _e23 = local_pages_is_finite(place_1);
        local_1 = !(_e23);
    } else {
        local_1 = true;
    }
    bool _e26 = local_1;
    if ((_e26 || !(((bias_1 >= 0.0) && (bias_1 <= 0.05))))) {
        return -1.0;
    }
    vec3 delta_1 = (place_1 - lamp_1.xyz);
    bool everywhere_1 = (lamp_1.w == 2.0);
    if (everywhere_1) {
        int _e42 = side_of(delta_1);
        side_1 = _e42;
    }
    int _e43 = side_1;
    if ((_e43 < 0)) {
        return -1.0;
    }
    int _e49 = side_1;
    int from_1 = ((first_1 + 2) + (_e49 * 4));
    S20_Seen _e53 = seen_from_buf17_(from_1, delta_1);
    if ((((((_e53.depth < 0.0) || (_e53.uv.x < 0.0)) || (_e53.uv.y < 0.0)) || (_e53.uv.x > 1.0)) || (_e53.uv.y > 1.0))) {
        return -1.0;
    }
    float radius_1 = length(delta_1);
    vec2 middle_1 = ((_e53.uv * 16384.0) - vec2(0.5));
    ivec2 base_1 = ivec2(ivec2(floor(middle_1)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e226 = y_1;
            y_1 = (_e226 + 1);
        }
        loop_init_1 = false;
        int _e95 = y_1;
        if ((_e95 < 3)) {
        } else {
            break;
        }
        {
            x_1 = -1;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e223 = x_1;
                    x_1 = (_e223 + 1);
                }
                loop_init_2 = false;
                int _e100 = x_1;
                if ((_e100 < 3)) {
                } else {
                    break;
                }
                {
                    int _e102 = x_1;
                    int _e103 = y_1;
                    tap_1 = (base_1 + ivec2(_e102, _e103));
                    ivec2 _e109 = tap_1;
                    vec2 w_1 = max(vec2(0.0), (vec2(2.0) - abs((vec2(vec2(_e109)) - middle_1))));
                    float a_1 = (w_1.x * w_1.y);
                    if ((a_1 <= 0.0)) {
                        continue;
                    }
                    target_1 = from_1;
                    compare_1 = _e53.depth;
                    if (everywhere_1) {
                        ivec2 _e126 = tap_1;
                        vec2 q_1 = (((2.0 * (vec2(vec2(_e126)) + vec2(0.5))) / vec2(16384.0)) - vec2(1.0));
                        vec4 _e144 = u7[(from_1 + 2)];
                        vec4 _e148 = u7[from_1];
                        vec4 _e157 = u7[(from_1 + 1)];
                        vec3 ray_1 = ((_e144.xyz + (_e148.xyz * q_1.x)) + (_e157.xyz * q_1.y));
                        int _e162 = side_of(ray_1);
                        if ((_e162 < 0)) {
                            return -1.0;
                        }
                        target_1 = ((first_1 + 2) + (_e162 * 4));
                        int _e171 = target_1;
                        S20_Seen _e174 = seen_from_buf17_(_e171, (normalize(ray_1) * radius_1));
                        if ((_e174.depth < 0.0)) {
                            return -1.0;
                        }
                        compare_1 = _e174.depth;
                        int _e180 = target_1;
                        if ((_e180 != from_1)) {
                            tap_1 = ivec2(ivec2(clamp((_e174.uv * 16384.0), vec2(0.0), vec2(16383.0))));
                        }
                    }
                    int _e193 = target_1;
                    float _e198 = u7[(_e193 + 3)].w;
                    ivec2 _e200 = tap_1;
                    float _e201 = local_pages_stored(u_layout_1, int(_e198), _e200, atlas_1, table_1);
                    float _e204 = compare_1;
                    float _e207 = compare_1;
                    if (((_e201 < 0.0) || !(((_e204 >= 0.0) && (_e207 <= 1.0))))) {
                        return -1.0;
                    }
                    float _e214 = result_1;
                    float _e215 = compare_1;
                    result_1 = (_e214 + (step((_e215 - bias_1), _e201) * a_1));
                    float _e220 = weight_1;
)"
R"(                    weight_1 = (_e220 + a_1);
                }
            }
        }
    }
    float _e228 = weight_1;
    if ((_e228 > 0.0)) {
        float _e231 = result_1;
        float _e232 = weight_1;
        return (_e231 / _e232);
    }
    return -1.0;
}
#endif

#if defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float open_way_buf19_(int first_1, vec3 place_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    float open_1 = -1.0;
    vec4 how_1 = u7[(first_1 + 3)];
    if ((how_1.y >= 0.5)) {
        return 1.0;
    }
    float _e22 = u7[(first_1 + 4)].w;
    if ((_e22 > 0.0)) {
        float _e28 = local_pages_visible_buf18_((first_1 + 4), place_1, 0.0, atlas_1, table_1);
        open_1 = _e28;
    }
    float _e29 = open_1;
    if ((_e29 >= 0.0)) {
        float _e32 = open_1;
        return _e32;
    }
    if ((how_1.x > 0.5)) {
        float _e36 = spot_light_buf16_(place_1, sun_map_spot_1);
        return _e36;
    }
    return 1.0;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
S10_Lamp lamp_at_buf20_(int i_1, vec3 place_1, vec3 n_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    float fade_1 = 0.0;
    S10_Lamp none_1 = S10_Lamp(vec3(0.0), vec3(0.0), 0.0);
    int first_1 = (6 + (i_1 * 30));
    vec4 from_1 = u7[first_1];
    vec3 delta_1 = (from_1.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if (!(((square_1 > 1e-8) && (square_1 < (from_1.w * from_1.w))))) {
        return none_1;
    }
    vec3 way_1 = (delta_1 / vec3(sqrt(square_1)));
    float facing_1 = max(dot(n_1, way_1), 0.0);
    if ((facing_1 <= 0.0)) {
        return none_1;
    }
    fade_1 = (1.0 - (square_1 / (from_1.w * from_1.w)));
    float _e46 = fade_1;
    float _e47 = fade_1;
    fade_1 = (_e46 * _e47);
    vec4 light_1 = u7[(first_1 + 1)];
    vec4 cone_1 = u7[(first_1 + 2)];
    if ((cone_1.w > -1.5)) {
        float inside_1 = smoothstep(cone_1.w, light_1.w, dot(-(way_1), cone_1.xyz));
        float _e68 = fade_1;
        fade_1 = (_e68 * (inside_1 * inside_1));
    }
    float _e71 = fade_1;
    if ((_e71 <= 0.0)) {
        return none_1;
    }
    float _e75 = fade_1;
    float _e79 = open_way_buf19_(first_1, (place_1 + (n_1 * 0.02)), atlas_1, table_1, sun_map_spot_1);
    return S10_Lamp(way_1, (light_1.xyz * (_e75 * _e79)), facing_1);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
S10_Lobes material_light_buf21_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2DShadow sun_map_spot_1) {
    S10_Lobes lobes_1 = S10_Lobes(vec3(0.0), vec3(0.0));
    int i_1 = 0;
    float gloss_1 = (1.0 - clamp(rough_1, 0.0, 1.0));
    float power_1 = mix(8.0, 256.0, (gloss_1 * gloss_1));
    float _e26 = u7[5].x;
    int i_end_1 = min(int(_e26), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e62 = i_1;
            i_1 = (_e62 + 1);
        }
        loop_init_1 = false;
        int _e32 = i_1;
        if ((_e32 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e34 = i_1;
            S10_Lamp _e35 = lamp_at_buf20_(_e34, place_1, n_1, atlas_1, table_1, sun_map_spot_1);
            if ((_e35.facing <= 0.0)) {
                continue;
            }
            vec3 _e41 = lobes_1.diffuse;
            lobes_1.diffuse = (_e41 + (_e35.light * _e35.facing));
            vec3 _e48 = lobes_1.shine;
            float _e52 = shine_of(n_1, _e35.way, eye_1, power_1);
            lobes_1.shine = (_e48 + (_e35.light * (((_e35.facing * _e52) * (power_1 + 8.0)) * 0.04)));
        }
    }
    S10_Lobes _e64 = lobes_1;
    return _e64;
}
#endif

#endif
#if !defined(NEMI_HW_SHADOW)
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
float open_way_buf19_(int first_1, vec3 place_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    float open_1 = -1.0;
    vec4 how_1 = u7[(first_1 + 3)];
    if ((how_1.y >= 0.5)) {
        return 1.0;
    }
    float _e22 = u7[(first_1 + 4)].w;
    if ((_e22 > 0.0)) {
        float _e28 = local_pages_visible_buf18_((first_1 + 4), place_1, 0.0, atlas_1, table_1);
        open_1 = _e28;
    }
    float _e29 = open_1;
    if ((_e29 >= 0.0)) {
        float _e32 = open_1;
        return _e32;
    }
    if ((how_1.x > 0.5)) {
        float _e36 = spot_light_buf16_(place_1, sun_map_spot_1);
        return _e36;
    }
    return 1.0;
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
S10_Lamp lamp_at_buf20_(int i_1, vec3 place_1, vec3 n_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    float fade_1 = 0.0;
    S10_Lamp none_1 = S10_Lamp(vec3(0.0), vec3(0.0), 0.0);
    int first_1 = (6 + (i_1 * 30));
    vec4 from_1 = u7[first_1];
    vec3 delta_1 = (from_1.xyz - place_1);
    float square_1 = dot(delta_1, delta_1);
    if (!(((square_1 > 1e-8) && (square_1 < (from_1.w * from_1.w))))) {
        return none_1;
    }
    vec3 way_1 = (delta_1 / vec3(sqrt(square_1)));
    float facing_1 = max(dot(n_1, way_1), 0.0);
    if ((facing_1 <= 0.0)) {
        return none_1;
    }
    fade_1 = (1.0 - (square_1 / (from_1.w * from_1.w)));
    float _e46 = fade_1;
    float _e47 = fade_1;
    fade_1 = (_e46 * _e47);
    vec4 light_1 = u7[(first_1 + 1)];
    vec4 cone_1 = u7[(first_1 + 2)];
    if ((cone_1.w > -1.5)) {
        float inside_1 = smoothstep(cone_1.w, light_1.w, dot(-(way_1), cone_1.xyz));
        float _e68 = fade_1;
        fade_1 = (_e68 * (inside_1 * inside_1));
    }
    float _e71 = fade_1;
    if ((_e71 <= 0.0)) {
        return none_1;
    }
    float _e75 = fade_1;
    float _e79 = open_way_buf19_(first_1, (place_1 + (n_1 * 0.02)), atlas_1, table_1, sun_map_spot_1);
    return S10_Lamp(way_1, (light_1.xyz * (_e75 * _e79)), facing_1);
}
#endif

#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
S10_Lobes material_light_buf21_(vec3 place_1, vec3 n_1, vec3 eye_1, float rough_1, highp sampler2D atlas_1, highp sampler2DArray table_1, highp sampler2D sun_map_spot_1) {
    S10_Lobes lobes_1 = S10_Lobes(vec3(0.0), vec3(0.0));
    int i_1 = 0;
    float gloss_1 = (1.0 - clamp(rough_1, 0.0, 1.0));
    float power_1 = mix(8.0, 256.0, (gloss_1 * gloss_1));
    float _e26 = u7[5].x;
    int i_end_1 = min(int(_e26), 8);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e62 = i_1;
            i_1 = (_e62 + 1);
        }
        loop_init_1 = false;
        int _e32 = i_1;
        if ((_e32 < i_end_1)) {
        } else {
            break;
        }
        {
            int _e34 = i_1;
            S10_Lamp _e35 = lamp_at_buf20_(_e34, place_1, n_1, atlas_1, table_1, sun_map_spot_1);
            if ((_e35.facing <= 0.0)) {
                continue;
            }
            vec3 _e41 = lobes_1.diffuse;
            lobes_1.diffuse = (_e41 + (_e35.light * _e35.facing));
            vec3 _e48 = lobes_1.shine;
            float _e52 = shine_of(n_1, _e35.way, eye_1, power_1);
            lobes_1.shine = (_e48 + (_e35.light * (((_e35.facing * _e52) * (power_1 + 8.0)) * 0.04)));
        }
    }
    S10_Lobes _e64 = lobes_1;
    return _e64;
}
#endif

#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
float cloud_shade_buf22_(vec3 place_1) {
    float much_1 = u5[3].x;
    if ((much_1 <= 0.0)) {
        return 1.0;
    }
    vec4 clouds_1 = u5[2];
    vec2 q_1 = ((place_1.xz * clouds_1.z) + clouds_1.xy);
    float v_1 = ((((sin(q_1.x) * sin((q_1.y * 1.31))) + ((0.6 * sin((((q_1.x * 2.13) + (q_1.y * 1.71)) + 1.7))) * sin(((q_1.y * 2.37) - (q_1.x * 0.93))))) * 0.4) + 0.5);
    return (1.0 - (smoothstep((1.0 - clouds_1.w), (1.25 - clouds_1.w), v_1) * much_1));
}
#endif

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3, _vs2fs_location4, _vs2fs_location5, _vs2fs_location6, _vs2fs_location7, _vs2fs_location8, _vs2fs_location9, _vs2fs_location10, _vs2fs_location11, _vs2fs_location12, _vs2fs_location13, _vs2fs_location14, _vs2fs_location15, _vs2fs_location16, _vs2fs_location17, _vs2fs_location18, _vs2fs_location19);
    bool in_front_1 = gl_FrontFacing;
    Drawn drawn_1 = Drawn(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    vec4 tint_1 = vec4(0.0);
    vec4 team_1 = vec4(0.0);
    vec4 draw_1 = vec4(0.0);
    vec4 lod_1 = vec4(0.0);
    int number_var_1 = 0;
    vec4 row_colour_1 = vec4(0.0);
    float metallic_1 = 0.0;
    float rough_1 = 0.0;
    float alpha_1 = 0.0;
    float glowing_edge_1 = 0.0;
    vec2 base_uv_1 = vec2(0.0);
    vec4 picture_1 = vec4(0.0);
    vec4 base_1 = vec4(0.0);
    bool local_1 = false;
    float team_mask_1 = 0.0;
    S5_Painted painted_1 = S5_Painted(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    float iris_1 = -1.0;
    vec3 n_1 = vec3(0.0);
    bool leaves_1 = false;
    float open_1 = 1.0;
    vec3 emission_1 = vec3(0.0);
    float sheet_1 = 0.0;
    float thick_1 = 0.0;
    S6_Inner inner_1 = S6_Inner(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    vec3 inner_colour_1 = vec3(0.0);
    float inner_thick_1 = 1.0;
    vec3 c_1 = vec3(0.0);
    vec4 soft_1 = vec4(0.0, 0.0, 0.0, -1.0);
    float lit_1 = 1.0;
    S3_Lit near_1 = S3_Lit(vec3(0.0), vec3(0.0), 1.0);
    vec3 all_around_1 = vec3(0.0);
    vec3 bounced_var_1 = vec3(0.0);
    float shine_open_1 = 1.0;
    int bake_mode_1 = 0;
    vec3 bake_way_1 = vec3(0.0);
    float bake_weight_1 = 0.0;
    vec3 bake_1 = vec3(0.0);
    bool local_2 = false;
    vec3 shine_1 = vec3(0.0);
    vec3 mirrored_1 = vec3(0.0);
    vec3 env_1 = vec3(0.0);
    vec3 weight_1 = vec3(0.0);
    float masks_1 = 0.0;
    vec3 grazing_1 = vec3(0.0);
    float room_share_1 = 0.0;
    vec2 parts_1 = vec2(0.0);
    vec3 direct_1 = vec3(0.0);
    vec3 passed_1 = vec3(1.0);
    vec3 passes_1 = vec3(1.0);
    bool local_3 = false;
    vec3 other_1 = vec3(0.0);
    float passes_2 = 1.0;
    vec3 points_1 = vec3(0.0);
    vec3 room_1 = vec3(0.0);
    vec3 focus_1 = vec3(0.0);
    float strength_1 = 0.0;
    bool local_4 = false;
    vec3 shown_1 = vec3(0.0);
    View view_1 = u1;
    S9_Material material_1 = u2;
    S14_Frame frame_1 = view_1.frame;
    vec3 place_1 = corner_1.place;
    vec2 uv_1 = corner_1.uv;
    float kind_1 = material_1.uv1_.y;
    bool is_flat_1 = ((kind_1 > 0.5) && (kind_1 < 1.5));
    bool is_skin_1 = ((kind_1 > 1.5) && (kind_1 < 2.5));
    bool is_eye_1 = ((kind_1 > 2.5) && (kind_1 < 3.5));
    bool is_hair_1 = ((kind_1 > 3.5) && (kind_1 < 4.5));
    bool is_cloth_1 = ((kind_1 > 4.5) && (kind_1 < 5.5));
    vec4 optics_1 = material_1.eye;
#if NEMI_SURFACES >= 3
    {
        drawn_1.third = vec4(0.0, 0.0, 0.0, -1.0);
    }
#endif
#if (defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) || defined(NEMI_MESH_STAGE)
    {
#if NEMI_INST > 1
        {
            number_var_1 = corner_1.number;
        }
#endif
        int _e72 = number_var_1;
        vec4 _e75 = u0[_e72].tint;
        tint_1 = _e75;
        int _e77 = number_var_1;
        vec4 _e80 = u0[_e77].team;
        team_1 = _e80;
        int _e82 = number_var_1;
        vec4 _e85 = u0[_e82].draw;
        draw_1 = _e85;
        int _e87 = number_var_1;
        vec4 _e90 = u0[_e87].lod;
        lod_1 = _e90;
    }
#else
    {
        tint_1 = corner_1.tint;
        team_1 = corner_1.team;
        draw_1 = corner_1.draw;
        lod_1 = corner_1.lod;
    }
#endif
    row_colour_1 = material_1.base;
    metallic_1 = material_1.pbr.x;
    rough_1 = material_1.pbr.y;
#if defined(MATERIAL_PALETTE)
    {
        vec4 _e109 = u3[(corner_1.row * 2)];
        row_colour_1 = _e109;
        float _e118 = u3[((corner_1.row * 2) + 1)].x;
        metallic_1 = _e118;
)"
R"(        float _e127 = u3[((corner_1.row * 2) + 1)].y;
        rough_1 = _e127;
    }
#endif
#if STUDIO_DEBUG_VIEW == 2
    {
        drawn_1.shown = vec4(((normalize(corner_1.n) * 0.5) + vec3(0.5)), 1.0);
        Drawn _e139 = drawn_1;
        _fs2p_location0 = _e139.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e139.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e139.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e139.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 3
    {
        drawn_1.shown = vec4(fract(uv_1), 0.0, 1.0);
        Drawn _e146 = drawn_1;
        _fs2p_location0 = _e146.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e146.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e146.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e146.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 4
    {
        drawn_1.shown = vec4(vec3(clamp((length((frame_1.eye.xyz - place_1)) / 100.0), 0.0, 1.0)), 1.0);
        Drawn _e161 = drawn_1;
        _fs2p_location0 = _e161.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e161.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e161.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e161.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 5
    {
        vec4 _e164 = row_colour_1;
        vec4 _e168 = texture(tex1, vec2(uv_1));
        drawn_1.shown = vec4((_e164.xyz * _e168.xyz), 1.0);
        Drawn _e173 = drawn_1;
        _fs2p_location0 = _e173.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e173.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e173.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e173.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 6
    {
        float _e176 = rough_1;
        drawn_1.shown = vec4(vec3(_e176), 1.0);
        Drawn _e180 = drawn_1;
        _fs2p_location0 = _e180.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e180.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e180.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e180.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 7
    {
        float _e183 = metallic_1;
        drawn_1.shown = vec4(vec3(_e183), 1.0);
        Drawn _e187 = drawn_1;
        _fs2p_location0 = _e187.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e187.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e187.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e187.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 8
    {
        drawn_1.shown = vec4(material_1.emissive.xyz, 1.0);
        Drawn _e194 = drawn_1;
        _fs2p_location0 = _e194.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e194.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e194.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e194.fourth;
#endif
        return;
    }
#endif
#if STUDIO_DEBUG_VIEW == 9
    {
        drawn_1.shown = vec4(fract((abs(place_1) * 0.05)), 1.0);
        Drawn _e203 = drawn_1;
        _fs2p_location0 = _e203.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e203.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e203.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e203.fourth;
#endif
        return;
    }
#endif
#if defined(DRAW_CALL_VIEW)
    {
        vec4 _e206 = tint_1;
        vec3 _e208 = encode(_e206.xyz);
        drawn_1.shown = vec4(_e208, 1.0);
        Drawn _e211 = drawn_1;
        _fs2p_location0 = _e211.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e211.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e211.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e211.fourth;
#endif
        return;
    }
#endif
#if defined(LODFADE)
    {
        float _e215 = pattern(corner_1.position.xy);
        float _e217 = lod_1.x;
        float _e220 = lod_1.x;
        float _e223 = lod_1.y;
        if (((_e223 > 0.5) ? (_e215 < _e220) : (_e215 >= _e217))) {
            {
                discard;
            }
        }
    }
#endif
#if STUDIO_DEBUG_VIEW == 10
    {
        vec4 _e239 = tint_1;
        vec3 _e254 = encode((_e239.xyz * (0.3 + (0.7 * abs(dot(normalize(corner_1.n), normalize((frame_1.eye.xyz - place_1))))))));
        drawn_1.shown = vec4(_e254, 1.0);
        Drawn _e257 = drawn_1;
        _fs2p_location0 = _e257.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e257.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e257.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e257.fourth;
#endif
        return;
    }
#endif
#if defined(OUTLINE)
    {
#if defined(ALPHAMASK)
        {
#if defined(VIRTUAL_ALPHA_MASK)
            {
                vec4 _e265 = texture(tex15, vec2(uv_1));
                alpha_1 = _e265.x;
            }
#else
            {
                vec4 _e269 = texture(tex1, vec2(uv_1));
                alpha_1 = _e269.w;
            }
#endif
            float _e271 = alpha_1;
            float _e273 = row_colour_1.w;
            if (((_e271 * _e273) < material_1.misc.x)) {
                {
                    discard;
                }
            }
        }
#endif
        vec4 _e289 = team_1;
        vec3 _e291 = encode(_e289.xyz);
        float _e293 = tint_1.w;
        drawn_1.shown = vec4(_e291, _e293);
        Drawn _e295 = drawn_1;
        _fs2p_location0 = _e295.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e295.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e295.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e295.fourth;
#endif
        return;
    }
#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        bool _e304 = aperture(corner_1.position.xy, place_1, material_1.reveal, material_1.axis);
        if (_e304) {
            {
                discard;
            }
        }
        float _e316 = draw_1.y;
        if ((_e316 > 0.0)) {
            vec3 place_2 = corner_1.own;
            float _e322 = noise((place_2 * 7.0));
            float _e327 = noise((place_2 * 19.0));
            float order_1 = ((_e322 * 0.7) + (_e327 * 0.3));
            float _e332 = draw_1.y;
            if ((order_1 < _e332)) {
                {
                    discard;
                }
            }
            float _e345 = draw_1.y;
            glowing_edge_1 = (1.0 - smoothstep(0.0, 0.06, (order_1 - _e345)));
        }
    }
#endif
    vec3 eye_1 = normalize((frame_1.eye.xyz - place_1));
    base_uv_1 = uv_1;
#if NEMI_Q >= 1
    {
#if !(defined(NEMI_OPAQUE_UNLIT))
        {
            if ((is_eye_1 && (optics_1.z > 0.0))) {
                float index_1 = material_1.uv1_.z;
                vec3 n_2 = normalize(corner_1.n);
                vec4 tangent_1 = corner_1.tangent;
                vec3 t_1 = normalize((tangent_1.xyz - (n_2 * dot(n_2, tangent_1.xyz))));
                vec3 b_1 = (cross(n_2, t_1) * tangent_1.w);
                vec3 ray_1 = refract(-(eye_1), n_2, (1.0 / clamp(index_1, 1.0, 2.0)));
                float r_1 = (length((uv_1 - optics_1.xy)) / optics_1.z);
                float inside_1 = (1.0 - smoothstep(0.8, 1.0, r_1));
                base_uv_1 = (uv_1 + (vec2(dot(ray_1, t_1), dot(ray_1, b_1)) * (((inside_1 * optics_1.w) * (1.25 - (0.5 * min((r_1 * r_1), 1.0)))) / max(0.35, -(dot(ray_1, n_2))))));
            }
        }
#endif
    }
#endif
    vec2 _e417 = base_uv_1;
    vec4 _e418 = texture(tex1, vec2(_e417));
    picture_1 = _e418;
#if defined(NEMI_MODEL_VT)
    {
        vec4 _e423 = u41[0];
        ivec2 modes_1 = ivec2(ivec2(_e423.zw));
#if defined(NEMI_MODEL_VT_LEVELS)
        {
            vec2 _e431 = base_uv_1;
            float _e435 = u41[0].x;
            float _e440 = u41[0].y;
            vec4 _e441 = picture_1;
            vec2 _e442 = base_uv_1;
            vec2 _e443 = dFdx(_e442);
            vec2 _e444 = base_uv_1;
            vec2 _e445 = dFdy(_e444);
            vec4 _e448 = u41[1];
            float _e453 = u41[1].w;
            float _e457 = u41[1].z;
            float _e462 = u41[2].x;
            vec4 _e464 = along_pixel(tex41, tex42, _e431, int(_e435), _e440, _e441, _e443, _e445, _e448.xy, _e453, int(_e457), int(_e462), modes_1);
            picture_1 = _e464;
        }
#else
        {
            vec2 _e468 = base_uv_1;
            float _e472 = u41[0].x;
            float _e477 = u41[0].y;
            vec4 _e478 = picture_1;
            vec4 _e479 = colour_at(tex41, tex42, _e468, int(_e472), _e477, _e478, modes_1);
            picture_1 = _e479;
        }
#endif
    }
#endif
#if defined(VIRTUAL_ALPHA_MASK)
    {
        vec4 _e484 = texture(tex15, vec2(uv_1));
        picture_1.w = _e484.x;
    }
#endif
    vec4 _e486 = row_colour_1;
    vec4 _e487 = picture_1;
    vec3 _e489 = light_of(_e487.xyz);
    vec4 _e490 = picture_1;
    bool _e498 = flag(material_1, 16);
    float _e501 = picture_1.w;
    base_1 = (_e486 * vec4((_e498 ? clamp(_e490.xyz, vec3(0.0), vec3(1.0)) : _e489), _e501));
    bool _e506 = flag(material_1, 2);
    if (!(_e506)) {
        bool _e511 = flag(material_1, 4);
        local_1 = _e511;
    } else {
        local_1 = true;
    }
    bool shades_1 = local_1;
    bool _e515 = flag(material_1, 1);
    if (_e515) {
        vec4 _e516 = base_1;
        base_1 = (_e516 * vec4(corner_1.paint.xyz, (shades_1 ? 1.0 : corner_1.paint.w)));
    }
    int mode_1 = int((material_1.misc.y + 0.5));
    if ((mode_1 == 2)) {
        vec4 _e536 = texture(tex6, vec2(uv_1));
        team_mask_1 = _e536.x;
    }
    vec4 _e538 = base_1;
    float _e540 = picture_1.w;
    float _e544 = row_colour_1.w;
    float _e545 = team_mask_1;
    vec4 _e546 = team_1;
    Ground _e550 = in_team(_e538, _e540, corner_1.paint.w, _e544, _e545, _e546.xyz, mode_1, material_1.misc.z);
    base_1 = vec4(_e550.colour, _e550.alpha);
    vec4 _e554 = base_1;
    painted_1 = S5_Painted(_e554, vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
#if defined(NEMI_GRAPH)
    {
        vec4 clip_1 = (frame_1.view_projection * vec4(place_1, 1.0));
        vec4 _e594 = base_1;
        vec4 _e595 = base_1;
        S5_Painted _e608;
        {
            vec2 sg_uv = uv_1;
            vec3 sg_world = place_1;
            vec3 sg_object = corner_1.own;
            vec3 sg_normal = corner_1.n;
            vec3 sg_view = (frame_1.eye.xyz - place_1);
            vec4 sg_color = corner_1.paint;
            float sg_time = frame_1.eye.w;
            vec2 sg_screen = (((clip_1.xy / vec2(max(abs(clip_1.w), 1e-5))) * 0.5) + vec2(0.5));
            vec4 sg_input = _e594;
            vec4 sg_base = _e595;
            vec4 sg_surface = vec4(0.0);
            vec4 sg_given = vec4(0.0);
            vec4 sg_emission = vec4(0.0);
            vec4 sg_n = vec4(0.0);
            vec4 sg_under = vec4(0.0);
            vec4 sg_depth = vec4(0.0);
/*fragment_graph*/
            S5_Painted painted_1_here_1 = S5_Painted(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
            painted_1_here_1 = S5_Painted(sg_base, sg_surface, sg_given, sg_emission, sg_n, sg_under, sg_depth);
            painted_1_here_1.base = sg_base;
            S5_Painted _e19_here = painted_1_here_1;
            _e608 = _e19_here;
        }
        painted_1 = _e608;
        vec4 _e610 = painted_1.base;
        base_1 = _e610;
    }
#endif
    vec4 _e611 = base_1;
    vec4 _e613 = tint_1;
    float _e617 = base_1.w;
    base_1 = vec4((_e611.xyz * _e613.xyz), _e617);
    vec2 at_1 = ((uv_1 - optics_1.xy) / vec2(max(optics_1.z, 1e-6)));
)"
R"(#if !(defined(NEMI_OPAQUE_UNLIT))
    {
#if NEMI_Q >= 1
        {
            if ((is_eye_1 && (optics_1.z > 0.0))) {
                iris_1 = length(at_1);
                vec4 _e636 = base_1;
                vec3 base_2 = _e636.xyz;
                float wet_1 = material_1.uv1_.w;
                float r_2 = length(at_1);
                float white_1 = smoothstep(1.1, 1.5, r_2);
                float turn_1 = atan(at_1.y, at_1.x);
                float _e656 = noise(vec3((cos(turn_1) * 4.0), (sin(turn_1) * 4.0), (r_2 * 2.2)));
                float _e668 = noise(vec3((cos(turn_1) * 11.0), (sin(turn_1) * 11.0), (r_2 * 5.0)));
                float lines_1 = ((_e656 * 0.65) + (_e668 * 0.35));
                float wide_1 = fwidth(lines_1);
                float vessel_1 = (((1.0 - smoothstep(0.0, (0.018 + wide_1), abs((lines_1 - 0.5)))) * 0.018) / (0.018 + wide_1));
                float much_1 = ((white_1 * smoothstep(1.3, 2.2, r_2)) * clamp(wet_1, 0.3, 1.0));
                float _e713 = base_1.w;
                base_1 = vec4((mix(base_2, (base_2 * vec3(0.86, 0.42, 0.38)), ((vessel_1 * much_1) * 0.6)) * mix(vec3(1.0), vec3(1.0, 0.95, 0.92), white_1)), _e713);
            }
        }
#endif
        if ((is_hair_1 && (material_1.uv1_.z > 1.5))) {
            float _e722 = base_1.w;
            float _e729 = hair_cover(material_1.uv1_.z, uv_1, corner_1.own, corner_1.n, corner_1.tangent.xyz);
            base_1.w = (_e722 * _e729);
        }
#if defined(ALPHAMASK)
        {
            float _e733 = base_1.w;
            if ((_e733 < material_1.misc.x)) {
                {
                    discard;
                }
            }
            base_1.w = 1.0;
        }
#else
        {
            if ((material_1.misc.x < 0.0)) {
                float cut_1 = -(material_1.misc.x);
                float _e757 = base_1.w;
                if ((_e757 >= cut_1)) {
                    {
                        discard;
                    }
                }
                float _e771 = base_1.w;
                base_1.w = smoothstep(0.0, 1.0, (_e771 / cut_1));
            }
        }
#endif
    }
#endif
    vec3 outward_var_1 = normalize(corner_1.n);
    vec3 smooth_n_1 = (in_front_1 ? outward_var_1 : -(outward_var_1));
    n_1 = smooth_n_1;
#if defined(NORMALMAP) && NEMI_Q >= 1
    {
        vec3 _e784 = n_1;
        vec3 _e785 = n_1;
        vec3 t_2 = normalize((corner_1.tangent.xyz - (_e784 * dot(_e785, corner_1.tangent.xyz))));
        vec3 _e792 = n_1;
        vec3 b_2 = (cross(_e792, t_2) * corner_1.tangent.w);
        vec2 x_step_1 = dFdx(uv_1);
        vec2 y_step_1 = dFdy(uv_1);
        vec2 texels_1 = vec2(vec2(ivec2(uvec2(textureSize(tex3, 0).xy))));
        float wide_2 = max(dot((x_step_1 * texels_1), (x_step_1 * texels_1)), dot((y_step_1 * texels_1), (y_step_1 * texels_1)));
        float filter_1 = (1.0 + (3.0 * clamp(((wide_2 - 1.0) / 3.0), 0.0, 1.0)));
        vec4 _e826 = textureGrad(tex3, vec2(uv_1), (x_step_1 * filter_1), (y_step_1 * filter_1));
        vec3 found_1 = ((_e826.xyz * 2.0) - vec3(1.0));
        bool _e843 = flag(material_1, 32);
        float up_1 = (_e843 ? sqrt(max(0.0, (1.0 - dot(found_1.xy, found_1.xy)))) : found_1.z);
        vec3 _e856 = n_1;
        n_1 = normalize((((t_2 * (found_1.x * material_1.pbr.z)) + (b_2 * (found_1.y * material_1.pbr.z))) + (_e856 * up_1)));
    }
#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        if ((((optics_1.z == -2.0) && (optics_1.w == -2.0)) && (optics_1.x > 0.0))) {
#if defined(ALPHAMASK)
            {
                leaves_1 = true;
            }
#endif
            vec4 _e877 = base_1;
            vec3 _e879 = n_1;
            bool _e880 = leaves_1;
            vec3 _e881 = snowed(_e877.xyz, _e879, place_1, optics_1, _e880);
            float _e883 = base_1.w;
            base_1 = vec4(_e881, _e883);
        }
    }
#endif
    emission_1 = material_1.emissive.xyz;
#if NEMI_Q >= 1
    {
        vec4 found_2 = texture(tex2, vec2(uv_1));
        float _e894 = rough_1;
        rough_1 = (_e894 * found_2.y);
        float _e897 = metallic_1;
        metallic_1 = (_e897 * found_2.z);
        vec4 _e902 = texture(tex5, vec2(uv_1));
        vec3 shines_1 = _e902.xyz;
        vec3 _e904 = emission_1;
        vec3 _e905 = light_of(shines_1);
        bool _e910 = flag(material_1, 8);
        emission_1 = (_e904 * (_e910 ? max(shines_1, vec3(0.0)) : _e905));
    }
#endif
#if NEMI_Q >= 2
    {
        vec4 _e916 = texture(tex4, vec2(uv_1));
        open_1 = mix(1.0, _e916.x, material_1.pbr.w);
    }
#endif
    sheet_1 = clamp((floor(material_1.light.w) / 255.0), 0.0, 1.0);
    thick_1 = fract(material_1.light.w);
#if defined(NEMI_SUBSURFACE)
    {
        inner_1 = S6_Inner(material_1.inner, material_1.inner_tint, material_1.inner_depth, material_1.inner_thin, material_1.inner_map);
        vec4 _e960 = inner_1.colour;
        inner_colour_1 = _e960.xyz;
        float _e964 = inner_1.thin.x;
        sheet_1 = clamp((_e964 / 255.0), 0.0, 1.0);
#if NEMI_Q >= 1
        {
            float _e973 = inner_1.map.y;
            if ((_e973 > 0.5)) {
                vec4 _e978 = texture(tex4, vec2(uv_1));
                vec4 _e981 = texture(tex2, vec2(uv_1));
                float _e984 = inner_1.map.y;
                vec4 found_3 = ((_e984 > 1.5) ? _e981 : _e978);
                float _e990 = inner_1.map.z;
                float _e994 = part(found_3, int((_e990 + 0.5)));
                inner_thick_1 = _e994;
            }
        }
#endif
    }
#endif
#if defined(NEMI_GRAPH)
    {
        float _e998 = painted_1.given.x;
        if ((_e998 > 0.5)) {
            float _e1003 = painted_1.surface.x;
            rough_1 = _e1003;
        }
        float _e1006 = painted_1.given.y;
        if ((_e1006 > 0.5)) {
            float _e1011 = painted_1.surface.y;
            metallic_1 = _e1011;
        }
        float _e1014 = painted_1.given.z;
        if ((_e1014 > 0.5)) {
            float _e1019 = painted_1.surface.z;
            open_1 = clamp(_e1019, 0.0, 1.0);
        }
        float _e1025 = painted_1.emission.w;
        if ((_e1025 > 0.5)) {
            vec4 _e1029 = painted_1.emission;
            emission_1 = _e1029.xyz;
        }
        float _e1033 = painted_1.n.w;
        if ((_e1033 > 0.5)) {
            vec4 _e1037 = painted_1.n;
            vec4 _e1040 = painted_1.n;
            n_1 = (_e1037.xyz / vec3(max(length(_e1040.xyz), 1e-5)));
        }
#if defined(NEMI_SUBSURFACE)
        {
            float _e1050 = painted_1.under.w;
            if ((_e1050 > 0.5)) {
                vec4 _e1054 = painted_1.under;
                inner_colour_1 = max(_e1054.xyz, vec3(0.0));
            }
            float _e1061 = painted_1.depth.y;
            if ((_e1061 > 0.5)) {
                float _e1066 = painted_1.depth.x;
                inner_thick_1 = clamp(_e1066, 0.0, 1.0);
            }
            float _e1072 = painted_1.depth.w;
            if ((_e1072 > 0.5)) {
                float _e1077 = painted_1.depth.z;
                sheet_1 = clamp(_e1077, 0.0, 1.0);
            }
        }
#endif
    }
#endif
#if defined(NEMI_SUBSURFACE)
    {
        float _e1084 = inner_1.depth.w;
        float _e1085 = inner_thick_1;
        thick_1 = (_e1084 * clamp(_e1085, 0.0, 1.0));
    }
#endif
#if NEMI_SURFACES >= 1
    {
        if (!(is_flat_1)) {
            vec3 _e1093 = n_1;
            vec2 _e1095 = on_eight(normalize(_e1093));
            float _e1096 = rough_1;
            float _e1104 = metallic_1;
            drawn_1.surface = vec4(_e1095, clamp(((kind_1 > 1.5) ? 1.0 : _e1096), 0.045, 1.0), clamp(_e1104, 0.0, 1.0));
        }
    }
#endif
#if defined(LUMAWEAVE_SURFACE)
    {
        if (is_flat_1) {
            {
                discard;
            }
        }
        vec3 _e1121 = n_1;
        float _e1123 = rough_1;
        drawn_1.shown = vec4(normalize(_e1121), clamp(_e1123, 0.045, 1.0));
        Drawn _e1128 = drawn_1;
        _fs2p_location0 = _e1128.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e1128.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e1128.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e1128.fourth;
#endif
        return;
    }
#endif
#if defined(LUMAWEAVE_MATERIAL)
    {
        if (is_flat_1) {
            {
                discard;
            }
        }
        vec4 _e1141 = base_1;
        float _e1148 = metallic_1;
        drawn_1.shown = vec4(clamp(_e1141.xyz, vec3(0.0), vec3(1.0)), clamp(_e1148, 0.0, 1.0));
        Drawn _e1153 = drawn_1;
        _fs2p_location0 = _e1153.shown;
#if NEMI_SURFACES >= 1
        _fs2p_location1 = _e1153.surface;
#endif
#if NEMI_SURFACES >= 2
        _fs2p_location2 = _e1153.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
        _fs2p_location3 = _e1153.fourth;
#endif
        return;
    }
#endif
    vec4 _e1154 = base_1;
    c_1 = _e1154.xyz;
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        if (is_flat_1) {
            if ((material_1.light.w > 0.5)) {
                vec4 _e1169 = base_1;
                c_1 = (_e1169.xyz * (material_1.uv1_.z + (material_1.uv1_.w * clamp(dot(normalize(corner_1.n), material_1.light.xyz), 0.0, 1.0))));
            }
        } else {
            if (shades_1) {
                float _e1186 = open_1;
                bool _e1192 = flag(material_1, 4);
                open_1 = (_e1186 * ((_e1192 && !(in_front_1)) ? corner_1.paint.x : corner_1.paint.w));
            }
            float _e1197 = iris_1;
            if ((_e1197 > 0.0)) {
                float _e1200 = open_1;
                float _e1201 = iris_1;
                open_1 = (_e1200 * mix(1.0, 0.6, smoothstep(1.4, 2.4, _e1201)));
            }
            float _e1209 = rough_1;
            rough_1 = clamp(_e1209, 0.045, 1.0);
            vec3 _e1213 = n_1;
            vec3 x_turn_1 = dFdx(_e1213);
            vec3 _e1215 = n_1;
            vec3 y_turn_1 = dFdy(_e1215);
            float _e1217 = rough_1;
            float _e1218 = rough_1;
            float _e1220 = rough_1;
            float _e1222 = rough_1;
            rough_1 = sqrt(sqrt(clamp(((((_e1217 * _e1218) * _e1220) * _e1222) + min((0.5 * (dot(x_turn_1, x_turn_1) + dot(y_turn_1, y_turn_1))), 0.18)), 0.0, 1.0)));
            float _e1237 = metallic_1;
            metallic_1 = clamp(_e1237, 0.0, 1.0);
            vec3 way_1 = normalize(frame_1.sun.xyz);
            vec3 _e1244 = n_1;
            float facing_1 = max(dot(_e1244, way_1), 0.0);
            vec3 _e1248 = n_1;
            float behind_1 = max(-(dot(_e1248, way_1)), 0.0);
            vec3 _e1253 = n_1;
            float facing_2 = max(dot(_e1253, eye_1), 0.0001);
            float _e1257 = sheet_1;
            float _e1258 = metallic_1;
            sheet_1 = (_e1257 * (1.0 - _e1258));
#if defined(NEMI_SUBSURFACE)
            {
                float _e1263 = thick_1;
                thick_1 = (_e1263 + 0.0);
            }
#else
            {
                if ((kind_1 > 0.5)) {
                    sheet_1 = 0.0;
                }
            }
#endif
            float _e1270 = sheet_1;
            vec3 shadow_n_1 = (((_e1270 > 0.0) && (dot(smooth_n_1, way_1) < 0.0)) ? -(smooth_n_1) : smooth_n_1);
            bool around_var_1 = ((kind_1 > 1.5) && (kind_1 < 4.5));
            float _e1283 = sheet_1;
            S18_SunPlace _e1286 = sun_place(frame_1, place_1, shadow_n_1, (_e1283 > 0.0));
            float _e1291 = sheet_1;
            float _e1298 = draw_1.x;
            if (((((facing_1 > 0.0) || ((_e1291 * behind_1) > 0.0)) || around_var_1) && (_e1298 > 0.5))) {
                float shade_1 = material_1.emissive.w;
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
                {
                    float _e1310 = sheet_1;
                    float _e1313 = whole_sun_light(frame_1, tex0, tex24, _e1286, place_1, shadow_n_1, corner_1.position.xy, shade_1, (_e1310 > 0.0));
                    lit_1 = _e1313;
                }
#else
                {
)"
R"(                    float _e1318 = sheet_1;
                    float _e1321 = sun_light(frame_1, tex0, _e1286, corner_1.position.xy, shade_1, (_e1318 > 0.0));
                    lit_1 = _e1321;
                }
#endif
#if defined(NEMI_SUN_PAGES)
                {
                    float _e1323 = sheet_1;
                    if (((_e1323 <= 0.0) && (shade_1 <= 0.0))) {
#if defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT)
                        {
                            float _e1331 = lit_1;
                            float _e1337 = page_light(view_1.pages, frame_1, place_1, shadow_n_1, _e1331, tex25, tex26, true, tex27, tex28);
                            lit_1 = _e1337;
                        }
#else
                        {
                            float _e1339 = lit_1;
                            float _e1345 = page_light(view_1.pages, frame_1, place_1, shadow_n_1, _e1339, tex25, tex26, false, tex25, tex26);
                            lit_1 = _e1345;
                        }
#endif
                    }
                }
#endif
                float _e1346 = lit_1;
                float _e1349 = hill_shadow(frame_1, tex10, place_1);
                lit_1 = min(_e1346, _e1349);
            }
            float _e1351 = lit_1;
            float _e1352 = cloud_shade_buf22_(place_1);
            lit_1 = (_e1351 * _e1352);
            vec3 _e1356 = decode(frame_1.sun_colour.xyz);
            vec3 sun_1 = (_e1356 * frame_1.sun.w);
#if defined(NEMI_PAGE_LAMPS)
            {
                vec3 _e1368 = n_1;
                float _e1369 = rough_1;
                S10_Lobes _e1374 = material_light_buf21_(place_1, _e1368, eye_1, _e1369, tex29, tex30, tex31);
                vec3 _e1377 = n_1;
                float _e1378 = room_open_buf14_(place_1, _e1377);
                near_1 = S3_Lit(_e1374.diffuse, _e1374.shine, _e1378);
            }
#else
            {
                vec3 _e1382 = n_1;
                float _e1383 = rough_1;
                float _e1384 = open_1;
                S3_Lit _e1385 = lamp_light_material_light_buf15_(tex9, place_1, _e1382, eye_1, _e1383, _e1384);
                near_1 = _e1385;
            }
#endif
            vec3 _e1388 = decode(frame_1.sky.xyz);
            float _e1390 = near_1.open;
            vec3 above_1 = (_e1388 * _e1390);
            vec3 _e1394 = decode(frame_1.ground.xyz);
            float _e1396 = near_1.open;
            vec3 below_1 = (_e1394 * _e1396);
            float _e1399 = n_1.y;
            all_around_1 = mix(below_1, above_1, ((_e1399 * 0.5) + 0.5));
#if defined(NEMI_MODEL_ENVIRONMENT)
            {
                vec4 _e1410 = u6;
                vec3 _e1411 = n_1;
                vec3 _e1413 = band(tex13, _e1410, _e1411, 4.0);
                float _e1415 = near_1.open;
                all_around_1 = (_e1413 * _e1415);
            }
#endif
#if defined(DYNAMIC_GI)
            {
                vec3 _e1422 = n_1;
                vec3 _e1423 = boxes_light_buf7_(tex43, place_1, _e1422);
                bounced_var_1 = _e1423;
            }
#endif
#if defined(PROBES)
            {
                float _e1432 = u4[0].w;
                if ((_e1432 > 0.5)) {
                    float _e1438 = u4[1].w;
                    float _e1442 = n_1.x;
                    float _e1447 = n_1.y;
                    float _e1452 = n_1.z;
                    vec3 found_4 = (_e1438 * max((((corner_1.around_all + (corner_1.around_x * _e1442)) + (corner_1.around_y * _e1447)) + (corner_1.around_z * _e1452)), vec3(0.0)));
                    float _e1459 = brightness(found_4);
                    vec3 _e1460 = all_around_1;
                    float _e1461 = brightness(_e1460);
                    shine_open_1 = clamp((_e1459 / max(_e1461, 0.0001)), 0.0, 1.0);
                    all_around_1 = found_4;
                }
            }
#endif
#if defined(LIGHTMAP)
            {
                vec4 found_5 = texture(tex7, vec2(corner_1.light_uv));
                float _e1487 = u4[1].w;
                bake_1 = ((found_5.xyz * found_5.w) * _e1487);
                float _e1492 = u4[2].w;
                bake_mode_1 = int((_e1492 + 0.5));
                int _e1496 = bake_mode_1;
                if (!((_e1496 == 2))) {
                    float _e1505 = u4[0].w;
                    local_2 = (_e1505 > 0.5);
                } else {
                    local_2 = true;
                }
                bool _e1509 = local_2;
                if (_e1509) {
                    vec4 more_1 = texture(tex8, vec2(corner_1.light_uv));
                    int _e1514 = bake_mode_1;
                    if ((_e1514 == 2)) {
                        float _e1517 = lit_1;
                        lit_1 = min(_e1517, more_1.x);
                    }
                    float _e1523 = u4[0].w;
                    if ((_e1523 > 0.5)) {
                        vec3 moment_1 = (((more_1.yzw * 255.0) - vec3(128.0)) / vec3(127.0));
                        bake_weight_1 = min(length(moment_1), 1.0);
                        bake_way_1 = (moment_1 / vec3(max(length(moment_1), 0.0001)));
                        vec3 _e1543 = bake_1;
                        vec3 _e1544 = n_1;
                        vec3 _e1545 = bake_way_1;
                        vec3 _e1549 = bake_way_1;
                        float _e1559 = bake_weight_1;
                        bake_1 = (_e1543 * mix(1.0, clamp(((1.0 + dot(_e1544, _e1545)) / max((1.0 + dot(shadow_n_1, _e1549)), 0.25)), 0.0, 2.0), _e1559));
                    }
                }
                vec3 _e1563 = bake_1;
                float _e1564 = brightness(_e1563);
                vec3 _e1565 = all_around_1;
                float _e1566 = brightness(_e1565);
                shine_open_1 = clamp((_e1564 / max(_e1566, 0.0001)), 0.0, 1.0);
                vec3 _e1573 = bake_1;
                all_around_1 = _e1573;
            }
#endif
            vec4 _e1574 = base_1;
            float _e1576 = metallic_1;
            vec3 body_1 = (_e1574.xyz * (1.0 - _e1576));
            float own_shine_1 = (is_skin_1 ? 0.35 : (is_cloth_1 ? 0.45 : (is_hair_1 ? 0.25 : 1.0)));
            vec4 _e1589 = base_1;
            float _e1591 = metallic_1;
            vec3 straight_1 = (is_skin_1 ? vec3(0.028) : (mix(vec3(0.04), _e1589.xyz, _e1591) * own_shine_1));
            vec3 half_1 = normalize((way_1 + eye_1));
            vec3 _e1599 = n_1;
            float to_half_1 = max(dot(_e1599, half_1), 0.0);
            vec3 _e1609 = all_around_1;
            env_1 = _e1609;
            float _e1611 = rough_1;
            weight_1 = ((straight_1 * (1.0 - _e1611)) * 0.5);
#if !(NEMI_Q >= 1)
            {
                float _e1627 = rough_1;
                float _e1628 = rough_1;
                float _e1630 = rough_1;
                float _e1632 = rough_1;
                float e_1 = clamp(((2.0 / (((_e1627 * _e1628) * _e1630) * _e1632)) - 2.0), 1.0, 512.0);
                shine_1 = ((((straight_1 * pow(to_half_1, e_1)) * (e_1 + 8.0)) * 0.125) * facing_1);
                vec3 _e1649 = all_around_1;
                float _e1651 = rough_1;
                mirrored_1 = (((straight_1 * _e1649) * (1.0 - _e1651)) * 0.5);
            }
#endif
#if NEMI_Q >= 1
            {
                float _e1658 = rough_1;
                float _e1659 = rough_1;
                float _e1661 = rough_1;
                float _e1663 = rough_1;
                float a_1 = (((_e1658 * _e1659) * _e1661) * _e1663);
                float d_1 = (((to_half_1 * to_half_1) * (a_1 - 1.0)) + 1.0);
                float _e1671 = rough_1;
                float _e1674 = rough_1;
                float k_1 = (((_e1671 + 1.0) * (_e1674 + 1.0)) * 0.125);
                masks_1 = (0.25 / (((facing_1 * (1.0 - k_1)) + k_1) * ((facing_2 * (1.0 - k_1)) + k_1)));
                grazing_1 = (straight_1 + ((vec3(1.0) - straight_1) * pow((1.0 - max(dot(way_1, half_1), 0.0)), 5.0)));
                float _e1707 = masks_1;
                vec3 _e1709 = grazing_1;
                shine_1 = (((((a_1 / ((3.1415927 * d_1) * d_1)) * _e1707) * _e1709) * facing_1) * 3.1415927);
                float _e1714 = rough_1;
                float _e1715 = rough_1;
                float rough_2 = (is_skin_1 ? max(_e1715, 0.65) : _e1714);
                vec4 r_3 = ((rough_2 * vec4(-1.0, -0.0275, -0.572, 0.022)) + vec4(1.0, 0.0425, 1.04, -0.04));
                float a_2 = ((min((r_3.x * r_3.x), exp2((-9.28 * facing_2))) * r_3.x) + r_3.y);
                parts_1 = ((vec2(-1.04, 1.04) * a_2) + r_3.zw);
                vec3 _e1750 = n_1;
                vec3 r_4 = reflect(-(eye_1), _e1750);
                vec3 _e1761 = all_around_1;
                env_1 = mix(mix(below_1, above_1, clamp(((r_4.y * 0.5) + 0.5), 0.0, 1.0)), _e1761, rough_2);
#if defined(NEMI_MODEL_ENVIRONMENT)
                {
                    float band_var_1 = (clamp(rough_2, 0.0, 1.0) * 3.0);
                    float low_1 = floor(band_var_1);
                    vec4 _e1773 = u6;
                    vec3 _e1774 = band(tex13, _e1773, r_4, low_1);
                    vec4 _e1778 = u6;
                    vec3 _e1783 = band(tex13, _e1778, r_4, min((low_1 + 1.0), 3.0));
                    float _e1787 = near_1.open;
                    env_1 = (mix(_e1774, _e1783, fract(band_var_1)) * _e1787);
                    vec2 _e1791 = parts_1;
                    vec2 _e1792 = sky_picture_thrown_back(tex13, facing_2, rough_2, _e1791);
                    parts_1 = _e1792;
                }
#endif
#if defined(NEMI_REFLECTION_PROBES)
                {
                    S13_Room _e1797 = seen(view_1.rooms, tex44, place_1, r_4, rough_2);
                    room_share_1 = _e1797.share;
                    float _e1799 = room_share_1;
                    if ((_e1799 > 0.0)) {
                        vec3 _e1805 = n_1;
                        S13_Room _e1807 = seen(view_1.rooms, tex44, place_1, _e1805, 1.0);
                        vec3 _e1808 = all_around_1;
                        vec3 _e1810 = near_1.diffuse;
                        float _e1813 = lit_1;
                        vec3 _e1816 = bounced_var_1;
                        vec3 now_1 = (((_e1808 + _e1810) + ((sun_1 * facing_1) * _e1813)) + _e1816);
                        vec3 _e1818 = env_1;
                        float _e1820 = brightness(now_1);
                        float _e1822 = brightness(_e1807.light);
                        float _e1830 = room_share_1;
                        env_1 = mix(_e1818, (_e1797.light * clamp((_e1820 / max(_e1822, 0.0001)), 0.0, 1.0)), _e1830);
                    }
                }
#endif
                float _e1833 = parts_1.x;
                float _e1836 = parts_1.y;
                weight_1 = ((straight_1 * _e1833) + vec3(_e1836));
                vec3 _e1839 = env_1;
                vec3 _e1840 = weight_1;
                mirrored_1 = (_e1839 * _e1840);
            }
#endif
#if defined(LIGHTMAP)
            {
                float _e1843 = bake_weight_1;
                if ((_e1843 > 0.01)) {
                    vec3 _e1846 = bake_way_1;
                    vec3 between_1 = (_e1846 + eye_1);
                    float _e1848 = rough_1;
                    float gloss_1 = (1.0 - _e1848);
                    vec3 _e1851 = n_1;
                    float turn_2 = max((dot(_e1851, between_1) / max(length(between_1), 0.0001)), 0.0);
                    vec3 _e1859 = mirrored_1;
                    vec3 _e1860 = bake_1;
                    float _e1862 = bake_weight_1;
                    vec3 _e1864 = n_1;
                    vec3 _e1865 = bake_way_1;
                    mirrored_1 = (_e1859 + ((straight_1 * _e1860) * (((_e1862 * gloss_1) * max(dot(_e1864, _e1865), 0.0)) * pow(min(turn_2, 1.0), (2.0 + ((126.0 * gloss_1) * gloss_1))))));
                }
            }
#endif
            float _e1882 = lit_1;
            direct_1 = ((sun_1 * facing_1) * _e1882);
#if defined(NEMI_SUBSURFACE)
            {
)"
R"(                S6_Inner _e1889 = inner_1;
                vec3 _e1890 = through(_e1889, way_1, eye_1, facing_2);
                passed_1 = _e1890;
                float _e1893 = inner_1.map.y;
                float _e1898 = inner_1.depth.w;
                if (((_e1893 > 0.5) && (_e1898 == 0.0))) {
                    vec3 _e1902 = passed_1;
                    vec4 _e1904 = inner_1.depth;
                    float _e1907 = inner_thick_1;
                    passed_1 = (_e1902 * exp((-(_e1904.xyz) * clamp(_e1907, 0.0, 1.0))));
                }
            }
#endif
            float _e1914 = sheet_1;
            if ((_e1914 > 0.0)) {
                float _e1917 = sheet_1;
                float _e1921 = sheet_1;
                vec3 _e1923 = passed_1;
                float _e1928 = lit_1;
                direct_1 = ((sun_1 * (vec3(((1.0 - _e1917) * facing_1)) + ((_e1921 * behind_1) * _e1923))) * _e1928);
            }
#if defined(LIGHTMAP)
            {
                int _e1931 = bake_mode_1;
                if ((_e1931 == 3)) {
                    vec3 _e1934 = bake_1;
                    float _e1936 = lit_1;
                    vec3 _e1941 = bake_1;
                    vec4 _e1944 = u4[3];
                    all_around_1 = max((_e1934 - ((sun_1 * facing_1) * (1.0 - _e1936))), min(_e1941, _e1944.xyz));
                    direct_1 = vec3(0.0);
                }
            }
#endif
            vec3 _e1950 = mirrored_1;
            float _e1951 = shine_open_1;
            float _e1952 = room_share_1;
            mirrored_1 = (_e1950 * mix(_e1951, 1.0, _e1952));
#if NEMI_SURFACES == 2
            {
                vec3 _e1957 = mirrored_1;
                float _e1958 = brightness(_e1957);
                vec3 _e1959 = env_1;
                vec3 _e1960 = weight_1;
                float _e1962 = brightness((_e1959 * _e1960));
                float seen_var_1 = clamp((_e1958 / max(_e1962, 1e-6)), 0.0, 1.0);
                vec3 _e1970 = weight_1;
                float _e1972 = open_1;
                drawn_1.third = vec4(((_e1970 * seen_var_1) * _e1972), 1.0);
                vec3 _e1977 = mirrored_1;
                float _e1978 = open_1;
                drawn_1.fourth = vec4((_e1977 * _e1978), 1.0);
            }
#endif
            vec3 _e1982 = all_around_1;
            float _e1983 = open_1;
            vec3 _e1985 = direct_1;
            vec3 _e1988 = shine_1;
            float _e1990 = lit_1;
            vec3 _e1993 = mirrored_1;
            float _e1994 = open_1;
            c_1 = (((body_1 * ((_e1982 * _e1983) + _e1985)) + ((sun_1 * _e1988) * _e1990)) + (_e1993 * _e1994));
#if defined(DYNAMIC_GI)
            {
                vec3 _e1998 = c_1;
                vec3 _e1999 = bounced_var_1;
                float _e2001 = open_1;
                c_1 = (_e1998 + ((body_1 * _e1999) * _e2001));
            }
#endif
#if defined(NEMI_SUBSURFACE)
            {
                float _e2007 = inner_1.colour.w;
                if ((_e2007 > 0.0)) {
                    S6_Inner _e2010 = inner_1;
                    vec3 _e2011 = n_1;
                    float _e2012 = from_behind(_e2010, _e2011, way_1);
                    float _e2016 = thick_1;
                    if ((_e2016 > 0.0)) {
                        passes_1 = vec3(0.0);
                        float _e2024 = draw_1.x;
                        if ((((_e2012 > 0.0) && (_e2024 > 0.5)) && (frame_1.quality.y > 0.5))) {
                            float _e2034 = thick_1;
                            float _e2035 = way_through(frame_1, tex0, place_1, _e2034);
                            if ((_e2035 > 0.0)) {
                                vec4 _e2039 = inner_1.depth;
                                float _e2045 = inner_1.depth.w;
                                passes_1 = exp(((-(_e2039.xyz) * _e2035) / vec3(_e2045)));
                            }
                        }
                    }
                    S6_Inner inner_2 = inner_1;
                    vec3 n_3 = n_1;
                    float lit_2 = lit_1;
                    vec3 passes_3 = passes_1;
                    vec3 left_1 = passed_1;
                    float _e2054 = around_edge(inner_2);
                    float wide_3 = max(((dot(n_3, way_1) + _e2054) / (1.0 + _e2054)), 0.0);
                    vec3 _e2062 = c_1;
                    vec3 _e2063 = inner_colour_1;
                    float _e2081 = open_1;
                    S6_Inner _e2082 = inner_1;
                    bool _e2084 = model_inner_flag(_e2082, 4);
                    c_1 = (_e2062 + ((((body_1 * _e2063) * sun_1) * ((vec3((max((wide_3 - facing_1), 0.0) * lit_2)) + (((_e2012 * inner_2.map.x) * passes_3) * left_1)) * inner_2.colour.w)) * (_e2084 ? _e2081 : 1.0)));
                }
                S6_Inner _e2089 = inner_1;
                bool _e2091 = model_inner_flag(_e2089, 1);
                if (_e2091) {
                    vec3 _e2092 = c_1;
                    S6_Inner _e2093 = inner_1;
                    vec3 _e2095 = n_1;
                    float _e2096 = sheet_1;
                    float _e2097 = thick_1;
                    vec3 _e2100 = inner_colour_1;
                    vec3 _e2101 = from_lamps_buf8_(_e2093, tex9, place_1, _e2095, eye_1, _e2096, (_e2097 * 0.5), _e2100);
                    c_1 = (_e2092 + (body_1 * _e2101));
                }
                float _e2104 = sheet_1;
                if ((_e2104 > 0.0)) {
                    S6_Inner _e2109 = inner_1;
                    bool _e2111 = model_inner_flag(_e2109, 2);
                    local_3 = _e2111;
                } else {
                    local_3 = false;
                }
                bool _e2113 = local_3;
                if (_e2113) {
                    float _e2115 = n_1.y;
                    other_1 = mix(below_1, above_1, ((-(_e2115) * 0.5) + 0.5));
#if defined(NEMI_MODEL_ENVIRONMENT)
                    {
                        vec4 _e2127 = u6;
                        vec3 _e2128 = n_1;
                        vec3 _e2131 = band(tex13, _e2127, -(_e2128), 4.0);
                        float _e2133 = near_1.open;
                        other_1 = (_e2131 * _e2133);
                    }
#endif
#if defined(PROBES)
                    {
                        vec3 _e2136 = all_around_1;
                        other_1 = _e2136;
                    }
#endif
#if defined(LIGHTMAP)
                    {
                        vec3 _e2138 = all_around_1;
                        other_1 = _e2138;
                    }
#endif
                    vec3 _e2139 = other_1;
                    vec3 _e2140 = passed_1;
                    vec3 _e2142 = all_around_1;
                    other_1 = ((_e2139 * _e2140) - _e2142);
#if defined(DYNAMIC_GI)
                    {
                        vec3 _e2145 = other_1;
                        vec3 _e2147 = n_1;
                        vec3 _e2149 = boxes_light_buf7_(tex43, place_1, -(_e2147));
                        vec3 _e2150 = passed_1;
                        vec3 _e2152 = bounced_var_1;
                        other_1 = (_e2145 + ((_e2149 * _e2150) - _e2152));
                    }
#endif
                    vec3 _e2155 = c_1;
                    float _e2156 = sheet_1;
                    vec3 _e2158 = other_1;
                    float _e2160 = open_1;
                    c_1 = (_e2155 + (((body_1 * _e2156) * _e2158) * _e2160));
                }
            }
#endif
#if !(defined(NEMI_SUBSURFACE))
            {
                if (((material_1.uv1_.z > 0.0) && (kind_1 < 0.5))) {
                    float wide_4 = clamp(material_1.uv1_.w, 0.0, 1.0);
                    vec3 _e2177 = n_1;
                    float back_1 = pow(max(dot(-(_e2177), way_1), 0.0), mix(8.0, 2.0, wide_4));
                    float _e2188 = thick_1;
                    if ((_e2188 > 0.0)) {
                        passes_2 = 0.0;
                        float _e2195 = draw_1.x;
                        if ((((back_1 > 0.0) && (_e2195 > 0.5)) && (frame_1.quality.y > 0.5))) {
                            float _e2205 = thick_1;
                            float _e2206 = way_through(frame_1, tex0, place_1, _e2205);
                            if ((_e2206 > 0.0)) {
                                float _e2211 = thick_1;
                                passes_2 = exp(((-3.0 * _e2206) / _e2211));
                            }
                        }
                    }
                    vec3 _e2214 = n_1;
                    float more_2 = (max(((dot(_e2214, way_1) + wide_4) / (1.0 + wide_4)), 0.0) - facing_1);
                    vec3 _e2223 = c_1;
                    float _e2230 = lit_1;
                    float _e2235 = passes_2;
                    float _e2242 = open_1;
                    c_1 = (_e2223 + ((((body_1 * material_1.light.xyz) * sun_1) * (((max(more_2, 0.0) * _e2230) + (((back_1 * wide_4) * 0.5) * _e2235)) * material_1.uv1_.z)) * _e2242));
                }
            }
#endif
#if NEMI_Q >= 1
            {
#if NEMI_HDR
                {
                    float _e2254 = rough_1;
                    if ((((frame_1.view.w > 1.5) && (kind_1 < 0.5)) && (_e2254 < 0.8))) {
                        vec3 _e2259 = n_1;
                        vec3 _e2264 = n_1;
                        vec3 even_1 = normalize(mix(((dot(shadow_n_1, _e2259) < 0.0) ? -(shadow_n_1) : shadow_n_1), _e2264, 0.35));
                        float _e2268 = rough_1;
                        vec3 _e2269 = n_1;
                        float wide_5 = max(_e2268, min((2.0 * length((_e2269 - even_1))), 0.6));
                        vec3 _e2281 = n_1;
                        S15_Hit _e2286 = reflected(frame_1, tex11, tex12, (place_1 + (_e2281 * 0.02)), even_1, eye_1, wide_5, false);
                        vec3 _e2287 = c_1;
                        vec3 _e2289 = weight_1;
                        vec3 _e2291 = mirrored_1;
                        float _e2293 = open_1;
                        float _e2296 = rough_1;
                        c_1 = (_e2287 + ((((_e2286.colour * _e2289) - _e2291) * _e2293) * (_e2286.sure * (1.0 - smoothstep(0.45, 0.8, _e2296)))));
                    }
                }
#endif
            }
#endif
            if ((kind_1 < 1.5)) {
                vec3 _e2307 = c_1;
                vec3 _e2308 = all_around_1;
                float _e2309 = open_1;
                vec4 _e2311 = base_1;
                c_1 = (_e2307 + ((((_e2308 * _e2309) * _e2311.xyz) * pow((1.0 - facing_2), 3.0)) * 0.25));
            }
            vec3 _e2322 = c_1;
            vec3 _e2324 = near_1.diffuse;
            float _e2328 = rough_1;
            float _e2332 = metallic_1;
            vec3 _e2339 = near_1.shine;
            c_1 = (_e2322 + ((body_1 * _e2324) + (((straight_1 + vec3((((0.15 * own_shine_1) * (1.0 - _e2328)) * (1.0 - _e2332)))) * _e2339) * (is_hair_1 ? 0.35 : 1.0))));
            if (is_skin_1) {
#if !(defined(NEMI_SUBSURFACE))
                {
                    float much_2 = clamp(material_1.uv1_.z, 0.0, 1.0);
                    vec3 _e2354 = n_1;
                    float more_3 = (clamp(((dot(_e2354, way_1) + (0.45 * much_2)) / (1.0 + (0.45 * much_2))), 0.0, 1.0) - facing_1);
                    vec3 _e2368 = n_1;
                    float back_2 = pow(max(dot(-(_e2368), way_1), 0.0), 3.0);
                    vec3 _e2375 = c_1;
                    float _e2376 = lit_1;
                    vec4 _e2378 = base_1;
                    vec4 _e2386 = base_1;
                    c_1 = (_e2375 + ((sun_1 * _e2376) * ((((_e2378.xyz * max(more_3, 0.0)) * much_2) * 0.65) + ((((_e2386.xyz * vec3(0.65, 0.19, 0.12)) * back_2) * much_2) * 0.12))));
                }
#endif
#if NEMI_Q >= 1
                {
                    float _e2401 = rough_1;
                    float r_5 = max((_e2401 * 0.55), 0.03);
                    float a_3 = (((r_5 * r_5) * r_5) * r_5);
                    float d_2 = (((to_half_1 * to_half_1) * (a_3 - 1.0)) + 1.0);
)"
R"(                    vec3 _e2415 = c_1;
                    float _e2416 = lit_1;
                    float _e2423 = masks_1;
                    vec3 _e2425 = grazing_1;
                    c_1 = (_e2415 + (((((((sun_1 * _e2416) * (a_3 / ((3.1415927 * d_2) * d_2))) * _e2423) * _e2425) * facing_1) * 3.1415927) * (0.15 + (0.35 * clamp(material_1.uv1_.w, 0.0, 1.0)))));
                }
#else
                {
                    vec3 _e2441 = c_1;
                    vec3 _e2442 = shine_1;
                    float _e2444 = lit_1;
                    c_1 = (_e2441 + ((((sun_1 * _e2442) * _e2444) * clamp(material_1.uv1_.w, 0.0, 1.0)) * 0.12));
                }
#endif
            }
            if (is_eye_1) {
                float wet_2 = clamp(material_1.uv1_.w, 0.0, 1.0);
                float index_2 = clamp(material_1.uv1_.z, 1.0, 2.0);
                float head_on_1 = ((index_2 - 1.0) / (index_2 + 1.0));
                float film_1 = ((head_on_1 * head_on_1) + ((1.0 - (head_on_1 * head_on_1)) * pow((1.0 - clamp(facing_2, 0.0, 1.0)), 5.0)));
                if ((optics_1.z > 0.0)) {
                    float _e2486 = iris_1;
                    float white_2 = smoothstep(0.68, 1.1, _e2486);
                    float wide_6 = max(length(x_turn_1), length(y_turn_1));
                    float _e2496 = rough_1;
                    float power_1 = (1.0 / ((1.0 / ((mix(105.0, 820.0, wet_2) * mix(1.0, 0.18, _e2496)) * mix((1.0 + (0.9 * wet_2)), 0.12, white_2))) + ((wide_6 * wide_6) * 0.25)));
                    float _e2516 = lit_1;
                    points_1 = ((sun_1 * _e2516) * (((pow(to_half_1, power_1) * (power_1 + 8.0)) * 0.125) * facing_1));
                    vec3 _e2528 = n_1;
                    room_1 = mix(below_1, above_1, clamp(((reflect(-(eye_1), _e2528).y * 0.5) + 0.5), 0.0, 1.0));
#if NEMI_Q >= 1
                    {
                        vec3 _e2544 = points_1;
                        vec3 _e2545 = n_1;
                        vec3 _e2546 = lamps_in_eye_buf5_(place_1, _e2545, eye_1, power_1);
                        points_1 = (_e2544 + _e2546);
                        vec3 _e2548 = env_1;
                        vec3 _e2549 = room_1;
                        room_1 = mix(_e2548, _e2549, 0.25);
                        vec3 out_1 = normalize(corner_1.n);
                        float _e2554 = lit_1;
                        S3_Key _e2557 = key_light_buf4_(tex9, place_1, out_1);
                        vec3 _e2559 = gathered((sun_1 * _e2554), way_1, _e2557, at_1, out_1, corner_1.tangent);
                        focus_1 = _e2559;
                    }
#endif
                    vec4 _e2560 = base_1;
                    vec3 _e2562 = all_around_1;
                    float _e2563 = open_1;
                    vec3 _e2565 = direct_1;
                    vec3 _e2568 = near_1.diffuse;
                    vec3 _e2570 = focus_1;
                    vec3 _e2576 = points_1;
                    vec3 _e2584 = room_1;
                    float _e2586 = open_1;
                    c_1 = ((((_e2560.xyz * ((((_e2562 * _e2563) + _e2565) + _e2568) + _e2570)) * (1.0 - film_1)) + ((_e2576 * film_1) * (1.0 - (0.74 * white_2)))) + ((_e2584 * film_1) * _e2586));
                } else {
                    vec3 _e2589 = c_1;
                    float _e2590 = lit_1;
                    float _e2594 = rough_1;
                    c_1 = (_e2589 + ((((sun_1 * _e2590) * vec3((pow(to_half_1, 96.0) * (1.0 - _e2594)))) * (0.15 + (0.68 * wet_2))) * (0.25 + (4.0 * film_1))));
                }
            }
            if (is_hair_1) {
                vec3 strand_1 = normalize(corner_1.tangent.xyz);
                float wide_7 = clamp(material_1.uv1_.w, 0.0, 1.0);
                strength_1 = clamp((material_1.uv1_.z - (2.0 * floor((material_1.uv1_.z * 0.5)))), 0.0, 1.0);
                if ((material_1.uv1_.z > 5.5)) {
                    float _e2637 = strength_1;
                    float _e2639 = picture_1.x;
                    strength_1 = (_e2637 * (0.42 + (0.58 * smoothstep(0.12, 0.62, _e2639))));
                }
                vec3 _e2649 = n_1;
                S3_Key _e2650 = key_light_buf4_(tex9, place_1, _e2649);
                vec3 _e2651 = c_1;
                float _e2652 = lit_1;
                vec3 _e2654 = n_1;
                float _e2655 = hair_light(strand_1, _e2654, way_1);
                vec3 _e2659 = n_1;
                float _e2661 = hair_light(strand_1, _e2659, _e2650.way);
                vec3 _e2662 = n_1;
                c_1 = (_e2651 + (body_1 * (((sun_1 * _e2652) * (_e2655 - facing_1)) + (_e2650.light * (_e2661 - max(dot(_e2662, _e2650.way), 0.0))))));
                vec3 _e2672 = c_1;
                float _e2673 = lit_1;
                vec3 _e2675 = n_1;
                vec4 _e2676 = base_1;
                vec3 _e2678 = hair_shine(strand_1, _e2675, way_1, eye_1, _e2676.xyz, wide_7);
                vec3 _e2681 = n_1;
                vec4 _e2683 = base_1;
                vec3 _e2685 = hair_shine(strand_1, _e2681, _e2650.way, eye_1, _e2683.xyz, wide_7);
                float _e2688 = strength_1;
                c_1 = (_e2672 + ((((sun_1 * _e2673) * _e2678) + (_e2650.light * _e2685)) * _e2688));
                vec3 _e2691 = c_1;
                c_1 = max(_e2691, vec3(0.0));
            }
            if (is_cloth_1) {
                float fuzz_1 = clamp(material_1.uv1_.w, 0.07, 1.0);
                float sharp_1 = (1.0 / (fuzz_1 * fuzz_1));
                float lobe_1 = (((2.0 + sharp_1) * pow(max((1.0 - (to_half_1 * to_half_1)), 0.0078125), (sharp_1 * 0.5))) / 6.2831855);
                float seen_var_2 = (1.0 / ((4.0 * ((facing_1 + facing_2) - (facing_1 * facing_2))) + 0.0001));
                vec4 _e2725 = base_1;
                vec3 sheen_1 = (mix(_e2725.xyz, vec3(1.0), 0.35) * clamp(material_1.uv1_.z, 0.0, 1.0));
                vec3 _e2737 = c_1;
                float _e2738 = lit_1;
                c_1 = (_e2737 + (((sun_1 * _e2738) * sheen_1) * (((lobe_1 * seen_var_2) * facing_1) * 3.1415927)));
                vec3 _e2747 = c_1;
                vec3 _e2748 = all_around_1;
                float _e2749 = open_1;
                c_1 = (_e2747 + ((((_e2748 * _e2749) * sheen_1) * pow((1.0 - clamp(abs(dot(normalize(corner_1.n), eye_1)), 0.0, 1.0)), 4.0)) * 0.25));
            }
            vec3 _e2767 = all_around_1;
            float _e2769 = sheet_1;
            soft_1 = vec4((body_1 * _e2767), _e2769);
        }
    }
#endif
    float _e2772 = lod_1.w;
    uint hit_1 = uint(max((_e2772 - 1.0), 0.0));
    float _e2800 = lod_1.w;
    vec3 flash_1 = ((_e2800 > 0.0) ? (vec3(float(((hit_1 >> 16u) & 255u)), float(((hit_1 >> 8u) & 255u)), float((hit_1 & 255u))) / vec3(255.0)) : vec3(1.0, 0.85, 0.7));
    vec3 _e2804 = c_1;
    vec3 _e2805 = emission_1;
    float _e2806 = night_glow_buf0_();
    float _e2811 = team_1.w;
    float _e2814 = glowing_edge_1;
    vec4 _e2823 = team_1;
    float _e2826 = draw_1.w;
    c_1 = (_e2804 + ((((_e2805 * (1.0 + _e2806)) + (_e2811 * flash_1)) + ((_e2814 * vec3(1.0, 0.45, 0.12)) * 3.0)) + (_e2823.xyz * (_e2826 * _e550.team))));
    float distance_1 = length((frame_1.eye.xyz - place_1));
    vec3 colour_1 = c_1;
    vec3 _e2839 = decode(frame_1.fog.xyz);
    float density_1 = frame_1.fog.w;
    c_1 = mix(colour_1, _e2839, (1.0 - exp((-(distance_1) * density_1))));
#if NEMI_SURFACES >= 3 && NEMI_HDR && defined(NEMI_ORDINARY) && !defined(LIGHTMAP) && !defined(PROBES)
    {
        float _e2860 = soft_1.w;
        float _e2864 = open_1;
        float _e2868 = open_1;
        float _e2873 = base_1.w;
        float _e2875 = tint_1.w;
        if (((((((((kind_1 >= 0.0) && (kind_1 < 0.5)) && (material_1.uv1_.z <= 0.0)) && (_e2860 == 0.0)) && (_e2864 >= 0.0)) && (_e2868 <= 1.0)) && ((_e2873 * _e2875) >= 0.99)) && (frame_1.fog.w >= 0.0))) {
            vec3 _e2887 = c_1;
            bool _e2888 = is_light(_e2887);
            local_4 = _e2888;
        } else {
            local_4 = false;
        }
        bool _e2890 = local_4;
        if (_e2890) {
            vec4 _e2891 = soft_1;
            vec3 arrives_1 = (_e2891.xyz * exp((-(distance_1) * frame_1.fog.w)));
            bool _e2899 = is_light(arrives_1);
            if (_e2899) {
                float _e2901 = open_1;
                drawn_1.third = vec4(arrives_1, _e2901);
            }
        }
        float _e2905 = drawn_1.third.w;
        float _e2909 = lod_1.z;
        float _e2914 = lod_1.z;
        bool known_1 = (((_e2905 >= 0.0) && (_e2909 >= 1.0)) && (_e2914 <= 1048575.0));
#if NEMI_SURFACES == 4 && !defined(MATERIAL_INSTANCE_PALETTE)
        {
            if (known_1) {
                float _e2921 = lod_1.z;
                float _e2923 = lod_1.z;
                float _e2931 = lod_1.z;
                drawn_1.fourth = vec4((_e2921 - (1024.0 * floor((_e2923 / 1024.0)))), floor((_e2931 / 1024.0)), 1.0, 0.0);
            }
        }
#endif
#if NEMI_SURFACES == 5 && !defined(MATERIAL_INSTANCE_PALETTE)
        {
            if (known_1) {
                float _e2941 = lod_1.z;
                drawn_1.fourth = vec4(0.0, 0.0, 0.0, -(_e2941));
#if defined(NEMI_OLD_POSE)
                {
                    float long_1 = length(corner_1.old_n);
                    vec3 far_1 = abs(corner_1.old_place);
                    if ((((((corner_1.old_known == 1.0) && in_front_1) && (long_1 > 1e-8)) && (long_1 < 10000000000.0)) && (max(max(far_1.x, far_1.y), far_1.z) <= 1000000.0))) {
                        vec2 _e2973 = on_eight((corner_1.old_n / vec3(long_1)));
                        vec2 q_1 = floor(((clamp(((_e2973 * 0.5) + vec2(0.5)), vec2(0.0), vec2(1.0)) * 63.0) + vec2(0.5)));
                        float _e2993 = lod_1.z;
                        drawn_1.fourth = vec4(corner_1.old_place, (_e2993 + (4096.0 * (q_1.x + (64.0 * q_1.y)))));
                    }
                }
#endif
            }
        }
#endif
    }
#endif
    vec3 _e3003 = c_1;
    vec3 _e3008 = tone(_e3003, (frame_1.sky.w > 0.5));
    shown_1 = _e3008;
#if !(NEMI_HDR)
    {
        shown_1 = ((frame_1.ground.w > 1.5) ? mix((_e3008 * 12.92), ((1.055 * pow(_e3008, vec3(0.41666666))) - vec3(0.055)), step(vec3(0.0031308), _e3008)) : sqrt(_e3008));
    }
#endif
    vec3 _e3033 = shown_1;
    float _e3035 = base_1.w;
    float _e3037 = tint_1.w;
    drawn_1.shown = vec4(_e3033, (_e3035 * _e3037));
    Drawn _e3040 = drawn_1;
    _fs2p_location0 = _e3040.shown;
#if NEMI_SURFACES >= 1
    _fs2p_location1 = _e3040.surface;
#endif
#if NEMI_SURFACES >= 2
    _fs2p_location2 = _e3040.third;
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
    _fs2p_location3 = _e3040.fourth;
#endif
    return;
}

)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if !defined(NEMI_SUN_PAGES)
#define PLACE_31 27
#else
#define PLACE_31 31
#endif
#if !defined(NEMI_SUN_PAGES)
#define PLACE_30 26
#else
#define PLACE_30 30
#endif
#if !defined(NEMI_SUN_PAGES)
#define PLACE_29 25
#else
#define PLACE_29 29
#endif
#if defined(GPU_INSTANCE_BUFFER)
#define NEMI_STORED device const
#else
#define NEMI_STORED constant
#endif
struct S9_Shape {
    float4 at;
    float3 n;
    float3 t;
};

struct S8_Bones {
    float4 x;
    float4 y;
    float4 z;
};

struct S5_Bent {
    float4 at;
    float3 n;
};

struct S12_Around {
    float3 all_;
    float3 by_x;
    float3 by_y;
    float3 by_z;
};

struct S9_Instance {
    float4x4 model;
    float4 tint;
    float4 team;
    float4 draw;
    float4 clip;
    float4 lod;
};

struct S14_Frame {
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

struct S13_Rooms {
    float4 head;
    float4x4 rows_a;
    float4x4 rows_b;
    float4x4 rows_c;
    float4x4 rows_d;
    float4x4 rows_e;
    float4x4 rows_f;
};

struct S17_Pages {
    float4 right;
    float4 up;
    float4 sun;
    float4 range;
    float4 source;
    float4 layout;
    float4x4 near_levels;
    float4x4 far_levels;
};

struct View {
    S14_Frame frame;
#if defined(NEMI_REFLECTION_PROBES) || defined(NEMI_SUN_PAGES)
    S13_Rooms rooms;
#endif
#if defined(NEMI_SUN_PAGES)
    S17_Pages pages;
#endif
};

struct S9_Material {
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
    float3 place [[user(locn0)]];
    float3 own [[user(locn1)]];
    float3 n [[user(locn2)]];
    float2 uv [[user(locn3)]];
    float4 paint [[user(locn4)]];
    float4 tangent [[user(locn5)]];
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
    float4 tint [[user(locn6), flat]];
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
    float4 team [[user(locn7), flat]];
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
    float4 draw [[user(locn8), flat]];
#endif
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
    float4 lod [[user(locn9), flat]];
#endif
#if defined(NEMI_MESH_STAGE) && NEMI_INST > 1
    int number [[user(locn10)]] [[flat]];
#endif
#if defined(MATERIAL_PALETTE)
    int row [[user(locn11)]] [[flat]];
#endif
#if defined(LIGHTMAP)
    float2 light_uv [[user(locn12)]];
#endif
#if defined(PROBES)
    float3 around_all [[user(locn13)]];
#endif
#if defined(PROBES)
    float3 around_x [[user(locn14)]];
#endif
#if defined(PROBES)
    float3 around_y [[user(locn15)]];
#endif
#if defined(PROBES)
    float3 around_z [[user(locn16)]];
#endif
#if defined(NEMI_OLD_POSE)
    float3 old_place [[user(locn17)]];
#endif
#if defined(NEMI_OLD_POSE)
    float3 old_n [[user(locn18)]];
#endif
#if defined(NEMI_OLD_POSE)
    float old_known [[user(locn19), flat]];
#endif
};

struct S19_Page {
    float2 uv;
    float2 scale;
    int layer;
};

struct Ground {
    float3 colour;
    float team;
    float alpha;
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

struct S18_SunPlace {
    float2 uv;
    float depth;
    bool outside;
    float2 slope;
    float footprint;
};

struct S20_Seen {
    float2 uv;
    float depth;
};

struct S10_Lamp {
    float3 way;
    float3 light;
    float facing;
};

struct S10_Lobes {
    float3 diffuse;
    float3 shine;
};

struct S3_Shadow {
    int offset;
    int side;
    int2 texel;
    int resolution;
    float3 way;
    float3 n;
    float distance_;
    float bias_;
};

struct S3_GridLamp {
    float3 light;
    float3 way;
    float facing;
    float shines;
};

struct S3_Lit {
    float3 diffuse;
    float3 shine;
    float open;
};

struct S3_Near {
    float3 way;
    float fade;
    float distance_;
};

struct S13_Room {
    float3 light;
    float share;
};

struct S6_Inner {
    float4 colour;
    float4 tint;
    float4 depth;
    float4 thin;
    float4 map;
};

struct S15_Place {
    float3 at;
    bool sky;
};

struct S15_Hit {
    float3 colour;
    float sure;
};

struct S3_Key {
    float3 light;
    float3 way;
};

struct Drawn {
    float4 shown [[color(0)]];
#if NEMI_SURFACES >= 1
    float4 surface [[color(1)]];
#endif
#if NEMI_SURFACES >= 2
    float4 third [[color(2)]];
#endif
#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
    float4 fourth [[color(3)]];
#endif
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

inline __attribute__((always_inline)) float3 posed(float3 p, S8_Bones bones) {
    return float3(dot(bones.x, float4(p, 1.0f)), dot(bones.y, float4(p, 1.0f)), dot(bones.z, float4(p, 1.0f)));
}

inline __attribute__((always_inline)) float3 turned(float3 v, S8_Bones bones) {
    return float3(dot(bones.x.xyz, v), dot(bones.y.xyz, v), dot(bones.z.xyz, v));
}

inline __attribute__((always_inline)) S9_Shape moved(S9_Shape shape, S8_Bones bones) {
    return S9_Shape{float4(posed(shape.at.xyz, bones), 1.0f), turned(shape.n, bones), turned(shape.t, bones)};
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

inline __attribute__((always_inline)) S8_Bones bones_of_clip_buf0(float4 joints, float4 weights, constant float4* palette, texture2d<float> clips, float4 when) {
    S8_Bones b = S8_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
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

inline __attribute__((always_inline)) S8_Bones bones_of_buf1(float4 joints, float4 weights, constant float4* rows) {
    S8_Bones b = S8_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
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

inline __attribute__((always_inline)) S9_Shape mixed_buf2(S9_Shape shape, int vertex_, constant float4* rows, texture2d<float> targets) {
    S9_Shape s = shape;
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

inline __attribute__((always_inline)) float4 texel_buf3(constant float4* rows, texture2d<float> probes, int i) {
    int wide = int(rows[3].w);
    return probes.read(uint2(int2(i % wide, i / wide)));
}

inline __attribute__((always_inline)) S12_Around with_probe_buf4(S12_Around sum, constant float4* rows, texture2d<float> probes, int3 cell_var, float share) {
    int3 count = int3(int3(rows[2].xyz));
    int3 c = clamp(cell_var, int3(0), count - 1);
    int i = (c.x + count.x * (c.y + count.y * c.z)) * 3;
    float4 a = texel_buf3(rows, probes, i);
    float4 b = texel_buf3(rows, probes, i + 1);
    float4 d = texel_buf3(rows, probes, i + 2);
    return S12_Around{sum.all_ + a.xyz * share, sum.by_x + float3(a.w, b.x, b.y) * share, sum.by_y + float3(b.z, b.w, d.x) * share, sum.by_z + d.yzw * share};
}

inline __attribute__((always_inline)) S12_Around around_buf5(constant float4* rows, texture2d<float> probes, float3 place) {
    S12_Around sum = S12_Around{float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f)};
    float3 at = clamp((place - rows[0].xyz) * rows[1].xyz, float3(0.0f), rows[2].xyz - 1.0f);
#if NEMI_GIQ >= 2
    {
        float3 low = min(floor(at), max(rows[2].xyz - 2.0f, float3(0.0f)));
        float3 t = at - low;
        for (int k = 0, k_end4 = 8; k < k_end4; k++) {
            int3 o = int3(k & 1, (k >> 1) & 1, (k >> 2) & 1);
            float3 w = mix(1.0f - t, t, float3(float3(o)));
            sum = with_probe_buf4(sum, rows, probes, int3(int3(low)) + o, w.x * w.y * w.z);
        }
    }
#else
    {
        sum = with_probe_buf4(sum, rows, probes, int3(int3(at + 0.5f)), 1.0f);
    }
#endif
    return sum;
}

inline __attribute__((always_inline)) S8_Bones bones_of_buf6(float4 joints, float4 weights, constant float4* rows) {
    S8_Bones b = S8_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
    float4 share = shares(weights);
    for (int k = 0, k_end5 = 4; k < k_end5; k++) {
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

inline __attribute__((always_inline)) S9_Shape mixed_buf7(S9_Shape shape, int vertex_, constant float4* rows, texture2d<float> targets) {
    S9_Shape s = shape;
    float4 info = rows[32];
)"
R"(    int wide = int(rows[33].x);
    for (int k = 0, k_end6 = 64; k < k_end6; k++) {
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

struct model_vertex_in {
    float3 at [[attribute(0)]];
    float3 n [[attribute(1)]];
    float2 uv [[attribute(2)]];
    float4 tangent [[attribute(3)]];
    float4 paint [[attribute(4)]];
#if defined(SKINNED) || defined(BAKED) || defined(LIGHTMAP)
    uchar4 extra [[attribute(5)]];
#endif
#if defined(SKINNED) || defined(BAKED) || defined(MATERIAL_PALETTE)
    float4 weights [[attribute(6)]];
#endif
};

vertex Corner vs_main(model_vertex_in in_ [[stage_in]], uint index_in [[instance_id]], uint vertex__in [[vertex_id]], NEMI_STORED S9_Instance* all_ [[buffer(1)]], constant View& view [[buffer(2)]], constant S9_Material& material [[buffer(3)]]
#if (defined(SKINNED)) || (defined(BAKED) && !defined(SKINNED))
    , constant float4* bones [[buffer(4)]]
#endif
#if (defined(MORPH)) || (defined(PROBES))
    , constant float4* morphs [[buffer(5)]]
#endif
#if defined(NEMI_OLD_POSE)
    , constant float4* old_bones [[buffer(7)]]
#endif
#if (defined(MORPH)) && (defined(NEMI_OLD_POSE))
    , constant float4* old_morphs [[buffer(8)]]
#endif
#if defined(BAKED) && !defined(SKINNED)
    , texture2d<float> clips [[texture(7)]]
#endif
#if (defined(MORPH)) || (defined(PROBES))
    , texture2d<float> targets [[texture(8)]]
#endif
    ) {
    float3 at = in_.at;
    float3 n = in_.n;
    float2 uv = in_.uv;
    float4 tangent = in_.tangent;
    float4 paint = in_.paint;
#if defined(SKINNED) || defined(BAKED) || defined(LIGHTMAP)
    float4 extra = float4(in_.extra);
#else
    float4 extra = float4(0.0);
#endif
#if defined(SKINNED) || defined(BAKED) || defined(MATERIAL_PALETTE)
    float4 weights = in_.weights;
#else
    float4 weights = float4(0.0);
#endif
    int index = int(index_in);
    int vertex_ = int(vertex__in);
    S9_Instance thing = all_[instance_of(index)];
    float4x4 model = thing.model;
    float4 eye = view.frame.eye;
    S9_Shape whole = S9_Shape{float4(at, 1.0f), n, tangent.xyz};
    S9_Shape shape = whole;
#if defined(MORPH)
    {
        shape = mixed_buf7(shape, vertex_, morphs, targets);
    }
#endif
#if defined(SKINNED)
    {
        shape = moved(shape, bones_of_buf6(extra, weights, bones));
    }
#endif
#if defined(BAKED) && !defined(SKINNED)
    {
        shape = moved(shape, bones_of_clip_buf0(extra, weights, bones, clips, thing.clip));
    }
#endif
#if defined(NEMI_VERTEX_GRAPH)
    {
        float4 there = model * shape.at;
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
            float3 sg_view = eye.xyz - there.xyz;
            float4 sg_color = paint;
            float sg_time = eye.w;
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
    float4 place = model * shape.at;
    float3 out = outward(model, shape.n);
#if defined(OUTLINE) && !defined(SELECTION_MASK)
    {
        place = place + float4(normalize(out) * thing.draw.z, 0.0f);
    }
#endif
    int row_var = 0;
#if defined(MATERIAL_PALETTE)
    {
#if defined(MATERIAL_INSTANCE_PALETTE)
        {
            row_var = int(thing.lod.z + 0.5f);
        }
#else
        {
            row_var = int(weights.x * 255.0f + 0.5f);
        }
#endif
    }
#endif
    float4 lod = thing.lod;
#if defined(LODFADE) && (defined(NEMI_VULKAN) || (defined(__METAL_VERSION__) && !defined(GPU_INSTANCE_BUFFER)))
    {
        int tag = 0;
#if NEMI_INST > 1
        {
            tag = select(0, index & 63, index >= 256);
        }
#else
        {
            tag = select(index, index & 63, index >= 256);
        }
#endif
        if ((tag >= 1) && (tag <= 34)) {
            lod = float4(float(tag - select(18, 1, tag < 18)) / 16.0f, select(0.0f, 1.0f, tag < 18), lod.zw);
        }
    }
#endif
    float2 light_uv = float2(0.0f);
#if defined(LIGHTMAP)
    {
        light_uv = (extra.xz + extra.yw * 256.0f) * (1.0f / 65535.0f) * thing.clip.xy + thing.clip.zw;
    }
#endif
    S12_Around around_var = S12_Around{float3(0.0f), float3(0.0f), float3(0.0f), float3(0.0f)};
#if defined(PROBES)
    {
        around_var = around_buf5(morphs, targets, place.xyz);
    }
#endif
    float3 old_place = float3(0.0f);
    float3 old_n = float3(0.0f);
    float old_known = float(0.0f);
#if defined(NEMI_OLD_POSE)
    {
        old_known = old_bones[5].x;
        if (old_known == 1.0f) {
            S9_Shape old = whole;
#if defined(MORPH)
            {
                old = mixed_buf2(old, vertex_, old_morphs, targets);
            }
#endif
#if defined(SKINNED)
            {
                old = moved(old, bones_of_buf1(extra + 2.0f, weights, old_bones));
            }
#endif
#if defined(BAKED) && !defined(SKINNED)
            {
                old = moved(old, bones_of_clip_buf0(extra, weights, bones, clips, old_bones[4]));
            }
#endif
            float4x4 old_model = float4x4(old_bones[0], old_bones[1], old_bones[2], old_bones[3]);
            old_place = (old_model * old.at).xyz;
            old_n = outward(old_model, old.n);
        }
    }
#endif
    return Corner{view.frame.view_projection * place, place.xyz, shape.at.xyz, out, model_cover_turned(uv, material.uv0, material.uv1), paint, float4((model * float4(shape.t, 0.0f)).xyz, tangent.w)
#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
, thing.tint
#endif

#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
, thing.team
#endif

#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
, thing.draw
#endif

#if !(defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) && !defined(NEMI_MESH_STAGE)
, lod
#endif

#if defined(NEMI_MESH_STAGE) && NEMI_INST > 1
, index
#endif

#if defined(MATERIAL_PALETTE)
, row_var
#endif

#if defined(LIGHTMAP)
, light_uv
#endif

#if defined(PROBES)
, around_var.all_
#endif

#if defined(PROBES)
, around_var.by_x
#endif

#if defined(PROBES)
, around_var.by_y
#endif

#if defined(PROBES)
, around_var.by_z
#endif

#if defined(NEMI_OLD_POSE)
, old_place
#endif

#if defined(NEMI_OLD_POSE)
, old_n
#endif

#if defined(NEMI_OLD_POSE)
, old_known
#endif
};
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 encode(float3 c) {
    return sqrt(c);
}

#endif
inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) bool aperture(float2 pixel, float3 place, float4 reveal, float4 axis_var) {
    if (reveal.w <= 0.0f) {
        return false;
    }
    float3 delta = place - reveal.xyz;
    float z = dot(delta, axis_var.xyz);
    float radius = reveal.w * max(0.01f, 1.0f - z * axis_var.w);
    float radial = length(delta - axis_var.xyz * z);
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

inline __attribute__((always_inline)) float2 behind_cornea(float2 uv, float4 optics, float index, float3 n, float4 tangent, float3 eye) {
    float3 t = normalize(tangent.xyz - n * dot(n, tangent.xyz));
    float3 b = cross(n, t) * tangent.w;
    float3 ray = refract(-eye, n, 1.0f / clamp(index, 1.0f, 2.0f));
    float r = length(uv - optics.xy) / optics.z;
    float inside = 1.0f - smoothstep(0.8f, 1.0f, r);
    return uv + float2(dot(ray, t), dot(ray, b)) * (inside * optics.w * (1.25f - 0.5f * min(r * r, 1.0f)) / max(0.35f, -dot(ray, n)));
}

inline __attribute__((always_inline)) bool is_small(float x) {
    return abs(x) <= 100000000.0f;
}

inline __attribute__((always_inline)) bool are_small(float2 v) {
    return is_small(v.x) && is_small(v.y);
}

inline __attribute__((always_inline)) float way_of(float x, int mode) {
    if (mode == 0) {
        return select(0.0f, 1.0f, (x > 0.0f) && (x < 1.0f));
    }
    return select(1.0f, -1.0f, (mode == 2) && (fract(x * 0.5f) >= 0.5f));
}

inline __attribute__((always_inline)) float4 colour_of(texture2d_array<float> atlas, sampler smooth_sampler, S19_Page page, float2 x_step, float2 y_step, float4 other) {
    if (page.layer < 0) {
        return other;
    }
    return atlas.sample(smooth_sampler, page.uv, uint(page.layer), gradient2d(x_step * page.scale, y_step * page.scale));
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

inline __attribute__((always_inline)) S19_Page page_of(texture2d_array<float> atlas, texture2d_array<float> table, float2 uv, int layer, float rim, int2 modes) {
    S19_Page none = S19_Page{float2(0.5f), float2(0.0f), -1};
    int2 tiles = int2(int(table.get_width()), int(table.get_height()));
    if ((((layer < 0) || (layer >= int(table.get_array_size()))) || (tiles.x <= 0)) || (tiles.y <= 0)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(0.99999994f));
    float4 found = table.read(uint2(clamp(int2(int2(at * float2(float2(tiles)))), int2(0), tiles - 1)), uint(layer));
    int4 number_var = int4(int4(floor(found * 255.0f + 0.5f)));
    if (number_var.w < 128) {
        return none;
    }
    int place = number_var.x + 256 * number_var.y;
    int2 texels = int2(int(atlas.get_width()), int(atlas.get_height()));
    if (((place >= int(atlas.get_array_size())) || (texels.x <= 0)) || (texels.y <= 0)) {
        return none;
    }
    float2 across = float2(float2(tiles)) / exp2(float(number_var.z));
    float2 edge = select(0.5f, rim, rim > 0.0f) / float2(float2(texels));
    if ((edge.x >= 0.5f) || (edge.y >= 0.5f)) {
        return none;
    }
)"
R"(    return S19_Page{mix(edge, 1.0f - edge, fract(at * across)), (1.0f - 2.0f * edge) * across, place};
}

inline __attribute__((always_inline)) float4 between_levels(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, float2 x_step, float2 y_step, float level_, int levels, int2 modes) {
    if (((((!are_small(uv)) || (!are_small(x_step))) || (!are_small(y_step))) || (!is_small(rim))) || (!is_small(level_))) {
        return other;
    }
    int all_ = int(table.get_array_size());
    if ((((levels < 1) || (levels > 30)) || (layer < 0)) || (all_ < levels)) {
        return other;
    }
    if ((layer >= all_ / levels) || ((all_ % levels) != 0)) {
        return other;
    }
    float l = clamp(level_, 0.0f, float(levels - 1));
    int fine = int(floor(l));
    int coarse = min(fine + 1, levels - 1);
    float2 way = float2(way_of(uv.x, modes.x), way_of(uv.y, modes.y));
    float4 a = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + fine, rim, modes), x_step * way, y_step * way, other);
    if (coarse == fine) {
        return a;
    }
    float4 b = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + coarse, rim, modes), x_step * way, y_step * way, other);
    return mix(a, b, l - float(fine));
}

inline __attribute__((always_inline)) float4 along_pixel(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, float2 x_step, float2 y_step, float2 texels, float bias_, int levels, int most, int2 modes) {
    if ((((((!are_small(uv)) || (!are_small(x_step))) || (!are_small(y_step))) || (!are_small(texels))) || (!is_small(bias_))) || (!is_small(rim))) {
        return other;
    }
    float2 all_ = max(texels, float2(1.0f));
    float x = length(x_step * all_);
    float y = length(y_step * all_);
    float long_ = max(x, y);
    float short_ = max(1.0f, min(x, y));
    int count = int(min(float(clamp(most, 1, 8)), max(1.0f, ceil(long_ / short_))));
    float part_var = float(count);
    float2 steps = select(y_step, x_step, x >= y);
    float level_ = max(0.0f, log2(max(max(short_, long_ / part_var), 1.0f)) + bias_);
    float4 sum = float4(0.0f);
    for (int i = 0, i_end7 = 8; i < i_end7; i++) {
        if (i >= count) {
            break;
        }
        float2 at = uv + ((float(i) + 0.5f) / part_var - 0.5f) * steps;
        sum = sum + between_levels(atlas, smooth_sampler, table, at, layer, rim, other, select(x_step, x_step / part_var, x >= y), select(y_step / part_var, y_step, x >= y), level_, levels, modes);
    }
    return sum / part_var;
}

inline __attribute__((always_inline)) float4 colour_at(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, int2 modes) {
    S19_Page page = page_of(atlas, table, uv, layer, rim, modes);
    float4 found = atlas.sample(smooth_sampler, page.uv, uint(max(page.layer, 0)));
    return select(other, found, page.layer >= 0);
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float3 light_of(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 light_of(float3 c) {
    return c * (c * (c * 0.30530602f + 0.6821711f) + 0.012522878f);
}

#endif
inline __attribute__((always_inline)) bool flag(S9_Material material, int bit) {
    return ((int(material.misc.w) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float brightness(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) Ground in_team(float4 base, float picture_alpha, float own_alpha, float row_alpha, float mask, float3 team, int mode, float strength) {
    if (mode == 1) {
        return Ground{mix(base.xyz, base.xyz * team, strength), strength, base.w};
    }
    if (mode < 1) {
        return Ground{base.xyz, 0.0f, base.w};
    }
    float shade = min(0.5f + brightness(base.xyz) * 1.5f, 1.0f);
    float much = mask;
    float k = shade;
    float alpha = base.w;
    if (mode == 3) {
        much = 1.0f - picture_alpha;
        k = 1.0f;
        alpha = row_alpha;
    }
    if (mode > 3) {
        much = 1.0f - own_alpha;
        alpha = row_alpha * picture_alpha;
    }
    float w = clamp(much * strength, 0.0f, 1.0f);
    return Ground{mix(base.xyz, team * k, w), w, alpha};
}

inline __attribute__((always_inline)) float3 white_of_eye(float3 base, float2 at, float wet) {
    float r = length(at);
    float white = smoothstep(1.1f, 1.5f, r);
    float turn = atan2(at.y, at.x);
    float lines = noise(float3(cos(turn) * 4.0f, sin(turn) * 4.0f, r * 2.2f)) * 0.65f + noise(float3(cos(turn) * 11.0f, sin(turn) * 11.0f, r * 5.0f)) * 0.35f;
    float wide = fwidth(lines);
    float vessel = (1.0f - smoothstep(0.0f, 0.018f + wide, abs(lines - 0.5f))) * 0.018f / (0.018f + wide);
    float much = white * smoothstep(1.3f, 2.2f, r) * clamp(wet, 0.3f, 1.0f);
    return mix(base, base * float3(0.86f, 0.42f, 0.38f), vessel * much * 0.6f) * mix(float3(1.0f), float3(1.0f, 0.95f, 0.92f), white);
}

inline __attribute__((always_inline)) float chance(float cell_var, float more) {
    return fract(sin(cell_var * 12.9898f + more) * 43758.547f);
}

inline __attribute__((always_inline)) float hair_cover(float mode, float2 uv, float3 own, float3 n, float3 tangent) {
    if (mode > 5.5f) {
        float share = min(1.0f, 0.060625f / max(fwidth(uv.x), 0.0001f));
        return mix(share, 1.0f, smoothstep(0.93f, 0.95f, uv.y));
    }
    if (mode > 3.5f) {
        float across = uv.x * 210.0f;
        float band_var = fract(uv.y * 6.0f);
        float h = chance(floor(across), floor(uv.y * 6.0f) * 4.1f);
        float long_ = 0.35f + 0.5f * fract(h * 7.31f);
        float t = clamp((band_var - 0.08f) / long_, 0.0f, 1.0f);
        float x = fract(across + t * t * (h - 0.5f) * 0.8f) - 0.5f;
        float wide = max(fwidth(across), 0.0001f);
        float half_ = 0.1f * (1.0f - 0.7f * t);
        float strand = 1.0f - smoothstep(half_, half_ + wide, abs(x));
        return mix(strand * step(0.3f, h) * step(band_var, 0.08f + long_) * step(0.08f, band_var), 0.25f, smoothstep(0.5f, 1.5f, wide));
    }
    float3 t = normalize(tangent);
    float3 b = normalize(cross(normalize(n), t) + float3(1e-6f));
    float across = dot(own, b) * 650.0f;
    float cell_var = floor(across);
    float h = chance(cell_var, floor(dot(own, t) * 35.0f + fract(sin(cell_var) * 43.7f) * 3.0f) * 78.233f);
    float wide = max(fwidth(across), 0.0001f);
    float strand = 1.0f - smoothstep(0.35f, 0.35f + wide, abs(fract(across) - 0.5f));
    return mix(strand * step(0.22f, h), 0.3f, smoothstep(0.35f, 1.0f, wide));
}

inline __attribute__((always_inline)) float3 snowed(float3 base, float3 n, float3 place, float4 snow, bool leaves) {
    float green = sqrt(max(base.y, 0.0f));
    float mask = smoothstep(0.04f, 0.69f, n.y + green * 0.62f - 0.23f);
    if (leaves) {
        mask = max(mask, 0.68f * smoothstep(0.045f, 0.27f, green));
    }
    float wind = 0.5f + 0.24f * sin(0.91f * place.x + 0.54f * place.z) + 0.16f * sin(place.z * 2.31f - place.x * 1.6f);
    float crystals = noise(place * 1.73f);
    float deposit = snow.x + 0.29f * (wind - 0.5f) + 0.42f * (crystals - 0.5f);
    float coat = smoothstep(0.02f, 0.81f, deposit) * smoothstep(0.0f, 0.16f, snow.x);
    float3 powder = light_of(clamp(float3(0.754f, 0.848f, 0.926f) * (0.88f + 0.21f * crystals + 0.13f * green), float3(0.0f), float3(1.0f)));
    return mix(base, powder, clamp(mask * coat * snow.y, 0.0f, 1.0f));
}

inline __attribute__((always_inline)) float2 on_eight(float3 v) {
    float3 n = v / max(abs(v.x) + abs(v.y) + abs(v.z), 1e-8f);
    if (n.z >= 0.0f) {
        return n.xy;
    }
    return (1.0f - abs(n.yx)) * float2(select(-1.0f, 1.0f, n.x >= 0.0f), select(-1.0f, 1.0f, n.y >= 0.0f));
}

inline __attribute__((always_inline)) float3 map_place(float4x4 projection, float4 shadow, float3 place) {
    float4 clip = projection * float4(place, 1.0f);
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    return float3(uv.x, select(uv.y, 1.0f - uv.y, shadow.x > 0.5f), p.z * shadow.y + shadow.z);
}

inline __attribute__((always_inline)) bool is_outside(float3 p) {
    return ((((p.x <= 0.0f) || (p.x >= 1.0f)) || (p.y <= 0.0f)) || (p.y >= 1.0f)) || (p.z >= 1.0f);
}

inline __attribute__((always_inline)) float3 first_row(float4x4 m) {
    return float3(m[0].x, m[1].x, m[2].x);
}

inline __attribute__((always_inline)) float3 second_row(float4x4 m) {
    return float3(m[0].y, m[1].y, m[2].y);
}

inline __attribute__((always_inline)) float3 third_row(float4x4 m) {
    return float3(m[0].z, m[1].z, m[2].z);
}

inline __attribute__((always_inline)) float2 plane_slope(S14_Frame frame, float3 n) {
    float3 ax = 0.5f * first_row(frame.sun_projection);
    float3 up = 0.5f * second_row(frame.sun_projection);
    float3 ay = select(up, -up, frame.shadow.x > 0.5f);
    float3 az = frame.shadow.y * third_row(frame.sun_projection);
    float turned_var = dot(n, az);
    if (abs(turned_var) > 1e-8f) {
        return (-float2(dot(n, ax) / max(dot(ax, ax), 1e-12f), dot(n, ay) / max(dot(ay, ay), 1e-12f))) * dot(az, az) / turned_var;
    }
    return float2(0.0f);
}

inline __attribute__((always_inline)) float depth_in_metre(S14_Frame frame) {
    return length(third_row(frame.sun_projection)) * frame.shadow.y;
}

inline __attribute__((always_inline)) float uv_in_metre(S14_Frame frame) {
    return 0.5f * length(first_row(frame.sun_projection));
}

inline __attribute__((always_inline)) S18_SunPlace sun_place(S14_Frame frame, float3 place, float3 n, bool flat) {
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float off = frame.quality.w;
#if defined(SKINNED) || defined(BAKED)
    {
        if (frame.quality.y < 1.5f) {
            off = off * clamp(frame.quality.z / max(frame.shadow.w, 1e-7f) * 0.15f, 1.0f, 4.0f);
        }
    }
#endif
    float3 p = map_place(frame.sun_projection, frame.shadow, place + n * off * (0.35f + back));
    bool outside = is_outside(p);
    S18_SunPlace simple = S18_SunPlace{p.xy, p.z, outside, float2(0.0f), 1.0f};
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return simple;
    }
#endif
    if ((frame.quality.x < 2.0f) || (frame.quality.y < 0.5f)) {
        return simple;
    }
    float2 dx = dfdx(p.xy);
    float2 dy = dfdy(p.xy);
    float zx = dfdx(p.z);
    float zy = dfdy(p.z);
    float det = dx.x * dy.y - dx.y * dy.x;
    float2 slope = select(float2(0.0f), float2(dy.y * zx - dx.y * zy, dx.x * zy - dy.x * zx) / det, abs(det) > 1e-10f);
#if defined(SKINNED) || defined(BAKED)
    {
        if (frame.quality.y < 1.5f) {
            slope = float2(0.0f);
        }
    }
#endif
    if (flat) {
        slope = plane_slope(frame, n);
    }
    float steepest = 2.0f * depth_in_metre(frame) / max(uv_in_metre(frame), 1e-6f);
    float steep = length(slope);
    if (steep > steepest) {
        slope = slope * (steepest / steep);
    }
    return S18_SunPlace{p.xy, p.z, outside, slope, max(length(dx), length(dy))};
}

inline __attribute__((always_inline)) float sun_depth(texture2d<float> sun_map, float2 uv) {
    int2 all_ = int2(int(sun_map.get_width()), int(sun_map.get_height()));
    return sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float compared(texture2d<float> sun_map, float2 uv, float depth) {
)"
R"(    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / all_;
    float2 t = 1.0f / all_;
    return mix(mix(step(depth, sun_depth(sun_map, base)), step(depth, sun_depth(sun_map, base + float2(t.x, 0.0f))), f.x), mix(step(depth, sun_depth(sun_map, base + float2(0.0f, t.y))), step(depth, sun_depth(sun_map, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float sun_compare(texture2d<float> sun_map, float2 uv, float depth) {
    return compared(sun_map, uv, depth);
}

inline __attribute__((always_inline)) float2 disk(int i) {
    int two = i / 2;
    float4 row_var = float4(0.0f);
    if (two < 4) {
        row_var = float4x4(float4(-0.613f, 0.617f, 0.17f, -0.04f), float4(-0.299f, 0.791f, 0.645f, 0.493f), float4(-0.651f, 0.717f, 0.421f, 0.027f), float4(-0.817f, -0.271f, -0.705f, -0.668f))[two];
    } else {
        if (two < 8) {
            row_var = float4x4(float4(0.977f, -0.108f, 0.063f, -0.233f), float4(0.346f, -0.894f, -0.272f, 0.416f), float4(-0.025f, 0.919f, -0.389f, -0.144f), float4(0.733f, -0.627f, 0.282f, 0.512f))[two - 4];
        } else {
            row_var = float4x4(float4(-0.9f, 0.16f, 0.88f, 0.25f), float4(-0.48f, -0.86f, 0.49f, 0.86f), float4(-0.08f, -0.98f, 0.97f, -0.36f), float4(-0.96f, -0.36f, 0.41f, -0.73f))[two - 8];
        }
    }
    return select(row_var.xy, row_var.zw, (i % 2) == 1);
}

inline __attribute__((always_inline)) float2 before_surface(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float2 sums = float2(0.0f);
    for (int i = 0, i_end8 = 4; i < i_end8; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 weight = mix(1.0f - f, f, corner);
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float gap = depth + dot(slope, tap - uv) - sun_depth(sun_map, tap);
        float hidden = smoothstep(0.0f, max(2e-6f, 0.25f * dot(abs(slope), 1.0f / all_)), gap);
        sums = sums + weight.x * weight.y * hidden * float2(max(gap, 0.0f), 1.0f);
    }
    return sums;
}

inline __attribute__((always_inline)) float plane_compare(texture2d<float> sun_map, float2 uv, float depth, float2 slope) {
    float2 all_ = float2(float2(int2(int(sun_map.get_width()), int(sun_map.get_height()))));
    float2 p = uv * all_ - 0.5f;
    float2 f = fract(p);
    float lit = float(0.0f);
    for (int i = 0, i_end9 = 4; i < i_end9; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        float2 tap = (clamp(floor(p) + corner, float2(0.0f), all_ - 1.0f) + 0.5f) / all_;
        float2 weight = mix(1.0f - f, f, corner);
        lit += weight.x * weight.y * step(depth + dot(slope, tap - uv), sun_depth(sun_map, tap));
    }
    return lit;
}

inline __attribute__((always_inline)) float sun_light(S14_Frame frame, texture2d<float> sun_map, S18_SunPlace at, float2 pixel, float soft, bool flat) {
    if ((frame.quality.y < 0.5f) || at.outside) {
        return 1.0f;
    }
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return sun_compare(sun_map, at.uv, at.depth);
    }
#endif
    if (frame.quality.x < 0.9f) {
        return step(at.depth, sun_depth(sun_map, at.uv));
    }
    if (frame.quality.x < 2.0f) {
        return sun_compare(sun_map, at.uv, at.depth);
    }
    float r = frame.quality.z;
    if (frame.quality.x < 5.0f) {
        float few = float(0.0f);
        for (int i = 0, i_end10 = 4; i < i_end10; i++) {
            float2 o = (float2(float(i % 2), float(i / 2)) - 0.5f) * r;
            few += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
        }
        return few * 0.25f;
    }
    float texel_var = frame.shadow.w;
    if (frame.quality.y > 1.5f) {
        bool large = flat && (at.footprint < texel_var);
        float search = min(r, texel_var * 6.0f);
        float2 found = float2(0.0f);
        for (int i = (-1), i_end11 = 16; i < i_end11; i++) {
            float2 o = float2(0.0f);
            if (i >= 0) {
                o = disk(i) * search;
            }
            if (large) {
                found = found + before_surface(sun_map, at.uv + o, at.depth + dot(at.slope, o), at.slope);
            } else {
                float2 tap = at.uv + o;
                if (flat) {
                    tap = clamp((floor(tap / texel_var) + 0.5f) * texel_var, float2(0.5f * texel_var), float2(1.0f - 0.5f * texel_var));
                }
                float gap = at.depth + dot(at.slope, tap - at.uv) - sun_depth(sun_map, tap);
                if (gap > 1e-6f) {
                    found = found + float2(gap, 1.0f);
                }
            }
        }
        if ((found.y == 0.0f) && (soft <= 0.0f)) {
            if (flat) {
                return plane_compare(sun_map, at.uv, at.depth, at.slope);
            }
            return 1.0f;
        }
        float half_shade = found.x / max(found.y, 1.0f) / max(depth_in_metre(frame), 1e-6f) * 0.05f * uv_in_metre(frame);
        r = min(clamp(half_shade, min(r, texel_var * select(0.5f, 1.5f, large)), r), search);
        if (((flat && (!large)) && (soft <= 0.0f)) && (r <= texel_var)) {
            return plane_compare(sun_map, at.uv, at.depth, at.slope);
        }
    }
    if (soft > 0.0f) {
        float inside = clamp(soft, 0.0f, 1.0f) * uv_in_metre(frame);
        r = sqrt(r * r + inside * inside);
    }
    float part_var = fract(frame.quality.x);
    if (part_var <= 0.25f) {
        int count = select(64, 128, frame.quality.x > 16.0f);
        float2 way = float2(1.0f, 0.0f);
        float2 turn = select(float2(0.0874257f, -0.996171f), float2(-0.7373689f, 0.6754903f), count == 128);
        float total = float(0.0f);
        for (int i = 0, i_end12 = count; i < i_end12; i++) {
            float square = 1.0f - sqrt(1.0f - (float(i * (128 / count)) + 0.5f) / 128.0f);
            float2 o = way * sqrt(square) * r;
            total += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
            way = float2(way.x * turn.x - way.y * turn.y, way.x * turn.y + way.y * turn.x);
        }
        return total / float(count);
    }
    float2 turn = float2(1.0f, 0.0f);
    if ((part_var <= 0.6f) && (r >= texel_var * 3.2f)) {
        float angle = 6.2831855f * fract(52.982918f * fract(dot(pixel, float2(0.06711056f, 0.00583715f))) + floor(frame.eye.w * 60.0f) * 0.618034f);
        turn = float2(cos(angle), sin(angle));
    }
    int count = int(frame.quality.x);
    float lit = float(0.0f);
    for (int i = 0, i_end13 = min(count, 24); i < i_end13; i++) {
        float2 p = disk(i);
        float2 o = float2(p.x * turn.x - p.y * turn.y, p.x * turn.y + p.y * turn.x) * r;
        lit += sun_compare(sun_map, at.uv + o, at.depth + dot(at.slope, o));
    }
    return lit / float(count);
}

inline __attribute__((always_inline)) float far_depth(texture2d<float> far_sun_map, int2 all_, float2 uv) {
    return far_sun_map.read(uint2(clamp(int2(int2(floor(uv * float2(float2(all_))))), int2(0), all_ - 1))).x;
}

inline __attribute__((always_inline)) float far_compare(texture2d<float> far_sun_map, int2 all_, float2 uv, float depth) {
    float2 p = uv * float2(float2(all_)) - 0.5f;
    float2 f = fract(p);
    float2 base = (floor(p) + 0.5f) / float2(float2(all_));
    float2 t = 1.0f / float2(float2(all_));
    return mix(mix(step(depth, far_depth(far_sun_map, all_, base)), step(depth, far_depth(far_sun_map, all_, base + float2(t.x, 0.0f))), f.x), mix(step(depth, far_depth(far_sun_map, all_, base + float2(0.0f, t.y))), step(depth, far_depth(far_sun_map, all_, base + t)), f.x), f.y);
}

inline __attribute__((always_inline)) float from_middle(float2 uv) {
    return max(abs(uv.x - 0.5f), abs(uv.y - 0.5f)) * 2.0f;
}

inline __attribute__((always_inline)) float far_sun_light(S14_Frame frame, texture2d<float> far_sun_map, float3 place, float3 n) {
    if (frame.far_sun.x < 0.5f) {
        return 1.0f;
    }
    float back = 1.0f - clamp(dot(n, normalize(frame.sun.xyz)), 0.0f, 1.0f);
    float3 p = map_place(frame.far_sun_projection, frame.shadow, place + n * frame.far_sun.w * (0.35f + back));
    float depth = p.z - frame.far_sun.y;
    if (is_outside(float3(p.xy, depth))) {
        return 1.0f;
    }
    int2 all_ = int2(int(far_sun_map.get_width()), int(far_sun_map.get_height()));
    float lit = float(0.0f);
    for (int i = 0, i_end14 = 8; i < i_end14; i++) {
        lit += far_compare(far_sun_map, all_, p.xy + disk(i) * frame.far_sun.z, depth);
    }
    return mix(lit * 0.125f, 1.0f, smoothstep(0.85f, 1.0f, from_middle(p.xy)));
}

inline __attribute__((always_inline)) float whole_sun_light(S14_Frame frame, texture2d<float> sun_map, texture2d<float> far_sun_map, S18_SunPlace at, float3 place, float3 n, float2 pixel, float soft, bool flat) {
    float near = sun_light(frame, sun_map, at, pixel, soft, flat);
    if (frame.far_sun.x < 0.5f) {
        return near;
    }
    if ((frame.quality.y >= 0.5f) && at.outside) {
        return far_sun_light(frame, far_sun_map, place, n);
    }
    if (frame.quality.y < 0.5f) {
        return near;
    }
    float w = smoothstep(0.9f, 1.0f, from_middle(at.uv));
    if (w > 0.0f) {
        return mix(near, far_sun_light(frame, far_sun_map, place, n), w);
    }
    return near;
}

inline __attribute__((always_inline)) bool is_finite(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) bool are_finite(float4 v) {
    return ((is_finite(v.x) && is_finite(v.y)) && is_finite(v.z)) && is_finite(v.w);
}

inline __attribute__((always_inline)) float3 as_light(S17_Pages pages, float3 place) {
    return float3(dot(pages.right.xyz, place), dot(pages.up.xyz, place), dot(pages.sun.xyz, place));
}

inline __attribute__((always_inline)) float largest_texel(float distance_) {
    if (distance_ <= 50.0f) {
        return 0.02f;
    }
    if (distance_ <= 400.0f) {
        return 0.02f + (distance_ - 50.0f) * (0.04f / 350.0f);
    }
    return 0.06f * (distance_ / 400.0f);
}

inline __attribute__((always_inline)) float4 level_of(S17_Pages pages, int i) {
    if (i < 4) {
        return pages.near_levels[i];
    }
    return pages.far_levels[i - 4];
}

inline __attribute__((always_inline)) bool is_inside(float2 p, float edge) {
    return (((p.x >= edge) && (p.y >= edge)) && (p.x < 128.0f - edge)) && (p.y < 128.0f - edge);
}

inline __attribute__((always_inline)) int choose_level(S17_Pages pages, float2 q, float distance_, float footprint) {
    if (((!are_finite(float4(q, distance_, footprint))) || (distance_ < 0.0f)) || (footprint < 0.0f)) {
        return -1;
    }
    float wanted = min(footprint, largest_texel(distance_));
    int first = -1;
    int best = -1;
    for (int i = 0, i_end15 = 8; i < i_end15; i++) {
        float4 l = level_of(pages, i);
        if (is_inside(floor(q / l.z) - l.xy, 1.0f)) {
            if (first < 0) {
                first = i;
            }
            if (l.w <= wanted) {
                best = i;
            }
        }
    }
    return select(best, first, best < 0);
}

inline __attribute__((always_inline)) float2 surface_slope(S17_Pages pages, float3 n) {
    float range = pages.range.y - pages.range.x;
    float facing = dot(n, pages.sun.xyz);
    if ((abs(facing) < 1e-7f) || (range <= 0.0f)) {
        return float2(0.0f);
    }
    float2 slope = float2(dot(n, pages.right.xyz), dot(n, pages.up.xyz)) / facing / range;
    float steep = length(slope);
    if (!is_finite(steep)) {
        return float2(0.0f);
    }
    return slope * min(1.0f, 2.0f / range / max(steep, 1e-12f));
}

inline __attribute__((always_inline)) int page_place(S17_Pages pages, int2 page, int level_, texture2d_array<float> table) {
    float4 l = level_of(pages, level_);
    if (!is_inside(float2(float2(page)) - l.xy, 0.0f)) {
)"
R"(        return -1;
    }
    int4 entry = int4(int4(floor(table.read(uint2(int2(page.x & 127, page.y & 127)), uint(level_)) * 255.0f + 0.5f)));
    int place = entry.x + 256 * entry.y;
    if (((entry.w < 128) || (entry.z != 0)) || (place >= int(pages.layout.z))) {
        return -1;
    }
    return place;
}

inline __attribute__((always_inline)) float stored(S17_Pages pages, int2 texel_var, int place, texture2d<float> picture) {
    int columns = int(pages.layout.x);
    int rows = int(pages.layout.y);
    if ((columns < 1) || (rows < 1)) {
        return -1.0f;
    }
    int row_var = place / columns;
    int y = select((rows - 1 - row_var) * 128 + texel_var.y, row_var * 128 + 127 - texel_var.y, pages.layout.w > 0.5f);
    float z = picture.read(uint2(int2((place % columns) * 128 + texel_var.x, y))).x;
    return select(-1.0f, z, (z >= 0.0f) && (z <= 1.0f));
}

inline __attribute__((always_inline)) float filtered(S17_Pages pages, float2 q, float depth, float2 slope, int level_, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
    if (((pages.source.w == 1.0f) != (split)) || (pages.source.w != floor(pages.source.w))) {
        return -1.0f;
    }
    float4 l = level_of(pages, level_);
    if ((!is_inside(floor(q / l.z) - l.xy, 1.0f)) || (!((depth >= 0.0f) && (depth <= 1.0f)))) {
        return -1.0f;
    }
    float2 middle = q / l.w - 0.5f;
    if (!((abs(middle.x) <= 4194300.0f) && (abs(middle.y) <= 4194300.0f))) {
        return -1.0f;
    }
    int2 base = int2(int2(floor(middle)));
    int2 first = base - 1;
    int2 page = int2(int2(floor(float2(float2(first)) / 128.0f)));
    int2 start = first - page * 128;
    int places[4];
    for (int i_16 = 0; i_16 < 4; i_16++) { places[i_16] = -2; }
    int moving_places[4];
    for (int i_17 = 0; i_17 < 4; i_17++) { moving_places[i_17] = -2; }
    float sum = float(0.0f);
    float all_ = float(0.0f);
    for (int i = 0, i_end18 = 16; i < i_end18; i++) {
        int2 by = int2(i % 4, i / 4);
        float2 off = float2(float2(base + by - 1)) - middle;
        float2 w = max(float2(0.0f), 2.0f - abs(off));
        float a = w.x * w.y;
        if (a <= 0.0001f) {
            continue;
        }
        int2 at = start + by;
        int2 next = at / 128;
        int key = next.x + 2 * next.y;
        if (places[key] == (-2)) {
            places[key] = page_place(pages, page + next, level_, table);
            if (places[key] < 0) {
                return -1.0f;
            }
        }
        float z = stored(pages, at - next * 128, places[key], picture);
        if (z < 0.0f) {
            return -1.0f;
        }
        if (split) {
            if (moving_places[key] == (-2)) {
                moving_places[key] = page_place(pages, page + next, level_, moving_table);
                if (moving_places[key] < 0) {
                    return -1.0f;
                }
            }
            float other = stored(pages, at - next * 128, moving_places[key], moving);
            if (other < 0.0f) {
                return -1.0f;
            }
            z = min(z, other);
        }
        sum += step(depth + dot(slope, off * l.w), z) * a;
        all_ += a;
    }
    return select(-1.0f, sum / max(all_, 0.0001f), all_ > 0.0f);
}

inline __attribute__((always_inline)) float visible(S17_Pages pages, float3 place, float3 n, float distance_, float footprint, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
    float long_ = length(n);
    float range = pages.range.y - pages.range.x;
    if ((((pages.range.w < 0.5f) || (!are_finite(float4(place, footprint)))) || (!is_finite(long_))) || (!((long_ > 1e-7f) && (range > 0.0f)))) {
        return -1.0f;
    }
    float3 normal = n / long_;
    float3 q = as_light(pages, place);
    if ((q.z < pages.range.x) || (q.z > pages.range.y)) {
        return -1.0f;
    }
    int level_ = choose_level(pages, q.xy, distance_, footprint);
    if (level_ < 0) {
        return -1.0f;
    }
    float2 slope = surface_slope(pages, normal);
    float back = 1.0f - clamp(dot(normal, pages.sun.xyz), 0.0f, 1.0f);
    for (int i = level_, i_end19 = min(level_ + 3, 8); i < i_end19; i++) {
        float texel_var = level_of(pages, i).w;
        float3 p = as_light(pages, place + normal * (texel_var * pages.range.z * (0.35f + back)));
        float lit = filtered(pages, p.xy, (pages.range.y - p.z) / range - 0.25f * texel_var / range, slope, i, picture, table, split, moving, moving_table);
        if (lit >= 0.0f) {
            return lit;
        }
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float4 from_screen(S17_Pages pages, float4x4 from_clip, float2 uv, float depth) {
    return from_clip * float4(uv * 2.0f - 1.0f, select(2.0f * depth - 1.0f, depth, pages.source.z > 0.5f), 1.0f);
}

inline __attribute__((always_inline)) float pixel_size(S17_Pages pages, S14_Frame frame, float3 place) {
    if ((pages.source.x < 1.0f) || (pages.source.y < 1.0f)) {
        return -1.0f;
    }
    float4 clip = frame.view_projection * float4(place, 1.0f);
    if ((!are_finite(clip)) || (clip.w <= 1e-8f)) {
        return -1.0f;
    }
    float3 p = clip.xyz / clip.w;
    float2 uv = p.xy * 0.5f + 0.5f;
    float depth = select(p.z * 0.5f + 0.5f, p.z, pages.source.z > 0.5f);
    if (!((depth >= 0.0f) && (depth < 1.0f))) {
        return -1.0f;
    }
    float4 h = from_screen(pages, frame.from_clip, uv, depth);
    float4 hx = from_screen(pages, frame.from_clip, uv + float2(1.0f / pages.source.x, 0.0f), depth);
    float4 hy = from_screen(pages, frame.from_clip, uv + float2(0.0f, 1.0f / pages.source.y), depth);
    if ((((!are_finite(h)) || (!are_finite(hx))) || (!are_finite(hy))) || (min(min(h.w, hx.w), hy.w) <= 1e-8f)) {
        return -1.0f;
    }
    float2 q = as_light(pages, h.xyz / h.w).xy;
    return max(length(as_light(pages, hx.xyz / hx.w).xy - q), length(as_light(pages, hy.xyz / hy.w).xy - q));
}

inline __attribute__((always_inline)) float page_light(S17_Pages pages, S14_Frame frame, float3 place, float3 n, float other, texture2d<float> picture, texture2d_array<float> table, bool split, texture2d<float> moving, texture2d_array<float> moving_table) {
    if ((frame.quality.y < 0.5f) || (pages.range.w < 0.5f)) {
        return other;
    }
    float lit = visible(pages, place, n, length(place - frame.eye.xyz), pixel_size(pages, frame, place), picture, table, split, moving, moving_table);
    return select(other, lit, lit >= 0.0f);
}

inline __attribute__((always_inline)) float height(S14_Frame frame, texture2d<float> heights, sampler height_sampler, float2 place) {
    float2 uv = (place - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return frame.field_height.x - 10000.0f;
    }
    float4 t = heights.sample(height_sampler, uv, level(0.0f));
    return frame.field_height.x + frame.field_height.y * (t.x * 65280.0f + t.y * 255.0f) / 65535.0f;
}

inline __attribute__((always_inline)) float hill_shadow(S14_Frame frame, texture2d<float> heights, sampler height_sampler, float3 place) {
    if (frame.field_height.y <= 0.0f) {
        return 1.0f;
    }
    float2 uv = (place.xz - frame.field.xy) * frame.field.zw;
    if ((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) {
        return 1.0f;
    }
    float3 sun = normalize(frame.sun.xyz);
    float across = length(sun.xz);
    if ((sun.y <= 0.02f) || (across < 0.05f)) {
        return 1.0f;
    }
    float2 way = sun.xz / across;
    float rise = sun.y / across;
    float grow = powr(frame.field_height.z / 0.6f, 1.0f / 20.0f);
    float d = float(0.6f);
    float dark = float(0.0f);
    for (int i = 0, i_end20 = 20; i < i_end20; i++) {
        float over = height(frame, heights, height_sampler, place.xz + way * d) - (place.y + frame.screen_rays.w + rise * d);
        dark = max(dark, over / (d * frame.field_height.w));
        if (dark >= 1.0f) {
            break;
        }
        d = d * grow;
    }
    return 1.0f - clamp(dark, 0.0f, 1.0f);
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    {
        return from_srgb(c);
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 decode(float3 c) {
    return c * c;
}

#endif
inline __attribute__((always_inline)) bool local_pages_is_finite(float3 v) {
    return max(max(abs(v.x), abs(v.y)), abs(v.z)) <= 3.4e38f;
}

inline __attribute__((always_inline)) int side_of(float3 d) {
    float3 a = abs(d);
    if ((!local_pages_is_finite(d)) || (max(max(a.x, a.y), a.z) <= 0.0f)) {
        return -1;
    }
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return select(1, 0, d.x >= 0.0f);
    }
    if (a.y >= a.z) {
        return select(3, 2, d.y >= 0.0f);
    }
    return select(5, 4, d.z >= 0.0f);
}

inline __attribute__((always_inline)) float local_pages_stored(float4 layout, int layer, int2 texel_var, texture2d<float> atlas, texture2d_array<float> table) {
    if ((((((layer < 0) || (layer >= 16)) || (texel_var.x < 0)) || (texel_var.y < 0)) || (texel_var.x >= 16384)) || (texel_var.y >= 16384)) {
        return -1.0f;
    }
    int2 page = texel_var / 128;
    int2 inside = texel_var - page * 128;
    int4 entry = int4(int4(floor(table.read(uint2(page), uint(layer)) * 255.0f + 0.5f)));
    int place = entry.x + entry.y * 256;
    int columns = int(layout.x);
    int all_ = int(layout.y);
    if ((((((columns < 1) || (all_ < 1)) || (entry.w < 128)) || (entry.z != 0)) || (place >= int(layout.z))) || (place >= columns * all_)) {
        return -1.0f;
    }
    int top = place / columns;
    float z = atlas.read(uint2(int2((place % columns) * 128 + inside.x, select((all_ - 1 - top) * 128 + inside.y, top * 128 + 127 - inside.y, layout.w > 0.5f)))).x;
    if ((z >= 0.0f) && (z <= 1.0f)) {
        return z;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float shine_of(float3 n, float3 way, float3 eye, float power) {
    float3 h = way + eye;
    float square = dot(h, h);
    if (square <= 1e-8f) {
        return 0.0f;
    }
    return powr(max(dot(n, h / sqrt(square)), 0.0f), power);
}

inline __attribute__((always_inline)) float4 number(texture2d<float> light_map, int width, int i) {
    return light_map.read(uint2(int2(i % width, i / width)));
}

inline __attribute__((always_inline)) float3 axis(int i) {
    return float3(select(0.0f, 1.0f, i == 0), select(0.0f, 1.0f, i == 1), select(0.0f, 1.0f, i == 2));
}

inline __attribute__((always_inline)) bool inside_grid(float3 cell_var, float3 cells) {
    return (((((cell_var.x >= 0.0f) && (cell_var.y >= 0.0f)) && (cell_var.z >= 0.0f)) && (cell_var.x < cells.x)) && (cell_var.y < cells.y)) && (cell_var.z < cells.z);
}

inline __attribute__((always_inline)) int cell_number(float3 cell_var, float3 cells) {
    return int(cell_var.x + cells.x * (cell_var.y + cells.y * cell_var.z));
}

inline __attribute__((always_inline)) bool lamp_light_flag(float flags, int bit) {
    return ((int(flags) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 cube_side(float3 v) {
    float3 a = abs(v);
    if ((a.x >= a.y) && (a.x >= a.z)) {
        return float3(select(1.0f, 0.0f, v.x > 0.0f), float2(select(v.z, -v.z, v.x > 0.0f), v.y) / a.x);
    }
    if (a.y >= a.z) {
        return float3(select(3.0f, 2.0f, v.y > 0.0f), float2(v.x, select(v.z, -v.z, v.y > 0.0f)) / a.y);
    }
    return float3(select(5.0f, 4.0f, v.z > 0.0f), float2(select(-v.x, v.x, v.z > 0.0f), v.y) / a.z);
}

inline __attribute__((always_inline)) float probe_sees(float4 plane, float3 q, float distance_) {
    float square = dot(plane.yzw, plane.yzw);
    float ratio = dot(plane.yzw, q);
    if ((ratio > 0.0f) && (ratio * ratio > 0.0001f * square * distance_ * distance_)) {
        return select(0.0f, 1.0f, ratio <= 1.0f + 0.03f * sqrt(square));
    }
)"
R"(    return select(0.0f, 1.0f, distance_ - 0.03f <= plane.x);
}

inline __attribute__((always_inline)) float probe_shadow(texture2d<float> light_map, int width, int offset, float3 q, float distance_, bool moments) {
    float3 at = cube_side(q);
    float2 texel_var = (at.yz * 0.5f + 0.5f) * 4.0f - 0.5f;
    float2 f = fract(texel_var);
    float plain = 0.0f;
    float2 both = float2(0.0f);
    for (int i = 0, i_end21 = 4; i < i_end21; i++) {
        float2 corner = float2(float(i % 2), float(i / 2));
        int2 p = int2(int2(clamp(floor(texel_var) + corner, float2(0.0f), float2(3.0f))));
        float2 w = mix(1.0f - f, f, corner);
        float4 hit = number(light_map, width, offset + 4 + int(at.x) * 16 + p.y * 4 + p.x);
        if (moments) {
            both = both + hit.xy * (w.x * w.y);
        } else {
            plain += w.x * w.y * probe_sees(hit, q, distance_);
        }
    }
    if (!moments) {
        return plain;
    }
    if (distance_ <= both.x) {
        return 1.0f;
    }
    float spread = max(both.y - both.x * both.x, 0.0001f);
    float more = distance_ - both.x;
    float part_var = spread / (spread + more * more);
    return part_var * part_var * part_var;
}

inline __attribute__((always_inline)) float3 three_dots(texture2d<float> light_map, int width, int i, float4 n) {
    return float3(dot(number(light_map, width, i), n), dot(number(light_map, width, i + 1), n), dot(number(light_map, width, i + 2), n));
}

inline __attribute__((always_inline)) float3 cube_way(int side, float2 c) {
    if (side == 0) {
        return float3(1.0f, c.y, -c.x);
    }
    if (side == 1) {
        return float3(-1.0f, c.y, c.x);
    }
    if (side == 2) {
        return float3(c.x, 1.0f, -c.y);
    }
    if (side == 3) {
        return float3(c.x, -1.0f, c.y);
    }
    if (side == 4) {
        return float3(c.x, c.y, 1.0f);
    }
    return float3(-c.x, c.y, -1.0f);
}

inline __attribute__((always_inline)) int3 cube_texel(int resolution, int side, int2 texel_var) {
    if ((((texel_var.x >= 0) && (texel_var.y >= 0)) && (texel_var.x < resolution)) && (texel_var.y < resolution)) {
        return int3(side, texel_var);
    }
    float3 at = cube_side(cube_way(side, (float2(float2(texel_var)) + 0.5f) * 2.0f / float(resolution) - 1.0f));
    return int3(int(at.x), clamp(int2(int2(floor((at.yz * 0.5f + 0.5f) * float(resolution)))), int2(0), int2(resolution - 1)));
}

inline __attribute__((always_inline)) int cube_place(S3_Shadow s, int3 at) {
    return s.offset + 1 + at.x * s.resolution * s.resolution + at.z * s.resolution + at.y;
}

inline __attribute__((always_inline)) float cube_lit(texture2d<float> light_map, int width, S3_Shadow s, int2 by) {
    int3 at = cube_texel(s.resolution, s.side, s.texel + by);
    float4 hit = number(light_map, width, cube_place(s, at));
    float3 ray = normalize(cube_way(at.x, (float2(float2(at.yz)) + 0.5f) * 2.0f / float(s.resolution) - 1.0f));
    float here = dot(hit.yzw, s.way);
    float there = dot(hit.yzw, ray);
    float depth = hit.x;
    if (((abs(dot(hit.yzw, s.n)) > 0.8f) && (abs(here) > 0.01f)) && (here * there > 0.0f)) {
        depth = depth * clamp(there / here, 0.5f, 2.0f);
    }
    return select(0.0f, 1.0f, s.distance_ - s.bias_ <= depth);
}

inline __attribute__((always_inline)) float cube_smooth(texture2d<float> light_map, int width, S3_Shadow s, int2 by, float2 f) {
    return mix(mix(cube_lit(light_map, width, s, by), cube_lit(light_map, width, s, by + int2(1, 0)), f.x), mix(cube_lit(light_map, width, s, by + int2(0, 1)), cube_lit(light_map, width, s, by + int2(1, 1)), f.x), f.y);
}

inline __attribute__((always_inline)) float spline(float x) {
    float a = abs(x);
    if (a < 1.0f) {
        return 2.0f / 3.0f - a * a + 0.5f * a * a * a;
    }
    return select(0.0f, (2.0f - a) * (2.0f - a) * (2.0f - a) / 6.0f, a < 2.0f);
}

inline __attribute__((always_inline)) float cube_shadow(texture2d<float> light_map, int width, int offset, float3 from, float3 n, float facing, int most) {
    if (offset <= 0) {
        return 1.0f;
    }
    float4 head = number(light_map, width, offset);
    int resolution = int(head.x);
    float texel_var = 2.0f * length(from) / float(resolution);
    float3 p = from + n * (texel_var * (0.5f + 1.5f * sqrt(max(1.0f - facing * facing, 0.0f))));
    float distance_ = length(p);
    float3 way = p / max(distance_, 1e-6f);
    int taps = most;
    if (head.y < 0.0f) {
        taps = min(taps, 4);
    }
    float3 at = cube_side(way);
    float2 t = (at.yz * 0.5f + 0.5f) * float(resolution) - 0.5f;
    float2 f = t - floor(t);
    int2 base = int2(int2(floor(t)));
    S3_Shadow s = S3_Shadow{offset, int(at.x), base, resolution, way, n, distance_, abs(head.y) + texel_var * 0.5f * (1.0f - facing)};
    if (taps <= 1) {
        return cube_smooth(light_map, width, s, int2(0), f);
    }
    float lit = 0.0f;
    if (taps < 6) {
        for (int j = 0, j_end22 = 4; j < j_end22; j++) {
            float y = select(select(1.0f, f.y, j == 3), 1.0f - f.y, j == 0);
            for (int i = 0, i_end23 = 4; i < i_end23; i++) {
                float x = select(select(1.0f, f.x, i == 3), 1.0f - f.x, i == 0);
                lit += x * y * cube_lit(light_map, width, s, int2(i - 1, j - 1));
            }
        }
        return lit / 9.0f;
    }
    float spread = 1.0f;
    float source = fract(head.x);
    if (source > 0.0f) {
        float2 before = float2(0.0f);
        for (int j = (-1), j_end24 = 3; j < j_end24; j++) {
            for (int i = (-1), i_end25 = 3; i < i_end25; i++) {
                float d = number(light_map, width, cube_place(s, cube_texel(resolution, s.side, base + int2(i, j)))).x;
                if (d < distance_ - s.bias_) {
                    before = before + float2(d, 1.0f);
                }
            }
        }
        if (before.y > 0.0f) {
            float caster = before.x / before.y;
            spread = clamp(source * (distance_ - caster) / max(caster, 0.001f) / max(texel_var * 1.5f, 1e-6f), 1.0f, 2.0f);
        }
    }
    float2 sum = float2(0.0f);
    for (int k = 0, k_end26 = 6; k < k_end26; k++) {
        sum = sum + float2(spline((float(k - 2) - f.x) / 1.5f), spline((float(k - 2) - f.y) / 1.5f));
    }
    for (int j = 0, j_end27 = 6; j < j_end27; j++) {
        float y = spline((float(j - 2) - f.y) / 1.5f);
        for (int i = 0, i_end28 = 6; i < i_end28; i++) {
            float x = spline((float(i - 2) - f.x) / 1.5f);
            if ((y > 0.0f) && (x > 0.0f)) {
                if (spread <= 1.0f) {
                    lit += x * y * cube_lit(light_map, width, s, int2(i - 2, j - 2));
                } else {
                    float2 q = t + (float2(float(i - 2), float(j - 2)) - f) * spread;
                    lit += x * y * cube_smooth(light_map, width, s, int2(int2(floor(q))) - base, q - floor(q));
                }
            }
        }
    }
    return lit / max(sum.x * sum.y, 1e-6f);
}

inline __attribute__((always_inline)) float map_fade(float2 uv) {
    float2 edge = min(uv, 1.0f - uv);
    return clamp(min(edge.x, edge.y) * 7.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float3 band(texture2d<float> sky, sampler sky_sampler, float4 how, float3 way, float number_var) {
    float u = fract(atan2(way.z, way.x) / 6.2831855f + 0.5f + how.x / 6.2831855f);
    float v = acos(clamp(way.y, -1.0f, 1.0f)) / 3.1415927f;
    return sky.sample(sky_sampler, float2((1.0f + u * 128.0f) / 130.0f, (number_var * 66.0f + 1.0f + v * 64.0f) / float(int2(int(sky.get_width()), int(sky.get_height())).y)), level(0.0f)).xyz * how.y;
}

inline __attribute__((always_inline)) int3 probe_boxes_axis(int i) {
    return int3(select(0, 1, i == 0), select(0, 1, i == 1), select(0, 1, i == 2));
}

inline __attribute__((always_inline)) float3 probe_light(texture2d<float> probes, int first, float4 n) {
    int row_var = first / 128;
    int x = (first % 128) * 3;
    return max(float3(dot(probes.read(uint2(int2(x, row_var))), n), dot(probes.read(uint2(int2(x + 1, row_var))), n), dot(probes.read(uint2(int2(x + 2, row_var))), n)), float3(0.0f));
}

inline __attribute__((always_inline)) float2 thrown_back(float facing, float rough) {
    float4 r = rough * float4(-1.0f, -0.0275f, -0.572f, 0.022f) + float4(1.0f, 0.0425f, 1.04f, -0.04f);
    float a = min(r.x * r.x, exp2((-9.28f) * facing)) * r.x + r.y;
    return float2(-1.04f, 1.04f) * a + r.zw;
}

inline __attribute__((always_inline)) float2 sky_picture_thrown_back(texture2d<float> sky, sampler sky_sampler, float facing, float rough, float2 other) {
    int2 all_ = int2(int(sky.get_width()), int(sky.get_height()));
    float2 found = sky.sample(sky_sampler, float2((1.0f + clamp(facing, 0.0f, 1.0f) * 128.0f) / 130.0f, (331.0f + clamp(rough, 0.0f, 1.0f) * 128.0f) / 460.0f), level(0.0f)).xy;
    return select(other, found, (all_.x == 130) && (all_.y == 460));
}

inline __attribute__((always_inline)) float4 row(S13_Rooms rooms, int i) {
    if (i < 4) {
        return rooms.rows_a[i];
    }
    if (i < 8) {
        return rooms.rows_b[i - 4];
    }
    if (i < 12) {
        return rooms.rows_c[i - 8];
    }
    if (i < 16) {
        return rooms.rows_d[i - 12];
    }
    if (i < 20) {
        return rooms.rows_e[i - 16];
    }
    return rooms.rows_f[i - 20];
}

inline __attribute__((always_inline)) float share_of(float3 place, float3 low, float3 high, float edge) {
    float off = length(max(max(low - place, place - high), float3(0.0f)));
    if (off <= 0.0f) {
        return 1.0f;
    }
    if (edge <= 0.0f) {
        return 0.0f;
    }
    return clamp(1.0f - off / edge, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float not_zero(float x) {
    return select(x, select(1e-6f, -1e-6f, x < 0.0f), abs(x) < 1e-6f);
}

inline __attribute__((always_inline)) float3 way_from_picture(float3 place, float3 ray, float3 low, float3 high, float3 taken, float rough) {
    float3 r = float3(not_zero(ray.x), not_zero(ray.y), not_zero(ray.z));
    float3 far = max((high - place) / r, (low - place) / r);
    float3 to = place + ray * max(min(min(far.x, far.y), far.z), 0.0f) - taken;
    float long_ = length(to);
    float3 way = select(ray, to / max(long_, 1e-5f), long_ > 1e-5f);
    float a = clamp(rough, 0.0f, 1.0f);
    float3 mixed_var = way + (ray - way) * (a * a);
    float size_ = length(mixed_var);
    return select(ray, mixed_var / max(size_, 1e-6f), size_ > 1e-6f);
}

inline __attribute__((always_inline)) float2 on_ball(float3 way) {
    return float2(fract(atan2(way.z, way.x) / 6.2831855f + 0.5f), acos(clamp(way.y, -1.0f, 1.0f)) / 3.1415927f);
}

inline __attribute__((always_inline)) float3 room_probes_band(float4 head, texture2d<float> pictures, sampler pictures_sampler, float3 way, float number_var, float picture) {
    float2 at = on_ball(way);
    float line = floor((picture + 0.5f) / head.y);
    float2 texel_var = float2((picture - line * head.y) * 130.0f + 1.0f + at.x * 128.0f, line * 264.0f + number_var * 66.0f + 1.0f + at.y * 64.0f);
    return pictures.sample(pictures_sampler, texel_var * head.zw, level(0.0f)).xyz;
}

inline __attribute__((always_inline)) S13_Room seen(S13_Rooms rooms, texture2d<float> pictures, sampler pictures_sampler, float3 place, float3 ray, float rough) {
    S13_Room room = S13_Room{float3(0.0f), 0.0f};
    float at = clamp(rough, 0.0f, 1.0f) * 3.0f;
    float fine = floor(at);
    for (int i = 0, i_end29 = 8; i < i_end29; i++) {
        if ((i >= int(rooms.head.x + 0.5f)) || (room.share >= 1.0f)) {
            break;
        }
        float4 low = row(rooms, i * 3);
        float4 high = row(rooms, i * 3 + 1);
        float4 taken = row(rooms, i * 3 + 2);
        float w = share_of(place, low.xyz, high.xyz, high.w) * (1.0f - room.share);
        if (w <= 0.0f) {
            continue;
        }
        float3 way = way_from_picture(place, ray, low.xyz, high.xyz, taken.xyz, rough);
)"
R"(        float3 light = mix(room_probes_band(rooms.head, pictures, pictures_sampler, way, fine, taken.w), room_probes_band(rooms.head, pictures, pictures_sampler, way, min(fine + 1.0f, 3.0f), taken.w), at - fine);
        room.light = room.light + light * (low.w * w);
        room.share += w;
    }
    if (room.share > 0.0f) {
        room.light = room.light / room.share;
    }
    return room;
}

inline __attribute__((always_inline)) float3 through(S6_Inner inner, float3 way, float3 eye, float facing) {
    float3 left = inner.tint.xyz;
    float g = inner.thin.z;
    if (g != 0.0f) {
        float k = 1.0f + g * g - 2.0f * g * dot(-way, eye);
        left = left * min((1.0f - g * g) / (k * sqrt(k)), 16.0f);
    }
    if (inner.thin.w > 1.0001f) {
        float edge = (inner.thin.w - 1.0f) / (inner.thin.w + 1.0f);
        float straight = edge * edge;
        left = left * (1.0f - (straight + (1.0f - straight) * powr(1.0f - clamp(facing, 0.0f, 1.0f), 5.0f)));
    }
    return left;
}

inline __attribute__((always_inline)) float around_edge(S6_Inner inner) {
    return clamp(inner.tint.w, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float from_behind(S6_Inner inner, float3 n, float3 way) {
    return powr(max(dot(-n, way), 0.0f), select(mix(8.0f, 2.0f, around_edge(inner)), inner.thin.y, inner.thin.y > 0.0f));
}

inline __attribute__((always_inline)) float way_through(S14_Frame frame, texture2d<float> sun_map, float3 place, float most) {
    float3 p = map_place(frame.sun_projection, frame.shadow, place);
    if (is_outside(p) || (p.z <= 0.0f)) {
        return -1.0f;
    }
    float entry = sun_depth(sun_map, p.xy);
    float path = (p.z - entry) / max(depth_in_metre(frame), 1e-6f);
    return select(-1.0f, path, ((entry < 0.9999f) && (path > 0.0001f)) && (path < most));
}

inline __attribute__((always_inline)) float3 from_sun(S6_Inner inner, float3 n, float3 way, float facing, float lit, float behind, float3 passes, float3 left) {
    float around_var = around_edge(inner);
    float wide = max((dot(n, way) + around_var) / (1.0f + around_var), 0.0f);
    return (float3(max(wide - facing, 0.0f) * lit) + behind * inner.map.x * passes * left) * inner.colour.w;
}

inline __attribute__((always_inline)) bool model_inner_flag(S6_Inner inner, int bit) {
    return ((int(inner.map.w) / bit) % 2) == 1;
}

inline __attribute__((always_inline)) float3 from_lamp(S6_Inner inner, float3 n, float3 way, float3 eye, float sheet, float depth, float3 tint) {
    float behind = max(-dot(n, way), 0.0f);
    if (behind <= 0.0f) {
        return float3(0.0f);
    }
    float3 sum = float3(sheet * behind);
    if (inner.colour.w > 0.0f) {
        float3 passes = select(float3(1.0f), exp((-inner.depth.xyz) * depth / max(inner.depth.w, 1e-6f)), inner.depth.w > 0.0f);
        sum = sum + tint * (from_behind(inner, n, way) * inner.map.x * inner.colour.w) * passes;
    }
    return sum * through(inner, way, eye, max(dot(n, eye), 0.0001f));
}

inline __attribute__((always_inline)) float along(float long_, float t, float k0, float k1) {
    return long_ * t * k1 / max(mix(k0, k1, t), 1e-8f);
}

inline __attribute__((always_inline)) float2 picture_uv(S14_Frame frame, float2 uv) {
    return float2(uv.x, select(uv.y, 1.0f - uv.y, frame.shadow.x > 0.5f));
}

inline __attribute__((always_inline)) float3 place_at(S14_Frame frame, float2 uv, float depth) {
    float4 w = frame.from_clip * float4(uv * 2.0f - 1.0f, (depth - frame.shadow.z) / frame.shadow.y, 1.0f);
    return w.xyz / w.w;
}

inline __attribute__((always_inline)) S15_Place place_seen(S14_Frame frame, texture2d<float> depths, sampler depths_sampler, float2 uv) {
    float depth = depths.sample(depths_sampler, picture_uv(frame, uv), level(0.0f)).x;
    return S15_Place{place_at(frame, uv, depth), depth >= 0.9999f};
}

inline __attribute__((always_inline)) float screen_rays_brightness(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

inline __attribute__((always_inline)) float3 limited(float3 c, float most) {
    float l = screen_rays_brightness(c);
    if (l > most) {
        return c * (most / l);
    }
    return c;
}

inline __attribute__((always_inline)) float3 colour_seen(S14_Frame frame, texture2d<float> colours, sampler colours_sampler, float2 uv) {
    return limited(max(colours.sample(colours_sampler, picture_uv(frame, clamp(uv, float2(0.0f), float2(1.0f))), level(0.0f)).xyz, float3(0.0f)), 32.0f);
}

inline __attribute__((always_inline)) float3 soft_colour(S14_Frame frame, texture2d<float> colours, sampler colours_sampler, float2 uv, float2 pixel) {
    return 0.25f * (colour_seen(frame, colours, colours_sampler, uv + pixel) + colour_seen(frame, colours, colours_sampler, uv - pixel) + colour_seen(frame, colours, colours_sampler, uv + float2(pixel.x, -pixel.y)) + colour_seen(frame, colours, colours_sampler, uv + float2(-pixel.x, pixel.y)));
}

inline __attribute__((always_inline)) S15_Hit reflected(S14_Frame frame, texture2d<float> colours, sampler colours_sampler, texture2d<float> depths, sampler depths_sampler, float3 place, float3 n, float3 eye, float rough, bool water) {
    S15_Hit none = S15_Hit{float3(0.0f), 0.0f};
    if (frame.view.w < 0.5f) {
        return none;
    }
    float3 ray = reflect(-eye, n);
    if (water && (ray.y <= 0.01f)) {
        return none;
    }
    float3 ahead = frame.view.xyz;
    float long_ = frame.screen_rays.x;
    float rise = dot(ray, ahead);
    float z0 = dot(place - frame.eye.xyz, ahead);
    if (rise < (-0.0001f)) {
        long_ = min(long_, max(z0 - 0.05f, 0.0f) / (-rise) * 0.98f);
    }
    if (long_ < 0.001f) {
        return none;
    }
    float4 c0 = frame.view_projection * float4(place, 1.0f);
    float4 c1 = frame.view_projection * float4(place + ray * long_, 1.0f);
    if ((c0.w <= 1e-6f) || (c1.w <= 1e-6f)) {
        return none;
    }
    float k0 = 1.0f / c0.w;
    float k1 = 1.0f / c1.w;
    float2 s0 = c0.xy * k0 * 0.5f + 0.5f;
    float2 way = c1.xy * k1 * 0.5f + 0.5f - s0;
    float end = float(1.0f);
    if (way.x > 1e-6f) {
        end = min(end, (1.0f - s0.x) / way.x);
    } else {
        if (way.x < (-1e-6f)) {
            end = min(end, (-s0.x) / way.x);
        }
    }
    if (way.y > 1e-6f) {
        end = min(end, (1.0f - s0.y) / way.y);
    } else {
        if (way.y < (-1e-6f)) {
            end = min(end, (-s0.y) / way.y);
        }
    }
    float2 all_ = float2(float2(int2(int(depths.get_width()), int(depths.get_height()))));
    float pixels = length(way * all_) * max(end, 0.0f);
    if (pixels < 2.0f) {
        return none;
    }
    float steps = clamp(ceil(pixels * 0.5f), 4.0f, clamp(floor(frame.screen_rays.z), 4.0f, 64.0f));
    float step_long = end / steps;
    float turn = fract(frame.screen_rays.z) * 64.0f;
    float offset = fract(52.982918f * fract(dot(floor(s0 * all_) + turn * 5.588238f, float2(0.06711056f, 0.00583715f))));
    float last_t = float(0.0f);
    float last_z = z0;
    bool front = true;
    for (int i = 0, i_end30 = 64; i < i_end30; i++) {
        if (float(i) >= steps) {
            break;
        }
        float t = (float(i) + 1.0f - offset) * step_long;
        float z = dot(place + ray * along(long_, t, k0, k1) - frame.eye.xyz, ahead);
        S15_Place seen_var = place_seen(frame, depths, depths_sampler, s0 + way * t);
        float behind = z - dot(seen_var.at - frame.eye.xyz, ahead);
        if ((seen_var.sky || (water && (seen_var.at.y <= place.y + 0.02f))) || (behind <= 0.0f)) {
            front = true;
            last_t = t;
            last_z = z;
            continue;
        }
        if (front) {
            float low = last_t;
            float high = t;
            for (int k = 0, k_end31 = 6; k < k_end31; k++) {
                float middle = 0.5f * (low + high);
                float3 q = place + ray * along(long_, middle, k0, k1);
                S15_Place there = place_seen(frame, depths, depths_sampler, s0 + way * middle);
                if ((!there.sky) && (dot(q - there.at, ahead) > 0.0f)) {
                    high = middle;
                } else {
                    low = middle;
                }
            }
            float far = along(long_, high, k0, k1);
            float3 hit = place + ray * far;
            float2 uv = s0 + way * high;
            S15_Place there = place_seen(frame, depths, depths_sampler, uv);
            float gap = dot(hit - there.at, ahead);
            float thick = frame.screen_rays.y + abs(z - last_z) * 0.03125f;
            float over = dot(there.at - place, n);
            float least = 0.002f + 0.001f * z0;
            if (((!there.sky) && (gap < thick)) && (over > least)) {
                float2 e = min(uv, 1.0f - uv);
                float sure = smoothstep(0.0f, 0.08f, min(e.x, e.y)) * (1.0f - smoothstep(0.7f, 1.0f, far / frame.screen_rays.x));
                sure *= (1.0f - smoothstep(thick - 0.85f * frame.screen_rays.y, thick, gap)) * smoothstep(least, 4.0f * least + 0.03f, over);
                float3 c = soft_colour(frame, colours, colours_sampler, uv, 0.75f / all_);
                float cone = rough * rough * far * 0.5f;
                if (cone > 0.001f) {
                    float3 side = normalize(cross(ahead, select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(ahead.y) < 0.99f)));
                    float4 cs = frame.view_projection * float4(hit + side * cone, 1.0f);
                    float whole = length(cs.xy / max(cs.w, 1e-6f) * 0.5f + 0.5f - uv);
                    float radius = min(whole, 0.03f);
                    if (whole > 0.03f) {
                        sure *= 0.03f / whole * (0.03f / whole);
                    }
                    if (radius > 1.5f / all_.x) {
                        float most = max(2.0f * screen_rays_brightness(c), 0.3f);
                        float begin = offset * 6.2831855f;
                        float3 sum = c * 2.0f;
                        for (int k = 0, k_end32 = 8; k < k_end32; k++) {
                            float angle = begin + float(k) * 2.3999631f;
                            float r = radius * sqrt((float(k) + 0.5f) / 8.0f);
                            sum = sum + limited(colour_seen(frame, colours, colours_sampler, uv + float2(cos(angle), sin(angle)) * r), most);
                        }
                        c = sum * 0.1f;
                    }
                }
                return S15_Hit{c, sure};
            }
        }
        front = false;
        last_t = t;
        last_z = z;
    }
    return none;
}

inline __attribute__((always_inline)) float3 gathered(float3 sun, float3 sun_way, S3_Key lamp, float2 at, float3 n, float4 tangent) {
    float r = length(at);
    if (r >= 1.0f) {
        return float3(0.0f);
    }
    float3 t = normalize(tangent.xyz - n * dot(n, tangent.xyz));
    float3 b = cross(n, t) * tangent.w;
    float2 s = float2(dot(sun_way, t), dot(sun_way, b));
    float2 l = float2(dot(lamp.way, t), dot(lamp.way, b));
    float iris = (1.0f - smoothstep(0.75f, 1.0f, r)) * smoothstep(0.15f, 0.4f, r);
    return (sun * clamp(-dot(s, at), 0.0f, 1.0f) * max(dot(n, sun_way), 0.0f) + lamp.light * clamp(-dot(l, at), 0.0f, 1.0f) * max(dot(n, lamp.way), 0.0f)) * iris * 1.4f;
}

inline __attribute__((always_inline)) float hair_light(float3 t, float3 n, float3 way) {
    float along_var = dot(t, way);
    return mix(max((dot(n, way) + 0.5f) / 1.5f, 0.0f), sqrt(max(1.0f - along_var * along_var, 0.0f)) * 0.8f, 0.45f);
}

inline __attribute__((always_inline)) float3 hair_shine(float3 t, float3 n, float3 way, float3 eye, float3 base, float wide) {
    float3 half_ = normalize(way + eye);
    float c1 = dot(normalize(t + n * 0.1f), half_);
    float c2 = dot(normalize(t - n * 0.14f), half_);
    float s1 = sqrt(max(1.0f - c1 * c1, 0.0f));
    float s2 = sqrt(max(1.0f - c2 * c2, 0.0f));
    float3 hue = base / max(max(base.x, base.y), max(base.z, 0.0001f));
    float along_var = dot(t, way);
)"
R"(    float3 front = float3(powr(s1, mix(60.0f, 280.0f, 1.0f - wide)) * 0.16f) + mix(float3(1.0f), hue, 0.6f) * powr(s2, mix(14.0f, 64.0f, 1.0f - wide)) * 0.07f;
    float3 back = mix(base, hue, 0.5f) * powr(max(dot(-way, eye), 0.0f), 6.0f) * sqrt(max(1.0f - along_var * along_var, 0.0f)) * 0.45f;
    return front * smoothstep(-0.2f, 0.4f, dot(n, way)) + back;
}

inline __attribute__((always_inline)) float3 fogged(float3 colour, float3 fog, float density, float distance_) {
    return mix(colour, fog, 1.0f - exp((-distance_) * density));
}

inline __attribute__((always_inline)) bool is_light(float3 v) {
    return (((((v.x >= 0.0f) && (v.y >= 0.0f)) && (v.z >= 0.0f)) && (v.x <= 65504.0f)) && (v.y <= 65504.0f)) && (v.z <= 65504.0f);
}

#if NEMI_HDR
inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    {
        return max(c, float3(0.0f));
    }
}

#endif
#if !NEMI_HDR
inline __attribute__((always_inline)) float3 tone(float3 c, bool map) {
    if (map) {
        return clamp(c * (2.51f * c + 0.03f) / (c * (2.43f * c + 0.59f) + 0.14f), float3(0.0f), float3(1.0f));
    }
    return clamp(c, float3(0.0f), float3(1.0f));
}

#endif
inline __attribute__((always_inline)) float3 to_srgb(float3 c) {
    return mix(c * 12.92f, 1.055f * powr(c, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), c));
}

inline __attribute__((always_inline)) float night_glow_buf0(constant float4* lamps) {
    return lamps[1].w;
}

inline __attribute__((always_inline)) S3_Near near_lamp_buf1(constant float4* lamps, int i, float3 place) {
    float3 to = lamps[5 + i].xyz - place;
    float square = dot(to, to);
    float radius = lamps[5 + i].w;
    float left = clamp(1.0f - square / (radius * radius), 0.0f, 1.0f);
    float fade = left * left;
    float3 way = to * (1.0f / sqrt(max(square, 1e-6f)));
    float4 spot = lamps[26 + i];
    if (spot.w > (-1.5f)) {
        float cone = smoothstep(spot.w, lamps[13 + i].w, dot(-way, spot.xyz));
        fade = fade * cone * cone;
    }
    return S3_Near{way, fade, sqrt(square)};
}

inline __attribute__((always_inline)) S3_GridLamp grid_lamp_buf2(constant float4* lamps, texture2d<float> light_map, int width, int at, float3 place, float3 n, bool inside, int taps) {
    S3_GridLamp lamp = S3_GridLamp{float3(0.0f), n, 0.0f, 1.0f};
    float4 source = number(light_map, width, at);
    float3 delta = source.xyz - place;
    float square = dot(delta, delta);
    if (square >= source.w * source.w) {
        return lamp;
    }
    float3 way = delta * (1.0f / sqrt(max(square, 1e-6f)));
    float facing = dot(n, way);
    if ((!inside) && (facing <= 0.0f)) {
        return lamp;
    }
    float fade = 1.0f - square / (source.w * source.w);
    float4 energy = number(light_map, width, at + 1);
    float emits = 1.0f;
    if (energy.w > 0.0f) {
        float4 head = number(light_map, width, int(energy.w));
        if (head.z > 0.5f) {
            lamp.shines = 0.0f;
            emits = max(dot(number(light_map, width, int(head.w)).xyz, -way), 0.0f);
        }
    }
    if (emits <= 0.0f) {
        return lamp;
    }
    float seen_var = cube_shadow(light_map, width, int(energy.w), -delta, select(n, -n, facing < 0.0f), select(facing, max(abs(facing), 0.05f), inside), taps);
    lamp.light = energy.xyz * lamps[23].xyz * (fade * fade / (1.0f + square)) * seen_var * emits;
    lamp.way = way;
    lamp.facing = facing;
    return lamp;
}

inline __attribute__((always_inline)) bool has_grid_buf3(constant float4* lamps) {
#if defined(NEMI_MOBILE_SINGLE_COMPARE)
    {
        return false;
    }
#endif
    return lamps[22].x > 0.0f;
}

inline __attribute__((always_inline)) S3_Key key_light_buf4(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
    float3 bright = float3(0.2126f, 0.7152f, 0.0722f);
    float3 sum = float3(0.0f);
    float3 way = float3(0.0f);
    if (has_grid_buf3(lamps)) {
        float3 cell_var = floor((place - lamps[21].xyz) * lamps[21].w);
        if (!inside_grid(cell_var, lamps[22].xyz)) {
            return S3_Key{sum, n};
        }
        int width = int(lamps[22].w);
        float4 head = number(light_map, width, cell_number(cell_var, lamps[22].xyz));
        for (int i = 0, i_end33 = int(head.y); i < i_end33; i++) {
            S3_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, true, 4);
            sum = sum + lamp.light;
            way = way + lamp.way * dot(lamp.light, bright);
        }
    } else {
        for (int i = 0, i_end34 = min(int(lamps[1].x), 8); i < i_end34; i++) {
            S3_Near lamp = near_lamp_buf1(lamps, i, place);
            float3 light = lamps[13 + i].xyz * lamp.fade;
            sum = sum + light;
            way = way + lamp.way * dot(light, bright);
        }
    }
    bool some = dot(way, way) > 1e-12f;
    return S3_Key{sum, select(n, way / sqrt(max(dot(way, way), 1e-12f)), some)};
}

inline __attribute__((always_inline)) float3 lamps_in_eye_buf5(constant float4* lamps, float3 place, float3 n, float3 eye, float power) {
    float3 sum = float3(0.0f);
    for (int i = 0, i_end35 = min(int(lamps[1].x), 8); i < i_end35; i++) {
        S3_Near lamp = near_lamp_buf1(lamps, i, place);
        float3 half_ = lamp.way + eye;
        float shine = powr(clamp(dot(n, half_) / sqrt(max(dot(half_, half_), 1e-6f)), 0.0f, 1.0f), power);
        sum = sum + lamps[13 + i].xyz * (lamp.fade * shine * (power + 8.0f) * 0.125f * max(dot(n, lamp.way), 0.0f));
    }
    return sum;
}

inline __attribute__((always_inline)) float4 box_light_buf6(constant float4* boxes, texture2d<float> probes, int box, float3 place, float3 n) {
    float4 corner = boxes[box * 3];
    float4 all_ = boxes[box * 3 + 1];
    float4 turned_var = boxes[box * 3 + 2];
    float3 at = (place - corner.xyz) * corner.w - 0.5f;
    float low = min(min(at.x, at.y), at.z);
    float3 left = all_.xyz - 0.5f - at;
    float high = min(min(left.x, left.y), left.z);
    if ((low < (-0.5f)) || (high < 0.0f)) {
        return float4(0.0f);
    }
    float edge = min(low + 0.5f, high);
    float3 inside = clamp(at, float3(0.0f), all_.xyz - 1.0f);
    int3 base = int3(int3(floor(inside)));
    float3 f = fract(inside);
    int first = select(select(2, 1, f.y >= f.z), select(2, 0, f.x >= f.z), f.x >= f.y);
    int last = select(select(2, 1, f.y <= f.z), select(2, 0, f.x <= f.z), f.x <= f.y);
    if (first == last) {
        last = (first + 2) % 3;
    }
    int3 one = probe_boxes_axis(first);
    int3 three = probe_boxes_axis(last);
    int3 two = int3(1) - one - three;
    float3 parts = float3(dot(f, float3(float3(one))), dot(f, float3(float3(two))), dot(f, float3(float3(three))));
    int3 count = int3(int3(all_.xyz));
    float3 sum = float3(0.0f);
    for (int i = 0, i_end36 = 4; i < i_end36; i++) {
        int3 by = int3(0);
        float w = 1.0f - parts.x;
        if (i == 1) {
            by = one;
            w = parts.x - parts.y;
        }
        if (i == 2) {
            by = one + two;
            w = parts.y - parts.z;
        }
        if (i == 3) {
            by = int3(1);
            w = parts.z;
        }
        if (w <= 0.0f) {
            continue;
        }
        int3 c = clamp(base + by, int3(0), count - 1) + int3(int3(turned_var.xyz));
        int3 slot = int3(c.x % count.x, c.y % count.y, c.z % count.z);
        sum = sum + w * probe_light(probes, int(all_.w) + slot.x + count.x * (slot.y + count.y * slot.z), float4(1.0f, n));
    }
    return float4(sum, clamp(edge * 2.0f, 0.0f, 1.0f));
}

inline __attribute__((always_inline)) float3 boxes_light_buf7(constant float4* boxes, texture2d<float> probes, float3 place, float3 n) {
    float3 sum = float3(0.0f);
    float rest = float(1.0f);
    for (int box = 0, box_end37 = clamp(int(boxes[2].w), 1, 3); box < box_end37; box++) {
        if (rest <= 0.0f) {
            break;
        }
        float4 c = box_light_buf6(boxes, probes, box, place, n);
        sum = sum + rest * c.w * c.xyz;
        rest = rest * (1.0f - c.w);
    }
    return sum;
}

inline __attribute__((always_inline)) float3 from_lamps_buf8(S6_Inner inner, constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float sheet, float depth, float3 tint) {
    float3 sum = float3(0.0f);
    if (has_grid_buf3(lamps)) {
        float3 cell_var = floor((place - lamps[21].xyz) * lamps[21].w);
        if (!inside_grid(cell_var, lamps[22].xyz)) {
            return sum;
        }
        int width = int(lamps[22].w);
        float4 head = number(light_map, width, cell_number(cell_var, lamps[22].xyz));
        for (int i = 0, i_end38 = int(head.y); i < i_end38; i++) {
            S3_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, -n, false, 1);
            if (lamp.facing <= 0.0f) {
                continue;
            }
            sum = sum + lamp.light * from_lamp(inner, n, lamp.way, eye, sheet, depth, tint);
        }
        return sum;
    }
    for (int i = 0, i_end39 = min(int(lamps[1].x), 8); i < i_end39; i++) {
        S3_Near lamp = near_lamp_buf1(lamps, i, place);
        if (lamp.fade <= 0.0f) {
            continue;
        }
        sum = sum + lamps[13 + i].xyz * (lamp.fade * 0.6f) * from_lamp(inner, n, lamp.way, eye, sheet, depth, tint);
    }
    return sum;
}

inline __attribute__((always_inline)) float2 map_uv_buf9(constant float4* lamps, float2 place) {
    float2 uv = (place - lamps[0].xy) * lamps[0].z;
    return float2(uv.x, select(uv.y, 1.0f - uv.y, lamps[1].z > 0.5f));
}

inline __attribute__((always_inline)) float4 bounced_buf10(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n) {
    int width = int(lamps[22].w);
    if ((lamps[23].w < 0.5f) || (number(light_map, width, 0).z <= 0.0f)) {
        return float4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    float4 grid = lamps[21];
    float3 cells = lamps[22].xyz;
    float3 at = (place - grid.xyz) * grid.w - 0.5f;
    float3 f = fract(at);
    bool phone = lamps[23].w < 1.5f;
    int first = select(select(2, 1, f.y >= f.z), select(2, 0, f.x >= f.z), f.x >= f.y);
    int last = select(select(2, 1, f.y <= f.z), select(2, 0, f.x <= f.z), f.x <= f.y);
    if (first == last) {
        last = (first + 2) % 3;
    }
    int middle = 3 - first - last;
    float3 one = axis(first);
    float3 two = axis(middle);
    float3 three = axis(last);
    float3 parts = float3(dot(f, one), dot(f, two), dot(f, three));
    float4 sum = float4(0.0f);
    float total = 0.0f;
    float4 all_ = float4(0.0f);
    float all_total = 0.0f;
    for (int i = 0, i_end40 = 8; i < i_end40; i++) {
        if ((phone && (i == 4)) && (total >= 0.05f)) {
            break;
        }
        float3 corner = float3(float(i % 2), float((i / 2) % 2), float(i / 4));
        float weight = 0.0f;
        if (phone) {
            if (i == 0) {
                corner = float3(0.0f);
                weight = 1.0f - parts.x;
            }
            if (i == 1) {
                corner = one;
                weight = parts.x - parts.y;
            }
            if (i == 2) {
                corner = one + two;
                weight = parts.y - parts.z;
            }
            if (i == 3) {
                corner = one + two + three;
                weight = parts.z;
            }
            if (i == 4) {
                corner = three;
            }
            if (i == 5) {
                corner = two;
            }
            if (i == 6) {
                corner = one + three;
            }
            if (i == 7) {
                corner = two + three;
            }
        }
        float3 cell_var = floor(at) + corner;
        float3 w = mix(1.0f - f, f, corner);
        float space = w.x * w.y * w.z;
        if (!phone) {
            weight = space;
        }
        if ((!inside_grid(cell_var, cells)) || (max(weight, space) <= 1e-6f)) {
            continue;
        }
)"
R"(        float4 head = number(light_map, width, cell_number(cell_var, cells));
        int offset = int(head.z);
        if (offset <= 0) {
            continue;
        }
        float3 delta = place - (grid.xyz + (cell_var + 0.5f) / grid.w);
        float distance_ = length(delta);
        float seen_var = 1.0f;
        if (lamp_light_flag(head.w, 16)) {
            float3 to_probe = select(n, (-delta) / max(distance_, 1e-5f), distance_ > 1e-5f);
            float facing = 0.5f * dot(to_probe, n) + 0.5f;
            float3 off = delta + n * (0.24f / grid.w);
            float reach = length(off);
            float v = 1.0f;
            if (reach > 1e-5f) {
                v = max(probe_shadow(light_map, width, offset, off, reach, true), 0.05f);
            }
            if (v < 0.2f) {
                v = v * v * v * 25.0f;
            }
            seen_var = (facing * facing + 0.2f) * v;
        } else {
            if (distance_ > 1e-5f) {
                seen_var = probe_shadow(light_map, width, offset, delta, distance_, false);
            }
        }
        weight = weight * seen_var;
        space = space * seen_var;
        if (max(weight, space) <= 0.0f) {
            continue;
        }
        float4 side = float4(1.0f, n);
        float3 value = float3(0.0f);
        if (lamp_light_flag(head.w, 1)) {
            value = three_dots(light_map, width, offset, side) * lamps[23].xyz;
        }
        if (lamp_light_flag(head.w, 2) && (dot(lamps[24].xyz, lamps[24].xyz) > 0.0f)) {
            value = value + three_dots(light_map, width, offset + 100, side) * lamps[24].xyz;
        }
        if (lamp_light_flag(head.w, 4) && (dot(lamps[25].xyz, lamps[25].xyz) > 0.0f)) {
            value = value + three_dots(light_map, width, offset + 103, side) * lamps[25].xyz;
        }
        float sky = 0.0f;
        if (lamp_light_flag(head.w, 8)) {
            sky = clamp(dot(number(light_map, width, offset + 106), side) / max(0.1f, 0.5f + 0.5f * n.y), 0.0f, 1.0f);
        }
        float4 light = float4(max(value, float3(0.0f)), sky);
        sum = sum + light * weight;
        total += weight;
        if (phone) {
            all_ = all_ + light * space;
            all_total += space;
        }
    }
    float4 result = float4(0.0f);
    if (total > 1e-5f) {
        result = sum / total;
    }
    if (phone && (total < 0.05f)) {
        float4 other = float4(0.0f);
        if (all_total > 1e-5f) {
            other = all_ / all_total;
        }
        result = mix(other, result, smoothstep(0.005f, 0.05f, total));
    }
    bool known = lamp_light_flag(number(light_map, width, 0).w, 8) && inside_grid((place - grid.xyz) * grid.w, cells);
    return float4(result.xyz, select(1.0f, result.w, known));
}

inline __attribute__((always_inline)) S3_Lit grid_light_buf11(constant float4* lamps, texture2d<float> light_map, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float4 from_probes = bounced_buf10(lamps, light_map, place, n);
    S3_Lit lit = S3_Lit{from_probes.xyz * bounce, float3(0.0f), from_probes.w};
    float3 cell_var = floor((place - lamps[21].xyz) * lamps[21].w);
    if (!inside_grid(cell_var, lamps[22].xyz)) {
        return lit;
    }
    int width = int(lamps[22].w);
    float4 head = number(light_map, width, cell_number(cell_var, lamps[22].xyz));
    float power = mix(8.0f, 256.0f, (1.0f - rough) * (1.0f - rough));
    for (int i = 0, i_end41 = int(head.y); i < i_end41; i++) {
        S3_GridLamp lamp = grid_lamp_buf2(lamps, light_map, width, int(head.x) + i * 2, place, n, false, 6);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        float3 between = lamp.way + eye;
        float3 half_ = between * (1.0f / sqrt(max(dot(between, between), 1e-6f)));
        lit.diffuse = lit.diffuse + lamp.light * lamp.facing;
        lit.shine = lit.shine + lamp.light * (lamp.facing * powr(max(dot(n, half_), 0.0f), power) * (power + 8.0f) * 0.04f) * lamp.shines;
    }
    return lit;
}

inline __attribute__((always_inline)) float room_distance_buf12(constant float4* lamps, int row_var, float3 place) {
    float4 turn = lamps[row_var + 3];
    float3 q = place - lamps[row_var].xyz;
    return length(max(abs(float3(q.x * turn.x + q.z * turn.y, q.y, q.z * turn.x - q.x * turn.y)) - lamps[row_var + 1].xyz, float3(0.0f)));
}

inline __attribute__((always_inline)) float room_least_buf13(constant float4* lamps, float3 place) {
    float least = float(0.0f);
    for (int i = 0, i_end42 = min(int(lamps[34].x), 12); i < i_end42; i++) {
        int row_var = 34 + 1 + i * 4;
        float much = lamps[row_var + 3].z;
        if (much > 0.0f) {
            least = max(least, much * (1.0f - smoothstep(0.0f, max(lamps[row_var + 1].w, 0.001f), room_distance_buf12(lamps, row_var, place))));
        }
    }
    return least;
}

inline __attribute__((always_inline)) float room_open_buf14(constant float4* lamps, float3 place, float3 n) {
    float open = float(1.0f);
    for (int i = 0, i_end43 = min(int(lamps[34].x), 12); i < i_end43; i++) {
        int row_var = 34 + 1 + i * 4;
        float w = 1.0f - smoothstep(0.0f, max(lamps[row_var + 1].w, 0.001f), room_distance_buf12(lamps, row_var, place));
        if (w <= 0.0f) {
            continue;
        }
        float inside = lamps[row_var].w;
        float4 door = lamps[row_var + 2];
        if (door.w > 0.0f) {
            float3 way = door.xyz - place;
            float r = length(way);
            float near = 1.0f - smoothstep(0.0f, door.w, r);
            float facing = 0.5f + 0.5f * select(1.0f, dot(n, way) / max(r, 0.0001f), r > 0.0001f);
            inside += (1.0f - inside) * near * near * facing;
        }
        open = min(open, mix(1.0f, inside, w));
    }
    return open;
}

inline __attribute__((always_inline)) S3_Lit lamp_light_material_light_buf15(constant float4* lamps, texture2d<float> light_map, sampler light_sampler, float3 place, float3 n, float3 eye, float rough, float bounce) {
    float open = room_open_buf14(lamps, place, n);
    float least = room_least_buf13(lamps, place);
    if (has_grid_buf3(lamps)) {
        S3_Lit from_grid = grid_light_buf11(lamps, light_map, place, n, eye, rough, bounce);
        from_grid.open = max(from_grid.open * open, least);
        return from_grid;
    }
    S3_Lit lit = S3_Lit{float3(0.0f), float3(0.0f), max(open, least)};
    float gloss = 1.0f - rough;
    if (lamps[0].w > 0.5f) {
        float2 uv = map_uv_buf9(lamps, place.xz);
        float fade = lamps[1].y * map_fade(uv);
        lit.diffuse = light_map.sample(light_sampler, uv, level(0.0f)).xyz * fade * (0.4f + 0.3f * max(n.y, 0.0f));
        if ((lamps[4].x > 0.5f) && (gloss > 0.35f)) {
            float3 r = reflect(-eye, n);
            lit.shine = light_map.sample(light_sampler, map_uv_buf9(lamps, place.xz + r.xz * (1.0f + 2.0f * max(r.y, 0.0f))), level(0.0f)).xyz * (fade * (gloss - 0.35f) * 1.6f);
        }
    }
    float power = mix(8.0f, 256.0f, gloss * gloss);
    for (int i = 0, i_end44 = min(int(lamps[1].x), 8); i < i_end44; i++) {
        S3_Near lamp = near_lamp_buf1(lamps, i, place);
        float facing = max(dot(n, lamp.way), 0.0f);
        lit.diffuse = lit.diffuse + lamps[13 + i].xyz * (lamp.fade * (facing - 0.5f) * 0.6f);
        lit.shine = lit.shine + lamps[13 + i].xyz * (lamp.fade * (facing * powr(max(dot(n, normalize(lamp.way + eye)), 0.0f), power) * (power + 8.0f) * 0.04f));
    }
    lit.diffuse = max(lit.diffuse, float3(0.0f));
    return lit;
}

inline __attribute__((always_inline)) float spot_light_buf16(constant float4* rows, float3 place, texture2d<float> sun_map_spot) {
    float4 h = rows[0] * place.x + rows[1] * place.y + rows[2] * place.z + rows[3];
    if (!(h.w > 0.0f)) {
        return 1.0f;
    }
    float3 q = h.xyz / h.w;
    float4 how = rows[4];
    float2 at = q.xy * 0.5f + 0.5f;
    float2 uv = float2(at.x, select(at.y, 1.0f - at.y, how.z > 0.5f));
    float d = q.z * how.x + how.y - 0.0015f;
    if (((((uv.x < 0.0f) || (uv.y < 0.0f)) || (uv.x > 1.0f)) || (uv.y > 1.0f)) || (!((d >= 0.0f) && (d <= 1.0f)))) {
        return 1.0f;
    }
    float t = how.w * 1.5f;
    return 0.25f * (sun_compare(sun_map_spot, uv + float2(-t, -t), d) + sun_compare(sun_map_spot, uv + float2(t, -t), d) + sun_compare(sun_map_spot, uv + float2(-t, t), d) + sun_compare(sun_map_spot, uv + float2(t, t), d));
}

inline __attribute__((always_inline)) S20_Seen seen_from_buf17(constant float4* rows, int side, float3 d) {
    float4 lens = rows[side + 3];
    float z = dot(rows[side + 2].xyz, d);
    S20_Seen none = S20_Seen{float2(0.0f), -1.0f};
    if ((lens.w < 0.0f) || (!(((((z >= lens.x) && (z <= lens.y)) && (lens.x > 0.0f)) && (lens.y > lens.x)) && (lens.z > 0.0f)))) {
        return none;
    }
    float2 uv = float2(dot(rows[side].xyz, d), dot(rows[side + 1].xyz, d)) / (z * lens.z) * 0.5f + 0.5f;
    float depth = lens.y / (lens.y - lens.x) * (1.0f - lens.x / z);
    if (!local_pages_is_finite(float3(uv, depth))) {
        return none;
    }
    return S20_Seen{uv, max(depth, 0.0f)};
}

inline __attribute__((always_inline)) float local_pages_visible_buf18(constant float4* rows, int first, float3 place, float bias_, texture2d<float> atlas, texture2d_array<float> table) {
    float4 lamp = rows[first];
    float4 layout = rows[first + 1];
    if ((((lamp.w != 1.0f) && (lamp.w != 2.0f)) || (!local_pages_is_finite(place))) || (!((bias_ >= 0.0f) && (bias_ <= 0.05f)))) {
        return -1.0f;
    }
    float3 delta = place - lamp.xyz;
    bool everywhere = lamp.w == 2.0f;
    int side = 0;
    if (everywhere) {
        side = side_of(delta);
    }
    if (side < 0) {
        return -1.0f;
    }
    int from = first + 2 + side * 4;
    S20_Seen seen_var = seen_from_buf17(rows, from, delta);
    if (((((seen_var.depth < 0.0f) || (seen_var.uv.x < 0.0f)) || (seen_var.uv.y < 0.0f)) || (seen_var.uv.x > 1.0f)) || (seen_var.uv.y > 1.0f)) {
        return -1.0f;
    }
    float radius = length(delta);
    float2 middle = seen_var.uv * 16384.0f - 0.5f;
    int2 base = int2(int2(floor(middle)));
    float result = float(0.0f);
    float weight = float(0.0f);
    for (int y = (-1), y_end45 = 3; y < y_end45; y++) {
        for (int x = (-1), x_end46 = 3; x < x_end46; x++) {
            int2 tap = base + int2(x, y);
            float2 w = max(float2(0.0f), 2.0f - abs(float2(float2(tap)) - middle));
            float a = w.x * w.y;
            if (a <= 0.0f) {
                continue;
            }
            int target = from;
            float compare = seen_var.depth;
            if (everywhere) {
                float2 q = 2.0f * (float2(float2(tap)) + 0.5f) / 16384.0f - 1.0f;
                float3 ray = rows[from + 2].xyz + rows[from].xyz * q.x + rows[from + 1].xyz * q.y;
                int next = side_of(ray);
                if (next < 0) {
                    return -1.0f;
                }
                target = first + 2 + next * 4;
                S20_Seen there = seen_from_buf17(rows, target, normalize(ray) * radius);
                if (there.depth < 0.0f) {
                    return -1.0f;
                }
                compare = there.depth;
                if (target != from) {
                    tap = int2(int2(clamp(there.uv * 16384.0f, float2(0.0f), float2(16383.0f))));
                }
            }
            float depth = local_pages_stored(layout, int(rows[target + 3].w), tap, atlas, table);
            if ((depth < 0.0f) || (!((compare >= 0.0f) && (compare <= 1.0f)))) {
                return -1.0f;
            }
            result += step(compare - bias_, depth) * a;
            weight += a;
        }
    }
    if (weight > 0.0f) {
        return result / weight;
    }
    return -1.0f;
}

inline __attribute__((always_inline)) float open_way_buf19(constant float4* rows, int first, float3 place, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    float4 how = rows[first + 3];
    if (how.y >= 0.5f) {
)"
R"(        return 1.0f;
    }
    float open = float(-1.0f);
    if (rows[first + 4].w > 0.0f) {
        open = local_pages_visible_buf18(rows, first + 4, place, 0.0f, atlas, table);
    }
    if (open >= 0.0f) {
        return open;
    }
    if (how.x > 0.5f) {
        return spot_light_buf16(rows, place, sun_map_spot);
    }
    return 1.0f;
}

inline __attribute__((always_inline)) S10_Lamp lamp_at_buf20(constant float4* rows, int i, float3 place, float3 n, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    S10_Lamp none = S10_Lamp{float3(0.0f), float3(0.0f), 0.0f};
    int first = 6 + i * 30;
    float4 from = rows[first];
    float3 delta = from.xyz - place;
    float square = dot(delta, delta);
    if (!((square > 1e-8f) && (square < from.w * from.w))) {
        return none;
    }
    float3 way = delta / sqrt(square);
    float facing = max(dot(n, way), 0.0f);
    if (facing <= 0.0f) {
        return none;
    }
    float fade = 1.0f - square / (from.w * from.w);
    fade *= fade;
    float4 light = rows[first + 1];
    float4 cone = rows[first + 2];
    if (cone.w > (-1.5f)) {
        float inside = smoothstep(cone.w, light.w, dot(-way, cone.xyz));
        fade *= inside * inside;
    }
    if (fade <= 0.0f) {
        return none;
    }
    return S10_Lamp{way, light.xyz * (fade * open_way_buf19(rows, first, place + n * 0.02f, atlas, table, sun_map_spot)), facing};
}

inline __attribute__((always_inline)) S10_Lobes material_light_buf21(constant float4* rows, float3 place, float3 n, float3 eye, float rough, texture2d<float> atlas, texture2d_array<float> table, texture2d<float> sun_map_spot) {
    S10_Lobes lobes = S10_Lobes{float3(0.0f), float3(0.0f)};
    float gloss = 1.0f - clamp(rough, 0.0f, 1.0f);
    float power = mix(8.0f, 256.0f, gloss * gloss);
    for (int i = 0, i_end47 = min(int(rows[5].x), 8); i < i_end47; i++) {
        S10_Lamp lamp = lamp_at_buf20(rows, i, place, n, atlas, table, sun_map_spot);
        if (lamp.facing <= 0.0f) {
            continue;
        }
        lobes.diffuse = lobes.diffuse + lamp.light * lamp.facing;
        lobes.shine = lobes.shine + lamp.light * (lamp.facing * shine_of(n, lamp.way, eye, power) * (power + 8.0f) * 0.04f);
    }
    return lobes;
}

inline __attribute__((always_inline)) float cloud_shade_buf22(constant float4* lamps, float3 place) {
    float much = lamps[3].x;
    if (much <= 0.0f) {
        return 1.0f;
    }
    float4 clouds = lamps[2];
    float2 q = place.xz * clouds.z + clouds.xy;
    float v = (sin(q.x) * sin(q.y * 1.31f) + 0.6f * sin(q.x * 2.13f + q.y * 1.71f + 1.7f) * sin(q.y * 2.37f - q.x * 0.93f)) * 0.4f + 0.5f;
    return 1.0f - smoothstep(1.0f - clouds.w, 1.25f - clouds.w, v) * much;
}

#if defined(NEMI_ICB_PBR)
struct Table {
    texture2d<float> sun_map [[id(0)]];
    sampler idle0 [[id(1)]];
    texture2d<float> base_map [[id(2)]];
    sampler base_sampler [[id(3)]];
    texture2d<float> rough_map [[id(4)]];
    sampler rough_sampler [[id(5)]];
    texture2d<float> normals [[id(6)]];
    sampler normals_sampler [[id(7)]];
    texture2d<float> corners [[id(8)]];
    sampler corners_sampler [[id(9)]];
    texture2d<float> glow [[id(10)]];
    sampler glow_sampler [[id(11)]];
    texture2d<float> team_map [[id(12)]];
    sampler team_sampler [[id(13)]];
    texture2d<float> light_map [[id(18)]];
    sampler light_sampler [[id(19)]];
    texture2d<float> heights [[id(20)]];
    sampler height_sampler [[id(21)]];
    texture2d<float> colours [[id(22)]];
    sampler colours_sampler [[id(23)]];
    texture2d<float> depths [[id(24)]];
    sampler depths_sampler [[id(25)]];
/*table*/
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
    texture2d<float> box_probes [[id(86)]];
#endif
#if defined(NEMI_MODEL_VT)
    texture2d_array<float> atlas [[id(82)]];
    texture2d_array<float> atlas_table [[id(84)]];
#endif
#if defined(VIRTUAL_ALPHA_MASK)
    texture2d<float> alphas [[id(30)]];
    sampler alphas_sampler [[id(31)]];
#endif
    texture2d<float> far_sun_map [[id(48)]];
};
#endif

fragment Drawn fs_main(Corner corner [[stage_in]]
    , bool in_front [[front_facing]]
#if (defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) || defined(NEMI_MESH_STAGE)
    , NEMI_STORED S9_Instance* all_ [[buffer(1)]]
#endif
    , constant View& view [[buffer(2)]]
    , constant S9_Material& material [[buffer(3)]]
#if defined(MATERIAL_PALETTE)
    , constant float4* rows [[buffer(4)]]
#endif
#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(PROBES))) || ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(LIGHTMAP)))
    , constant float4* baked [[buffer(5)]]
#endif
    , constant float4* lamps [[buffer(6)]]
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_MODEL_ENVIRONMENT))
    , constant float4& sky_how [[buffer(7)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
    , constant float4* near_lamps [[buffer(8)]]
#endif
#if defined(NEMI_MODEL_VT)
    , constant float4* pages_how [[buffer(42)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
    , constant float4* boxes [[buffer(44)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> sun_map [[texture(0)]]
#endif
#if !defined(NEMI_ICB_PBR)
    , texture2d<float> base_map [[texture(1)]]
    , sampler base_sampler [[sampler(1)]]
#endif
#if (NEMI_Q >= 1) && !defined(NEMI_ICB_PBR)
    , texture2d<float> rough_map [[texture(2)]]
    , sampler rough_sampler [[sampler(2)]]
#endif
#if (defined(NORMALMAP) && NEMI_Q >= 1) && !defined(NEMI_ICB_PBR)
    , texture2d<float> normals [[texture(3)]]
    , sampler normals_sampler [[sampler(3)]]
#endif
#if ((NEMI_Q >= 2) || ((NEMI_Q >= 1) && (defined(NEMI_SUBSURFACE)))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> corners [[texture(4)]]
    , sampler corners_sampler [[sampler(4)]]
#endif
#if (NEMI_Q >= 1) && !defined(NEMI_ICB_PBR)
    , texture2d<float> glow [[texture(5)]]
    , sampler glow_sampler [[sampler(5)]]
#endif
#if !defined(NEMI_ICB_PBR)
    , texture2d<float> team_map [[texture(6)]]
    , sampler team_sampler [[sampler(6)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(LIGHTMAP))
    , texture2d<float> baked_light [[texture(7)]]
    , sampler baked_sampler [[sampler(7)]]
    , texture2d<float> baked_ways [[texture(8)]]
    , sampler ways_sampler [[sampler(8)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> light_map [[texture(9)]]
#endif
#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))) && !defined(NEMI_ICB_PBR)
    , sampler light_sampler [[sampler(9)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> heights [[texture(10)]]
    , sampler height_sampler [[sampler(10)]]
#endif
#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)) && !defined(NEMI_ICB_PBR)
    , texture2d<float> colours [[texture(11)]]
    , sampler colours_sampler [[sampler(11)]]
    , texture2d<float> depths [[texture(12)]]
    , sampler depths_sampler [[sampler(12)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_MODEL_ENVIRONMENT))
    , texture2d<float> sky_map [[texture(13)]]
    , sampler sky_sampler [[sampler(13)]]
#endif
#if (defined(VIRTUAL_ALPHA_MASK)) && !defined(NEMI_ICB_PBR)
    , texture2d<float> alphas [[texture(15)]]
    , sampler alphas_sampler [[sampler(15)]]
#endif
#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> far_sun_map [[texture(24)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES))
    , texture2d<float> sun_pages_map [[texture(25)]]
    , texture2d_array<float> page_table [[texture(26)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_SUN_PAGES)) && (defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT))
    , texture2d<float> moving_map [[texture(27)]]
    , texture2d_array<float> moving_table [[texture(28)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_PAGE_LAMPS))
    , texture2d<float> lamp_atlas [[texture(PLACE_29)]]
    , texture2d_array<float> lamp_table [[texture(PLACE_30)]]
    , texture2d<float> sun_map_spot [[texture(PLACE_31)]]
#endif
#if (defined(NEMI_MODEL_VT)) && !defined(NEMI_ICB_PBR)
    , texture2d_array<float> atlas [[texture(41)]]
    , texture2d_array<float> atlas_table [[texture(42)]]
#endif
#if ((!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))) && !defined(NEMI_ICB_PBR)
    , texture2d<float> box_probes [[texture(43)]]
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_Q >= 1) && (defined(NEMI_REFLECTION_PROBES))
    , texture2d<float> rooms_map [[texture(44)]]
#endif
#if defined(NEMI_ICB_PBR)
    , constant Table& table [[buffer(8)]]
#endif
) {
#if defined(NEMI_ICB_PBR)
#if !(defined(NEMI_OPAQUE_UNLIT))
    texture2d<float> sun_map = table.sun_map;
#endif
    texture2d<float> base_map = table.base_map;
    sampler base_sampler = table.base_sampler;
#if NEMI_Q >= 1
    texture2d<float> rough_map = table.rough_map;
    sampler rough_sampler = table.rough_sampler;
#endif
#if defined(NORMALMAP) && NEMI_Q >= 1
    texture2d<float> normals = table.normals;
    sampler normals_sampler = table.normals_sampler;
#endif
#if (NEMI_Q >= 2) || ((NEMI_Q >= 1) && (defined(NEMI_SUBSURFACE)))
    texture2d<float> corners = table.corners;
    sampler corners_sampler = table.corners_sampler;
#endif
#if NEMI_Q >= 1
    texture2d<float> glow = table.glow;
    sampler glow_sampler = table.glow_sampler;
#endif
    texture2d<float> team_map = table.team_map;
    sampler team_sampler = table.team_sampler;
#if !(defined(NEMI_OPAQUE_UNLIT))
    texture2d<float> light_map = table.light_map;
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (!defined(NEMI_PAGE_LAMPS))
    sampler light_sampler = table.light_sampler;
#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
    texture2d<float> heights = table.heights;
    sampler height_sampler = table.height_sampler;
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (NEMI_HDR) && (NEMI_Q >= 1)
    texture2d<float> colours = table.colours;
    sampler colours_sampler = table.colours_sampler;
    texture2d<float> depths = table.depths;
    sampler depths_sampler = table.depths_sampler;
#endif
#if defined(VIRTUAL_ALPHA_MASK)
    texture2d<float> alphas = table.alphas;
    sampler alphas_sampler = table.alphas_sampler;
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(NEMI_VULKAN) || defined(__METAL_VERSION__))
    texture2d<float> far_sun_map = table.far_sun_map;
#endif
#if defined(NEMI_MODEL_VT)
    texture2d_array<float> atlas = table.atlas;
    texture2d_array<float> atlas_table = table.atlas_table;
#endif
#if (!(defined(NEMI_OPAQUE_UNLIT))) && (defined(DYNAMIC_GI))
    texture2d<float> box_probes = table.box_probes;
#endif
/*taken*/
#endif
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    S14_Frame frame = view.frame;
    float3 place = corner.place;
    float2 uv = corner.uv;
    float kind = material.uv1.y;
    bool is_flat = (kind > 0.5f) && (kind < 1.5f);
    bool is_skin = (kind > 1.5f) && (kind < 2.5f);
    bool is_eye = (kind > 2.5f) && (kind < 3.5f);
    bool is_hair = (kind > 3.5f) && (kind < 4.5f);
    bool is_cloth = (kind > 4.5f) && (kind < 5.5f);
    float4 optics = material.eye;
    Drawn drawn = Drawn{float4(0.0f)
#if NEMI_SURFACES >= 1
, float4(0.0f)
#endif

#if NEMI_SURFACES >= 2
, float4(0.0f)
#endif

#if NEMI_SURFACES == 2 || NEMI_SURFACES >= 4
, float4(0.0f)
#endif
};
#if NEMI_SURFACES >= 3
    {
        drawn.third = float4(0.0f, 0.0f, 0.0f, -1.0f);
    }
#endif
    float4 tint = float4(0.0f);
    float4 team = float4(0.0f);
    float4 draw = float4(0.0f);
    float4 lod = float4(0.0f);
#if (defined(GL_ES) && defined(NEMI_OPAQUE_UNLIT) && NEMI_INST == 1) || defined(NEMI_MESH_STAGE)
    {
        int number_var = 0;
#if NEMI_INST > 1
        {
            number_var = corner.number;
        }
#endif
)"
R"(        tint = all_[number_var].tint;
        team = all_[number_var].team;
        draw = all_[number_var].draw;
        lod = all_[number_var].lod;
    }
#else
    {
        tint = corner.tint;
        team = corner.team;
        draw = corner.draw;
        lod = corner.lod;
    }
#endif
    float4 row_colour = material.base;
    float metallic = material.pbr.x;
    float rough = material.pbr.y;
#if defined(MATERIAL_PALETTE)
    {
        row_colour = rows[corner.row * 2];
        metallic = rows[corner.row * 2 + 1].x;
        rough = rows[corner.row * 2 + 1].y;
    }
#endif
#if STUDIO_DEBUG_VIEW == 2
    {
        drawn.shown = float4(normalize(corner.n) * 0.5f + 0.5f, 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 3
    {
        drawn.shown = float4(fract(uv), 0.0f, 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 4
    {
        drawn.shown = float4(float3(clamp(length(frame.eye.xyz - place) / 100.0f, 0.0f, 1.0f)), 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 5
    {
        drawn.shown = float4(row_colour.xyz * base_map.sample(base_sampler, uv).xyz, 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 6
    {
        drawn.shown = float4(float3(rough), 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 7
    {
        drawn.shown = float4(float3(metallic), 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 8
    {
        drawn.shown = float4(material.emissive.xyz, 1.0f);
        return drawn;
    }
#endif
#if STUDIO_DEBUG_VIEW == 9
    {
        drawn.shown = float4(fract(abs(place) * 0.05f), 1.0f);
        return drawn;
    }
#endif
#if defined(DRAW_CALL_VIEW)
    {
        drawn.shown = float4(encode(tint.xyz), 1.0f);
        return drawn;
    }
#endif
#if defined(LODFADE)
    {
        float share = pattern(corner.position.xy);
        if (select(share >= lod.x, share < lod.x, lod.y > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
#endif
#if STUDIO_DEBUG_VIEW == 10
    {
        drawn.shown = float4(encode(tint.xyz * (0.3f + 0.7f * abs(dot(normalize(corner.n), normalize(frame.eye.xyz - place))))), 1.0f);
        return drawn;
    }
#endif
#if defined(OUTLINE)
    {
#if defined(ALPHAMASK)
        {
            float alpha = float(0.0f);
#if defined(VIRTUAL_ALPHA_MASK)
            {
                alpha = alphas.sample(alphas_sampler, uv).x;
            }
#else
            {
                alpha = base_map.sample(base_sampler, uv).w;
            }
#endif
            if (alpha * row_colour.w < material.misc.x) {
                {
                    discard_fragment();
                }
            }
        }
#endif
        drawn.shown = float4(encode(team.xyz), tint.w);
        return drawn;
    }
#endif
    float glowing_edge = float(0.0f);
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        if (aperture(corner.position.xy, place, material.reveal, material.axis)) {
            {
                discard_fragment();
            }
        }
        if (draw.y > 0.0f) {
            float order = dust(corner.own);
            if (order < draw.y) {
                {
                    discard_fragment();
                }
            }
            glowing_edge = 1.0f - smoothstep(0.0f, 0.06f, order - draw.y);
        }
    }
#endif
    float3 eye = normalize(frame.eye.xyz - place);
    float2 base_uv = uv;
#if NEMI_Q >= 1
    {
#if !(defined(NEMI_OPAQUE_UNLIT))
        {
            if (is_eye && (optics.z > 0.0f)) {
                base_uv = behind_cornea(uv, optics, material.uv1.z, normalize(corner.n), corner.tangent, eye);
            }
        }
#endif
    }
#endif
    float4 picture = base_map.sample(base_sampler, base_uv);
#if defined(NEMI_MODEL_VT)
    {
        int2 modes = int2(int2(pages_how[0].zw));
#if defined(NEMI_MODEL_VT_LEVELS)
        {
            picture = along_pixel(atlas, base_sampler, atlas_table, base_uv, int(pages_how[0].x), pages_how[0].y, picture, dfdx(base_uv), dfdy(base_uv), pages_how[1].xy, pages_how[1].w, int(pages_how[1].z), int(pages_how[2].x), modes);
        }
#else
        {
            picture = colour_at(atlas, base_sampler, atlas_table, base_uv, int(pages_how[0].x), pages_how[0].y, picture, modes);
        }
#endif
    }
#endif
#if defined(VIRTUAL_ALPHA_MASK)
    {
        picture.w = alphas.sample(alphas_sampler, uv).x;
    }
#endif
    float4 base = row_colour * float4(select(light_of(picture.xyz), clamp(picture.xyz, float3(0.0f), float3(1.0f)), flag(material, 16)), picture.w);
    bool shades = flag(material, 2) || flag(material, 4);
    if (flag(material, 1)) {
        base = base * float4(corner.paint.xyz, select(corner.paint.w, 1.0f, shades));
    }
    int mode = int(material.misc.y + 0.5f);
    float team_mask = float(0.0f);
    if (mode == 2) {
        team_mask = team_map.sample(team_sampler, uv).x;
    }
    Ground ground = in_team(base, picture.w, corner.paint.w, row_colour.w, team_mask, team.xyz, mode, material.misc.z);
    base = float4(ground.colour, ground.alpha);
    S5_Painted painted = S5_Painted{base, float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f)};
#if defined(NEMI_GRAPH)
    {
        float4 clip = frame.view_projection * float4(place, 1.0f);
        {
            float2 sg_uv = uv;
            float3 sg_world = place;
            float3 sg_object = corner.own;
            float3 sg_normal = corner.n;
            float3 sg_view = frame.eye.xyz - place;
            float4 sg_color = corner.paint;
            float sg_time = frame.eye.w;
            float2 sg_screen = clip.xy / max(abs(clip.w), 1e-5f) * 0.5f + 0.5f;
            float4 sg_input = base;
            float4 sg_base = base;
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
        base = painted.base;
    }
#endif
    base = float4(base.xyz * tint.xyz, base.w);
    float iris = float(-1.0f);
    float2 from_iris = (uv - optics.xy) / max(optics.z, 1e-6f);
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
#if NEMI_Q >= 1
        {
            if (is_eye && (optics.z > 0.0f)) {
                iris = length(from_iris);
                base = float4(white_of_eye(base.xyz, from_iris, material.uv1.w), base.w);
            }
        }
#endif
        if (is_hair && (material.uv1.z > 1.5f)) {
            base.w = base.w * hair_cover(material.uv1.z, uv, corner.own, corner.n, corner.tangent.xyz);
        }
#if defined(ALPHAMASK)
        {
            if (base.w < material.misc.x) {
                {
                    discard_fragment();
                }
            }
            base.w = 1.0f;
        }
#else
        {
            if (material.misc.x < 0.0f) {
                float cut = -material.misc.x;
                if (base.w >= cut) {
                    {
                        discard_fragment();
                    }
                }
                base.w = smoothstep(0.0f, 1.0f, base.w / cut);
            }
        }
#endif
    }
#endif
    float3 outward_var = normalize(corner.n);
    float3 smooth_n = select(-outward_var, outward_var, in_front);
    float3 n = smooth_n;
#if defined(NORMALMAP) && NEMI_Q >= 1
    {
        float3 t = normalize(corner.tangent.xyz - n * dot(n, corner.tangent.xyz));
        float3 b = cross(n, t) * corner.tangent.w;
        float2 x_step = dfdx(uv);
        float2 y_step = dfdy(uv);
        float2 texels = float2(float2(int2(int(normals.get_width()), int(normals.get_height()))));
        float wide = max(dot(x_step * texels, x_step * texels), dot(y_step * texels, y_step * texels));
        float filter_ = 1.0f + 3.0f * clamp((wide - 1.0f) / 3.0f, 0.0f, 1.0f);
        float3 found = normals.sample(normals_sampler, uv, gradient2d(x_step * filter_, y_step * filter_)).xyz * 2.0f - 1.0f;
        float up = select(found.z, sqrt(max(0.0f, 1.0f - dot(found.xy, found.xy))), flag(material, 32));
        n = normalize(t * (found.x * material.pbr.z) + b * (found.y * material.pbr.z) + n * up);
    }
#endif
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        if (((optics.z == (-2.0f)) && (optics.w == (-2.0f))) && (optics.x > 0.0f)) {
            bool leaves = false;
#if defined(ALPHAMASK)
            {
                leaves = true;
            }
#endif
            base = float4(snowed(base.xyz, n, place, optics, leaves), base.w);
        }
    }
#endif
    float open = float(1.0f);
    float3 emission = material.emissive.xyz;
#if NEMI_Q >= 1
    {
        float4 found = rough_map.sample(rough_sampler, uv);
        rough = rough * found.y;
        metallic = metallic * found.z;
        float3 shines = glow.sample(glow_sampler, uv).xyz;
        emission = emission * select(light_of(shines), max(shines, float3(0.0f)), flag(material, 8));
    }
#endif
#if NEMI_Q >= 2
    {
        open = mix(1.0f, corners.sample(corners_sampler, uv).x, material.pbr.w);
    }
#endif
    float sheet = clamp(floor(material.light.w) / 255.0f, 0.0f, 1.0f);
    float thick = fract(material.light.w);
    S6_Inner inner = S6_Inner{float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f)};
    float3 inner_colour = float3(0.0f);
    float inner_thick = float(1.0f);
#if defined(NEMI_SUBSURFACE)
    {
        inner = S6_Inner{material.inner, material.inner_tint, material.inner_depth, material.inner_thin, material.inner_map};
        inner_colour = inner.colour.xyz;
        sheet = clamp(inner.thin.x / 255.0f, 0.0f, 1.0f);
#if NEMI_Q >= 1
        {
            if (inner.map.y > 0.5f) {
                float4 found = select(corners.sample(corners_sampler, uv), rough_map.sample(rough_sampler, uv), inner.map.y > 1.5f);
                inner_thick = part(found, int(inner.map.z + 0.5f));
            }
        }
#endif
    }
#endif
#if defined(NEMI_GRAPH)
    {
        if (painted.given.x > 0.5f) {
            rough = painted.surface.x;
        }
        if (painted.given.y > 0.5f) {
            metallic = painted.surface.y;
        }
        if (painted.given.z > 0.5f) {
            open = clamp(painted.surface.z, 0.0f, 1.0f);
        }
        if (painted.emission.w > 0.5f) {
            emission = painted.emission.xyz;
        }
        if (painted.n.w > 0.5f) {
            n = painted.n.xyz / max(length(painted.n.xyz), 1e-5f);
        }
#if defined(NEMI_SUBSURFACE)
        {
            if (painted.under.w > 0.5f) {
                inner_colour = max(painted.under.xyz, float3(0.0f));
            }
            if (painted.depth.y > 0.5f) {
                inner_thick = clamp(painted.depth.x, 0.0f, 1.0f);
            }
            if (painted.depth.w > 0.5f) {
                sheet = clamp(painted.depth.z, 0.0f, 1.0f);
            }
        }
#endif
    }
#endif
#if defined(NEMI_SUBSURFACE)
    {
        thick = inner.depth.w * clamp(inner_thick, 0.0f, 1.0f);
    }
#endif
#if NEMI_SURFACES >= 1
    {
        if (!is_flat) {
            drawn.surface = float4(on_eight(normalize(n)), clamp(select(rough, 1.0f, kind > 1.5f), 0.045f, 1.0f), clamp(metallic, 0.0f, 1.0f));
        }
    }
#endif
#if defined(LUMAWEAVE_SURFACE)
    {
        if (is_flat) {
            {
                discard_fragment();
            }
        }
        drawn.shown = float4(normalize(n), clamp(rough, 0.045f, 1.0f));
        return drawn;
    }
#endif
#if defined(LUMAWEAVE_MATERIAL)
    {
        if (is_flat) {
            {
                discard_fragment();
            }
        }
        drawn.shown = float4(clamp(base.xyz, float3(0.0f), float3(1.0f)), clamp(metallic, 0.0f, 1.0f));
        return drawn;
    }
#endif
    float3 c = base.xyz;
)"
R"(    float4 soft = float4(0.0f, 0.0f, 0.0f, -1.0f);
#if !(defined(NEMI_OPAQUE_UNLIT))
    {
        if (is_flat) {
            if (material.light.w > 0.5f) {
                c = base.xyz * (material.uv1.z + material.uv1.w * clamp(dot(normalize(corner.n), material.light.xyz), 0.0f, 1.0f));
            }
        } else {
            if (shades) {
                open = open * select(corner.paint.w, corner.paint.x, flag(material, 4) && (!in_front));
            }
            if (iris > 0.0f) {
                open = open * mix(1.0f, 0.6f, smoothstep(1.4f, 2.4f, iris));
            }
            rough = clamp(rough, 0.045f, 1.0f);
            float3 x_turn = dfdx(n);
            float3 y_turn = dfdy(n);
            rough = sqrt(sqrt(clamp(rough * rough * rough * rough + min(0.5f * (dot(x_turn, x_turn) + dot(y_turn, y_turn)), 0.18f), 0.0f, 1.0f)));
            metallic = clamp(metallic, 0.0f, 1.0f);
            float3 sun_way = normalize(frame.sun.xyz);
            float facing = max(dot(n, sun_way), 0.0f);
            float behind = max(-dot(n, sun_way), 0.0f);
            float to_eye = max(dot(n, eye), 0.0001f);
            sheet = sheet * (1.0f - metallic);
#if defined(NEMI_SUBSURFACE)
            {
                thick = thick + 0.0f;
            }
#else
            {
                if (kind > 0.5f) {
                    sheet = 0.0f;
                }
            }
#endif
            float3 shadow_n = select(smooth_n, -smooth_n, (sheet > 0.0f) && (dot(smooth_n, sun_way) < 0.0f));
            bool around_var = (kind > 1.5f) && (kind < 4.5f);
            S18_SunPlace at = sun_place(frame, place, shadow_n, sheet > 0.0f);
            float lit = float(1.0f);
            if ((((facing > 0.0f) || (sheet * behind > 0.0f)) || around_var) && (draw.x > 0.5f)) {
                float shade = material.emissive.w;
#if defined(NEMI_VULKAN) || defined(__METAL_VERSION__)
                {
                    lit = whole_sun_light(frame, sun_map, far_sun_map, at, place, shadow_n, corner.position.xy, shade, sheet > 0.0f);
                }
#else
                {
                    lit = sun_light(frame, sun_map, at, corner.position.xy, shade, sheet > 0.0f);
                }
#endif
#if defined(NEMI_SUN_PAGES)
                {
                    if ((sheet <= 0.0f) && (shade <= 0.0f)) {
#if defined(NEMI_SUN_PAGES) && defined(NEMI_SUN_PAGES_SPLIT)
                        {
                            lit = page_light(view.pages, frame, place, shadow_n, lit, sun_pages_map, page_table, true, moving_map, moving_table);
                        }
#else
                        {
                            lit = page_light(view.pages, frame, place, shadow_n, lit, sun_pages_map, page_table, false, sun_pages_map, page_table);
                        }
#endif
                    }
                }
#endif
                lit = min(lit, hill_shadow(frame, heights, height_sampler, place));
            }
            lit = lit * cloud_shade_buf22(lamps, place);
            float3 sun = decode(frame.sun_colour.xyz) * frame.sun.w;
            S3_Lit near = S3_Lit{float3(0.0f), float3(0.0f), 1.0f};
#if defined(NEMI_PAGE_LAMPS)
            {
                S10_Lobes found = material_light_buf21(near_lamps, place, n, eye, rough, lamp_atlas, lamp_table, sun_map_spot);
                near = S3_Lit{found.diffuse, found.shine, room_open_buf14(lamps, place, n)};
            }
#else
            {
                near = lamp_light_material_light_buf15(lamps, light_map, light_sampler, place, n, eye, rough, open);
            }
#endif
            float3 above = decode(frame.sky.xyz) * near.open;
            float3 below = decode(frame.ground.xyz) * near.open;
            float3 all_around = mix(below, above, n.y * 0.5f + 0.5f);
#if defined(NEMI_MODEL_ENVIRONMENT)
            {
                all_around = band(sky_map, sky_sampler, sky_how, n, 4.0f) * near.open;
            }
#endif
            float3 bounced_var = float3(0.0f);
#if defined(DYNAMIC_GI)
            {
                bounced_var = boxes_light_buf7(boxes, box_probes, place, n);
            }
#endif
            float shine_open = float(1.0f);
            int bake_mode = 0;
#if defined(PROBES)
            {
                if (baked[0].w > 0.5f) {
                    float3 found = baked[1].w * max(corner.around_all + corner.around_x * n.x + corner.around_y * n.y + corner.around_z * n.z, float3(0.0f));
                    shine_open = clamp(brightness(found) / max(brightness(all_around), 0.0001f), 0.0f, 1.0f);
                    all_around = found;
                }
            }
#endif
            float3 bake_way = float3(0.0f);
            float bake_weight = float(0.0f);
            float3 bake = float3(0.0f);
#if defined(LIGHTMAP)
            {
                float4 found = baked_light.sample(baked_sampler, corner.light_uv);
                bake = found.xyz * found.w * baked[1].w;
                bake_mode = int(baked[2].w + 0.5f);
                if ((bake_mode == 2) || (baked[0].w > 0.5f)) {
                    float4 more = baked_ways.sample(ways_sampler, corner.light_uv);
                    if (bake_mode == 2) {
                        lit = min(lit, more.x);
                    }
                    if (baked[0].w > 0.5f) {
                        float3 moment = (more.yzw * 255.0f - 128.0f) / 127.0f;
                        bake_weight = min(length(moment), 1.0f);
                        bake_way = moment / max(length(moment), 0.0001f);
                        bake = bake * mix(1.0f, clamp((1.0f + dot(n, bake_way)) / max(1.0f + dot(shadow_n, bake_way), 0.25f), 0.0f, 2.0f), bake_weight);
                    }
                }
                shine_open = clamp(brightness(bake) / max(brightness(all_around), 0.0001f), 0.0f, 1.0f);
                all_around = bake;
            }
#endif
            float3 body = base.xyz * (1.0f - metallic);
            float own_shine = select(select(select(1.0f, 0.25f, is_hair), 0.45f, is_cloth), 0.35f, is_skin);
            float3 straight = select(mix(float3(0.04f), base.xyz, metallic) * own_shine, float3(0.028f), is_skin);
            float3 half_ = normalize(sun_way + eye);
            float to_half = max(dot(n, half_), 0.0f);
            float3 shine = float3(0.0f);
            float3 mirrored = float3(0.0f);
            float3 env = all_around;
            float3 weight = straight * (1.0f - rough) * 0.5f;
            float masks = float(0.0f);
            float3 grazing = float3(0.0f);
            float room_share = float(0.0f);
#if !(NEMI_Q >= 1)
            {
                float e = clamp(2.0f / (rough * rough * rough * rough) - 2.0f, 1.0f, 512.0f);
                shine = straight * powr(to_half, e) * (e + 8.0f) * 0.125f * facing;
                mirrored = straight * all_around * (1.0f - rough) * 0.5f;
            }
#endif
#if NEMI_Q >= 1
            {
                float a2 = rough * rough * rough * rough;
                float d = to_half * to_half * (a2 - 1.0f) + 1.0f;
                float k = (rough + 1.0f) * (rough + 1.0f) * 0.125f;
                masks = 0.25f / ((facing * (1.0f - k) + k) * (to_eye * (1.0f - k) + k));
                grazing = straight + (1.0f - straight) * powr(1.0f - max(dot(sun_way, half_), 0.0f), 5.0f);
                shine = a2 / (3.1415927f * d * d) * masks * grazing * facing * 3.1415927f;
                float env_rough = select(rough, max(rough, 0.65f), is_skin);
                float2 parts = thrown_back(to_eye, env_rough);
                float3 r = reflect(-eye, n);
                env = mix(mix(below, above, clamp(r.y * 0.5f + 0.5f, 0.0f, 1.0f)), all_around, env_rough);
#if defined(NEMI_MODEL_ENVIRONMENT)
                {
                    float band_var = clamp(env_rough, 0.0f, 1.0f) * 3.0f;
                    float low = floor(band_var);
                    env = mix(band(sky_map, sky_sampler, sky_how, r, low), band(sky_map, sky_sampler, sky_how, r, min(low + 1.0f, 3.0f)), fract(band_var)) * near.open;
                    parts = sky_picture_thrown_back(sky_map, sky_sampler, to_eye, env_rough, parts);
                }
#endif
#if defined(NEMI_REFLECTION_PROBES)
                {
                    S13_Room room = seen(view.rooms, rooms_map, linear_clamp, place, r, env_rough);
                    room_share = room.share;
                    if (room_share > 0.0f) {
                        S13_Room then = seen(view.rooms, rooms_map, linear_clamp, place, n, 1.0f);
                        float3 now = all_around + near.diffuse + sun * facing * lit + bounced_var;
                        env = mix(env, room.light * clamp(brightness(now) / max(brightness(then.light), 0.0001f), 0.0f, 1.0f), room_share);
                    }
                }
#endif
                weight = straight * parts.x + parts.y;
                mirrored = env * weight;
            }
#endif
#if defined(LIGHTMAP)
            {
                if (bake_weight > 0.01f) {
                    float3 between = bake_way + eye;
                    float gloss = 1.0f - rough;
                    float turn = max(dot(n, between) / max(length(between), 0.0001f), 0.0f);
                    mirrored = mirrored + straight * bake * (bake_weight * gloss * max(dot(n, bake_way), 0.0f) * powr(min(turn, 1.0f), 2.0f + 126.0f * gloss * gloss));
                }
            }
#endif
            float3 direct = sun * facing * lit;
            float3 passed = float3(1.0f);
#if defined(NEMI_SUBSURFACE)
            {
                passed = through(inner, sun_way, eye, to_eye);
                if ((inner.map.y > 0.5f) && (inner.depth.w == 0.0f)) {
                    passed = passed * exp((-inner.depth.xyz) * clamp(inner_thick, 0.0f, 1.0f));
                }
            }
#endif
            if (sheet > 0.0f) {
                direct = sun * ((1.0f - sheet) * facing + sheet * behind * passed) * lit;
            }
#if defined(LIGHTMAP)
            {
                if (bake_mode == 3) {
                    all_around = max(bake - sun * facing * (1.0f - lit), min(bake, baked[3].xyz));
                    direct = float3(0.0f);
                }
            }
#endif
            mirrored = mirrored * mix(shine_open, 1.0f, room_share);
#if NEMI_SURFACES == 2
            {
                float seen_var = clamp(brightness(mirrored) / max(brightness(env * weight), 1e-6f), 0.0f, 1.0f);
                drawn.third = float4(weight * seen_var * open, 1.0f);
                drawn.fourth = float4(mirrored * open, 1.0f);
            }
#endif
            c = body * (all_around * open + direct) + sun * shine * lit + mirrored * open;
#if defined(DYNAMIC_GI)
            {
                c = c + body * bounced_var * open;
            }
#endif
#if defined(NEMI_SUBSURFACE)
            {
                if (inner.colour.w > 0.0f) {
                    float back = from_behind(inner, n, sun_way);
                    float3 passes = float3(1.0f);
                    if (thick > 0.0f) {
                        passes = float3(0.0f);
                        if (((back > 0.0f) && (draw.x > 0.5f)) && (frame.quality.y > 0.5f)) {
                            float path = way_through(frame, sun_map, place, thick);
                            if (path > 0.0f) {
                                passes = exp((-inner.depth.xyz) * path / inner.depth.w);
                            }
                        }
                    }
                    c = c + body * inner_colour * sun * from_sun(inner, n, sun_way, facing, lit, back, passes, passed) * select(1.0f, open, model_inner_flag(inner, 4));
                }
                if (model_inner_flag(inner, 1)) {
                    c = c + body * from_lamps_buf8(inner, lamps, light_map, place, n, eye, sheet, thick * 0.5f, inner_colour);
                }
                if ((sheet > 0.0f) && model_inner_flag(inner, 2)) {
                    float3 other = mix(below, above, (-n.y) * 0.5f + 0.5f);
#if defined(NEMI_MODEL_ENVIRONMENT)
                    {
)"
R"(                        other = band(sky_map, sky_sampler, sky_how, -n, 4.0f) * near.open;
                    }
#endif
#if defined(PROBES)
                    {
                        other = all_around;
                    }
#endif
#if defined(LIGHTMAP)
                    {
                        other = all_around;
                    }
#endif
                    other = other * passed - all_around;
#if defined(DYNAMIC_GI)
                    {
                        other = other + (boxes_light_buf7(boxes, box_probes, place, -n) * passed - bounced_var);
                    }
#endif
                    c = c + body * sheet * other * open;
                }
            }
#endif
#if !(defined(NEMI_SUBSURFACE))
            {
                if ((material.uv1.z > 0.0f) && (kind < 0.5f)) {
                    float wide = clamp(material.uv1.w, 0.0f, 1.0f);
                    float back = powr(max(dot(-n, sun_way), 0.0f), mix(8.0f, 2.0f, wide));
                    float passes = float(1.0f);
                    if (thick > 0.0f) {
                        passes = 0.0f;
                        if (((back > 0.0f) && (draw.x > 0.5f)) && (frame.quality.y > 0.5f)) {
                            float path = way_through(frame, sun_map, place, thick);
                            if (path > 0.0f) {
                                passes = exp((-3.0f) * path / thick);
                            }
                        }
                    }
                    float more = max((dot(n, sun_way) + wide) / (1.0f + wide), 0.0f) - facing;
                    c = c + body * material.light.xyz * sun * ((max(more, 0.0f) * lit + back * wide * 0.5f * passes) * material.uv1.z) * open;
                }
            }
#endif
#if NEMI_Q >= 1
            {
#if NEMI_HDR
                {
                    if (((frame.view.w > 1.5f) && (kind < 0.5f)) && (rough < 0.8f)) {
                        float3 even = normalize(mix(select(shadow_n, -shadow_n, dot(shadow_n, n) < 0.0f), n, 0.35f));
                        float wide = max(rough, min(2.0f * length(n - even), 0.6f));
                        S15_Hit hit = reflected(frame, colours, colours_sampler, depths, depths_sampler, place + n * 0.02f, even, eye, wide, false);
                        c = c + (hit.colour * weight - mirrored) * open * (hit.sure * (1.0f - smoothstep(0.45f, 0.8f, rough)));
                    }
                }
#endif
            }
#endif
            if (kind < 1.5f) {
                c = c + all_around * open * base.xyz * powr(1.0f - to_eye, 3.0f) * 0.25f;
            }
            c = c + (body * near.diffuse + (straight + 0.15f * own_shine * (1.0f - rough) * (1.0f - metallic)) * near.shine * select(1.0f, 0.35f, is_hair));
            if (is_skin) {
#if !(defined(NEMI_SUBSURFACE))
                {
                    float much = clamp(material.uv1.z, 0.0f, 1.0f);
                    float more = clamp((dot(n, sun_way) + 0.45f * much) / (1.0f + 0.45f * much), 0.0f, 1.0f) - facing;
                    float back = powr(max(dot(-n, sun_way), 0.0f), 3.0f);
                    c = c + sun * lit * (base.xyz * max(more, 0.0f) * much * 0.65f + base.xyz * float3(0.65f, 0.19f, 0.12f) * back * much * 0.12f);
                }
#endif
#if NEMI_Q >= 1
                {
                    float r = max(rough * 0.55f, 0.03f);
                    float a2 = r * r * r * r;
                    float d = to_half * to_half * (a2 - 1.0f) + 1.0f;
                    c = c + sun * lit * (a2 / (3.1415927f * d * d)) * masks * grazing * facing * 3.1415927f * (0.15f + 0.35f * clamp(material.uv1.w, 0.0f, 1.0f));
                }
#else
                {
                    c = c + sun * shine * lit * clamp(material.uv1.w, 0.0f, 1.0f) * 0.12f;
                }
#endif
            }
            if (is_eye) {
                float wet = clamp(material.uv1.w, 0.0f, 1.0f);
                float index = clamp(material.uv1.z, 1.0f, 2.0f);
                float head_on = (index - 1.0f) / (index + 1.0f);
                float film = head_on * head_on + (1.0f - head_on * head_on) * powr(1.0f - clamp(to_eye, 0.0f, 1.0f), 5.0f);
                if (optics.z > 0.0f) {
                    float white = smoothstep(0.68f, 1.1f, iris);
                    float wide = max(length(x_turn), length(y_turn));
                    float power = 1.0f / (1.0f / (mix(105.0f, 820.0f, wet) * mix(1.0f, 0.18f, rough) * mix(1.0f + 0.9f * wet, 0.12f, white)) + wide * wide * 0.25f);
                    float3 points = sun * lit * (powr(to_half, power) * (power + 8.0f) * 0.125f * facing);
                    float3 room = mix(below, above, clamp(reflect(-eye, n).y * 0.5f + 0.5f, 0.0f, 1.0f));
                    float3 focus = float3(0.0f);
#if NEMI_Q >= 1
                    {
                        points = points + lamps_in_eye_buf5(lamps, place, n, eye, power);
                        room = mix(env, room, 0.25f);
                        float3 out = normalize(corner.n);
                        focus = gathered(sun * lit, sun_way, key_light_buf4(lamps, light_map, place, out), from_iris, out, corner.tangent);
                    }
#endif
                    c = base.xyz * (all_around * open + direct + near.diffuse + focus) * (1.0f - film) + points * film * (1.0f - 0.74f * white) + room * film * open;
                } else {
                    c = c + sun * lit * float3(powr(to_half, 96.0f) * (1.0f - rough)) * (0.15f + 0.68f * wet) * (0.25f + 4.0f * film);
                }
            }
            if (is_hair) {
                float3 strand = normalize(corner.tangent.xyz);
                float wide = clamp(material.uv1.w, 0.0f, 1.0f);
                float strength = clamp(material.uv1.z - 2.0f * floor(material.uv1.z * 0.5f), 0.0f, 1.0f);
                if (material.uv1.z > 5.5f) {
                    strength = strength * (0.42f + 0.58f * smoothstep(0.12f, 0.62f, picture.x));
                }
                S3_Key key = key_light_buf4(lamps, light_map, place, n);
                c = c + body * (sun * lit * (hair_light(strand, n, sun_way) - facing) + key.light * (hair_light(strand, n, key.way) - max(dot(n, key.way), 0.0f)));
                c = c + (sun * lit * hair_shine(strand, n, sun_way, eye, base.xyz, wide) + key.light * hair_shine(strand, n, key.way, eye, base.xyz, wide)) * strength;
                c = max(c, float3(0.0f));
            }
            if (is_cloth) {
                float fuzz = clamp(material.uv1.w, 0.07f, 1.0f);
                float sharp = 1.0f / (fuzz * fuzz);
                float lobe = (2.0f + sharp) * powr(max(1.0f - to_half * to_half, 0.0078125f), sharp * 0.5f) / (2.0f * 3.1415927f);
                float seen_var = 1.0f / (4.0f * (facing + to_eye - facing * to_eye) + 0.0001f);
                float3 sheen = mix(base.xyz, float3(1.0f), 0.35f) * clamp(material.uv1.z, 0.0f, 1.0f);
                c = c + sun * lit * sheen * (lobe * seen_var * facing * 3.1415927f);
                c = c + all_around * open * sheen * powr(1.0f - clamp(abs(dot(normalize(corner.n), eye)), 0.0f, 1.0f), 4.0f) * 0.25f;
            }
            soft = float4(body * all_around, sheet);
        }
    }
#endif
    uint hit = uint(max(lod.w - 1.0f, 0.0f));
    float3 flash = select(float3(1.0f, 0.85f, 0.7f), float3(float((hit >> uint(16)) & uint(255)), float((hit >> uint(8)) & uint(255)), float(hit & uint(255))) / 255.0f, lod.w > 0.0f);
    c = c + (emission * (1.0f + night_glow_buf0(lamps)) + team.w * flash + glowing_edge * float3(1.0f, 0.45f, 0.12f) * 3.0f + team.xyz * (draw.w * ground.team));
    float distance_ = length(frame.eye.xyz - place);
    c = fogged(c, decode(frame.fog.xyz), frame.fog.w, distance_);
#if NEMI_SURFACES >= 3 && NEMI_HDR && defined(NEMI_ORDINARY) && !defined(LIGHTMAP) && !defined(PROBES)
    {
        if (((((((((kind >= 0.0f) && (kind < 0.5f)) && (material.uv1.z <= 0.0f)) && (soft.w == 0.0f)) && (open >= 0.0f)) && (open <= 1.0f)) && (base.w * tint.w >= 0.99f)) && (frame.fog.w >= 0.0f)) && is_light(c)) {
            float3 arrives = soft.xyz * exp((-distance_) * frame.fog.w);
            if (is_light(arrives)) {
                drawn.third = float4(arrives, open);
            }
        }
        bool known = ((drawn.third.w >= 0.0f) && (lod.z >= 1.0f)) && (lod.z <= 1048575.0f);
#if NEMI_SURFACES == 4 && !defined(MATERIAL_INSTANCE_PALETTE)
        {
            if (known) {
                drawn.fourth = float4(lod.z - 1024.0f * floor(lod.z / 1024.0f), floor(lod.z / 1024.0f), 1.0f, 0.0f);
            }
        }
#endif
#if NEMI_SURFACES == 5 && !defined(MATERIAL_INSTANCE_PALETTE)
        {
            if (known) {
                drawn.fourth = float4(0.0f, 0.0f, 0.0f, -lod.z);
#if defined(NEMI_OLD_POSE)
                {
                    float long_ = length(corner.old_n);
                    float3 far = abs(corner.old_place);
                    if (((((corner.old_known == 1.0f) && in_front) && (long_ > 1e-8f)) && (long_ < 10000000000.0f)) && (max(max(far.x, far.y), far.z) <= 1000000.0f)) {
                        float2 q = floor(clamp(on_eight(corner.old_n / long_) * 0.5f + 0.5f, float2(0.0f), float2(1.0f)) * 63.0f + 0.5f);
                        drawn.fourth = float4(corner.old_place, lod.z + 4096.0f * (q.x + 64.0f * q.y));
                    }
                }
#endif
            }
        }
#endif
    }
#endif
    float3 toned = tone(c, frame.sky.w > 0.5f);
    float3 shown = toned;
#if !(NEMI_HDR)
    {
        shown = select(sqrt(toned), to_srgb(toned), frame.ground.w > 1.5f);
    }
#endif
    drawn.shown = float4(shown, base.w * tint.w);
    return drawn;
}

)");

} // namespace whole

} // namespace nemi::render::model_draw
