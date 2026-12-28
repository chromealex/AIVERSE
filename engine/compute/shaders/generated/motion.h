// Made by tools/fledge/shaders.py from motion.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::motion {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 counts;
    uint4 at;
    uint4 more;
};

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 place;
    float4 turn;
    float4 scale;
};

)"),
NEMI_MSL_SOURCE(R"(struct Rows {
    float4 x;
    float4 y;
    float4 z;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 still() {
    return float4(0.0f, 0.0f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 unit(float4 q) {
    float l = sqrt(dot(q, q));
    if (l > 1e-8f) {
        return q * (1.0f / l);
    }
    return still();
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 near(float4 a, float4 b, float t) {
    float4 to = b;
    if (dot(a, b) < 0.0f) {
        to = -b;
    }
    return unit(a + (to - a) * t);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 between(float4 a, float4 b, float t) {
    float4 to = b;
    float d = dot(a, b);
    if (d < 0.0f) {
        to = -b;
        d = -d;
    }
    if (d > 0.9995f) {
        return unit(a + (to - a) * t);
    }
    float angle = acos(d);
    float s = sin(angle);
    return a * (sin((1.0f - t) * angle) / s) + to * (sin(t * angle) / s);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 after(float4 a, float4 b) {
    return float4(a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 direction(float3 a) {
    float l = length(a);
    if (l > 1e-8f) {
        return a * (1.0f / l);
    }
    return float3(0.0f, 1.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 about(float3 axis, float angle) {
    return float4(direction(axis) * sin(angle * 0.5f), cos(angle * 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Rows rows(float3 t, float4 q, float3 s) {
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.x * q.y;
    float xz = q.x * q.z;
    float yz = q.y * q.z;
    float wx = q.w * q.x;
    float wy = q.w * q.y;
    float wz = q.w * q.z;
    return Rows{float4((1.0f - 2.0f * (yy + zz)) * s.x, 2.0f * (xy - wz) * s.y, 2.0f * (xz + wy) * s.z, t.x), float4(2.0f * (xy + wz) * s.x, (1.0f - 2.0f * (xx + zz)) * s.y, 2.0f * (yz - wx) * s.z, t.y), float4(2.0f * (xz - wy) * s.x, 2.0f * (yz + wx) * s.y, (1.0f - 2.0f * (xx + yy)) * s.z, t.z)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 row_by(float4 a, float4 b0, float4 b1, float4 b2) {
    return float4(a.x * b0.x + a.y * b1.x + a.z * b2.x, a.x * b0.y + a.y * b1.y + a.z * b2.y, a.x * b0.z + a.y * b1.z + a.z * b2.z, a.x * b0.w + a.y * b1.w + a.z * b2.w + a.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 from_axes(float3 x, float3 y, float3 z) {
    float sum = x.x + y.y + z.z;
    if (sum > 0.0f) {
        float s = sqrt(sum + 1.0f) * 2.0f;
        return unit(float4((y.z - z.y) / s, (z.x - x.z) / s, (x.y - y.x) / s, 0.25f * s));
    }
    if ((x.x > y.y) && (x.x > z.z)) {
        float s = sqrt(1.0f + x.x - y.y - z.z) * 2.0f;
        return unit(float4(0.25f * s, (y.x + x.y) / s, (z.x + x.z) / s, (y.z - z.y) / s));
    }
    if (y.y > z.z) {
        float s = sqrt(1.0f + y.y - x.x - z.z) * 2.0f;
        return unit(float4((y.x + x.y) / s, 0.25f * s, (z.y + y.z) / s, (z.x - x.z) / s));
    }
    float s = sqrt(1.0f + z.z - x.x - y.y) * 2.0f;
    return unit(float4((z.x + x.z) / s, (z.y + y.z) / s, 0.25f * s, (x.y - y.x) / s));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 turned(float4 q, float3 v) {
    float3 t = cross(q.xyz, v) * 2.0f;
    return v + t * q.w + cross(q.xyz, t);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 back(float4 q) {
    return float4(-q.x, -q.y, -q.z, q.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 any_side(float3 a) {
    if (abs(a.y) < 0.9f) {
        return float3(0.0f, 1.0f, 0.0f);
    }
    return float3(1.0f, 0.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 swing(float3 a, float3 b) {
    float3 x = direction(a);
    float3 y = direction(b);
    float d = clamp(dot(x, y), -1.0f, 1.0f);
    if (d < (-0.99999f)) {
        return about(direction(cross(x, any_side(x))), 3.1415927f);
    }
    return unit(float4(cross(x, y), 1.0f + d));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void place_nodes_buf0(const device uint4* meta, device float4* pose, device float4* world, Params params, uint base) {
    for (int k = 0, k_end1 = int(params.info.w); k < k_end1; k++) {
        uint node = meta[params.at.x + uint(k)].x;
        uint above = meta[node].x;
        uint at = base + (node * 3u);
        Rows own = rows(pose[at].xyz, pose[at + 1u], pose[at + 2u].xyz);
        if (above > 0u) {
            uint up = base + ((above - 1u) * 3u);
            own = Rows{row_by(world[up], own.x, own.y, own.z), row_by(world[up + 1u], own.x, own.y, own.z), row_by(world[up + 2u], own.x, own.y, own.z)};
        }
        world[at] = own.x;
        world[at + 1u] = own.y;
        world[at + 2u] = own.z;
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 turn_of_buf1(device float4* world, uint at) {
    float4 x = world[at];
    float4 y = world[at + 1u];
    float4 z = world[at + 2u];
    return from_axes(direction(float3(x.x, y.x, z.x)), direction(float3(x.y, y.y, z.y)), direction(float3(x.z, y.z, z.z)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 turn_above_buf2(const device uint4* meta, device float4* world, uint node, uint base) {
    uint above = meta[node].x;
    if (above == 0u) {
        return still();
    }
    return turn_of_buf1(world, base + ((above - 1u) * 3u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 place_of_buf3(device float4* world, uint at) {
    return float3(world[at].w, world[at + 1u].w, world[at + 2u].w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void swing_node_buf4(device float4* pose, device float4* world, uint at, float4 by) {
    float4 now = turn_of_buf1(world, at);
    pose[at + 1u] = unit(after(after(after(pose[at + 1u], back(now)), by), now));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 key_buf5(const device float* data, uint at, bool four) {
    float w = 0.0f;
    if (four) {
        w = data[at + 3u];
    }
    return float4(data[at], data[at + 1u], data[at + 2u], w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Node changed_buf6(const device uint4* meta, const device float* data, Params params, uint4 pose, uint node, Node before) {
    Node now = before;
    for (int k = 0, k_end2 = int(pose.y); k < k_end2; k++) {
        uint4 change = meta[(params.more.x + pose.x) + uint(k)];
        if (change.x != node) {
            continue;
        }
        uint d = change.z;
        if ((change.y & 1u) != 0u) {
            now.place = key_buf5(data, d, false);
        }
        if ((change.y & 2u) != 0u) {
            now.turn = key_buf5(data, d + 3u, true);
        }
        if ((change.y & 4u) != 0u) {
            now.scale = key_buf5(data, d + 7u, false);
        }
    }
    return now;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 channel_buf7(const device float* data, uint4 a, uint4 b, float t) {
    bool is_turn = a.y == 1u;
    uint values = b.y + b.w;
    uint last = a.w - 1u;
    if ((t <= data[b.x]) || (a.w == 1u)) {
        return key_buf5(data, values, is_turn);
    }
    if (t >= data[b.x + last]) {
        return key_buf5(data, values + (last * b.z), is_turn);
    }
    uint low = uint(0);
    uint high = a.w;
    while (low < high) {
        uint middle = (low + high) / 2u;
        if (t < data[b.x + middle]) {
            high = middle;
        } else {
            low = middle + 1u;
        }
    }
    uint k = low - 1u;
    float start = data[b.x + k];
    float time = data[(b.x + k) + 1u] - start;
    float u = 0.0f;
    if (time > 0.0f) {
        u = (t - start) / time;
    }
    float4 from = key_buf5(data, values + (k * b.z), is_turn);
    float4 to = key_buf5(data, values + ((k + 1u) * b.z), is_turn);
    if (a.z == 0u) {
        return from;
    }
    if (a.z == 2u) {
        uint size_ = uint(3);
        if (is_turn) {
            size_ = uint(4);
        }
        float u2 = u * u;
        float u3 = u2 * u;
        float4 leave = key_buf5(data, (b.y + (2u * size_)) + (k * b.z), is_turn) * time;
        float4 come = key_buf5(data, b.y + ((k + 1u) * b.z), is_turn) * time;
        float4 v = from * (2.0f * u3 - 3.0f * u2 + 1.0f) + leave * (u3 - 2.0f * u2 + u) + to * ((-2.0f) * u3 + 3.0f * u2) + come * (u3 - u2);
        if (is_turn) {
            return unit(v);
        }
        return v;
    }
    if (is_turn) {
        return near(from, to, u);
    }
    return from + (to - from) * u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* meta [[buffer(0)]], const device float* data [[buffer(1)]], const device float4* plan [[buffer(2)]], device float4* pose [[buffer(3)]], device float4* world [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    uint f = params.info.x + id.x;
    if (f >= params.info.z) {
        return;
    }
    uint nodes = params.info.w;
    uint base = (f * nodes) * 3u;
    uint clips = params.counts.x;
    uint frame = f * params.counts.z;
    for (int n = 0, n_end3 = int(nodes); n < n_end3; n++) {
        uint from = uint(n) * 10u;
        uint at = base + (uint(n) * 3u);
        pose[at] = key_buf5(data, from, false);
        pose[at + 1u] = key_buf5(data, from + 3u, true);
        pose[at + 2u] = key_buf5(data, from + 7u, false);
    }
    for (int c = 0, c_end4 = int(clips); c < c_end4; c++) {
        float4 clip_use = plan[(frame + 2u) + uint(c)];
        float weight = clip_use.y;
        if (weight <= 0.0f) {
            continue;
        }
        uint4 clip = meta[params.at.y + uint(c)];
        for (int k = 0, k_end5 = int(clip.y); k < k_end5; k++) {
            uint i = params.at.z + ((clip.x + uint(k)) * 2u);
            uint4 a = meta[i];
            if (((a.w == 0u) || (a.y > 2u)) || (a.x >= nodes)) {
                continue;
            }
            float4 v = channel_buf7(data, a, meta[i + 1u], clip_use.x);
            uint at = (base + (a.x * 3u)) + a.y;
            if (weight < 1.0f) {
                float4 now = pose[at];
                if (a.y == 1u) {
                    v = near(now, v, weight);
                } else {
                    v = now + (v - now) * weight;
                }
            }
            pose[at] = v;
        }
    }
    float4 keys = plan[frame];
    if (keys.x >= 0.0f) {
        uint4 first = meta[params.at.w + uint(keys.x)];
        uint4 second = meta[params.at.w + uint(max(keys.y, 0.0f))];
        bool is_one = (int(keys.x) == int(keys.y)) || (keys.z <= 0.0f);
        for (int n = 0, n_end6 = int(nodes); n < n_end6; n++) {
            uint at = base + (uint(n) * 3u);
            Node old = Node{pose[at], pose[at + 1u], pose[at + 2u]};
            Node now = changed_buf6(meta, data, params, first, uint(n), old);
            if (!is_one) {
                Node to = changed_buf6(meta, data, params, second, uint(n), old);
                now.place = now.place + (to.place - now.place) * keys.z;
                now.turn = between(now.turn, to.turn, keys.z);
                now.scale = now.scale + (to.scale - now.scale) * keys.z;
            }
            pose[at] = now.place;
            pose[at + 1u] = now.turn;
            pose[at + 2u] = now.scale;
        }
    }
    if ((params.more.z != 0u) && (params.counts.w > 0u)) {
        uint root = params.counts.w - 1u;
        float4 move_ = plan[frame + 1u];
        uint at = base + (root * 3u);
        pose[at] = float4(data[root * 10u] + move_.x, pose[at].y + move_.y, data[(root * 10u) + 2u] + move_.z, 0.0f);
        pose[at + 1u] = unit(after(about(float3(0.0f, 1.0f, 0.0f), move_.w), pose[at + 1u]));
    }
    place_nodes_buf0(meta, pose, world, params, base);
    for (int e = 0, e_end7 = int(params.counts.y); e < e_end7; e++) {
        uint4 target = meta[params.more.y + uint(e)];
        uint place = ((frame + 2u) + clips) + (uint(e) * 3u);
        float4 goal = plan[place];
        if (goal.w <= 0.0f) {
            continue;
        }
        uint end = base + (target.x * 3u);
        if (target.w == 0u) {
            float3 d = (goal.xyz - place_of_buf3(world, end)) * goal.w;
            float4 above = turn_above_buf2(meta, world, target.x, base);
            pose[end] = float4(pose[end].xyz + turned(back(above), d), 0.0f);
            place_nodes_buf0(meta, pose, world, params, base);
        } else if (target.w == 1u) {
            uint top = base + (target.z * 3u);
            uint middle = base + (target.y * 3u);
            float3 a = place_of_buf3(world, top);
            float3 b = place_of_buf3(world, middle);
            float3 c = place_of_buf3(world, end);
            float upper = length(b - a);
            float lower = length(c - b);
            if ((upper >= 1e-5f) && (lower >= 1e-5f)) {
                float3 pole = b + (b - (a + c) * 0.5f);
                float3 way = goal.xyz - a;
                if (length(way) < 1e-6f) {
                    way = c - a;
                }
                if (length(way) < 1e-6f) {
                    way = b - a;
                }
                way = direction(way);
                float far = clamp(length(goal.xyz - a), abs(upper - lower) + 1e-6f, upper + lower - 1e-6f);
                float3 side = pole - a - way * dot(pole - a, way);
                if (length(side) < 1e-6f) {
                    side = b - a - way * dot(b - a, way);
                }
                if (length(side) < 1e-6f) {
                    side = any_side(way) - way * dot(any_side(way), way);
                }
                side = direction(side);
                float along = (upper * upper - lower * lower + far * far) / (2.0f * far);
                float height = sqrt(max(0.0f, upper * upper - along * along));
                float4 old_top = pose[top + 1u];
                float4 old_middle = pose[middle + 1u];
                swing_node_buf4(pose, world, top, swing(b - a, way * along + side * height));
                place_nodes_buf0(meta, pose, world, params, base);
                float3 joint = place_of_buf3(world, middle);
                swing_node_buf4(pose, world, middle, swing(place_of_buf3(world, end) - joint, a + way * far - joint));
                float part = clamp(goal.w, 0.0f, 1.0f);
                pose[top + 1u] = near(old_top, pose[top + 1u], part);
                pose[middle + 1u] = near(old_middle, pose[middle + 1u], part);
                place_nodes_buf0(meta, pose, world, params, base);
            }
        }
        if (plan[place + 2u].x > 0.0f) {
            float4 above = turn_above_buf2(meta, world, target.x, base);
            pose[end + 1u] = between(pose[end + 1u], unit(after(back(above), plan[place + 1u])), goal.w);
            place_nodes_buf0(meta, pose, world, params, base);
        }
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 counts;
    uvec4 at;
    uvec4 more;
};
struct Node {
    vec4 place;
    vec4 turn;
    vec4 scale;
};
struct Rows {
    vec4 x;
    vec4 y;
    vec4 z;
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_meta[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_data[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_plan[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_pose[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { vec4 b_world[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 still() {
    return vec4(0.0, 0.0, 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 unit(vec4 q) {
    float l = sqrt(dot(q, q));
    if ((l > 1e-8)) {
        return (q * (1.0 / l));
    }
    vec4 _e8 = still();
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 near(vec4 a, vec4 b, float t) {
    vec4 to = vec4(0.0);
    to = b;
    if ((dot(a, b) < 0.0)) {
        to = -(b);
    }
    vec4 _e8 = to;
    vec4 _e12 = unit((a + ((_e8 - a) * t)));
    return _e12;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 between(vec4 a_1, vec4 b_1, float t_1) {
    vec4 to_1 = vec4(0.0);
    float d = 0.0;
    to_1 = b_1;
    d = dot(a_1, b_1);
    float _e6 = d;
    if ((_e6 < 0.0)) {
        to_1 = -(b_1);
        float _e10 = d;
        d = -(_e10);
    }
    float _e12 = d;
    if ((_e12 > 0.9995)) {
        vec4 _e15 = to_1;
        vec4 _e19 = unit((a_1 + ((_e15 - a_1) * t_1)));
        return _e19;
    }
    float _e20 = d;
    float angle_1 = acos(_e20);
    float s = sin(angle_1);
    vec4 _e29 = to_1;
    return ((a_1 * (sin(((1.0 - t_1) * angle_1)) / s)) + (_e29 * (sin((t_1 * angle_1)) / s)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 after(vec4 a_2, vec4 b_2) {
    return vec4(((((a_2.w * b_2.x) + (a_2.x * b_2.w)) + (a_2.y * b_2.z)) - (a_2.z * b_2.y)), ((((a_2.w * b_2.y) - (a_2.x * b_2.z)) + (a_2.y * b_2.w)) + (a_2.z * b_2.x)), ((((a_2.w * b_2.z) + (a_2.x * b_2.y)) - (a_2.y * b_2.x)) + (a_2.z * b_2.w)), ((((a_2.w * b_2.w) - (a_2.x * b_2.x)) - (a_2.y * b_2.y)) - (a_2.z * b_2.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 direction(vec3 a_3) {
    float l_1 = length(a_3);
    if ((l_1 > 1e-8)) {
        return (a_3 * (1.0 / l_1));
    }
    return vec3(0.0, 1.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 about(vec3 axis, float angle) {
    vec3 _e2 = direction(axis);
    return vec4((_e2 * sin((angle * 0.5))), cos((angle * 0.5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 row_by(vec4 a_4, vec4 b0_, vec4 b1_, vec4 b2_) {
    return vec4((((a_4.x * b0_.x) + (a_4.y * b1_.x)) + (a_4.z * b2_.x)), (((a_4.x * b0_.y) + (a_4.y * b1_.y)) + (a_4.z * b2_.y)), (((a_4.x * b0_.z) + (a_4.y * b1_.z)) + (a_4.z * b2_.z)), ((((a_4.x * b0_.w) + (a_4.y * b1_.w)) + (a_4.z * b2_.w)) + a_4.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 from_axes(vec3 x, vec3 y, vec3 z) {
    float sum = ((x.x + y.y) + z.z);
    if ((sum > 0.0)) {
        float s_1 = (sqrt((sum + 1.0)) * 2.0);
        vec4 _e30 = unit(vec4(((y.z - z.y) / s_1), ((z.x - x.z) / s_1), ((x.y - y.x) / s_1), (0.25 * s_1)));
        return _e30;
    }
    if (((x.x > y.y) && (x.x > z.z))) {
        float s_2 = (sqrt((((1.0 + x.x) - y.y) - z.z)) * 2.0);
        vec4 _e63 = unit(vec4((0.25 * s_2), ((y.x + x.y) / s_2), ((z.x + x.z) / s_2), ((y.z - z.y) / s_2)));
        return _e63;
    }
    if ((y.y > z.z)) {
        float s_3 = (sqrt((((1.0 + y.y) - x.x) - z.z)) * 2.0);
        vec4 _e92 = unit(vec4(((y.x + x.y) / s_3), (0.25 * s_3), ((z.y + y.z) / s_3), ((z.x - x.z) / s_3)));
        return _e92;
    }
    float s_4 = (sqrt((((1.0 + z.z) - x.x) - y.y)) * 2.0);
    vec4 _e118 = unit(vec4(((z.x + x.z) / s_4), ((z.y + y.z) / s_4), (0.25 * s_4), ((x.y - y.x) / s_4)));
    return _e118;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 back(vec4 q_1) {
    return vec4(-(q_1.x), -(q_1.y), -(q_1.z), q_1.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 any_side(vec3 a_5) {
    if ((abs(a_5.y) < 0.9)) {
        return vec3(0.0, 1.0, 0.0);
    }
    return vec3(1.0, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 swing(vec3 a_6, vec3 b_3) {
    vec3 _e2 = direction(a_6);
    vec3 _e3 = direction(b_3);
    float d_1 = clamp(dot(_e2, _e3), -1.0, 1.0);
    if ((d_1 < -0.99999)) {
        vec3 _e10 = any_side(_e2);
        vec3 _e12 = direction(cross(_e2, _e10));
        vec4 _e14 = about(_e12, 3.1415927);
        return _e14;
    }
    vec4 _e19 = unit(vec4(cross(_e2, _e3), (1.0 + d_1)));
    return _e19;
}

)"),
NEMI_COMPUTE_GLSL(R"(void place_nodes_buf0_(Params params, uint base) {
    int k_1 = 0;
    Rows own = Rows(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_end1_ = int(params.info.w);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e185 = k_1;
            k_1 = (_e185 + 1);
        }
        loop_init = false;
        int _e7 = k_1;
        if ((_e7 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e12 = k_1;
            uint node_2 = b_meta[(params.at.x + uint(_e12))].x;
            uint above = b_meta[node_2].x;
            uint at_4 = (base + (node_2 * 3u));
            vec4 _e27 = b_pose[at_4];
            vec3 t_2_ = _e27.xyz;
            vec4 q_3_ = b_pose[(at_4 + 1u)];
            vec4 _e38 = b_pose[(at_4 + 2u)];
            vec3 s_4_ = _e38.xyz;
            float xx_5_ = (q_3_.x * q_3_.x);
            float yy_6_ = (q_3_.y * q_3_.y);
            float zz_7_ = (q_3_.z * q_3_.z);
            float xy_8_ = (q_3_.x * q_3_.y);
            float xz_9_ = (q_3_.x * q_3_.z);
            float yz_10_ = (q_3_.y * q_3_.z);
            float wx_11_ = (q_3_.w * q_3_.x);
            float wy_12_ = (q_3_.w * q_3_.y);
            float wz_13_ = (q_3_.w * q_3_.z);
            own = Rows(vec4(((1.0 - (2.0 * (yy_6_ + zz_7_))) * s_4_.x), ((2.0 * (xy_8_ - wz_13_)) * s_4_.y), ((2.0 * (xz_9_ + wy_12_)) * s_4_.z), t_2_.x), vec4(((2.0 * (xy_8_ + wz_13_)) * s_4_.x), ((1.0 - (2.0 * (xx_5_ + zz_7_))) * s_4_.y), ((2.0 * (yz_10_ - wx_11_)) * s_4_.z), t_2_.y), vec4(((2.0 * (xz_9_ - wy_12_)) * s_4_.x), ((2.0 * (yz_10_ + wx_11_)) * s_4_.y), ((1.0 - (2.0 * (xx_5_ + yy_6_))) * s_4_.z), t_2_.z));
            if ((above > 0u)) {
                uint up = (base + ((above - 1u) * 3u));
                vec4 _e135 = b_world[up];
                vec4 _e137 = own.x;
                vec4 _e139 = own.y;
                vec4 _e141 = own.z;
                vec4 _e142 = row_by(_e135, _e137, _e139, _e141);
                vec4 _e147 = b_world[(up + 1u)];
                vec4 _e149 = own.x;
                vec4 _e151 = own.y;
                vec4 _e153 = own.z;
                vec4 _e154 = row_by(_e147, _e149, _e151, _e153);
                vec4 _e159 = b_world[(up + 2u)];
                vec4 _e161 = own.x;
                vec4 _e163 = own.y;
                vec4 _e165 = own.z;
                vec4 _e166 = row_by(_e159, _e161, _e163, _e165);
                own = Rows(_e142, _e154, _e166);
            }
            vec4 _e171 = own.x;
            b_world[at_4] = _e171;
            vec4 _e177 = own.y;
            b_world[(at_4 + 1u)] = _e177;
            vec4 _e183 = own.z;
            b_world[(at_4 + 2u)] = _e183;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 turn_of_buf1_(uint at) {
    vec4 x_1 = b_world[at];
    vec4 y_1 = b_world[(at + 1u)];
    vec4 z_1 = b_world[(at + 2u)];
    vec3 _e18 = direction(vec3(x_1.x, y_1.x, z_1.x));
    vec3 _e23 = direction(vec3(x_1.y, y_1.y, z_1.y));
    vec3 _e28 = direction(vec3(x_1.z, y_1.z, z_1.z));
    vec4 _e29 = from_axes(_e18, _e23, _e28);
    return _e29;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 turn_above_buf2_(uint node, uint base_1) {
    uint above_1 = b_meta[node].x;
    if ((above_1 == 0u)) {
        vec4 _e8 = still();
        return _e8;
    }
    vec4 _e14 = turn_of_buf1_((base_1 + ((above_1 - 1u) * 3u)));
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 place_of_buf3_(uint at_1) {
    float _e4 = b_world[at_1].w;
    float _e10 = b_world[(at_1 + 1u)].w;
    float _e16 = b_world[(at_1 + 2u)].w;
    return vec3(_e4, _e10, _e16);
}

)"),
NEMI_COMPUTE_GLSL(R"(void swing_node_buf4_(uint at_2, vec4 by) {
    vec4 _e2 = turn_of_buf1_(at_2);
    vec4 _e11 = b_pose[(at_2 + 1u)];
    vec4 _e12 = back(_e2);
    vec4 _e13 = after(_e11, _e12);
    vec4 _e14 = after(_e13, by);
    vec4 _e15 = after(_e14, _e2);
    vec4 _e16 = unit(_e15);
    b_pose[(at_2 + 1u)] = _e16;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 key_buf5_(uint at_3, bool four) {
    float w = 0.0;
    if (four) {
        float _e8 = b_data[(at_3 + 3u)];
        w = _e8;
    }
    float _e11 = b_data[at_3];
    float _e16 = b_data[(at_3 + 1u)];
    float _e21 = b_data[(at_3 + 2u)];
    float _e22 = w;
    return vec4(_e11, _e16, _e21, _e22);
}

)"),
NEMI_COMPUTE_GLSL(R"(Node changed_buf6_(Params params_1, uvec4 pose, uint node_1, Node before) {
    Node now_1 = Node(vec4(0.0), vec4(0.0), vec4(0.0));
    int k_2 = 0;
    now_1 = before;
    int k_end14_ = int(pose.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e53 = k_2;
            k_2 = (_e53 + 1);
        }
        loop_init_1 = false;
        int _e9 = k_2;
        if ((_e9 < k_end14_)) {
        } else {
            break;
        }
        {
            int _e16 = k_2;
            uvec4 change = b_meta[((params_1.more.x + pose.x) + uint(_e16))];
            if ((change.x != node_1)) {
                continue;
            }
            uint d_2 = change.z;
            if (((change.y & 1u) != 0u)) {
                vec4 _e31 = key_buf5_(d_2, false);
                now_1.place = _e31;
            }
            if (((change.y & 2u) != 0u)) {
                vec4 _e41 = key_buf5_((d_2 + 3u), true);
                now_1.turn = _e41;
            }
            if (((change.y & 4u) != 0u)) {
                vec4 _e51 = key_buf5_((d_2 + 7u), false);
                now_1.scale = _e51;
            }
        }
    }
    Node _e55 = now_1;
    return _e55;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 channel_buf7_(uvec4 a_7, uvec4 b_4, float t_2) {
    uint low = 0u;
    uint high = 0u;
    float u = 0.0;
    uint size = 3u;
    bool is_turn = (a_7.y == 1u);
    uint values = (b_4.y + b_4.w);
    uint last = (a_7.w - 1u);
    float _e15 = b_data[b_4.x];
    if (((t_2 <= _e15) || (a_7.w == 1u))) {
        vec4 _e21 = key_buf5_(values, is_turn);
        return _e21;
    }
    float _e26 = b_data[(b_4.x + last)];
    if ((t_2 >= _e26)) {
        vec4 _e31 = key_buf5_((values + (last * b_4.z)), is_turn);
        return _e31;
    }
    high = a_7.w;
    while(true) {
        uint _e36 = low;
        uint _e37 = high;
        if ((_e36 < _e37)) {
        } else {
            break;
        }
        {
            uint _e39 = low;
            uint _e40 = high;
            uint middle = ((_e39 + _e40) / 2u);
            float _e48 = b_data[(b_4.x + middle)];
            if ((t_2 < _e48)) {
                high = middle;
            } else {
                low = (middle + 1u);
            }
        }
    }
    uint _e52 = low;
    uint k_3 = (_e52 - 1u);
    float start = b_data[(b_4.x + k_3)];
    float _e66 = b_data[((b_4.x + k_3) + 1u)];
    float time = (_e66 - start);
    if ((time > 0.0)) {
        u = ((t_2 - start) / time);
    }
    vec4 _e77 = key_buf5_((values + (k_3 * b_4.z)), is_turn);
    vec4 _e83 = key_buf5_((values + ((k_3 + 1u) * b_4.z)), is_turn);
    if ((a_7.z == 0u)) {
        return _e77;
    }
    if ((a_7.z == 2u)) {
        if (is_turn) {
            size = 4u;
        }
        float _e93 = u;
        float _e94 = u;
        float u2_ = (_e93 * _e94);
        float _e96 = u;
        float u3_ = (u2_ * _e96);
        uint _e100 = size;
        vec4 _e106 = key_buf5_(((b_4.y + (2u * _e100)) + (k_3 * b_4.z)), is_turn);
        vec4 leave = (_e106 * time);
        vec4 _e114 = key_buf5_((b_4.y + ((k_3 + 1u) * b_4.z)), is_turn);
        vec4 come = (_e114 * time);
        float _e127 = u;
        vec4 v_1 = ((((_e77 * (((2.0 * u3_) - (3.0 * u2_)) + 1.0)) + (leave * ((u3_ - (2.0 * u2_)) + _e127))) + (_e83 * ((-2.0 * u3_) + (3.0 * u2_)))) + (come * (u3_ - u2_)));
        if (is_turn) {
            vec4 _e141 = unit(v_1);
            return _e141;
        }
        return v_1;
    }
    if (is_turn) {
        float _e142 = u;
        vec4 _e143 = near(_e77, _e83, _e142);
        return _e143;
    }
    float _e145 = u;
    return (_e77 + ((_e83 - _e77) * _e145));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int n = 0;
    int c = 0;
    int k = 0;
    vec4 v = vec4(0.0);
    int n_1 = 0;
    Node now = Node(vec4(0.0), vec4(0.0), vec4(0.0));
    int e = 0;
    vec3 way = vec3(0.0);
    vec3 side = vec3(0.0);
    Params params_2 = b_params;
    if ((id.x >= params_2.info.y)) {
        return;
    }
    uint f = (params_2.info.x + id.x);
    if ((f >= params_2.info.z)) {
        return;
    }
    uint nodes = params_2.info.w;
    uint base_2 = ((f * nodes) * 3u);
    uint clips = params_2.counts.x;
    uint frame = (f * params_2.counts.z);
    int n_end15_ = int(nodes);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e59 = n;
            n = (_e59 + 1);
        }
        loop_init_2 = false;
        int _e27 = n;
        if ((_e27 < n_end15_)) {
        } else {
            break;
        }
        {
            int _e29 = n;
            uint from = (uint(_e29) * 10u);
            int _e33 = n;
            uint at_5 = (base_2 + (uint(_e33) * 3u));
            vec4 _e41 = key_buf5_(from, false);
            b_pose[at_5] = _e41;
            vec4 _e49 = key_buf5_((from + 3u), true);
            b_pose[(at_5 + 1u)] = _e49;
            vec4 _e57 = key_buf5_((from + 7u), false);
            b_pose[(at_5 + 2u)] = _e57;
        }
    }
    int c_end16_ = int(clips);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e148 = c;
            c = (_e148 + 1);
        }
        loop_init_3 = false;
        int _e64 = c;
        if ((_e64 < c_end16_)) {
        } else {
            break;
        }
        {
            int _e69 = c;
            vec4 clip_use = b_plan[((frame + 2u) + uint(_e69))];
            float weight = clip_use.y;
            if ((weight <= 0.0)) {
                continue;
            }
            int _e80 = c;
            uvec4 clip = b_meta[(params_2.at.y + uint(_e80))];
            int k_end17_ = int(clip.y);
            k = 0;
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e145 = k;
                    k = (_e145 + 1);
                }
                loop_init_4 = false;
                int _e89 = k;
                if ((_e89 < k_end17_)) {
                } else {
                    break;
                }
                {
                    int _e94 = k;
                    uint i = (params_2.at.z + ((clip.x + uint(_e94)) * 2u));
                    uvec4 a_8 = b_meta[i];
                    if ((((a_8.w == 0u) || (a_8.y > 2u)) || (a_8.x >= nodes))) {
                        continue;
                    }
                    uvec4 _e117 = b_meta[(i + 1u)];
                    vec4 _e119 = channel_buf7_(a_8, _e117, clip_use.x);
                    v = _e119;
                    uint at_6 = ((base_2 + (a_8.x * 3u)) + a_8.y);
                    if ((weight < 1.0)) {
                        vec4 now_2 = b_pose[at_6];
                        if ((a_8.y == 1u)) {
                            vec4 _e135 = v;
                            vec4 _e136 = near(now_2, _e135, weight);
                            v = _e136;
                        } else {
                            vec4 _e137 = v;
                            v = (now_2 + ((_e137 - now_2) * weight));
                        }
                    }
                    vec4 _e143 = v;
                    b_pose[at_6] = _e143;
                }
            }
        }
    }
    vec4 keys = b_plan[frame];
    if ((keys.x >= 0.0)) {
        uvec4 first = b_meta[(params_2.at.w + uint(keys.x))];
        uvec4 second = b_meta[(params_2.at.w + uint(max(keys.y, 0.0)))];
        bool is_one = ((int(keys.x) == int(keys.y)) || (keys.z <= 0.0));
        int n_end18_ = int(nodes);
        bool loop_init_5 = true;
        while(true) {
            if (!loop_init_5) {
                int _e258 = n_1;
                n_1 = (_e258 + 1);
            }
            loop_init_5 = false;
            int _e186 = n_1;
            if ((_e186 < n_end18_)) {
            } else {
                break;
            }
            {
                int _e188 = n_1;
                uint at_7 = (base_2 + (uint(_e188) * 3u));
                vec4 _e195 = b_pose[at_7];
                vec4 _e200 = b_pose[(at_7 + 1u)];
                vec4 _e205 = b_pose[(at_7 + 2u)];
                Node old = Node(_e195, _e200, _e205);
                int _e207 = n_1;
                Node _e209 = changed_buf6_(params_2, first, uint(_e207), old);
                now = _e209;
                if (!(is_one)) {
                    int _e212 = n_1;
                    Node _e214 = changed_buf6_(params_2, second, uint(_e212), old);
                    vec4 _e217 = now.place;
                    vec4 _e220 = now.place;
                    now.place = (_e217 + ((_e214.place - _e220) * keys.z));
                    vec4 _e227 = now.turn;
                    vec4 _e230 = between(_e227, _e214.turn, keys.z);
                    now.turn = _e230;
                    vec4 _e233 = now.scale;
                    vec4 _e236 = now.scale;
                    now.scale = (_e233 + ((_e214.scale - _e236) * keys.z));
                }
                vec4 _e244 = now.place;
                b_pose[at_7] = _e244;
                vec4 _e250 = now.turn;
                b_pose[(at_7 + 1u)] = _e250;
                vec4 _e256 = now.scale;
                b_pose[(at_7 + 2u)] = _e256;
            }
        }
    }
    if (((params_2.more.z != 0u) && (params_2.counts.w > 0u))) {
        uint root = (params_2.counts.w - 1u);
        vec4 move = b_plan[(frame + 1u)];
        uint at_8 = (base_2 + (root * 3u));
        float _e287 = b_data[(root * 10u)];
        float _e293 = b_pose[at_8].y;
        float _e302 = b_data[((root * 10u) + 2u)];
        b_pose[at_8] = vec4((_e287 + move.x), (_e293 + move.y), (_e302 + move.z), 0.0);
        vec4 _e316 = about(vec3(0.0, 1.0, 0.0), move.w);
        vec4 _e321 = b_pose[(at_8 + 1u)];
        vec4 _e322 = after(_e316, _e321);
        vec4 _e323 = unit(_e322);
        b_pose[(at_8 + 1u)] = _e323;
    }
    place_nodes_buf0_(params_2, base_2);
    int e_end19_ = int(params_2.counts.y);
    bool loop_init_6 = true;
    while(true) {
        if (!loop_init_6) {
            int _e568 = e;
            e = (_e568 + 1);
        }
        loop_init_6 = false;
        int _e329 = e;
        if ((_e329 < e_end19_)) {
        } else {
            break;
        }
        {
            int _e334 = e;
            uvec4 target = b_meta[(params_2.more.y + uint(_e334))];
            int _e342 = e;
            uint place = (((frame + 2u) + clips) + (uint(_e342) * 3u));
            vec4 goal = b_plan[place];
            if ((goal.w <= 0.0)) {
                continue;
            }
            uint end = (base_2 + (target.x * 3u));
            if ((target.w == 0u)) {
                vec3 _e361 = place_of_buf3_(end);
                vec3 v_21_ = ((goal.xyz - _e361) * goal.w);
                vec4 _e366 = turn_above_buf2_(target.x, base_2);
                vec4 _e367 = back(_e366);
                vec3 t_22_ = (cross(_e367.xyz, v_21_) * 2.0);
                vec4 _e376 = b_pose[end];
                b_pose[end] = vec4((_e376.xyz + ((v_21_ + (t_22_ * _e367.w)) + cross(_e367.xyz, t_22_))), 0.0);
                place_nodes_buf0_(params_2, base_2);
            } else {
                if ((target.w == 1u)) {
                    uint top = (base_2 + (target.z * 3u));
                    uint middle_1 = (base_2 + (target.y * 3u));
                    vec3 _e398 = place_of_buf3_(top);
                    vec3 _e399 = place_of_buf3_(middle_1);
                    vec3 _e400 = place_of_buf3_(end);
                    float upper = length((_e399 - _e398));
                    float lower = length((_e400 - _e399));
                    if (((upper >= 1e-5) && (lower >= 1e-5))) {
                        vec3 pole = (_e399 + (_e399 - ((_e398 + _e400) * 0.5)));
                        way = (goal.xyz - _e398);
                        vec3 _e418 = way;
                        if ((length(_e418) < 1e-6)) {
                            way = (_e400 - _e398);
                        }
                        vec3 _e423 = way;
                        if ((length(_e423) < 1e-6)) {
                            way = (_e399 - _e398);
                        }
                        vec3 _e428 = way;
                        vec3 _e429 = direction(_e428);
                        way = _e429;
                        float far = clamp(length((goal.xyz - _e398)), (abs((upper - lower)) + 1e-6), ((upper + lower) - 1e-6));
                        vec3 _e442 = way;
                        vec3 _e444 = way;
                        side = ((pole - _e398) - (_e442 * dot((pole - _e398), _e444)));
                        vec3 _e449 = side;
                        if ((length(_e449) < 1e-6)) {
                            vec3 _e454 = way;
                            vec3 _e456 = way;
                            side = ((_e399 - _e398) - (_e454 * dot((_e399 - _e398), _e456)));
                        }
                        vec3 _e460 = side;
                        if ((length(_e460) < 1e-6)) {
                            vec3 _e464 = way;
                            vec3 _e465 = any_side(_e464);
                            vec3 _e466 = way;
                            vec3 _e467 = way;
                            vec3 _e468 = any_side(_e467);
                            vec3 _e469 = way;
                            side = (_e465 - (_e466 * dot(_e468, _e469)));
                        }
                        vec3 _e473 = side;
                        vec3 _e474 = direction(_e473);
                        side = _e474;
                        float along = ((((upper * upper) - (lower * lower)) + (far * far)) / (2.0 * far));
                        float height = sqrt(max(0.0, ((upper * upper) - (along * along))));
                        vec4 old_top = b_pose[(top + 1u)];
                        vec4 old_middle = b_pose[(middle_1 + 1u)];
                        vec3 _e500 = way;
                        vec3 _e502 = side;
                        vec4 _e505 = swing((_e399 - _e398), ((_e500 * along) + (_e502 * height)));
                        swing_node_buf4_(top, _e505);
                        place_nodes_buf0_(params_2, base_2);
                        vec3 _e506 = place_of_buf3_(middle_1);
                        vec3 _e507 = place_of_buf3_(end);
                        vec3 _e509 = way;
                        vec4 _e513 = swing((_e507 - _e506), ((_e398 + (_e509 * far)) - _e506));
                        swing_node_buf4_(middle_1, _e513);
                        float part = clamp(goal.w, 0.0, 1.0);
                        vec4 _e526 = b_pose[(top + 1u)];
                        vec4 _e527 = near(old_top, _e526, part);
                        b_pose[(top + 1u)] = _e527;
                        vec4 _e536 = b_pose[(middle_1 + 1u)];
                        vec4 _e537 = near(old_middle, _e536, part);
                        b_pose[(middle_1 + 1u)] = _e537;
                        place_nodes_buf0_(params_2, base_2);
                    }
                }
            }
            float _e543 = b_plan[(place + 2u)].x;
            if ((_e543 > 0.0)) {
                vec4 _e547 = turn_above_buf2_(target.x, base_2);
                vec4 _e556 = b_pose[(end + 1u)];
                vec4 _e557 = back(_e547);
                vec4 _e562 = b_plan[(place + 1u)];
                vec4 _e563 = after(_e557, _e562);
                vec4 _e564 = unit(_e563);
                vec4 _e566 = between(_e556, _e564, goal.w);
                b_pose[(end + 1u)] = _e566;
                place_nodes_buf0_(params_2, base_2);
            }
        }
    }
    return;
}

)")};

inline Kernel evaluate() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 5};
}

} // namespace nemi::compute::motion
