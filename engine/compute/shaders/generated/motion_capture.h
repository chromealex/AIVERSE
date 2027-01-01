// Made by tools/fledge/shaders.py from motion_capture.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::motion_capture {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    float4 values;
    float4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float volume(float3 a, float3 b, float3 c) {
    return a.x * (b.y * c.z - b.z * c.y) - a.y * (b.x * c.z - b.z * c.x) + a.z * (b.x * c.y - b.y * c.x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device float* times [[buffer(1)]], device float4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int i = int(params.info.x + id.x);
    int frames = int(params.info.z);
    int now = i / 26;
    if (now >= frames) {
        return;
    }
    float4 own = points[i];
    float half_ = params.values.x;
    if (own.w < params.values.y) {
        out[i] = own;
        return;
    }
    int j = i - now * 26;
    float t = times[now];
    int first = now;
    int last = now;
    while (first > 0) {
        if (t - times[first - 1] > half_) {
            break;
        }
        first -= 1;
    }
    while (last + 1 < frames) {
        if (times[last + 1] - t > half_) {
            break;
        }
        last += 1;
    }
    float s0 = 0.0f;
    float s1 = 0.0f;
    float s2 = 0.0f;
    float s3 = 0.0f;
    float s4 = 0.0f;
    float3 b0 = float3(0.0f);
    float3 b1 = float3(0.0f);
    float3 b2 = float3(0.0f);
    int used = 0;
    for (int k = first, k_end1 = (last + 1); k < k_end1; k++) {
        float4 p = points[k * 26 + j];
        if (p.w < params.values.y) {
            continue;
        }
        float d = times[k] - t;
        float u = min(1.0f, abs(d) / half_ * (1.0f / 1.0001f));
        float near = 1.0f - u * u * u;
        float w = near * near * near * p.w;
        if (w <= 0.0f) {
            continue;
        }
        float s = d / half_;
        float ws = w * s;
        float wss = ws * s;
        s0 += w;
        s1 += ws;
        s2 += wss;
        s3 += wss * s;
        s4 += wss * s * s;
        b0 = b0 + p.xyz * w;
        b1 = b1 + p.xyz * ws;
        b2 = b2 + p.xyz * wss;
        used += 1;
    }
    if ((used == 0) || (s0 <= 0.0f)) {
        out[i] = own;
        return;
    }
    if (used >= 4) {
        float d = volume(float3(s0, s1, s2), float3(s1, s2, s3), float3(s2, s3, s4));
        float scale = s0 * s2 * s4;
        if (abs(d) > max(1e-12f * max(1.0f / (half_ * half_ * half_ * half_ * half_ * half_), scale), 1e-5f * scale)) {
            float x = volume(float3(b0.x, s1, s2), float3(b1.x, s2, s3), float3(b2.x, s3, s4));
            float y = volume(float3(b0.y, s1, s2), float3(b1.y, s2, s3), float3(b2.y, s3, s4));
            float z = volume(float3(b0.z, s1, s2), float3(b1.z, s2, s3), float3(b2.z, s3, s4));
            out[i] = float4(x / d, y / d, z / d, own.w);
            return;
        }
    }
    out[i] = float4(b0 / s0, own.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device float4* bones [[buffer(1)]], device float4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int f = int(params.info.x + id.x);
    if (f >= int(params.info.z)) {
        return;
    }
    int base = f * 26;
    for (int j = 0, j_end1 = 26; j < j_end1; j++) {
        out[base + j] = points[base + j];
    }
    for (int j = 0, j_end2 = 26; j < j_end2; j++) {
        float4 bone = bones[j];
        int before = int(bone.y);
        if ((before < 0) || (bone.x <= 0.0f)) {
            continue;
        }
        float4 a = points[base + j];
        float4 b = points[base + before];
        if ((a.w < params.values.y) || (b.w < params.values.y)) {
            continue;
        }
        float3 d = a.xyz - b.xyz;
        float l = length(d);
        if (l < 1e-6f) {
            continue;
        }
        out[base + j] = float4(out[base + before].xyz + d * (bone.x / l), a.w);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float seen_scale_buf0(const device float4* points, const device float4* bones, int base, int j, float sure) {
    float4 bone = bones[j];
    int before = int(bone.y);
    if (before < 0) {
        return 0.0f;
    }
    float4 a = points[base + j];
    float4 b = points[base + before];
    if (((a.w < sure) || (b.w < sure)) || (bone.x <= 0.0f)) {
        return 0.0f;
    }
    float3 d = a.xyz - b.xyz;
    return sqrt(d.x * d.x + d.y * d.y) / bone.x;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device float4* bones [[buffer(1)]], device float* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int f = int(params.info.x + id.x);
    if (f >= int(params.info.z)) {
        return;
    }
    int base = f * 26;
    float sure = params.values.y;
    float limbs = 0.0f;
    for (int side = 0, side_end1 = 2; side < side_end1; side++) {
        limbs = max(limbs, seen_scale_buf0(points, bones, base, 4 + 5 * side, sure));
        limbs = max(limbs, seen_scale_buf0(points, bones, base, 5 + 5 * side, sure));
        limbs = max(limbs, seen_scale_buf0(points, bones, base, 14 + 4 * side, sure));
    }
    float body = seen_scale_buf0(points, bones, base, 1, sure);
    float scale = limbs;
    if (body > 0.0f) {
        scale = max(body, limbs / params.values.z);
    }
    out[f] = scale;
}

)"),
NEMI_MSL_SOURCE(R"(struct Frame {
    float4 turn;
    bool ok;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Frame frame(float3 a, float3 b) {
    float la = length(a);
    if (la < 1e-6f) {
        return Frame{still(), false};
    }
    float3 x = a * (1.0f / la);
    float3 rest = b - x * dot(x, b);
    float lb = length(rest);
    if (lb < 1e-6f) {
        return Frame{still(), false};
    }
    float3 y = rest * (1.0f / lb);
    return Frame{from_axes(x, y, cross(x, y)), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 after(float4 a, float4 b) {
    return float4(a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 back(float4 q) {
    return float4(-q.x, -q.y, -q.z, q.w);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 turned(float4 q, float3 v) {
    float3 t = cross(q.xyz, v) * 2.0f;
    return v + t * q.w + cross(q.xyz, t);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool seen_buf0(const device float4* points, int at, float sure) {
    return points[at].w >= sure;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void turn_node_buf1(const device float4* rig, const device float4* rest, device float4* world, device float4* out, int role, float4 by, int world_at, int out_at) {
    int node = int(rig[role].w);
    if (node < 0) {
        return;
    }
    world[world_at + node] = unit(after(by, rest[node * 2 + 1]));
    out[out_at + node] = float4(1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void align_buf2(const device float4* rig, const device float4* rest, device float4* world, device float4* out, int role, float3 now, float3 was, float3 now_side, float3 was_side, int world_at, int out_at) {
    Frame a = frame(now, now_side);
    Frame b = frame(was, was_side);
    if (a.ok && b.ok) {
        turn_node_buf1(rig, rest, world, out, role, after(a.turn, back(b.turn)), world_at, out_at);
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], const device float4* rig [[buffer(1)]], const device uint4* nodes [[buffer(2)]], const device float4* rest [[buffer(3)]], device float4* world [[buffer(4)]], device float4* out [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int f = int(params.info.x + id.x);
    int count = int(params.info.z);
    int p = f * 26;
    int w = f * count;
    int o = f * (count + 1);
    float sure = params.values.y;
    for (int n = 0, n_end1 = count; n < n_end1; n++) {
        out[o + n] = float4(0.0f);
    }
    float4 hips = still();
    float4 chest = still();
    float4 head = still();
    bool has_hips = false;
    bool has_chest = false;
    bool has_head = false;
    if (seen_buf0(points, p + 1, sure) && seen_buf0(points, p, sure)) {
        float3 up = points[p + 1].xyz - points[p].xyz;
        if (seen_buf0(points, p + 3, sure) && seen_buf0(points, p + 8, sure)) {
            Frame a = frame(points[p + 3].xyz - points[p + 8].xyz, up);
            has_hips = a.ok;
            if (a.ok) {
                hips = after(a.turn, back(rig[22]));
            }
        }
        if (seen_buf0(points, p + 13, sure) && seen_buf0(points, p + 17, sure)) {
            Frame a = frame(points[p + 13].xyz - points[p + 17].xyz, up);
            has_chest = a.ok;
            if (a.ok) {
                chest = after(a.turn, back(rig[23]));
            }
        }
    }
    if (((seen_buf0(points, p + 24, sure) && seen_buf0(points, p + 25, sure)) && seen_buf0(points, p + 21, sure)) && seen_buf0(points, p + 2, sure)) {
        float3 left = points[p + 24].xyz - points[p + 25].xyz;
        Frame a = frame(left, cross(points[p + 21].xyz - points[p + 2].xyz, left));
        has_head = a.ok;
        if (a.ok) {
            head = after(a.turn, back(rig[23]));
        }
    }
    if (!has_chest) {
        chest = hips;
    }
    if (!has_head) {
        head = chest;
    }
    if (has_hips) {
        turn_node_buf1(rig, rest, world, out, 0, hips, w, o);
        turn_node_buf1(rig, rest, world, out, 1, between(hips, chest, 0.5f), w, o);
        float4 lower = chest;
        if (rig[3].w >= 0.0f) {
            lower = between(hips, chest, 0.8f);
        }
        turn_node_buf1(rig, rest, world, out, 2, lower, w, o);
        turn_node_buf1(rig, rest, world, out, 3, chest, w, o);
        turn_node_buf1(rig, rest, world, out, 4, between(chest, head, 0.5f), w, o);
        turn_node_buf1(rig, rest, world, out, 5, head, w, o);
    }
    for (int limb = 0, limb_end2 = 4; limb < limb_end2; limb++) {
        float4 roles = rig[28 + limb];
        float4 at = rig[32 + limb];
        int upper = int(roles.x);
        int lower = int(roles.y);
        int end = int(roles.z);
        int tip = int(roles.w);
        bool is_arm = limb < 2;
        if (((rig[upper].w < 0.0f) || (rig[lower].w < 0.0f)) || (rig[end].w < 0.0f)) {
            continue;
        }
        if (((!seen_buf0(points, p + int(at.x), sure)) || (!seen_buf0(points, p + int(at.y), sure))) || (!seen_buf0(points, p + int(at.z), sure))) {
            continue;
        }
        float4 body_rest = rig[22];
        float4 by = hips;
        float way = -1.0f;
        if (is_arm) {
            body_rest = rig[23];
            by = chest;
            way = 1.0f;
        }
        float3 front_rest = turned(body_rest, float3(0.0f, 0.0f, 1.0f)) * way;
        float3 front = turned(after(by, body_rest), float3(0.0f, 0.0f, 1.0f)) * way;
        float3 upper_rest = rig[lower].xyz - rig[upper].xyz;
        float3 lower_rest = rig[end].xyz - rig[lower].xyz;
        float3 c = points[p + int(at.z)].xyz;
        float3 upper_now = points[p + int(at.y)].xyz - points[p + int(at.x)].xyz;
        float3 lower_now = c - points[p + int(at.y)].xyz;
        float3 side_rest = cross(upper_rest, lower_rest);
        if (length(side_rest) / max(1e-6f, length(upper_rest) * length(lower_rest)) <= 0.25f) {
            side_rest = cross(upper_rest, front_rest);
        }
        side_rest = direction(side_rest);
        float3 usual = cross(upper_now, front);
        float trust = clamp((length(usual) / max(1e-6f, length(upper_now)) - 0.2f) / 0.3f, 0.0f, 1.0f);
        float3 fallback = direction(direction(usual) * trust + turned(by, side_rest) * (1.0f - trust));
        float3 bent = cross(upper_now, lower_now);
        float bend = length(bent) / max(1e-6f, length(upper_now) * length(lower_now));
        float part = clamp((bend - 0.05f) / 0.2f, 0.0f, 1.0f);
        float3 side = direction(fallback * (1.0f - part) + direction(bent) * part);
        align_buf2(rig, rest, world, out, upper, upper_now, upper_rest, side, side_rest, w, o);
        align_buf2(rig, rest, world, out, lower, lower_now, lower_rest, side, side_rest, w, o);
        if (!seen_buf0(points, p + int(at.w), sure)) {
            continue;
        }
        float3 end_rest = float3(0.0f);
        if (is_arm) {
            end_rest = lower_rest;
        } else if (tip >= 0) {
            if (rig[tip].w >= 0.0f) {
                end_rest = rig[tip].xyz - rig[end].xyz;
            }
        }
        if (length(end_rest) > 1e-6f) {
            align_buf2(rig, rest, world, out, end, points[p + int(at.w)].xyz - c, end_rest, side, side_rest, w, o);
        }
    }
    for (int k = 0, k_end3 = count; k < k_end3; k++) {
        int node = int(nodes[k].x);
        float4 above = still();
        if (nodes[k].y > 0u) {
            above = world[w + int(nodes[k].y) - 1];
        }
        float4 own = rest[node * 2];
        if (out[o + node].x != 0.0f) {
            own = unit(after(back(above), world[w + node]));
        } else {
            world[w + node] = unit(after(above, own));
        }
        out[o + node] = own;
    }
    float4 place = float4(0.0f);
    if ((params.info.w != 2u) && seen_buf0(points, p, sure)) {
        float3 d = (points[p].xyz - params.extra.xyz) * params.values.x;
        if (params.info.w == 1u) {
            d = float3(0.0f, d.y, 0.0f);
        }
        float3 to = rig[0].xyz + d;
        place = float4(to, 1.0f);
        if (rig[24].w >= 0.5f) {
            float3 local = turned(back(rig[25]), to - rig[24].xyz);
            place = float4(local.x / rig[26].x, local.y / rig[26].y, local.z / rig[26].z, 1.0f);
        }
    }
    out[o + count] = place;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 about(float3 axis, float angle) {
    return float4(direction(axis) * sin(angle * 0.5f), cos(angle * 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* hands [[buffer(0)]], const device float4* rig [[buffer(1)]], device float4* world [[buffer(2)]], device float4* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int t = int(params.info.x + id.x);
    int count = int(params.info.z);
    int h = t * 21;
    int r = (t % 2) * 64;
    int w = t / 2 * count;
    int o = t / 2 * (count + 1);
    if (rig[r + 2].y < 0.5f) {
        return;
    }
    for (int k = 0, k_end1 = 21; k < k_end1; k++) {
        if (hands[h + k].w < params.values.y) {
            return;
        }
    }
    Frame palm = frame(hands[h + 9].xyz - hands[h].xyz, hands[h + 5].xyz - hands[h + 17].xyz);
    if (!palm.ok) {
        return;
    }
    int hand = int(rig[r + 2].x);
    float4 to_world = after(after(after(world[w + hand], back(rig[r + 1])), rig[r]), back(palm.turn));
    for (int finger = 0, finger_end2 = 5; finger < finger_end2; finger++) {
        int base = 1 + 4 * finger;
        for (int k = 0, k_end3 = 3; k < k_end3; k++) {
            int e = r + 3 + (finger * 3 + k) * 4;
            float4 bone = rig[e];
            if (bone.z < 0.5f) {
                break;
            }
            int node = int(bone.x);
            float4 above = still();
            if (bone.y >= 0.0f) {
                above = world[w + int(bone.y)];
            }
            float4 straight = after(after(above, back(rig[e + 3])), rig[e + 2]);
            float3 a = direction(turned(after(straight, back(rig[e + 2])), rig[e + 1].xyz));
            float3 b = direction(turned(to_world, hands[h + base + k + 1].xyz - hands[h + base + k].xyz));
            float d = dot(a, b);
            float4 swing = still();
            if (d < 0.99999f) {
                float3 c = cross(a, b);
                if (length(c) < 1e-6f) {
                    float3 axis = select(float3(0.0f, 1.0f, 0.0f), float3(1.0f, 0.0f, 0.0f), abs(a.x) < 0.9f);
                    swing = about(cross(a, axis), 3.1415927f);
                } else {
                    swing = unit(float4(c, 1.0f + d));
                }
            }
            float4 now = unit(after(swing, straight));
            out[o + node] = unit(after(back(above), now));
            world[w + node] = now;
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part(float a) {
    return clamp(a, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float apart_buf0(const device float4* points, int base, int a, int b) {
    float2 d = points[base + a].xy - points[base + b].xy;
    return sqrt(d.x * d.x + d.y * d.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float eye_open_buf1(const device float4* points, int base, int a) {
    float width = apart_buf0(points, base, a, a + 3);
    if (width <= 1e-6f) {
        return 0.0f;
    }
    return (apart_buf0(points, base, a + 1, a + 5) + apart_buf0(points, base, a + 2, a + 4)) / (2.0f * width);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* points [[buffer(0)]], device float4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int f = int(params.info.x + id.x);
    if (f >= int(params.info.z)) {
        return;
    }
    int p = f * 68;
    int o = f * 14;
    for (int k = 0, k_end1 = 14; k < k_end1; k++) {
        out[o + k] = float4(0.0f);
    }
    if (points[p].w <= 0.5f) {
        return;
    }
    float3 right = float3(0.0f);
    float3 left = float3(0.0f);
    for (int k = 0, k_end2 = 6; k < k_end2; k++) {
        right = right + points[p + 36 + k].xyz;
        left = left + points[p + 42 + k].xyz;
    }
    float3 eyes = left * (1.0f / 6.0f) - right * (1.0f / 6.0f);
    float size_ = sqrt(eyes.x * eyes.x + eyes.y * eyes.y);
    if (size_ < 1e-6f) {
        return;
    }
    float eye_right = eye_open_buf1(points, p, 36);
    float eye_left = eye_open_buf1(points, p, 42);
    float gap = (apart_buf0(points, p, 61, 67) + apart_buf0(points, p, 62, 66) + apart_buf0(points, p, 63, 65)) / (3.0f * size_);
    float mouth = apart_buf0(points, p, 48, 54) / size_ / max(0.0001f, params.values.z);
    float brow_right = apart_buf0(points, p, 21, 39) / size_ / max(0.0001f, params.extra.x);
    float brow_left = apart_buf0(points, p, 22, 42) / size_ / max(0.0001f, params.values.w);
    float calm = params.values.x;
    float blink = max(0.0001f, calm * 0.75f);
    float smile = part((mouth - 1.0f) / 0.25f);
    out[o] = float4(part((1.0f - brow_left) / 0.2f), part((1.0f - brow_right) / 0.2f), part((0.5f * (brow_left + brow_right) - 1.0f) / 0.25f), 0.0f);
    out[o + 2] = float4(part((calm - eye_left) / blink), part((calm - eye_right) / blink), 0.0f, 0.0f);
    out[o + 5] = float4(part((eye_left / max(0.0001f, calm) - 1.0f) / 0.3f), part((eye_right / max(0.0001f, calm) - 1.0f) / 0.3f), 0.0f, 0.0f);
    out[o + 6] = float4(part((gap - params.values.y) / 0.5f), 0.0f, 0.0f, 0.0f);
    out[o + 9] = float4(0.0f, part((1.0f - mouth) / 0.2f), 0.0f, 0.0f);
    out[o + 10] = float4(0.0f, 0.0f, 0.0f, smile);
    out[o + 11] = float4(smile, 0.0f, 0.0f, 0.0f);
    out[o + 13] = float4(1.0f, 0.0f, 0.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* faces [[buffer(0)]], const device float* times [[buffer(1)]], device float4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int t = int(params.info.x + id.x);
    int frames = int(params.info.z);
    int f = t / 13;
    int group = t % 13;
    if (f >= frames) {
        return;
    }
    float half_ = params.values.x;
    float now = times[f];
    float4 sum = float4(0.0f);
    float weights = 0.0f;
    int k = f;
    while (k >= 0) {
        if (now - times[k] > half_) {
            break;
        }
        float w = (1.0f - (now - times[k]) / (half_ * 1.0001f)) * faces[k * 14 + 13].x;
        if (w > 0.0f) {
            sum = sum + faces[k * 14 + group] * w;
            weights += w;
        }
        k -= 1;
    }
    k = f + 1;
    while (k < frames) {
        if (times[k] - now > half_) {
            break;
        }
        float w = (1.0f - (times[k] - now) / (half_ * 1.0001f)) * faces[k * 14 + 13].x;
        if (w > 0.0f) {
            sum = sum + faces[k * 14 + group] * w;
            weights += w;
        }
        k += 1;
    }
    float4 sure = faces[f * 14 + 13];
    float4 mean = faces[f * 14 + group];
    if (weights > 0.0f) {
        mean = sum * (1.0f / weights);
        sure.x = max(sure.x, 0.5f);
    }
    out[f * 14 + group] = mean;
    if (group == 0) {
        out[f * 14 + 13] = sure;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* points [[buffer(0)]], const device float4* targets [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x >= params.info.y) {
        return;
    }
    int t = int(params.info.x + id.x);
    if (t / 2 >= int(params.info.z)) {
        return;
    }
    int hip_at = t / 2 * 26 + 3 + 5 * (t % 2);
    float sure = params.values.y;
    float4 hip = points[hip_at];
    float4 knee = points[hip_at + 1];
    float4 ankle = points[hip_at + 2];
    float4 heel = points[hip_at + 3];
    float4 toe = points[hip_at + 4];
    if (((hip.w < sure) || (knee.w < sure)) || (ankle.w < sure)) {
        return;
    }
    float3 goal = ankle.xyz;
    float4 target = targets[t];
    if (target.w > 0.0f) {
        goal = ankle.xyz + (target.xyz - ankle.xyz) * target.w;
    }
    float low = ankle.y - params.values.z;
    if (heel.w >= sure) {
        low = heel.y;
        if (toe.w >= sure) {
            low = min(low, toe.y);
        }
    } else if (toe.w >= sure) {
        low = toe.y;
    }
    low = low + (goal.y - ankle.y);
    if (low < 0.0f) {
        goal = float3(goal.x, goal.y - low, goal.z);
    }
    if (length(goal - ankle.xyz) < 1e-7f) {
        return;
    }
    float upper = length(knee.xyz - hip.xyz);
    float lower = length(ankle.xyz - knee.xyz);
    float3 to = goal - hip.xyz;
    if (((length(to) < 1e-6f) || (upper < 1e-6f)) || (lower < 1e-6f)) {
        return;
    }
    float d = clamp(length(to), abs(upper - lower) * 1.0001f, (upper + lower) * 0.9999f);
    float3 way = direction(to);
    float3 side = knee.xyz - hip.xyz - way * dot(knee.xyz - hip.xyz, way);
    if (length(side) < 1e-6f) {
        side = cross(way, float3(1.0f, 0.0f, 0.0f));
    }
    side = direction(side);
    float along = (upper * upper - lower * lower + d * d) / (2.0f * d);
    float height = sqrt(max(0.0f, upper * upper - along * along));
    float3 end = hip.xyz + way * d;
    float3 shift = end - ankle.xyz;
    points[hip_at + 1] = float4(hip.xyz + way * along + side * height, knee.w);
    points[hip_at + 2] = float4(end, ankle.w);
    if (heel.w >= sure) {
        points[hip_at + 3] = float4(heel.xyz + shift, heel.w);
    }
    if (toe.w >= sure) {
        points[hip_at + 4] = float4(toe.xyz + shift, toe.w);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
    vec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_times[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float volume(vec3 a, vec3 b, vec3 c) {
    return (((a.x * ((b.y * c.z) - (b.z * c.y))) - (a.y * ((b.x * c.z) - (b.z * c.x)))) + (a.z * ((b.x * c.y) - (b.y * c.x))));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    int first = 0;
    int last = 0;
    float s0_ = 0.0;
    float s1_ = 0.0;
    float s2_ = 0.0;
    float s3_ = 0.0;
    float s4_ = 0.0;
    vec3 b0_ = vec3(0.0);
    vec3 b1_ = vec3(0.0);
    vec3 b2_ = vec3(0.0);
    int used = 0;
    int k = 0;
    Params params = b_params;
    if ((id.x >= params.info.y)) {
        return;
    }
    int i = int((params.info.x + id.x));
    int frames = int(params.info.z);
    int now_1 = (i / 26);
    if ((now_1 >= frames)) {
        return;
    }
    vec4 own_1 = b_points[i];
    float half_ = params.values.x;
    if ((own_1.w < params.values.y)) {
        b_out[i] = own_1;
        return;
    }
    int j_3 = (i - (now_1 * 26));
    float t_2 = b_times[now_1];
    first = now_1;
    last = now_1;
    while(true) {
        int _e37 = first;
        if ((_e37 > 0)) {
        } else {
            break;
        }
        {
            int _e41 = first;
            float _e45 = b_times[(_e41 - 1)];
            if (((t_2 - _e45) > half_)) {
                break;
            }
            int _e48 = first;
            first = (_e48 - 1);
        }
    }
    while(true) {
        int _e51 = last;
        if (((_e51 + 1) < frames)) {
        } else {
            break;
        }
        {
            int _e56 = last;
            float _e60 = b_times[(_e56 + 1)];
            if (((_e60 - t_2) > half_)) {
                break;
            }
            int _e63 = last;
            last = (_e63 + 1);
        }
    }
    int _e87 = last;
    int k_end1_ = (_e87 + 1);
    int _e90 = first;
    k = _e90;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e158 = k;
            k = (_e158 + 1);
        }
        loop_init = false;
        int _e92 = k;
        if ((_e92 < k_end1_)) {
        } else {
            break;
        }
        {
            int _e95 = k;
            vec4 p = b_points[((_e95 * 26) + j_3)];
            if ((p.w < params.values.y)) {
                continue;
            }
            int _e106 = k;
            float _e108 = b_times[_e106];
            float d_2 = (_e108 - t_2);
            float u = min(1.0, ((abs(d_2) / half_) * 0.9999));
            float near = (1.0 - ((u * u) * u));
            float w = (((near * near) * near) * p.w);
            if ((w <= 0.0)) {
                continue;
            }
            float s_5 = (d_2 / half_);
            float ws = (w * s_5);
            float wss = (ws * s_5);
            float _e129 = s0_;
            s0_ = (_e129 + w);
            float _e131 = s1_;
            s1_ = (_e131 + ws);
            float _e133 = s2_;
            s2_ = (_e133 + wss);
            float _e135 = s3_;
            s3_ = (_e135 + (wss * s_5));
            float _e138 = s4_;
            s4_ = (_e138 + ((wss * s_5) * s_5));
            vec3 _e142 = b0_;
            b0_ = (_e142 + (p.xyz * w));
            vec3 _e146 = b1_;
            b1_ = (_e146 + (p.xyz * ws));
            vec3 _e150 = b2_;
            b2_ = (_e150 + (p.xyz * wss));
            int _e154 = used;
            used = (_e154 + 1);
        }
    }
    int _e160 = used;
    float _e163 = s0_;
    if (((_e160 == 0) || (_e163 <= 0.0))) {
        b_out[i] = own_1;
        return;
    }
    int _e169 = used;
    if ((_e169 >= 4)) {
        float _e172 = s0_;
        float _e173 = s1_;
        float _e174 = s2_;
        float _e176 = s1_;
        float _e177 = s2_;
        float _e178 = s3_;
        float _e180 = s2_;
        float _e181 = s3_;
        float _e182 = s4_;
        float _e184 = volume(vec3(_e172, _e173, _e174), vec3(_e176, _e177, _e178), vec3(_e180, _e181, _e182));
        float _e185 = s0_;
        float _e186 = s2_;
        float _e188 = s4_;
        float scale_1 = ((_e185 * _e186) * _e188);
        if ((abs(_e184) > max((1e-12 * max((1.0 / (((((half_ * half_) * half_) * half_) * half_) * half_)), scale_1)), (1e-5 * scale_1)))) {
            float _e206 = b0_.x;
            float _e207 = s1_;
            float _e208 = s2_;
            float _e211 = b1_.x;
            float _e212 = s2_;
            float _e213 = s3_;
            float _e216 = b2_.x;
            float _e217 = s3_;
            float _e218 = s4_;
            float _e220 = volume(vec3(_e206, _e207, _e208), vec3(_e211, _e212, _e213), vec3(_e216, _e217, _e218));
            float _e222 = b0_.y;
            float _e223 = s1_;
            float _e224 = s2_;
            float _e227 = b1_.y;
            float _e228 = s2_;
            float _e229 = s3_;
            float _e232 = b2_.y;
            float _e233 = s3_;
            float _e234 = s4_;
            float _e236 = volume(vec3(_e222, _e223, _e224), vec3(_e227, _e228, _e229), vec3(_e232, _e233, _e234));
            float _e238 = b0_.z;
            float _e239 = s1_;
            float _e240 = s2_;
            float _e243 = b1_.z;
            float _e244 = s2_;
            float _e245 = s3_;
            float _e248 = b2_.z;
            float _e249 = s3_;
            float _e250 = s4_;
            float _e252 = volume(vec3(_e238, _e239, _e240), vec3(_e243, _e244, _e245), vec3(_e248, _e249, _e250));
            b_out[i] = vec4((_e220 / _e184), (_e236 / _e184), (_e252 / _e184), own_1.w);
            return;
        }
    }
    vec3 _e262 = b0_;
    float _e263 = s0_;
    b_out[i] = vec4((_e262 / vec3(_e263)), own_1.w);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_bones[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    int j = 0;
    int j_1 = 0;
    Params params = b_params;
    if ((id_1.x >= params.info.y)) {
        return;
    }
    int f = int((params.info.x + id_1.x));
    if ((f >= int(params.info.z))) {
        return;
    }
    int base_3 = (f * 26);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e33 = j;
            j = (_e33 + 1);
        }
        loop_init = false;
        int _e21 = j;
        if ((_e21 < 26)) {
        } else {
            break;
        }
        {
            int _e24 = j;
            int _e28 = j;
            vec4 _e31 = b_points[(base_3 + _e28)];
            b_out[(base_3 + _e24)] = _e31;
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e92 = j_1;
            j_1 = (_e92 + 1);
        }
        loop_init_1 = false;
        int _e38 = j_1;
        if ((_e38 < 26)) {
        } else {
            break;
        }
        {
            int _e41 = j_1;
            vec4 bone = b_bones[_e41];
            int before = int(bone.y);
            if (((before < 0) || (bone.x <= 0.0))) {
                continue;
            }
            int _e53 = j_1;
            vec4 a_8 = b_points[(base_3 + _e53)];
            vec4 b_5 = b_points[(base_3 + before)];
            if (((a_8.w < params.values.y) || (b_5.w < params.values.y))) {
                continue;
            }
            vec3 d_2 = (a_8.xyz - b_5.xyz);
            float l_2 = length(d_2);
            if ((l_2 < 1e-6)) {
                continue;
            }
            int _e77 = j_1;
            vec4 _e83 = b_out[(base_3 + before)];
            b_out[(base_3 + _e77)] = vec4((_e83.xyz + (d_2 * (bone.x / l_2))), a_8.w);
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float seen_scale_buf0_(int base, int j_2, float sure_1) {
    vec4 bone = b_bones[j_2];
    int before = int(bone.y);
    if ((before < 0)) {
        return 0.0;
    }
    vec4 a_8 = b_points[(base + j_2)];
    vec4 b_5 = b_points[(base + before)];
    if ((((a_8.w < sure_1) || (b_5.w < sure_1)) || (bone.x <= 0.0))) {
        return 0.0;
    }
    vec3 d_2 = (a_8.xyz - b_5.xyz);
    return (sqrt(((d_2.x * d_2.x) + (d_2.y * d_2.y))) / bone.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    float limbs = 0.0;
    int side = 0;
    float scale = 0.0;
    Params params = b_params;
    if ((id_2.x >= params.info.y)) {
        return;
    }
    int f = int((params.info.x + id_2.x));
    if ((f >= int(params.info.z))) {
        return;
    }
    int base_3 = (f * 26);
    float sure_3 = params.values.y;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e52 = side;
            side = (_e52 + 1);
        }
        loop_init = false;
        int _e25 = side;
        if ((_e25 < 2)) {
        } else {
            break;
        }
        {
            float _e27 = limbs;
            int _e28 = side;
            float _e33 = seen_scale_buf0_(base_3, (4 + (5 * _e28)), sure_3);
            limbs = max(_e27, _e33);
            float _e35 = limbs;
            int _e36 = side;
            float _e41 = seen_scale_buf0_(base_3, (5 + (5 * _e36)), sure_3);
            limbs = max(_e35, _e41);
            float _e43 = limbs;
            int _e44 = side;
            float _e49 = seen_scale_buf0_(base_3, (14 + (4 * _e44)), sure_3);
            limbs = max(_e43, _e49);
        }
    }
    float _e55 = seen_scale_buf0_(base_3, 1, sure_3);
    float _e56 = limbs;
    scale = _e56;
    if ((_e55 > 0.0)) {
        float _e60 = limbs;
        scale = max(_e55, (_e60 / params.values.z));
    }
    float _e67 = scale;
    b_out[f] = _e67;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
    vec4 extra;
};
struct Frame {
    vec4 turn;
    bool ok;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_rig[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { vec4 b_rest[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { vec4 b_world[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { vec4 b_out[]; };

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
NEMI_COMPUTE_GLSL(R"(vec4 from_axes(vec3 x, vec3 y, vec3 z) {
    float sum_1 = ((x.x + y.y) + z.z);
    if ((sum_1 > 0.0)) {
        float s = (sqrt((sum_1 + 1.0)) * 2.0);
        vec4 _e30 = unit(vec4(((y.z - z.y) / s), ((z.x - x.z) / s), ((x.y - y.x) / s), (0.25 * s)));
        return _e30;
    }
    if (((x.x > y.y) && (x.x > z.z))) {
        float s_1 = (sqrt((((1.0 + x.x) - y.y) - z.z)) * 2.0);
        vec4 _e63 = unit(vec4((0.25 * s_1), ((y.x + x.y) / s_1), ((z.x + x.z) / s_1), ((y.z - z.y) / s_1)));
        return _e63;
    }
    if ((y.y > z.z)) {
        float s_2 = (sqrt((((1.0 + y.y) - x.x) - z.z)) * 2.0);
        vec4 _e92 = unit(vec4(((y.x + x.y) / s_2), (0.25 * s_2), ((z.y + y.z) / s_2), ((z.x - x.z) / s_2)));
        return _e92;
    }
    float s_3 = (sqrt((((1.0 + z.z) - x.x) - y.y)) * 2.0);
    vec4 _e118 = unit(vec4(((z.x + x.z) / s_3), ((z.y + y.z) / s_3), (0.25 * s_3), ((x.y - y.x) / s_3)));
    return _e118;
}

)"),
NEMI_COMPUTE_GLSL(R"(Frame frame(vec3 a_1, vec3 b_1) {
    float la = length(a_1);
    if ((la < 1e-6)) {
        vec4 _e5 = still();
        return Frame(_e5, false);
    }
    vec3 x_1 = (a_1 * (1.0 / la));
    vec3 rest = (b_1 - (x_1 * dot(x_1, b_1)));
    float lb = length(rest);
    if ((lb < 1e-6)) {
        vec4 _e17 = still();
        return Frame(_e17, false);
    }
    vec3 y_1 = (rest * (1.0 / lb));
    vec4 _e24 = from_axes(x_1, y_1, cross(x_1, y_1));
    return Frame(_e24, true);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 after(vec4 a_2, vec4 b_2) {
    return vec4(((((a_2.w * b_2.x) + (a_2.x * b_2.w)) + (a_2.y * b_2.z)) - (a_2.z * b_2.y)), ((((a_2.w * b_2.y) - (a_2.x * b_2.z)) + (a_2.y * b_2.w)) + (a_2.z * b_2.x)), ((((a_2.w * b_2.z) + (a_2.x * b_2.y)) - (a_2.y * b_2.x)) + (a_2.z * b_2.w)), ((((a_2.w * b_2.w) - (a_2.x * b_2.x)) - (a_2.y * b_2.y)) - (a_2.z * b_2.z)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 back(vec4 q_1) {
    return vec4(-(q_1.x), -(q_1.y), -(q_1.z), q_1.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 between(vec4 a_3, vec4 b_3, float t) {
    vec4 to = vec4(0.0);
    float d_1 = 0.0;
    to = b_3;
    d_1 = dot(a_3, b_3);
    float _e6 = d_1;
    if ((_e6 < 0.0)) {
        to = -(b_3);
        float _e10 = d_1;
        d_1 = -(_e10);
    }
    float _e12 = d_1;
    if ((_e12 > 0.9995)) {
        vec4 _e15 = to;
        vec4 _e19 = unit((a_3 + ((_e15 - a_3) * t)));
        return _e19;
    }
    float _e20 = d_1;
    float angle = acos(_e20);
    float s_4 = sin(angle);
    vec4 _e29 = to;
    return ((a_3 * (sin(((1.0 - t) * angle)) / s_4)) + (_e29 * (sin((t * angle)) / s_4)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 turned(vec4 q_2, vec3 v) {
    vec3 t_1 = (cross(q_2.xyz, v) * 2.0);
    return ((v + (t_1 * q_2.w)) + cross(q_2.xyz, t_1));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 direction(vec3 a_4) {
    float l_1 = length(a_4);
    if ((l_1 > 1e-8)) {
        return (a_4 * (1.0 / l_1));
    }
    return vec3(0.0, 1.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool seen_buf0_(int at, float sure_2) {
    float _e5 = b_points[at].w;
    return (_e5 >= sure_2);
}

)"),
NEMI_COMPUTE_GLSL(R"(void turn_node_buf1_(int role, vec4 by_1, int world_at, int out_at) {
    float _e7 = b_rig[role].w;
    int node = int(_e7);
    if ((node < 0)) {
        return;
    }
    vec4 _e20 = b_rest[((node * 2) + 1)];
    vec4 _e21 = after(by_1, _e20);
    vec4 _e22 = unit(_e21);
    b_world[(world_at + node)] = _e22;
    b_out[(out_at + node)] = vec4(1.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void align_buf2_(int role_1, vec3 now, vec3 was, vec3 now_side, vec3 was_side, int world_at_1, int out_at_1) {
    Frame _e7 = frame(now, now_side);
    Frame _e8 = frame(was, was_side);
    if ((_e7.ok && _e8.ok)) {
        vec4 _e14 = back(_e8.turn);
        vec4 _e15 = after(_e7.turn, _e14);
        turn_node_buf1_(role_1, _e15, world_at_1, out_at_1);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL((R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    int n = 0;
    vec4 hips = vec4(0.0);
    vec4 chest = vec4(0.0);
    vec4 head = vec4(0.0);
    bool has_hips = false;
    bool has_chest = false;
    bool has_head = false;
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    vec4 lower = vec4(0.0);
    int limb = 0;
    bool local_6 = false;
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    vec4 body_rest = vec4(0.0);
    vec4 by = vec4(0.0);
    float way = 0.0;
    vec3 side_rest = vec3(0.0);
    vec3 end_rest = vec3(0.0);
    int k_1 = 0;
    vec4 above = vec4(0.0);
    vec4 own = vec4(0.0);
    vec4 place = vec4(0.0);
    bool local_10 = false;
    vec3 d = vec3(0.0);
    Params params = b_params;
    if ((id_3.x >= params.info.y)) {
        return;
    }
    int f = int((params.info.x + id_3.x));
    int k_end7_ = int(params.info.z);
    int p = (f * 26);
    int w = (f * k_end7_);
    int o = (f * (k_end7_ + 1));
    float sure_3 = params.values.y;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e34 = n;
            n = (_e34 + 1);
        }
        loop_init = false;
        int _e25 = n;
        if ((_e25 < k_end7_)) {
        } else {
            break;
        }
        {
            int _e28 = n;
            b_out[(o + _e28)] = vec4(0.0);
        }
    }
    vec4 _e36 = still();
    hips = _e36;
    vec4 _e38 = still();
    chest = _e38;
    vec4 _e40 = still();
    head = _e40;
    bool _e50 = seen_buf0_((p + 1), sure_3);
    if (_e50) {
        bool _e53 = seen_buf0_(p, sure_3);
        local = _e53;
    } else {
        local = false;
    }
    bool _e55 = local;
    if (_e55) {
        vec4 _e60 = b_points[(p + 1)];
        vec4 _e64 = b_points[p];
        vec3 up = (_e60.xyz - _e64.xyz);
        bool _e69 = seen_buf0_((p + 3), sure_3);
        if (_e69) {
            bool _e74 = seen_buf0_((p + 8), sure_3);
            local_1 = _e74;
        } else {
            local_1 = false;
        }
        bool _e76 = local_1;
        if (_e76) {
            vec4 _e81 = b_points[(p + 3)];
            vec4 _e87 = b_points[(p + 8)];
            Frame _e90 = frame((_e81.xyz - _e87.xyz), up);
            has_hips = _e90.ok;
            if (_e90.ok) {
                vec4 _e96 = b_rig[22];
                vec4 _e97 = back(_e96);
                vec4 _e98 = after(_e90.turn, _e97);
                hips = _e98;
            }
        }
        bool _e101 = seen_buf0_((p + 13), sure_3);
        if (_e101) {
            bool _e106 = seen_buf0_((p + 17), sure_3);
            local_2 = _e106;
        } else {
            local_2 = false;
        }
        bool _e108 = local_2;
        if (_e108) {
            vec4 _e113 = b_points[(p + 13)];
            vec4 _e119 = b_points[(p + 17)];
            Frame _e122 = frame((_e113.xyz - _e119.xyz), up);
            has_chest = _e122.ok;
            if (_e122.ok) {
                vec4 _e128 = b_rig[23];
                vec4 _e129 = back(_e128);
                vec4 _e130 = after(_e122.turn, _e129);
                chest = _e130;
            }
        }
    }
    bool _e133 = seen_buf0_((p + 24), sure_3);
    if (_e133) {
        bool _e138 = seen_buf0_((p + 25), sure_3);
        local_3 = _e138;
    } else {
        local_3 = false;
    }
    bool _e140 = local_3;
    if (_e140) {
        bool _e145 = seen_buf0_((p + 21), sure_3);
        local_4 = _e145;
    } else {
        local_4 = false;
    }
    bool _e147 = local_4;
    if (_e147) {
        bool _e152 = seen_buf0_((p + 2), sure_3);
        local_5 = _e152;
    } else {
        local_5 = false;
    }
    bool _e154 = local_5;
    if (_e154) {
        vec4 _e159 = b_points[(p + 24)];
        vec4 _e165 = b_points[(p + 25)];
        vec3 left_1 = (_e159.xyz - _e165.xyz);
        vec4 _e172 = b_points[(p + 21)];
        vec4 _e178 = b_points[(p + 2)];
        Frame _e182 = frame(left_1, cross((_e172.xyz - _e178.xyz), left_1));
        has_head = _e182.ok;
        if (_e182.ok) {
            vec4 _e188 = b_rig[23];
            vec4 _e189 = back(_e188);
            vec4 _e190 = after(_e182.turn, _e189);
            head = _e190;
        }
    }
    bool _e191 = has_chest;
    if (!(_e191)) {
        vec4 _e193 = hips;
        chest = _e193;
    }
    bool _e194 = has_head;
    if (!(_e194)) {
        vec4 _e196 = chest;
        head = _e196;
    }
    bool _e197 = has_hips;
    if (_e197) {
        vec4 _e199 = hips;
        turn_node_buf1_(0, _e199, w, o);
        vec4 _e201 = hips;
        vec4 _e202 = chest;
        vec4 _e204 = between(_e201, _e202, 0.5);
        turn_node_buf1_(1, _e204, w, o);
        vec4 _e205 = chest;
        lower = _e205;
        float _e210 = b_rig[3].w;
        if ((_e210 >= 0.0)) {
            vec4 _e213 = hips;
            vec4 _e214 = chest;
            vec4 _e216 = between(_e213, _e214, 0.8);
            lower = _e216;
        }
        vec4 _e218 = lower;
        turn_node_buf1_(2, _e218, w, o);
        vec4 _e220 = chest;
        turn_node_buf1_(3, _e220, w, o);
        vec4 _e222 = chest;
        vec4 _e223 = head;
        vec4 _e225 = between(_e222, _e223, 0.5);
        turn_node_buf1_(4, _e225, w, o);
        vec4 _e227 = head;
        turn_node_buf1_(5, _e227, w, o);
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e490 = limb;
            limb = (_e490 + 1);
        }
        loop_init_1 = false;
        int _e231 = limb;
        if ((_e231 < 4)) {
        } else {
            break;
        }
        {
            int _e234 = limb;
            vec4 roles = b_rig[(28 + _e234)];
            int _e240 = limb;
            vec4 at_1 = b_rig[(32 + _e240)];
            int upper = int(roles.x);
            int lower_1 = int(roles.y);
            int end = int(roles.z);
            int tip = int(roles.w);
            int _e253 = limb;
            bool is_arm = (_e253 < 2);
            float _e259 = b_rig[upper].w;
            if (!((_e259 < 0.0))) {
                float _e268 = b_rig[lower_1].w;
                local_6 = (_e268 < 0.0);
            } else {
                local_6 = true;
            }
            bool _e272 = local_6;
            if (!(_e272)) {
                float _e279 = b_rig[end].w;
                local_7 = (_e279 < 0.0);
            } else {
                local_7 = true;
            }
            bool _e283 = local_7;
            if (_e283) {
                continue;
            }
            bool _e287 = seen_buf0_((p + int(at_1.x)), sure_3);
            if (!(!(_e287))) {
                bool _e295 = seen_buf0_((p + int(at_1.y)), sure_3);
                local_8 = !(_e295);
            } else {
                local_8 = true;
            }
            bool _e298 = local_8;
            if (!(_e298)) {
                bool _e305 = seen_buf0_((p + int(at_1.z)), sure_3);
                local_9 = !(_e305);
            } else {
                local_9 = true;
            }
            bool _e308 = local_9;
            if (_e308) {
                continue;
            }
            vec4 _e311 = b_rig[22];
            body_rest = _e311;
            vec4 _e313 = hips;
            by = _e313;
            way = -1.0;
            if (is_arm) {
                vec4 _e319 = b_rig[23];
                body_rest = _e319;
                vec4 _e320 = chest;
                by = _e320;
                way = 1.0;
            }
            vec4 _e322 = body_rest;
            vec3 _e327 = turned(_e322, vec3(0.0, 0.0, 1.0));
            float _e328 = way;
            vec3 front_rest = (_e327 * _e328);
            vec4 _e330 = by;
            vec4 _e331 = body_rest;
            vec4 _e332 = after(_e330, _e331);
            vec3 _e337 = turned(_e332, vec3(0.0, 0.0, 1.0));
            float _e338 = way;
            vec3 front = (_e337 * _e338);
            vec4 _e342 = b_rig[lower_1];
            vec4 _e346 = b_rig[upper];
            vec3 upper_rest = (_e342.xyz - _e346.xyz);
            vec4 _e351 = b_rig[end];
            vec4 _e355 = b_rig[lower_1];
            vec3 lower_rest = (_e351.xyz - _e355.xyz);
            vec4 _e363 = b_points[(p + int(at_1.z))];
            vec3 c_1 = _e363.xyz;
            vec4 _e370 = b_points[(p + int(at_1.y))];
            vec4 _e377 = b_points[(p + int(at_1.x))];
            vec3 upper_now = (_e370.xyz - _e377.xyz);
            vec4 _e385 = b_points[(p + int(at_1.y))];
            vec3 lower_now = (c_1 - _e385.xyz);
            side_rest = cross(upper_rest, lower_rest);
            vec3 _e390 = side_rest;
            if (((length(_e390) / max(1e-6, (length(upper_rest) * length(lower_rest)))) <= 0.25)) {
                side_rest = cross(upper_rest, front_rest);
            }
            vec3 _e401 = side_rest;
            vec3 _e402 = direction(_e401);
            side_rest = _e402;
            vec3 usual = cross(upper_now, front);
            float trust = clamp((((length(usual) / max(1e-6, length(upper_now))) - 0.2) / 0.3), 0.0, 1.0);
            vec3 _e416 = direction(usual);
            vec4 _e418 = by;
            vec3 _e419 = side_rest;
            vec3 _e420 = turned(_e418, _e419);
            vec3 _e425 = direction(((_e416 * trust) + (_e420 * (1.0 - trust))));
            vec3 bent = cross(upper_now, lower_now);
            float bend = (length(bent) / max(1e-6, (length(upper_now) * length(lower_now))));
            float part_var = clamp(((bend - 0.05) / 0.2), 0.0, 1.0);
            vec3 _e444 = direction(bent);
            vec3 _e447 = direction(((_e425 * (1.0 - part_var)) + (_e444 * part_var)));
            vec3 _e448 = side_rest;
            align_buf2_(upper, upper_now, upper_rest, _e447, _e448, w, o);
            vec3 _e449 = side_rest;
            align_buf2_(lower_1, lower_now, lower_rest, _e447, _e449, w, o);
            bool _e453 = seen_buf0_((p + int(at_1.w)), sure_3);
            if (!(_e453)) {
                continue;
            }
            end_rest = vec3(0.0);
            if (is_arm) {
                end_rest = lower_rest;
            } else {
                if ((tip >= 0)) {
                    float _e463 = b_rig[tip].w;
                    if ((_e463 >= 0.0)) {
                        vec4 _e468 = b_rig[tip];
                        vec4 _e472 = b_rig[end];
                        end_rest = (_e468.xyz - _e472.xyz);
                    }
                }
            }
            vec3 _e475 = end_rest;
            if ((length(_e475) > 1e-6)) {
                vec4 _e484 = b_points[(p + int(at_1.w))];
                vec3 _e487 = end_rest;
                vec3 _e488 = side_rest;
                align_buf2_(end, (_e484.xyz - c_1), _e487, _e447, _e488, w, o);
            }
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e556 = k_1;
            k_1 = (_e556 + 1);
        }
        loop_init_2 = false;
        int _e494 = k_1;
        if ((_e494 < k_end7_)) {
        } else {
            break;
        }
        {
            int _e497 = k_1;
            uint _e500 = b_nodes[_e497].x;
            int node_1 = int(_e500);
            vec4 _e502 = still();
            above = _e502;
            int _e505 = k_1;
            uint _e508 = b_nodes[_e505].y;
            if ((_e508 > 0u)) {
                int _e513 = k_1;
                uint _e516 = b_nodes[_e513].y;
                vec4 _e522 = b_world[((w + int(_e516)) - 1)];
                above = _e522;
            }
            vec4 _e527 = b_rest[(node_1 * 2)];
            own = _e527;
            float _e533 = b_out[(o + node_1)].x;
            if ((_e533 != 0.0)) {
                vec4 _e536 = above;
                vec4 _e537 = back(_e536);
                vec4 _e541 = b_world[(w + node_1)];
                vec4 _e542 = after(_e537, _e541);
                vec4 _e543 = unit(_e542);
                own = _e543;
)"
R"(            } else {
                vec4 _e547 = above;
                vec4 _e548 = own;
                vec4 _e549 = after(_e547, _e548);
                vec4 _e550 = unit(_e549);
                b_world[(w + node_1)] = _e550;
            }
            vec4 _e554 = own;
            b_out[(o + node_1)] = _e554;
        }
    }
    if ((params.info.w != 2u)) {
        bool _e567 = seen_buf0_(p, sure_3);
        local_10 = _e567;
    } else {
        local_10 = false;
    }
    bool _e569 = local_10;
    if (_e569) {
        vec4 _e572 = b_points[p];
        d = ((_e572.xyz - params.extra.xyz) * params.values.x);
        if ((params.info.w == 1u)) {
            float _e586 = d.y;
            d = vec3(0.0, _e586, 0.0);
        }
        vec4 _e592 = b_rig[0];
        vec3 _e594 = d;
        vec3 to_1 = (_e592.xyz + _e594);
        place = vec4(to_1, 1.0);
        float _e601 = b_rig[24].w;
        if ((_e601 >= 0.5)) {
            vec4 _e606 = b_rig[25];
            vec4 _e607 = back(_e606);
            vec4 _e610 = b_rig[24];
            vec3 _e613 = turned(_e607, (to_1 - _e610.xyz));
            float _e618 = b_rig[26].x;
            float _e624 = b_rig[26].y;
            float _e630 = b_rig[26].z;
            place = vec4((_e613.x / _e618), (_e613.y / _e624), (_e613.z / _e630), 1.0);
        }
    }
    vec4 _e637 = place;
    b_out[(o + k_end7_)] = _e637;
    return;
}

)")),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
    vec4 extra;
};
struct Frame {
    vec4 turn;
    bool ok;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_hands[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_world[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    int k_2 = 0;
    int finger = 0;
    int k_3 = 0;
    vec4 above_1 = vec4(0.0);
    vec4 swing = vec4(0.0);
    Params params = b_params;
    if ((id_4.x >= params.info.y)) {
        return;
    }
    int t_2 = int((params.info.x + id_4.x));
    int count = int(params.info.z);
    int h = (t_2 * 21);
    int r = ((t_2 - 2 * (t_2 / 2)) * 64);
    int w = ((t_2 / 2) * count);
    int o = ((t_2 / 2) * (count + 1));
    float _e34 = b_rig[(r + 2)].y;
    if ((_e34 < 0.5)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e52 = k_2;
            k_2 = (_e52 + 1);
        }
        loop_init = false;
        int _e40 = k_2;
        if ((_e40 < 21)) {
        } else {
            break;
        }
        {
            int _e43 = k_2;
            float _e47 = b_hands[(h + _e43)].w;
            if ((_e47 < params.values.y)) {
                return;
            }
        }
    }
    vec4 _e58 = b_hands[(h + 9)];
    vec4 _e62 = b_hands[h];
    vec4 _e69 = b_hands[(h + 5)];
    vec4 _e75 = b_hands[(h + 17)];
    Frame _e78 = frame((_e58.xyz - _e62.xyz), (_e69.xyz - _e75.xyz));
    if (!(_e78.ok)) {
        return;
    }
    float _e86 = b_rig[(r + 2)].x;
    int hand = int(_e86);
    vec4 _e91 = b_world[(w + hand)];
    vec4 _e96 = b_rig[(r + 1)];
    vec4 _e97 = back(_e96);
    vec4 _e98 = after(_e91, _e97);
    vec4 _e101 = b_rig[r];
    vec4 _e102 = after(_e98, _e101);
    vec4 _e104 = back(_e78.turn);
    vec4 _e105 = after(_e102, _e104);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e252 = finger;
            finger = (_e252 + 1);
        }
        loop_init_1 = false;
        int _e109 = finger;
        if ((_e109 < 5)) {
        } else {
            break;
        }
        {
            int _e111 = finger;
            int base_3 = (1 + (4 * _e111));
            k_3 = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e249 = k_3;
                    k_3 = (_e249 + 1);
                }
                loop_init_2 = false;
                int _e119 = k_3;
                if ((_e119 < 3)) {
                } else {
                    break;
                }
                {
                    int _e123 = finger;
                    int _e126 = k_3;
                    int e = ((r + 3) + (((_e123 * 3) + _e126) * 4));
                    vec4 bone = b_rig[e];
                    if ((bone.z < 0.5)) {
                        break;
                    }
                    int node = int(bone.x);
                    vec4 _e139 = still();
                    above_1 = _e139;
                    if ((bone.y >= 0.0)) {
                        vec4 _e149 = b_world[(w + int(bone.y))];
                        above_1 = _e149;
                    }
                    vec4 _e150 = above_1;
                    vec4 _e155 = b_rig[(e + 3)];
                    vec4 _e156 = back(_e155);
                    vec4 _e157 = after(_e150, _e156);
                    vec4 _e162 = b_rig[(e + 2)];
                    vec4 _e163 = after(_e157, _e162);
                    vec4 _e168 = b_rig[(e + 2)];
                    vec4 _e169 = back(_e168);
                    vec4 _e170 = after(_e163, _e169);
                    vec4 _e175 = b_rig[(e + 1)];
                    vec3 _e177 = turned(_e170, _e175.xyz);
                    vec3 _e178 = direction(_e177);
                    int _e181 = k_3;
                    vec4 _e186 = b_hands[(((h + base_3) + _e181) + 1)];
                    int _e190 = k_3;
                    vec4 _e193 = b_hands[((h + base_3) + _e190)];
                    vec3 _e196 = turned(_e105, (_e186.xyz - _e193.xyz));
                    vec3 _e197 = direction(_e196);
                    float d_2 = dot(_e178, _e197);
                    vec4 _e199 = still();
                    swing = _e199;
                    if ((d_2 < 0.99999)) {
                        vec3 c_1 = cross(_e178, _e197);
                        if ((length(c_1) < 1e-6)) {
                            vec3 axis = ((abs(_e178.x) < 0.9) ? vec3(1.0, 0.0, 0.0) : vec3(0.0, 1.0, 0.0));
                            vec3 axis_11_ = cross(_e178, axis);
                            vec3 _e222 = direction(axis_11_);
                            swing = vec4((_e222 * sin((3.1415927 * 0.5))), cos((3.1415927 * 0.5)));
                        } else {
                            vec4 _e234 = unit(vec4(c_1, (1.0 + d_2)));
                            swing = _e234;
                        }
                    }
                    vec4 _e235 = swing;
                    vec4 _e236 = after(_e235, _e163);
                    vec4 _e237 = unit(_e236);
                    vec4 _e241 = above_1;
                    vec4 _e242 = back(_e241);
                    vec4 _e243 = after(_e242, _e237);
                    vec4 _e244 = unit(_e243);
                    b_out[(o + node)] = _e244;
                    b_world[(w + node)] = _e237;
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float part(float a_5) {
    return clamp(a_5, 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float apart_buf0_(int base_1, int a_6, int b_4) {
    vec4 _e6 = b_points[(base_1 + a_6)];
    vec4 _e11 = b_points[(base_1 + b_4)];
    vec2 d_2 = (_e6.xy - _e11.xy);
    return sqrt(((d_2.x * d_2.x) + (d_2.y * d_2.y)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float eye_open_buf1_(int base_2, int a_7) {
    float _e4 = apart_buf0_(base_2, a_7, (a_7 + 3));
    if ((_e4 <= 1e-6)) {
        return 0.0;
    }
    float _e12 = apart_buf0_(base_2, (a_7 + 1), (a_7 + 5));
    float _e17 = apart_buf0_(base_2, (a_7 + 2), (a_7 + 4));
    return ((_e12 + _e17) / (2.0 * _e4));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    int k_4 = 0;
    vec3 right = vec3(0.0);
    vec3 left = vec3(0.0);
    int k_5 = 0;
    Params params = b_params;
    if ((id_5.x >= params.info.y)) {
        return;
    }
    int f = int((params.info.x + id_5.x));
    if ((f >= int(params.info.z))) {
        return;
    }
    int p = (f * 68);
    int o = (f * 14);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e32 = k_4;
            k_4 = (_e32 + 1);
        }
        loop_init = false;
        int _e23 = k_4;
        if ((_e23 < 14)) {
        } else {
            break;
        }
        {
            int _e26 = k_4;
            b_out[(o + _e26)] = vec4(0.0);
        }
    }
    float _e37 = b_points[p].w;
    if ((_e37 <= 0.5)) {
        return;
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e72 = k_5;
            k_5 = (_e72 + 1);
        }
        loop_init_1 = false;
        int _e49 = k_5;
        if ((_e49 < 6)) {
        } else {
            break;
        }
        {
            vec3 _e51 = right;
            int _e55 = k_5;
            vec4 _e58 = b_points[((p + 36) + _e55)];
            right = (_e51 + _e58.xyz);
            vec3 _e61 = left;
            int _e65 = k_5;
            vec4 _e68 = b_points[((p + 42) + _e65)];
            left = (_e61 + _e68.xyz);
        }
    }
    vec3 _e74 = left;
    vec3 _e77 = right;
    vec3 eyes = ((_e74 * 0.16666667) - (_e77 * 0.16666667));
    float size = sqrt(((eyes.x * eyes.x) + (eyes.y * eyes.y)));
    if ((size < 1e-6)) {
        return;
    }
    float _e92 = eye_open_buf1_(p, 36);
    float _e94 = eye_open_buf1_(p, 42);
    float _e97 = apart_buf0_(p, 61, 67);
    float _e100 = apart_buf0_(p, 62, 66);
    float _e104 = apart_buf0_(p, 63, 65);
    float gap = (((_e97 + _e100) + _e104) / (3.0 * size));
    float _e111 = apart_buf0_(p, 48, 54);
    float mouth = ((_e111 / size) / max(0.0001, params.values.z));
    float _e120 = apart_buf0_(p, 21, 39);
    float brow_right = ((_e120 / size) / max(0.0001, params.extra.x));
    float _e129 = apart_buf0_(p, 22, 42);
    float brow_left = ((_e129 / size) / max(0.0001, params.values.w));
    float calm = params.values.x;
    float blink = max(0.0001, (calm * 0.75));
    float _e146 = part(((mouth - 1.0) / 0.25));
    float _e153 = part(((1.0 - brow_left) / 0.2));
    float _e158 = part(((1.0 - brow_right) / 0.2));
    float _e166 = part((((0.5 * (brow_left + brow_right)) - 1.0) / 0.25));
    b_out[o] = vec4(_e153, _e158, _e166, 0.0);
    float _e175 = part(((calm - _e94) / blink));
    float _e178 = part(((calm - _e92) / blink));
    b_out[(o + 2)] = vec4(_e175, _e178, 0.0, 0.0);
    float _e193 = part((((_e94 / max(0.0001, calm)) - 1.0) / 0.3));
    float _e201 = part((((_e92 / max(0.0001, calm)) - 1.0) / 0.3));
    b_out[(o + 5)] = vec4(_e193, _e201, 0.0, 0.0);
    float _e214 = part(((gap - params.values.y) / 0.5));
    b_out[(o + 6)] = vec4(_e214, 0.0, 0.0, 0.0);
    float _e227 = part(((1.0 - mouth) / 0.2));
    b_out[(o + 9)] = vec4(0.0, _e227, 0.0, 0.0);
    b_out[(o + 10)] = vec4(0.0, 0.0, 0.0, _e146);
    b_out[(o + 11)] = vec4(_e146, 0.0, 0.0, 0.0);
    b_out[(o + 13)] = vec4(1.0, 0.0, 0.0, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
    vec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_faces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    vec4 sum = vec4(0.0);
    float weights = 0.0;
    int k_6 = 0;
    vec4 sure = vec4(0.0);
    vec4 mean = vec4(0.0);
    Params params = b_params;
    if ((id_6.x >= params.info.y)) {
        return;
    }
    int t_2 = int((params.info.x + id_6.x));
    int frames = int(params.info.z);
    int f = (t_2 / 13);
    int group = (t_2 - 13 * (t_2 / 13));
    if ((f >= frames)) {
        return;
    }
    float half_ = params.values.x;
    float now_1 = b_times[f];
    k_6 = f;
    while(true) {
        int _e31 = k_6;
        if ((_e31 >= 0)) {
        } else {
            break;
        }
        {
            int _e35 = k_6;
            float _e37 = b_times[_e35];
            if (((now_1 - _e37) > half_)) {
                break;
            }
            int _e41 = k_6;
            float _e43 = b_times[_e41];
            int _e51 = k_6;
            float _e58 = b_faces[((_e51 * 14) + 13)].x;
            float w = ((1.0 - ((now_1 - _e43) / (half_ * 1.0001))) * _e58);
            if ((w > 0.0)) {
                vec4 _e62 = sum;
                int _e64 = k_6;
                vec4 _e69 = b_faces[((_e64 * 14) + group)];
                sum = (_e62 + (_e69 * w));
                float _e72 = weights;
                weights = (_e72 + w);
            }
            int _e74 = k_6;
            k_6 = (_e74 - 1);
        }
    }
    k_6 = (f + 1);
    while(true) {
        int _e79 = k_6;
        if ((_e79 < frames)) {
        } else {
            break;
        }
        {
            int _e82 = k_6;
            float _e84 = b_times[_e82];
            if (((_e84 - now_1) > half_)) {
                break;
            }
            int _e88 = k_6;
            float _e90 = b_times[_e88];
            int _e98 = k_6;
            float _e105 = b_faces[((_e98 * 14) + 13)].x;
            float w_1 = ((1.0 - ((_e90 - now_1) / (half_ * 1.0001))) * _e105);
            if ((w_1 > 0.0)) {
                vec4 _e109 = sum;
                int _e111 = k_6;
                vec4 _e116 = b_faces[((_e111 * 14) + group)];
                sum = (_e109 + (_e116 * w_1));
                float _e119 = weights;
                weights = (_e119 + w_1);
            }
            int _e121 = k_6;
            k_6 = (_e121 + 1);
        }
    }
    vec4 _e130 = b_faces[((f * 14) + 13)];
    sure = _e130;
    vec4 _e137 = b_faces[((f * 14) + group)];
    mean = _e137;
    float _e139 = weights;
    if ((_e139 > 0.0)) {
        vec4 _e142 = sum;
        float _e143 = weights;
        mean = (_e142 * (1.0 / _e143));
        float _e149 = sure.x;
        sure.x = max(_e149, 0.5);
    }
    vec4 _e157 = mean;
    b_out[((f * 14) + group)] = _e157;
    if ((group == 0)) {
        vec4 _e166 = sure;
        b_out[((f * 14) + 13)] = _e166;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    vec4 values;
    vec4 extra;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_points[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_targets[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    vec3 goal = vec3(0.0);
    float low = 0.0;
    vec3 side_1 = vec3(0.0);
    Params params = b_params;
    if ((id_7.x >= params.info.y)) {
        return;
    }
    int t_2 = int((params.info.x + id_7.x));
    if (((t_2 / 2) >= int(params.info.z))) {
        return;
    }
    int hip_at = ((((t_2 / 2) * 26) + 3) + (5 * (t_2 - 2 * (t_2 / 2))));
    float sure_3 = params.values.y;
    vec4 hip = b_points[hip_at];
    vec4 knee = b_points[(hip_at + 1)];
    vec4 ankle = b_points[(hip_at + 2)];
    vec4 heel = b_points[(hip_at + 3)];
    vec4 toe = b_points[(hip_at + 4)];
    if ((((hip.w < sure_3) || (knee.w < sure_3)) || (ankle.w < sure_3))) {
        return;
    }
    goal = ankle.xyz;
    vec4 target = b_targets[t_2];
    if ((target.w > 0.0)) {
        goal = (ankle.xyz + ((target.xyz - ankle.xyz) * target.w));
    }
    low = (ankle.y - params.values.z);
    if ((heel.w >= sure_3)) {
        low = heel.y;
        if ((toe.w >= sure_3)) {
            float _e87 = low;
            low = min(_e87, toe.y);
        }
    } else {
        if ((toe.w >= sure_3)) {
            low = toe.y;
        }
    }
    float _e93 = low;
    float _e95 = goal.y;
    low = (_e93 + (_e95 - ankle.y));
    float _e99 = low;
    if ((_e99 < 0.0)) {
        float _e103 = goal.x;
        float _e105 = goal.y;
        float _e106 = low;
        float _e109 = goal.z;
        goal = vec3(_e103, (_e105 - _e106), _e109);
    }
    vec3 _e111 = goal;
    if ((length((_e111 - ankle.xyz)) < 1e-7)) {
        return;
    }
    float upper = length((knee.xyz - hip.xyz));
    float lower_1 = length((ankle.xyz - knee.xyz));
    vec3 _e125 = goal;
    vec3 to_1 = (_e125 - hip.xyz);
    if ((((length(to_1) < 1e-6) || (upper < 1e-6)) || (lower_1 < 1e-6))) {
        return;
    }
    float d_2 = clamp(length(to_1), (abs((upper - lower_1)) * 1.0001), ((upper + lower_1) * 0.9999));
    vec3 _e146 = direction(to_1);
    side_1 = ((knee.xyz - hip.xyz) - (_e146 * dot((knee.xyz - hip.xyz), _e146)));
    vec3 _e157 = side_1;
    if ((length(_e157) < 1e-6)) {
        side_1 = cross(_e146, vec3(1.0, 0.0, 0.0));
    }
    vec3 _e166 = side_1;
    vec3 _e167 = direction(_e166);
    side_1 = _e167;
    float along = ((((upper * upper) - (lower_1 * lower_1)) + (d_2 * d_2)) / (2.0 * d_2));
    float height = sqrt(max(0.0, ((upper * upper) - (along * along))));
    vec3 end = (hip.xyz + (_e146 * d_2));
    vec3 shift = (end - ankle.xyz);
    vec3 _e194 = side_1;
    b_points[(hip_at + 1)] = vec4(((hip.xyz + (_e146 * along)) + (_e194 * height)), knee.w);
    b_points[(hip_at + 2)] = vec4(end, ankle.w);
    if ((heel.w >= sure_3)) {
        b_points[(hip_at + 3)] = vec4((heel.xyz + shift), heel.w);
    }
    if ((toe.w >= sure_3)) {
        b_points[(hip_at + 4)] = vec4((toe.xyz + shift), toe.w);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel smoothPoints() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6}), 3};
}

inline Kernel evenBones() {
    return {joined(kMetal, {0, 1, 4}),
            joined(kGlsl, {0, 1, 7, 3, 4, 8}), 3};
}

inline Kernel pictureScale() {
    return {joined(kMetal, {0, 1, 5, 6}),
            joined(kGlsl, {0, 1, 7, 9, 4, 10, 11}), 3};
}

inline Kernel solve() {
    return {joined(kMetal, {0, 7, 1, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20}),
            joined(kGlsl, {0, 12, 13, 14, 15, 16, 17, 4, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30}), 6};
}

inline Kernel fingers() {
    return {joined(kMetal, {0, 7, 1, 8, 9, 10, 11, 12, 13, 16, 15, 21, 22}),
            joined(kGlsl, {0, 31, 13, 32, 33, 4, 18, 19, 20, 21, 22, 23, 25, 26, 34}), 4};
}

inline Kernel face() {
    return {joined(kMetal, {0, 1, 23, 24, 25, 26}),
            joined(kGlsl, {0, 1, 35, 4, 36, 37, 38, 39}), 2};
}

inline Kernel smoothFace() {
    return {joined(kMetal, {0, 1, 27}),
            joined(kGlsl, {0, 40, 2, 3, 4, 41}), 3};
}

inline Kernel keepFeet() {
    return {joined(kMetal, {0, 1, 16, 28}),
            joined(kGlsl, {0, 42, 43, 4, 26, 44}), 2};
}

} // namespace nemi::compute::motion_capture
