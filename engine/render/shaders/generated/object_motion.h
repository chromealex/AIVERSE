// Made by tools/fledge/shaders.py from object_motion.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::object_motion {

namespace rigid {

inline constexpr const char* kVertex = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { Motion u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec4 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    Motion m = u0;
    Trail _tmp_return = Trail((m.now * vec4(at, 1.0)), (m.before * vec4(at, 1.0)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.before;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { Motion u0; };

uniform highp sampler2D tex0;

smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool hidden(vec4 at_5, vec4 before_2, vec4 params, highp sampler2D depth) {
    vec4 _e11 = textureLod(depth, vec2((at_5.xy / abs(params.xy))), 0.0);
    return ((at_5.z > (_e11.x + 0.0015)) || (before_2.w <= 1e-5));
}

vec4 way(vec4 at_6, vec4 before_3, vec4 params_1) {
    vec2 s = (at_6.xy / abs(params_1.xy));
    vec2 now_2 = vec2(s.x, ((params_1.y < 0.0) ? (1.0 - s.y) : s.y));
    return vec4((now_2 - (((before_3.xy / vec2(before_3.w)) * 0.5) + vec2(0.5))), 1.0, 1.0);
}

void main() {
    Trail trail = Trail(gl_FragCoord, _vs2fs_location0);
    Motion m = u0;
    bool _e8 = hidden(trail.position, trail.before, m.params, tex0);
    if (_e8) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e15 = way(trail.position, trail.before, m.params);
    _fs2p_location0 = _e15;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Motion {
    float4x4 now;
    float4x4 before;
    float4 params;
};

struct Trail {
    float4 position [[position]];
    float4 before [[user(locn0)]];
};

struct rigid_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Trail vs_main(rigid_vertex_in in_ [[stage_in]], constant Motion& m [[buffer(1)]]) {
    float3 at = in_.at;
    return Trail{m.now * float4(at, 1.0f), m.before * float4(at, 1.0f)};
}

inline __attribute__((always_inline)) bool hidden(float4 at, float4 before, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return (at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f) || (before.w <= 1e-5f);
}

inline __attribute__((always_inline)) float4 way(float4 at, float4 before, float4 params) {
    float2 s = at.xy / abs(params.xy);
    float2 now = float2(s.x, select(s.y, 1.0f - s.y, params.y < 0.0f));
    return float4(now - (before.xy / before.w * 0.5f + 0.5f), 1.0f, 1.0f);
}

fragment float4 fs_main(Trail trail [[stage_in]], constant Motion& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    if (hidden(trail.position, trail.before, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return way(trail.position, trail.before, m.params);
}

)");

} // namespace rigid

namespace group {

inline constexpr const char* kVertex = R"(
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { vec4 u0[129]; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec4 _vs2fs_location0;

vec4 by_rows_buf0_(int first, vec3 at_7) {
    vec4 _e4 = u0[first];
    vec4 _e11 = u0[(first + 1)];
    vec4 _e19 = u0[(first + 2)];
    vec4 _e27 = u0[(first + 3)];
    return ((((_e4 * at_7.x) + (_e11 * at_7.y)) + (_e19 * at_7.z)) + _e27);
}

void main() {
    vec3 at_1 = _p2vs_location0;
    uint i_in = uint(gl_InstanceID);
    int i_1 = int(i_in);
    vec4 _e5 = by_rows_buf0_((i_1 * 4), at_1);
    vec4 _e10 = by_rows_buf0_((64 + (i_1 * 4)), at_1);
    Trail _tmp_return = Trail(_e5, _e10);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.before;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { vec4 u0[129]; };

uniform highp sampler2D tex0;

smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool hidden(vec4 at_5, vec4 before_2, vec4 params, highp sampler2D depth) {
    vec4 _e11 = textureLod(depth, vec2((at_5.xy / abs(params.xy))), 0.0);
    return ((at_5.z > (_e11.x + 0.0015)) || (before_2.w <= 1e-5));
}

vec4 way(vec4 at_6, vec4 before_3, vec4 params_1) {
    vec2 s = (at_6.xy / abs(params_1.xy));
    vec2 now_2 = vec2(s.x, ((params_1.y < 0.0) ? (1.0 - s.y) : s.y));
    return vec4((now_2 - (((before_3.xy / vec2(before_3.w)) * 0.5) + vec2(0.5))), 1.0, 1.0);
}

void main() {
    Trail trail_1 = Trail(gl_FragCoord, _vs2fs_location0);
    vec4 _e5 = u0[128];
    bool _e8 = hidden(trail_1.position, trail_1.before, _e5, tex0);
    if (_e8) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e16 = u0[128];
    vec4 _e17 = way(trail_1.position, trail_1.before, _e16);
    _fs2p_location0 = _e17;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Trail {
    float4 position [[position]];
    float4 before [[user(locn0)]];
};

inline __attribute__((always_inline)) bool hidden(float4 at, float4 before, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return (at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f) || (before.w <= 1e-5f);
}

inline __attribute__((always_inline)) float4 way(float4 at, float4 before, float4 params) {
    float2 s = at.xy / abs(params.xy);
    float2 now = float2(s.x, select(s.y, 1.0f - s.y, params.y < 0.0f));
    return float4(now - (before.xy / before.w * 0.5f + 0.5f), 1.0f, 1.0f);
}

inline __attribute__((always_inline)) float4 by_rows_buf0(constant float4* rows, int first, float3 at) {
    return rows[first] * at.x + rows[first + 1] * at.y + rows[first + 2] * at.z + rows[first + 3];
}

struct group_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Trail vs_main(group_vertex_in in_ [[stage_in]], uint i_in [[instance_id]], constant float4* rows [[buffer(1)]]) {
    float3 at = in_.at;
    int i = int(i_in);
    return Trail{by_rows_buf0(rows, i * 4, at), by_rows_buf0(rows, 64 + i * 4, at)};
}

fragment float4 fs_main(Trail trail [[stage_in]], constant float4* rows [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    if (hidden(trail.position, trail.before, rows[128], depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return way(trail.position, trail.before, rows[128]);
}

)");

} // namespace group

namespace posed {

inline constexpr const char* kVertex = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
struct S1_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U3 { vec4 u3[240]; };

layout(std140) uniform U4 { vec4 u4[240]; };

layout(std140) uniform U5 { vec4 u5[6]; };

uniform highp sampler2D tex8;

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 5) in vec4 _p2vs_location5;
layout(location = 6) in vec4 _p2vs_location6;
smooth out vec4 _vs2fs_location0;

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
                int at_8 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b.x;
                vec4 _e32 = u4[at_8];
                b.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b.y;
                vec4 _e42 = u4[(at_8 + 1)];
                b.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b.z;
                vec4 _e52 = u4[(at_8 + 2)];
                b.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S1_Bones _e58 = b;
    return _e58;
}

S1_Bones bones_of_buf1_(vec4 joints_3, vec4 weights_4) {
    S1_Bones b_1 = S1_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_1 = 0;
    vec4 _e10 = shares(weights_4);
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
                float _e21 = part(joints_3, _e20);
                int at_9 = (int((_e21 + 0.5)) * 3);
                vec4 _e29 = b_1.x;
                vec4 _e32 = u3[at_9];
                b_1.x = (_e29 + (_e32 * _e17));
                vec4 _e37 = b_1.y;
                vec4 _e42 = u3[(at_9 + 1)];
                b_1.y = (_e37 + (_e42 * _e17));
                vec4 _e47 = b_1.z;
                vec4 _e52 = u3[(at_9 + 2)];
                b_1.z = (_e47 + (_e52 * _e17));
            }
        }
    }
    S1_Bones _e58 = b_1;
    return _e58;
}

vec3 mixed_buf2_(vec3 p_1, int vertex, int first_1, vec4 info, int wide, highp sampler2D targets) {
    vec3 moved = vec3(0.0);
    int k_2 = 0;
    moved = p_1;
    int own = (vertex - int(info.y));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e52 = k_2;
            k_2 = (_e52 + 1);
        }
        loop_init_2 = false;
        int _e13 = k_2;
        if ((_e13 < 8)) {
        } else {
            break;
        }
        {
            int _e15 = k_2;
            if ((_e15 >= int(info.w))) {
                break;
            }
            int _e20 = k_2;
            vec4 _e25 = u5[(first_1 + (_e20 / 4))];
            int _e26 = k_2;
            float _e29 = part(_e25, (_e26 - 4 * (_e26 / 4)));
            if ((_e29 != 0.0)) {
                int _e34 = k_2;
                int index_4_ = (int(info.x) + (((_e34 * int(info.z)) + own) * 2));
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
    vec4 joints = _p2vs_location5;
    vec4 weights = _p2vs_location6;
    uint index_in = uint(gl_VertexID);
    vec3 now = vec3(0.0);
    vec3 before = vec3(0.0);
    int index = int(index_in);
    Motion m = u0;
    now = at_2;
    before = at_2;
    if ((m.params.w > 0.5)) {
        vec4 _e16 = u5[4];
        float _e20 = u5[5].x;
        vec3 _e25 = mixed_buf2_(at_2, index, 0, _e16, max(int(_e20), 1), tex8);
        now = _e25;
        vec4 _e29 = u5[4];
        float _e33 = u5[5].x;
        vec3 _e38 = mixed_buf2_(at_2, index, 2, _e29, max(int(_e33), 1), tex8);
        before = _e38;
    }
    if ((m.params.z > 0.5)) {
        vec3 _e43 = now;
        S1_Bones _e44 = bones_of_buf1_(joints, weights);
        vec3 _e45 = posed(_e43, _e44);
        now = _e45;
        vec3 _e46 = before;
        S1_Bones _e47 = bones_of_buf0_(joints, weights);
        vec3 _e48 = posed(_e46, _e47);
        before = _e48;
    }
    vec3 _e50 = now;
    vec3 _e55 = before;
    Trail _tmp_return = Trail((m.now * vec4(_e50, 1.0)), (m.before * vec4(_e55, 1.0)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.before;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { Motion u0; };

uniform highp sampler2D tex0;

smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool hidden(vec4 at_5, vec4 before_2, vec4 params, highp sampler2D depth) {
    vec4 _e11 = textureLod(depth, vec2((at_5.xy / abs(params.xy))), 0.0);
    return ((at_5.z > (_e11.x + 0.0015)) || (before_2.w <= 1e-5));
}

vec4 way(vec4 at_6, vec4 before_3, vec4 params_1) {
    vec2 s = (at_6.xy / abs(params_1.xy));
    vec2 now_2 = vec2(s.x, ((params_1.y < 0.0) ? (1.0 - s.y) : s.y));
    return vec4((now_2 - (((before_3.xy / vec2(before_3.w)) * 0.5) + vec2(0.5))), 1.0, 1.0);
}

void main() {
    Trail trail = Trail(gl_FragCoord, _vs2fs_location0);
    Motion m = u0;
    bool _e8 = hidden(trail.position, trail.before, m.params, tex0);
    if (_e8) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e15 = way(trail.position, trail.before, m.params);
    _fs2p_location0 = _e15;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Motion {
    float4x4 now;
    float4x4 before;
    float4 params;
};

struct Trail {
    float4 position [[position]];
    float4 before [[user(locn0)]];
};

struct S1_Bones {
    float4 x;
    float4 y;
    float4 z;
};

inline __attribute__((always_inline)) bool hidden(float4 at, float4 before, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return (at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f) || (before.w <= 1e-5f);
}

inline __attribute__((always_inline)) float4 way(float4 at, float4 before, float4 params) {
    float2 s = at.xy / abs(params.xy);
    float2 now = float2(s.x, select(s.y, 1.0f - s.y, params.y < 0.0f));
    return float4(now - (before.xy / before.w * 0.5f + 0.5f), 1.0f, 1.0f);
}

fragment float4 fs_main(Trail trail [[stage_in]], constant Motion& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    if (hidden(trail.position, trail.before, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return way(trail.position, trail.before, m.params);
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

inline __attribute__((always_inline)) S1_Bones bones_of_buf1(float4 joints, float4 weights, constant float4* rows) {
    S1_Bones b = S1_Bones{float4(0.0f), float4(0.0f), float4(0.0f)};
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

inline __attribute__((always_inline)) float3 mixed_buf2(float3 p, int vertex_, constant float4* rows, int first, float4 info, int wide, texture2d<float> targets) {
    float3 moved = p;
    int own = vertex_ - int(info.y);
    for (int k = 0, k_end3 = 8; k < k_end3; k++) {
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
    uchar4 joints [[attribute(5)]];
    float4 weights [[attribute(6)]];
};

vertex Trail vs_main(posed_vertex_in in_ [[stage_in]], uint index_in [[vertex_id]], constant Motion& m [[buffer(1)]], constant float4* joints_now [[buffer(4)]], constant float4* joints_before [[buffer(5)]], constant float4* morphs [[buffer(6)]], texture2d<float> targets [[texture(8)]]) {
    float3 at = in_.at;
    float4 joints = float4(in_.joints);
    float4 weights = in_.weights;
    int index = int(index_in);
    float3 now = at;
    float3 before = at;
    if (m.params.w > 0.5f) {
        now = mixed_buf2(at, index, morphs, 0, morphs[4], max(int(morphs[5].x), 1), targets);
        before = mixed_buf2(at, index, morphs, 2, morphs[4], max(int(morphs[5].x), 1), targets);
    }
    if (m.params.z > 0.5f) {
        now = posed(now, bones_of_buf1(joints, weights, joints_now));
        before = posed(before, bones_of_buf0(joints, weights, joints_before));
    }
    return Trail{m.now * float4(now, 1.0f), m.before * float4(before, 1.0f)};
}

)");

} // namespace posed

namespace clip {

inline constexpr const char* kVertex = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
struct S1_Bones {
    vec4 x;
    vec4 y;
    vec4 z;
};
layout(std140) uniform U0 { Motion u0; };

layout(std140) uniform U3 { vec4 u3[20]; };

layout(std140) uniform U4 { vec4 u4[2]; };

layout(std140) uniform U5 { vec4 u5[6]; };

uniform highp sampler2D tex7;

uniform highp sampler2D tex8;

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 5) in vec4 _p2vs_location5;
layout(location = 6) in vec4 _p2vs_location6;
smooth out vec4 _vs2fs_location0;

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

S1_Bones bones_of_clip_buf0_(vec4 joints_4, vec4 weights_5, highp sampler2D clips_1, vec4 when_1) {
    S1_Bones b_2 = S1_Bones(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_3 = 0;
    vec4 _e12 = shares(weights_5);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e63 = k_3;
            k_3 = (_e63 + 1);
        }
        loop_init = false;
        int _e16 = k_3;
        if ((_e16 < 4)) {
        } else {
            break;
        }
        {
            int _e18 = k_3;
            float _e19 = part(_e12, _e18);
            if ((_e19 > 0.0)) {
                int _e22 = k_3;
                float _e23 = part(joints_4, _e22);
                int slot = int((_e23 + 0.5));
                vec4 _e31 = u3[(slot / 4)];
                float _e34 = part(_e31, (slot - 4 * (slot / 4)));
                int at_8 = (int((_e34 + 0.5)) * 3);
                vec4 _e42 = b_2.x;
                vec4 _e43 = clip_row(clips_1, at_8, when_1);
                b_2.x = (_e42 + (_e43 * _e19));
                vec4 _e48 = b_2.y;
                vec4 _e51 = clip_row(clips_1, (at_8 + 1), when_1);
                b_2.y = (_e48 + (_e51 * _e19));
                vec4 _e56 = b_2.z;
                vec4 _e59 = clip_row(clips_1, (at_8 + 2), when_1);
                b_2.z = (_e56 + (_e59 * _e19));
            }
        }
    }
    S1_Bones _e65 = b_2;
    return _e65;
}

vec3 mixed_buf1_(vec3 p_2, int vertex_1, int first_2, vec4 info_1, int wide_1, highp sampler2D targets_1) {
    vec3 moved_1 = vec3(0.0);
    int k_4 = 0;
    moved_1 = p_2;
    int own = (vertex_1 - int(info_1.y));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e52 = k_4;
            k_4 = (_e52 + 1);
        }
        loop_init_1 = false;
        int _e13 = k_4;
        if ((_e13 < 8)) {
        } else {
            break;
        }
        {
            int _e15 = k_4;
            if ((_e15 >= int(info_1.w))) {
                break;
            }
            int _e20 = k_4;
            vec4 _e25 = u5[(first_2 + (_e20 / 4))];
            int _e26 = k_4;
            float _e29 = part(_e25, (_e26 - 4 * (_e26 / 4)));
            if ((_e29 != 0.0)) {
                int _e34 = k_4;
                int index_8_ = (int(info_1.x) + (((_e34 * int(info_1.z)) + own) * 2));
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
    vec4 joints_1 = _p2vs_location5;
    vec4 weights_1 = _p2vs_location6;
    uint index_in_1 = uint(gl_VertexID);
    vec3 now_1 = vec3(0.0);
    vec3 before_1 = vec3(0.0);
    int index = int(index_in_1);
    Motion m = u0;
    now_1 = at_3;
    before_1 = at_3;
    if ((m.params.z > 0.5)) {
        vec4 _e16 = u5[4];
        float _e20 = u5[5].x;
        vec3 _e25 = mixed_buf1_(at_3, index, 0, _e16, max(int(_e20), 1), tex8);
        now_1 = _e25;
        vec4 _e29 = u5[4];
        float _e33 = u5[5].x;
        vec3 _e38 = mixed_buf1_(at_3, index, 2, _e29, max(int(_e33), 1), tex8);
        before_1 = _e38;
    }
    vec3 _e39 = now_1;
    vec4 _e43 = u4[0];
    S1_Bones _e44 = bones_of_clip_buf0_(joints_1, weights_1, tex7, _e43);
    vec3 _e45 = posed(_e39, _e44);
    now_1 = _e45;
    vec3 _e46 = before_1;
    vec4 _e50 = u4[1];
    S1_Bones _e51 = bones_of_clip_buf0_(joints_1, weights_1, tex7, _e50);
    vec3 _e52 = posed(_e46, _e51);
    before_1 = _e52;
    vec3 _e54 = now_1;
    vec3 _e59 = before_1;
    Trail _tmp_return = Trail((m.now * vec4(_e54, 1.0)), (m.before * vec4(_e59, 1.0)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.before;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Motion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
};
struct Trail {
    vec4 position;
    vec4 before;
};
layout(std140) uniform U0 { Motion u0; };

uniform highp sampler2D tex0;

smooth in vec4 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

bool hidden(vec4 at_5, vec4 before_2, vec4 params, highp sampler2D depth) {
    vec4 _e11 = textureLod(depth, vec2((at_5.xy / abs(params.xy))), 0.0);
    return ((at_5.z > (_e11.x + 0.0015)) || (before_2.w <= 1e-5));
}

vec4 way(vec4 at_6, vec4 before_3, vec4 params_1) {
    vec2 s = (at_6.xy / abs(params_1.xy));
    vec2 now_2 = vec2(s.x, ((params_1.y < 0.0) ? (1.0 - s.y) : s.y));
    return vec4((now_2 - (((before_3.xy / vec2(before_3.w)) * 0.5) + vec2(0.5))), 1.0, 1.0);
}

void main() {
    Trail trail = Trail(gl_FragCoord, _vs2fs_location0);
    Motion m = u0;
    bool _e8 = hidden(trail.position, trail.before, m.params, tex0);
    if (_e8) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e15 = way(trail.position, trail.before, m.params);
    _fs2p_location0 = _e15;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Motion {
    float4x4 now;
    float4x4 before;
    float4 params;
};

struct Trail {
    float4 position [[position]];
    float4 before [[user(locn0)]];
};

struct S1_Bones {
    float4 x;
    float4 y;
    float4 z;
};

inline __attribute__((always_inline)) bool hidden(float4 at, float4 before, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return (at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f) || (before.w <= 1e-5f);
}

inline __attribute__((always_inline)) float4 way(float4 at, float4 before, float4 params) {
    float2 s = at.xy / abs(params.xy);
    float2 now = float2(s.x, select(s.y, 1.0f - s.y, params.y < 0.0f));
    return float4(now - (before.xy / before.w * 0.5f + 0.5f), 1.0f, 1.0f);
}

fragment float4 fs_main(Trail trail [[stage_in]], constant Motion& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]]) {
    if (hidden(trail.position, trail.before, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return way(trail.position, trail.before, m.params);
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
    for (int k = 0, k_end4 = 4; k < k_end4; k++) {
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

inline __attribute__((always_inline)) float3 mixed_buf1(float3 p, int vertex_, constant float4* rows, int first, float4 info, int wide, texture2d<float> targets) {
    float3 moved = p;
    int own = vertex_ - int(info.y);
    for (int k = 0, k_end5 = 8; k < k_end5; k++) {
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
    uchar4 joints [[attribute(5)]];
    float4 weights [[attribute(6)]];
};

vertex Trail vs_main(clip_vertex_in in_ [[stage_in]], uint index_in [[vertex_id]], constant Motion& m [[buffer(1)]], constant float4* palette [[buffer(4)]], constant float4* when [[buffer(5)]], constant float4* morphs [[buffer(6)]], texture2d<float> clips [[texture(7)]], texture2d<float> targets [[texture(8)]]) {
    float3 at = in_.at;
    float4 joints = float4(in_.joints);
    float4 weights = in_.weights;
    int index = int(index_in);
    float3 now = at;
    float3 before = at;
    if (m.params.z > 0.5f) {
        now = mixed_buf1(at, index, morphs, 0, morphs[4], max(int(morphs[5].x), 1), targets);
        before = mixed_buf1(at, index, morphs, 2, morphs[4], max(int(morphs[5].x), 1), targets);
    }
    now = posed(now, bones_of_clip_buf0(joints, weights, palette, clips, when[0]));
    before = posed(before, bones_of_clip_buf0(joints, weights, palette, clips, when[1]));
    return Trail{m.now * float4(now, 1.0f), m.before * float4(before, 1.0f)};
}

)");

} // namespace clip

namespace masked {

inline constexpr const char* kVertex = R"(
struct MaskedMotion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
    vec4 uv0_;
    vec4 uv1_;
};
struct MaskedTrail {
    vec4 position;
    vec4 before;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { MaskedMotion u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
layout(location = 4) in vec4 _p2vs_location4;
smooth out vec4 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;
smooth out float _vs2fs_location2;

void main() {
    vec3 at_4 = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    vec4 paint = _p2vs_location4;
    MaskedMotion m = u0;
    vec4 uv0_11_ = m.uv0_;
    vec4 uv1_12_ = m.uv1_;
    vec2 q_13_ = (uv * uv0_11_.zw);
    float c_14_ = cos(uv1_12_.x);
    float s_15_ = sin(uv1_12_.x);
    MaskedTrail _tmp_return = MaskedTrail((m.now * vec4(at_4, 1.0)), (m.before * vec4(at_4, 1.0)), (vec2(((c_14_ * q_13_.x) + (s_15_ * q_13_.y)), ((-(s_15_) * q_13_.x) + (c_14_ * q_13_.y))) + uv0_11_.xy), ((m.uv1_.w >= 0.5) ? paint.w : 1.0));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.before;
    _vs2fs_location1 = _tmp_return.uv;
    _vs2fs_location2 = _tmp_return.alpha;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct MaskedMotion {
    mat4x4 now;
    mat4x4 before;
    vec4 params;
    vec4 uv0_;
    vec4 uv1_;
};
struct MaskedTrail {
    vec4 position;
    vec4 before;
    vec2 uv;
    float alpha;
};
layout(std140) uniform U0 { MaskedMotion u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec4 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
smooth in float _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

bool hidden(vec4 at_5, vec4 before_2, vec4 params, highp sampler2D depth) {
    vec4 _e11 = textureLod(depth, vec2((at_5.xy / abs(params.xy))), 0.0);
    return ((at_5.z > (_e11.x + 0.0015)) || (before_2.w <= 1e-5));
}

vec4 way(vec4 at_6, vec4 before_3, vec4 params_1) {
    vec2 s = (at_6.xy / abs(params_1.xy));
    vec2 now_2 = vec2(s.x, ((params_1.y < 0.0) ? (1.0 - s.y) : s.y));
    return vec4((now_2 - (((before_3.xy / vec2(before_3.w)) * 0.5) + vec2(0.5))), 1.0, 1.0);
}

void main() {
    MaskedTrail trail_2 = MaskedTrail(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    MaskedMotion m = u0;
    vec4 _e6 = texture(tex1, vec2(trail_2.uv));
    if ((((_e6.w * m.uv1_.z) * trail_2.alpha) < m.uv1_.y)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    bool _e24 = hidden(trail_2.position, trail_2.before, m.params, tex0);
    if (_e24) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    vec4 _e31 = way(trail_2.position, trail_2.before, m.params);
    _fs2p_location0 = _e31;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct MaskedMotion {
    float4x4 now;
    float4x4 before;
    float4 params;
    float4 uv0;
    float4 uv1;
};

struct MaskedTrail {
    float4 position [[position]];
    float4 before [[user(locn0)]];
    float2 uv [[user(locn1)]];
    float alpha [[user(locn2)]];
};

inline __attribute__((always_inline)) bool hidden(float4 at, float4 before, float4 params, texture2d<float> depth, sampler depth_sampler) {
    return (at.z > depth.sample(depth_sampler, at.xy / abs(params.xy), level(0.0f)).x + 0.0015f) || (before.w <= 1e-5f);
}

inline __attribute__((always_inline)) float4 way(float4 at, float4 before, float4 params) {
    float2 s = at.xy / abs(params.xy);
    float2 now = float2(s.x, select(s.y, 1.0f - s.y, params.y < 0.0f));
    return float4(now - (before.xy / before.w * 0.5f + 0.5f), 1.0f, 1.0f);
}

inline __attribute__((always_inline)) float2 turned(float2 uv, float4 uv0, float4 uv1) {
    float2 q = uv * uv0.zw;
    float c = cos(uv1.x);
    float s = sin(uv1.x);
    return float2(c * q.x + s * q.y, (-s) * q.x + c * q.y) + uv0.xy;
}

struct masked_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
    float4 paint [[attribute(4)]];
};

vertex MaskedTrail vs_main(masked_vertex_in in_ [[stage_in]], constant MaskedMotion& m [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    float4 paint = in_.paint;
    return MaskedTrail{m.now * float4(at, 1.0f), m.before * float4(at, 1.0f), turned(uv, m.uv0, m.uv1), select(1.0f, paint.w, m.uv1.w >= 0.5f)};
}

fragment float4 fs_main(MaskedTrail trail [[stage_in]], constant MaskedMotion& m [[buffer(1)]], texture2d<float> depth [[texture(0)]], sampler depth_sampler [[sampler(0)]], texture2d<float> base [[texture(1)]], sampler base_sampler [[sampler(1)]]) {
    if (base.sample(base_sampler, trail.uv).w * m.uv1.z * trail.alpha < m.uv1.y) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    if (hidden(trail.position, trail.before, m.params, depth, depth_sampler)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    return way(trail.position, trail.before, m.params);
}
)");

} // namespace masked

} // namespace nemi::render::object_motion
