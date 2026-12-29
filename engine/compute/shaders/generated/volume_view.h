// Made by tools/fledge/shaders.py from volume_view.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::volume_view {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4x4 inverse;
    uint4 info;
    float4 box;
    float4 camera;
    float4 smoke;
    float4 fire;
    float4 controls;
    float4 sun;
    float4 sun_color;
    float4 limits;
    float4 detail;
    float4 light0;
    float4 light1;
    float4 light2;
    float4 light3;
    float4 color0;
    float4 color1;
    float4 color2;
    float4 color3;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Medium {
    float4 optical;
    float scatter;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Air {
    float3 p;
    float burns;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Shape {
    float time;
    float seed;
    float taper;
    float bend;
    float warp;
    float rise;
    float detail;
    float4 sheet;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Piece {
    float weight;
    float heat;
    float h;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 through(float3 eye, float3 way, float3 low, float3 high, float reach) {
    float a = float(0.0f);
    float b = reach;
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if (way[k] == 0.0f) {
            if ((eye[k] < low[k]) || (eye[k] > high[k])) {
                return float2(1.0f, -1.0f);
            }
        } else {
            float x = (low[k] - eye[k]) / way[k];
            float y = (high[k] - eye[k]) / way[k];
            a = max(a, min(x, y));
            b = min(b, max(x, y));
        }
    }
    return float2(a, b);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium nothing() {
    return S1_Medium{float4(0.0f), 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float ease(float v) {
    float x = clamp(v, 0.0f, 1.0f);
    return x * x * (3.0f - 2.0f * x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sheet_hash(int3 p) {
    uint n = ((uint(p.x) * 73856093u) ^ (uint(p.y) * 19349663u)) ^ (uint(p.z) * 83492791u);
    n = (n ^ (n >> 16)) * 2146121005u;
    n = (n ^ (n >> 15)) * 2221713035u;
    return float((n ^ (n >> 16)) & 16777215u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sheet_noise(float3 p) {
    int3 b = int3(int3(floor(p)));
    float3 f = p - float3(float3(b));
    f = f * f * (3.0f - 2.0f * f);
    float a = mix(mix(sheet_hash(b), sheet_hash(b + int3(1, 0, 0)), f.x), mix(sheet_hash(b + int3(0, 1, 0)), sheet_hash(b + int3(1, 1, 0)), f.x), f.y);
    float c = mix(mix(sheet_hash(b + int3(0, 0, 1)), sheet_hash(b + int3(1, 0, 1)), f.x), mix(sheet_hash(b + int3(0, 1, 1)), sheet_hash(b + int3(1, 1, 1)), f.x), f.y);
    return mix(a, c, f.z) * (1.0f / 16777215.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far_noise(float3 p) {
    return sheet_noise(clamp(p, float3(-100000000.0f), float3(100000000.0f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float fade(float detail, float octave) {
    return clamp(detail - octave, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 carried(float3 p, float time, float4 flow, float detail) {
    if ((flow.x <= 0.0f) || (detail == 0.0f)) {
        return p;
    }
    float y = p.y * flow.y - time * flow.z;
    float x = p.x * flow.y;
    float z = p.z * flow.y;
    float grows = ease(max(0.0f, p.y) * flow.y);
    float dx = 2.0f * far_noise(float3(x * 0.35f + 11.0f, y, z * 0.35f + 3.0f)) - 1.0f;
    float dz = 2.0f * far_noise(float3(x * 0.35f + 31.0f, y + 7.0f, z * 0.35f + 17.0f)) - 1.0f;
    return p - float3(fade(detail, 0.0f) * flow.x * grows * dx, 0.0f, fade(detail, 0.0f) * flow.x * grows * dz);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float burning(float3 p, float time, float4 flow, float4 reaction, float detail) {
    if (flow.w <= 0.0f) {
        return 1.0f;
    }
    float shift = float(0.0f);
    if (detail > 0.0f) {
        shift = (far_noise(float3(p.x * flow.y + 9.0f, p.y * flow.y - time * flow.z, p.z * flow.y + 27.0f)) - 0.5f) * reaction.y * fade(detail, 0.0f);
    }
    return 1.0f - ease((p.y - reaction.x + shift) / reaction.y + 0.5f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint flow_row(bool mixed) {
    if (mixed) {
        return 7u;
    }
    return 2u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint part_row(bool mixed) {
    return flow_row(mixed) + 3u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float hash(float3 p) {
    return fract(sin(dot(p, float3(12.9898f, 78.233f, 37.719f))) * 43758.547f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float noise(float3 p) {
    float3 b = floor(p);
    float3 f = p - b;
    f = f * f * (3.0f - 2.0f * f);
    float a = mix(mix(hash(b), hash(b + float3(1.0f, 0.0f, 0.0f)), f.x), mix(hash(b + float3(0.0f, 1.0f, 0.0f)), hash(b + float3(1.0f, 1.0f, 0.0f)), f.x), f.y);
    float c = mix(mix(hash(b + float3(0.0f, 0.0f, 1.0f)), hash(b + float3(1.0f, 0.0f, 1.0f)), f.x), mix(hash(b + float3(0.0f, 1.0f, 1.0f)), hash(b + float3(1.0f, 1.0f, 1.0f)), f.x), f.y);
    return mix(a, c, f.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 swayed(S1_Shape shape, float3 n) {
    float detail = shape.detail;
    float h = 0.5f * (n.y + 1.0f);
    float phase_var = shape.seed + h * 5.2f - shape.time * 4.2f;
    float x = n.x - shape.bend * h * sin(phase_var);
    float z = n.z - shape.bend * h * cos(phase_var * 0.83f);
    if ((shape.warp > 0.0f) && (detail > 0.0f)) {
        float3 p = float3(x * 1.7f + shape.seed, n.y * 3.1f - shape.time * 2.7f, z * 1.7f);
        x -= fade(detail, 0.0f) * shape.warp * h * (2.0f * noise(p) - 1.0f);
        z -= fade(detail, 0.0f) * shape.warp * h * (2.0f * noise(p + float3(19.0f, 7.0f, 3.0f)) - 1.0f);
    }
    return float3(x, n.y, z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float front(S1_Shape shape, float3 p) {
    if (abs(p.y) >= 1.0f) {
        return 0.0f;
    }
    float detail = shape.detail;
    float seed = shape.seed;
    float4 s = shape.sheet;
    float net = s.x;
    float h = 0.5f * (p.y + 1.0f);
    float along = h * 4.6f - shape.time * shape.rise;
    float width = 1.0f - 0.85f * shape.taper * h;
    float dx = (p.x - shape.bend * h * h * (2.0f * sheet_noise(float3(seed + 7.0f, along * 0.45f, 3.0f)) - 1.0f)) / width;
    float dz = (p.z - shape.bend * h * h * (2.0f * sheet_noise(float3(seed + 23.0f, along * 0.45f, 9.0f)) - 1.0f)) / width;
    float rr = dx * dx + dz * dz;
    if (rr >= 1.0f) {
        return 0.0f;
    }
    float n = sheet_noise(float3(dx * 2.2f + seed, along, dz * 2.2f));
    if (detail > 0.0f) {
        n = mix(n, sheet_noise(float3(dx * 4.7f + seed, along * 2.2f, dz * 4.7f)), 0.32f * fade(detail, 0.0f));
    }
    if (detail > 1.0f) {
        n = mix(n, sheet_noise(float3(dx * 9.3f + seed, along * 4.3f, dz * 9.3f)), 0.18f * fade(detail, 1.0f));
    }
    if (detail > 2.0f) {
        n = mix(n, sheet_noise(float3(dx * 19.1f + seed, along * 8.7f, dz * 19.1f)), 0.1f * fade(detail, 2.0f));
    }
    float field = 1.0f - rr + shape.warp * 2.15f * (n - 0.5f);
    if ((net > 0.0f) && (detail > 0.0f)) {
        float k = sheet_noise(float3(dx * 3.1f + seed + 27.0f, along * 1.35f + 11.0f, dz * 3.1f - 7.0f));
        float ridge = 1.0f - 2.0f * abs(k - 0.5f);
        field = mix(field, 0.27f * (1.0f - rr) + 1.2f * (n - 0.5f) + 0.72f * (ridge - 0.5f), fade(detail, 0.0f) * net * ease(h * 4.0f));
    }
    float level_ = 0.48f + 0.12f * s.z * sin(along * 0.8f + seed);
    float thickness = s.y * (1.0f - 0.45f * h);
    float band = ease(1.0f - abs(field - level_) / thickness);
    float cut = fade(detail, 0.0f) * s.w * ease((h - 0.25f) * 1.6f);
    float coverage = 1.0f - cut * ease((0.6f - n) * 4.0f);
    if ((net > 0.0f) && (detail > 0.0f)) {
        float cavity = sheet_noise(float3(dx * 4.2f + seed + 51.0f, along * 2.6f, dz * 4.2f + 19.0f));
        coverage *= 1.0f - fade(detail, 0.0f) * net * ease(h * 3.0f) * ease((0.34f - cavity) * 5.0f);
    }
    return band * ease((1.0f - rr) * 5.0f) * ease(h * 12.0f) * ease((1.0f - h) * 5.0f) * coverage;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float ribbon(S1_Shape shape, float3 n) {
    float detail = shape.detail;
    float4 s = shape.sheet;
    float seed = shape.seed;
    float h = 0.5f * (n.y + 1.0f);
    float w = 1.0f - shape.taper * h;
    float t = shape.time * shape.rise;
    float along = h * 3.4f - t * 0.75f;
    float angle = s.x + shape.bend * h * h * (0.8f + 0.2f * sin(shape.time * 0.9f + seed));
    if ((shape.warp > 0.0f) && (detail > 0.0f)) {
        float radial = n.x * n.x + n.z * n.z;
        float roll = 2.0f * sheet_noise(float3(radial * 1.7f + seed, along * 1.6f, t * 0.23f)) - 1.0f;
        angle += fade(detail, 0.0f) * shape.warp * 1.65f * ease(h * 2.5f) * roll;
    }
    float cs = cos(angle);
    float sn = sin(angle);
    float u = cs * n.x + sn * n.z;
    float v = (-sn) * n.x + cs * n.z;
    float q = (u - 0.24f * h * (2.0f * sheet_noise(float3(seed, along, 0.0f)) - 1.0f)) / w;
    if (abs(q) >= 1.0f) {
        return 0.0f;
    }
    float bend = s.z * (0.35f + 0.65f * h) * (2.0f * sheet_noise(float3(q * 1.6f + seed, along, 0.31f * t)) - 1.0f);
    if (detail > 0.0f) {
        bend += fade(detail, 0.0f) * s.z * 0.55f * h * (2.0f * sheet_noise(float3(q * 3.7f + seed, along * 2.7f, 0.45f * t)) - 1.0f);
    }
    if (detail > 1.0f) {
        bend += fade(detail, 1.0f) * s.z * 0.22f * h * (2.0f * sheet_noise(float3(q * 8.1f + seed, along * 5.2f, 0.57f * t)) - 1.0f);
    }
    if (detail > 2.0f) {
        bend += fade(detail, 2.0f) * s.z * 0.09f * h * (2.0f * sheet_noise(float3(q * 17.0f + seed, along * 11.0f, 0.7f * t)) - 1.0f);
    }
    float tear = fade(detail, 0.0f) * s.w * ease((h - 0.16f) * 1.5f);
    float coverage = float(1.0f);
    float thin = float(1.0f);
    if (tear > 0.0f) {
        float pattern = sheet_noise(float3(q * 3.4f + seed, along * 3.2f, 1.3f + t * 0.3f));
        float fine = float(0.5f);
        if (detail > 1.0f) {
            fine = mix(0.5f, sheet_noise(float3(q * 8.2f + seed, along * 6.4f, 2.1f + t * 0.5f)), fade(detail, 1.0f));
        }
        float cut = ease((0.75f * pattern + 0.25f * fine - 0.43f) * 5.0f);
        coverage = max(0.0f, 1.0f - tear * 1.65f * cut);
        thin = 1.0f - 0.65f * tear * cut;
    }
    if ((shape.warp > 0.0f) && (detail > 0.0f)) {
        float grain = sheet_noise(float3(q * 4.3f + seed, along * 4.1f, t * 0.37f));
        thin *= 1.0f - fade(detail, 0.0f) * shape.warp * 0.58f * ease((grain - 0.15f) * 1.5f);
    }
    float band = abs(v - bend) / (s.y * (1.0f - 0.5f * h) * thin);
    if (band >= 1.0f) {
        return 0.0f;
    }
    return ease(1.0f - band) * ease((1.0f - abs(q)) * 4.0f) * ease(h * 12.0f) * ease((1.0f - h) * 5.0f) * coverage;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float tongue(S1_Shape shape, float3 n) {
    if (abs(n.y) >= 1.0f) {
        return 0.0f;
    }
    float seed = shape.seed;
    float h = 0.5f * (n.y + 1.0f);
    float along = h * 3.4f - shape.time * shape.rise * 0.75f;
    float split = ease((h - 0.28f) * 2.1f);
    float stretch = 0.83f + 0.17f * sheet_noise(float3(seed + 41.0f, shape.time * shape.rise * 0.4f, 5.0f));
    float y = 2.0f * h / stretch - 1.0f;
    if (abs(y) >= 1.0f) {
        return 0.0f;
    }
    float off = 0.48f * split * (0.65f + 0.35f * sheet_noise(float3(seed + 13.0f, along, 7.0f)));
    float sn = sin(shape.sheet.x);
    float cs = cos(shape.sheet.x);
    float2 both_var = float2(0.0f);
    for (int k = 0, k_end2 = 2; k < k_end2; k++) {
        if ((k == 1) && ((split <= 0.0f) || (shape.detail == 0.0f))) {
            return both_var.x;
        }
        float side = float(1 - 2 * k) * off;
        both_var[k] = ribbon(shape, float3(n.x + sn * side, y, n.z - cs * side));
    }
    float tear = ease((h - 0.48f) * 3.0f);
    float neck = ease(1.0f - abs(h - 0.64f) * 11.0f);
    float pulse = ease((sheet_noise(float3(seed + 71.0f, along * 1.5f, 3.0f)) - 0.45f) * 3.0f);
    float gate = 1.0f - shape.sheet.w * pulse * max(neck, 0.55f * tear);
    return max(both_var.x, both_var.y * split * gate * fade(shape.detail, 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float plume(S1_Shape shape, float3 p) {
    if (abs(p.y) >= 1.0f) {
        return 0.0f;
    }
    float detail = shape.detail;
    float seed = shape.seed;
    float warp = shape.warp;
    float roll = shape.sheet.x;
    float edge = shape.sheet.z;
    float h = 0.5f * (p.y + 1.0f);
    float along = h * 4.5f - shape.time * shape.rise;
    float width = 1.0f - shape.taper * (1.0f - h) * (1.0f - h);
    float dx = p.x - shape.bend * h * h * (2.0f * sheet_noise(float3(seed, along * 0.52f, 1.0f)) - 1.0f);
    float dz = p.z - shape.bend * h * h * (2.0f * sheet_noise(float3(seed + 19.0f, along * 0.52f, 4.0f)) - 1.0f);
    if ((edge > 0.0f) && (detail > 0.0f)) {
        float radial = sqrt(dx * dx + dz * dz);
        float ax = dx / max(radial, 1e-5f);
        float az = dz / max(radial, 1e-5f);
        float angle = roll * (0.4f + 0.6f * h) * sin(along * 0.65f + seed);
        float cs = cos(angle);
        float sn = sin(angle);
        float u = cs * ax + sn * az;
        float v = (-sn) * ax + cs * az;
        float lobe = 2.0f * sheet_noise(float3(u * 1.7f + seed, along * 1.45f, v * 1.7f)) - 1.0f;
        if (detail > 1.0f) {
            lobe = mix(lobe, 2.0f * sheet_noise(float3(u * 4.3f + seed, along * 3.1f, v * 4.3f)) - 1.0f, 0.28f * fade(detail, 1.0f));
        }
        if (detail > 2.0f) {
            lobe = mix(lobe, 2.0f * sheet_noise(float3(u * 9.1f + seed, along * 6.3f, v * 9.1f)) - 1.0f, 0.14f * fade(detail, 2.0f));
        }
        width *= 1.0f + fade(detail, 0.0f) * edge * 0.65f * ease(h * 4.0f) * ease(radial / (width * 0.35f)) * lobe;
    }
    float rr = (dx * dx + dz * dz) / (width * width);
    if (rr >= 1.0f) {
        return 0.0f;
    }
    float base = (1.0f - rr) * ease(h * 12.0f) * ease((1.0f - h) * 3.2f);
    if ((warp <= 0.0f) || (detail == 0.0f)) {
        return base;
    }
    float nx = dx / width;
    float nz = dz / width;
    float flow = along;
    float lobes = float(1.0f);
    if (roll != 0.0f) {
        float angle = roll * (0.25f + 0.75f * h) * (1.0f - 0.65f * rr) * (2.0f * sheet_noise(float3(seed + 37.0f, along * 0.72f, 7.0f)) - 1.0f);
        float cs = cos(angle);
        float sn = sin(angle);
        float rx = cs * nx + sn * nz;
        nz = (-sn) * nx + cs * nz;
        nx = rx;
        flow += 0.65f * roll * rr * (2.0f * sheet_noise(float3(seed + 9.0f, along * 0.8f, 3.0f)) - 1.0f);
        float coarse = sheet_noise(float3(nx * 1.35f + seed, flow * 0.8f, nz * 1.35f));
        lobes = 1.0f - min(1.0f, abs(roll)) * 0.75f * (1.0f - ease((coarse - 0.18f) * 1.8f));
    }
    float n = sheet_noise(float3(nx * 2.8f + seed, flow, nz * 2.8f));
    if (detail > 1.0f) {
        n = mix(n, sheet_noise(float3(nx * 6.2f + seed, flow * 2.1f, nz * 6.2f)), 0.35f * fade(detail, 1.0f));
    }
    if (detail > 2.0f) {
        n = mix(n, sheet_noise(float3(nx * 13.4f + seed, flow * 4.6f, nz * 13.4f)), 0.2f * fade(detail, 2.0f));
    }
    float carve = ease((base - warp * 0.72f * (1.0f - n)) * 3.2f);
    return mix(base, base * (1.0f - warp * 0.88f + warp * 0.88f * carve) * (0.72f + 0.28f * n) * lobes, fade(detail, 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float candle(S1_Shape shape, float3 n) {
    float h = 0.5f * (n.y + 1.0f);
    float width = 1.0f - shape.taper * h;
    return max(0.0f, 1.0f - (n.x * n.x + n.z * n.z) / (width * width)) * clamp(4.0f * h, 0.0f, 1.0f) * clamp(6.0f * (1.0f - h), 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float billow(S1_Shape shape, float3 p) {
    float detail = shape.detail;
    float warp = shape.warp;
    float base = max(0.0f, 1.0f - dot(p, p));
    if (((base <= 0.0f) || (warp <= 0.0f)) || (detail == 0.0f)) {
        return base;
    }
    float t = shape.time * 0.85f;
    float3 q = p * 2.7f + float3(shape.seed, -t, 0.0f);
    float3 d = p + warp * 0.25f * (2.0f * float3(sheet_noise(q), sheet_noise(q + float3(17.0f, 5.0f, 13.0f)), sheet_noise(q + float3(7.0f, 19.0f, 3.0f))) - float3(1.0f));
    float n = sheet_noise(d * 3.5f + float3(shape.seed, -t, 0.0f));
    if (detail > 1.0f) {
        n = mix(n, sheet_noise(d * 7.9f + float3(shape.seed, (-t) * 2.0f, 0.0f)), 0.3f * fade(detail, 1.0f));
    }
    if (detail > 2.0f) {
        n = mix(n, sheet_noise(d * 17.1f + float3(shape.seed, (-t) * 4.0f, 0.0f)), 0.15f * fade(detail, 2.0f));
    }
    float carved = ease((base - warp * 0.8f * (1.0f - n)) * 3.0f);
    return mix(base, base * (1.0f - warp + warp * carved), fade(detail, 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float support(float kind, S1_Shape shape, float3 n) {
    if (kind > 4.5f) {
        return front(shape, n);
    }
    if (kind > 3.5f) {
        return tongue(shape, n);
    }
    if (kind > 2.5f) {
        return plume(shape, n);
    }
    if (kind > 1.5f) {
        return ribbon(shape, n);
    }
    if (kind > 0.5f) {
        return candle(shape, n);
    }
    return billow(shape, n);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 heat_color(float kelvin) {
    if (kelvin <= 1000.0f) {
        return mix(float3(0.12f, 0.001f, 0.0f), float3(1.0f, 0.035f, 0.002f), clamp((kelvin - 650.0f) / 350.0f, 0.0f, 1.0f));
    }
    if (kelvin <= 1600.0f) {
        return mix(float3(1.0f, 0.035f, 0.002f), float3(1.0f, 0.29f, 0.025f), (kelvin - 1000.0f) / 600.0f);
    }
    if (kelvin <= 2400.0f) {
        return mix(float3(1.0f, 0.29f, 0.025f), float3(1.0f, 0.75f, 0.36f), (kelvin - 1600.0f) / 800.0f);
    }
    return mix(float3(1.0f, 0.75f, 0.36f), float3(1.0f), clamp((kelvin - 2400.0f) / 1600.0f, 0.0f, 1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_row(int3 p, int n) {
    return 2 * ((p.z * n + p.y) * n + p.x);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float flicker(float3 p) {
    return clamp((noise(p * 2.3f) * 0.7f + noise(p * 6.1f) * 0.3f - 0.26f) * 2.15f, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float billows(float3 p, float strength) {
    if (strength <= 0.0f) {
        return 1.0f;
    }
    return max(0.025f, 1.0f + strength * ((noise(p * 0.95f) - 0.5f) * 4.4f + (noise(p * 3.1f) - 0.5f) * 1.3f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sixteenths(float2 part, float2 ray) {
    float from = max(part.x, ray.x);
    if ((part.y <= from) || (ray.y <= ray.x)) {
        return 0u;
    }
    float scale = 16.0f / (ray.y - ray.x);
    uint first = uint(clamp(floor((from - ray.x) * scale), 0.0f, 15.0f));
    uint last = uint(clamp(floor((part.y - ray.x) * scale), 0.0f, 15.0f));
    return (uint(1) << (last + 1u)) - (uint(1) << first);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint share(uint2 rays, uint k, uint hot) {
    uint bit = uint(1) << k;
    if ((rays.x & bit) == 0u) {
        return 0u;
    }
    if ((rays.y & bit) != 0u) {
        return hot;
    }
    return 1u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 pick(float4 a, float4 b, float4 c, float4 d, int i) {
    if (i == 0) {
        return a;
    }
    if (i == 1) {
        return b;
    }
    if (i == 2) {
        return c;
    }
    return d;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float phase(float cosine, float g) {
    float v = max(0.001f, 1.0f + g * g - 2.0f * g * cosine);
    return (1.0f - g * g) / (12.566371f * v * sqrt(v));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 row_between_buf0(const device float4* cells, float3 p, float4 box, int n, int row) {
    float3 q = (p - box.xyz) / box.w;
    if ((((((q.x < 0.0f) || (q.y < 0.0f)) || (q.z < 0.0f)) || (q.x >= float(n))) || (q.y >= float(n))) || (q.z >= float(n))) {
        return float3(0.0f);
    }
    q = clamp(q - float3(0.5f), float3(0.0f), float3(float(n - 1)));
    int3 b = min(int3(int3(q)), int3(n - 2));
    float3 f = q - float3(float3(b));
    int at = cell_row(b, n) + row;
    int y = 2 * n;
    int z = 2 * n * n;
    float3 low = mix(mix(cells[at].xyz, cells[at + 2].xyz, f.x), mix(cells[at + y].xyz, cells[at + y + 2].xyz, f.x), f.y);
    float3 high = mix(mix(cells[at + z].xyz, cells[at + z + 2].xyz, f.x), mix(cells[at + z + y].xyz, cells[at + z + y + 2].xyz, f.x), f.y);
    return mix(low, high, f.z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium matter_of_buf1(const device float4* parts, uint at, S1_Piece one, float burns, float spent, float4 reaction) {
    float4 matter = parts[at + 2u];
    float4 light = parts[at + 3u];
    float cooling = 1.0f - burns;
    float3 glow = light.xyz;
    if (matter.z > 0.0f) {
        float root = 1.0f - matter.y * (1.0f - ease(one.h * 3.5f));
        glow = glow + heat_color(650.0f + (matter.z - 650.0f) * one.heat) * (matter.w * one.heat * one.heat * root * (1.0f - spent * cooling));
    }
    bool hot = (matter.z > 0.0f) && (matter.w > 0.0f);
    bool dark = (((!hot) && (light.x == 0.0f)) && (light.y == 0.0f)) && (light.z == 0.0f);
    float density = matter.x;
    if (dark) {
        density = matter.x * (1.0f - spent * burns);
    }
    float soot = float(0.0f);
    if (hot) {
        soot = reaction.z * spent * cooling;
    }
    float all_ = density + soot;
    if (dark) {
        soot += density;
    }
    return S1_Medium{float4(all_, glow) * one.weight, (all_ - reaction.w * soot) * one.weight};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float mask_weight_buf2(const device float4* masks, float3 p, uint wanted, uint count, uint first) {
    float weight = float(1.0f);
    for (int i = 0, i_end3 = int(count); i < i_end3; i++) {
        uint bits = wanted >> uint(i);
        if (bits == 0u) {
            break;
        }
        if ((bits & 1u) == 0u) {
            continue;
        }
        uint at = first + (uint(i) * 3u);
        float4 place = masks[at];
        float4 size_ = masks[at + 1u];
        float4 how = masks[at + 2u];
        float3 n = (p - place.xyz) / size_.xyz;
        float far = length(n);
        if (place.w > 0.5f) {
            far = max(max(abs(n.x), abs(n.y)), abs(n.z));
        }
        float coverage = float(0.0f);
        if (size_.w > 0.0f) {
            coverage = ease((1.0f - far) / size_.w);
        } else if (far < 1.0f) {
            coverage = 1.0f;
        }
        if (how.y > 0.5f) {
            coverage = 1.0f - coverage;
        }
        weight *= 1.0f - how.x * (1.0f - coverage);
        if (weight <= 0.0f) {
            break;
        }
    }
    return weight;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Piece piece_buf3(const device float4* parts, const device float4* masks, uint at, float3 p, float3 unmoved, float detail, float whole, float4 head, uint first_mask) {
    S1_Piece none = S1_Piece{0.0f, 0.0f, 0.0f};
    float4 center = parts[at];
    float4 size_ = parts[at + 1u];
    float4 flags = parts[at + 7u];
    uint part_bits = uint(flags.x);
    uint least = part_bits >> 16;
    float active = float(1.0f);
    if (least != 0u) {
        active = fade(detail, float(least) - 1.0f);
    }
    if (active <= 0.0f) {
        return none;
    }
    float3 n = (p - center.xyz) / size_.xyz;
    if (((abs(n.y) >= 1.0f) || (abs(n.x) >= flags.y)) || (abs(n.z) >= flags.z)) {
        return none;
    }
    float4 light = parts[at + 3u];
    float4 form = parts[at + 4u];
    float4 more = parts[at + 6u];
    float time = head.w;
    float seed = more.w;
    float h = 0.5f * (n.y + 1.0f);
    S1_Shape shape = S1_Shape{time, seed, form.x, form.y, form.z, more.x, detail, parts[at + 5u]};
    if ((center.w > 0.5f) && (center.w <= 1.5f)) {
        n = swayed(shape, n);
    }
    float there = support(center.w, shape, n);
    if (there <= 0.0f) {
        return none;
    }
    float weight = powr(there, form.w) * size_.w * whole * active;
    if ((more.y > 0.0f) && (detail > 0.0f)) {
        float3 np = n * more.z + float3(seed, seed * 0.73f - time * 2.7f, seed * 0.31f);
        float grain = noise(np);
        if (detail > 1.0f) {
            grain = mix(grain, noise(np * 2.1f), 0.3f * fade(detail, 1.0f));
        }
        if (detail > 2.0f) {
            grain = mix(grain, noise(np * 4.3f), 0.15f * fade(detail, 2.0f));
        }
        weight *= max(0.0f, 1.0f - fade(detail, 0.0f) * more.y * (1.0f - there) * clamp((0.55f - grain) * 2.0f, 0.0f, 1.0f));
    }
    weight *= mask_weight_buf2(masks, unmoved, part_bits & 65535u, uint(head.y), first_mask);
    return S1_Piece{weight, max(0.0f, 1.0f - light.w * h) * (1.0f - flags.w * (1.0f - ease(there))), h};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 near_buf4(const device float4* parts, float3 p, uint count, uint first, bool mixed) {
    uint at = (first + part_row(mixed)) + (count * 8u);
    float3 q = (p - parts[at].xyz) / parts[at + 1u].xyz;
    if (!((((((q.x >= 0.0f) && (q.x <= 1.0f)) && (q.y >= 0.0f)) && (q.y <= 1.0f)) && (q.z >= 0.0f)) && (q.z <= 1.0f))) {
        return uint2(4294967295u);
    }
    uint3 cell = uint3(uint3(clamp(floor(q * 4.0f), float3(0.0f), float3(3.0f))));
    uint4 bits = uint4(uint4(parts[(((at + 2u) + cell.x) + (4u * cell.y)) + (16u * cell.z)]));
    return uint2(bits.x | (bits.y << 16), bits.z | (bits.w << 16));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Air air_buf5(const device float4* parts, uint row, float3 place, float time, float detail) {
    float4 frame = parts[row];
    float4 flow = parts[row + 1u];
    float4 reaction = parts[row + 2u];
    float3 p = place;
    float burns = float(1.0f);
    if ((flow.x > 0.0f) || (flow.w > 0.0f)) {
        float3 local = carried((p - frame.xyz) / frame.w, time, flow, detail);
        if ((flow.x > 0.0f) && (detail > 0.0f)) {
            p = frame.xyz + local * frame.w;
        }
        burns = burning(local, time, flow, reaction, detail);
    }
    return S1_Air{p, burns};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium at_detail_buf6(const device float4* parts, const device float4* masks, float3 place, float3 unmoved, float detail, uint first, uint first_mask, bool mixed) {
    float4 head = parts[first];
    uint count = uint(head.x);
    uint bits = uint(head.z);
    float whole = mask_weight_buf2(masks, unmoved, bits & 65535u, uint(head.y), first_mask);
    if ((whole <= 0.0f) || (count == 0u)) {
        return nothing();
    }
    S1_Air here = air_buf5(parts, first + flow_row(mixed), place, head.w, detail);
    float spent = parts[(first + flow_row(mixed)) + 1u].w;
    float4 reaction = parts[(first + flow_row(mixed)) + 2u];
    bool indexed = (bits & 131072u) != 0u;
    uint2 wanted = uint2(0u);
    if (indexed) {
        wanted = near_buf4(parts, here.p, count, first, mixed);
    }
    float4 optical = float4(0.0f);
    float scatter = float(0.0f);
    uint next = uint(0);
    while (next < count) {
        uint i = next;
        if (indexed) {
            if (wanted.x != 0u) {
                i = ctz(wanted.x);
                wanted.x = wanted.x & (wanted.x - 1u);
            } else if (wanted.y != 0u) {
                i = 32u + ctz(wanted.y);
                wanted.y = wanted.y & (wanted.y - 1u);
            } else {
                break;
            }
            if (i >= count) {
                break;
            }
        }
        next = i + 1u;
        uint at = (first + part_row(mixed)) + (i * 8u);
        S1_Piece one = piece_buf3(parts, masks, at, here.p, unmoved, detail, whole, head, first_mask);
        if (one.weight <= 0.0f) {
            continue;
        }
        S1_Medium of_it = matter_of_buf1(parts, at, one, here.burns, spent, reaction);
        optical = optical + of_it.optical;
        scatter += of_it.scatter;
    }
    return S1_Medium{optical, scatter};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium effect_at_buf7(const device float4* parts, const device float4* masks, float3 p, float3 unmoved, float detail, bool single, uint first, uint first_mask, bool mixed) {
    float level_ = clamp(detail, 0.0f, 3.0f);
    float lower = floor(level_);
    float rest = level_ - lower;
    float from = lower;
    if (single) {
        from = level_;
        rest = 0.0f;
    }
    S1_Medium medium = nothing();
    for (int k = 0, k_end4 = 2; k < k_end4; k++) {
        if ((k == 1) && (rest <= 0.0f)) {
            break;
        }
        S1_Medium next = at_detail_buf6(parts, masks, p, unmoved, from + float(k), first, first_mask, mixed);
        if (k == 0) {
            medium = next;
        } else {
            medium = S1_Medium{mix(medium.optical, next.optical, rest), mix(medium.scatter, next.scatter, rest)};
        }
    }
    return medium;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium effect_buf8(const device float4* parts, const device float4* masks, float3 p, float3 unmoved, uint first, uint first_mask, bool mixed) {
    return effect_at_buf7(parts, masks, p, unmoved, parts[first + 1u].x, (uint(parts[first].z) & 65536u) != 0u, first, first_mask, mixed);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium both_buf9(const device float4* cells, const device float4* parts, const device float4* masks, float3 p) {
    float4 weights = parts[3];
    float4 heat_of = parts[4];
    float4 fire = parts[5];
    float4 flow = parts[6];
    int n = int(weights.x);
    float3 gas_var = row_between_buf0(cells, p, parts[2], n, 1);
    float gate = mix(1.0f, smoothstep(0.0f, max(0.001f, heat_of.w), max(0.0f, gas_var.y - heat_of.z)), heat_of.y);
    S1_Medium shapes_var = nothing();
    if (((parts[0].x > 0.0f) && (gate > 0.0f)) && ((weights.w > 0.0f) || (heat_of.x > 0.0f))) {
        float3 away = float3(0.0f);
        if ((flow.x > 0.0f) && (flow.y > 0.0f)) {
            away = row_between_buf0(cells, p, parts[2], n, 0) * flow.x;
            away = away * min(1.0f, flow.y / max(1e-6f, length(away)));
        }
        shapes_var = effect_buf8(parts, masks, p - away, p, 0u, 0u, true);
    }
    float heat = max(0.0f, gas_var.y - heat_of.z) * fire.w;
    if ((heat > 0.0f) && (weights.z > 0.0f)) {
        heat = heat * flicker(p);
    } else {
        heat = 0.0f;
    }
    float smoke = gas_var.x * weights.y;
    return S1_Medium{float4(smoke + shapes_var.optical.x * weights.w * gate, fire.xyz * (heat * weights.z) + shapes_var.optical.yzw * (heat_of.x * gate)), smoke + shapes_var.scatter * weights.w * gate};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium effects_buf10(const device float4* parts, const device float4* masks, float3 p, uint wanted) {
    S1_Medium medium = nothing();
    for (int i = 0, i_end5 = int(parts[0].x); i < i_end5; i++) {
        if ((wanted & (uint(1) << uint(i))) == 0u) {
            continue;
        }
        float4 low = parts[2 + 3 * i];
        float4 high = parts[3 + 3 * i];
        if ((((((p.x < low.x) || (p.y < low.y)) || (p.z < low.z)) || (p.x > high.x)) || (p.y > high.y)) || (p.z > high.z)) {
            continue;
        }
        S1_Medium one = effect_buf8(parts, masks, p, p, uint(low.w), uint(high.w), false);
        medium = S1_Medium{medium.optical + one.optical, medium.scatter + one.scatter};
    }
    return medium;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Medium medium_at_buf11(int kind, const device float4* cells, const device float4* parts, const device float4* masks, Params params, float3 p, uint wanted) {
    if (kind == 1) {
        return effect_buf8(parts, masks, p, p, 0u, 0u, false);
    }
    if (kind == 2) {
        return effects_buf10(parts, masks, p, wanted);
    }
    if (kind == 3) {
        return both_buf9(cells, parts, masks, p);
    }
    float3 gas_var = row_between_buf0(cells, p, params.box, int(params.info.z), 1);
    return S1_Medium{float4(gas_var.xy, 0.0f, 0.0f), gas_var.x};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 top_of_buf12(int kind, const device float4* parts, Params params) {
    if (kind == 0) {
        return params.box.xyz + float3(params.box.w * float(params.info.z));
    }
    return params.box.xyz + parts[1].yzw;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float shadow_buf13(int kind, const device float4* cells, const device float4* parts, const device float4* masks, Params params, float3 p, float3 way, float reach) {
    int steps = int(params.limits.x);
    if ((steps == 0) || (reach <= 0.0f)) {
        return 1.0f;
    }
    float2 ray = through(p, way, params.box.xyz, top_of_buf12(kind, parts, params), reach);
    if (ray.y <= ray.x) {
        return 1.0f;
    }
    float ds = (ray.y - ray.x) / float(steps);
    float thick = 0.0f;
    for (int i = 0, i_end6 = steps; i < i_end6; i++) {
        float3 q = p + way * (ray.x + (float(i) + 0.5f) * ds);
        float density = medium_at_buf11(kind, cells, parts, masks, params, q, 255u).optical.x;
        if (density > 0.0f) {
            thick += density * billows(q - params.detail.xyz, params.limits.z) * params.smoke.w * ds;
        }
        if (thick > 12.0f) {
            break;
        }
    }
    return exp(-thick);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 occupied_buf14(bool many, bool mixed, const device float4* parts, float3 eye, float3 way, float2 ray) {
    uint there = uint(0);
    uint hot = uint(0);
    if (many) {
        for (int i = 0, i_end7 = int(parts[0].x); i < i_end7; i++) {
            int at = 2 + 3 * i;
            uint bits = sixteenths(through(eye, way, parts[at].xyz, parts[at + 1].xyz, ray.y), ray);
            there = there | bits;
            if (parts[at + 2].x > 0.0f) {
                hot = hot | bits;
            }
        }
        return uint2(there, hot);
    }
    float pad = float(0.0f);
    if (parts[1].x > 0.0f) {
        pad = parts[flow_row(mixed) + 1u].x * parts[flow_row(mixed)].w;
    }
    float3 room = float3(pad, 0.0f, pad);
    if (mixed) {
        float4 gas_var = parts[2];
        float4 weights = parts[3];
        if (parts[6].x > 0.0f) {
            room = room + float3(parts[6].y);
        }
        if ((weights.y > 0.0f) || (weights.z > 0.0f)) {
            uint bits = sixteenths(through(eye, way, gas_var.xyz, gas_var.xyz + float3(gas_var.w * weights.x), ray.y), ray);
            there = there | bits;
            if (weights.z > 0.0f) {
                hot = hot | bits;
            }
        }
    }
    for (int i = 0, i_end8 = int(parts[0].x); i < i_end8; i++) {
        uint at = part_row(mixed) + (uint(i) * 8u);
        float4 matter = parts[at + 2u];
        float4 light = parts[at + 3u];
        bool glows = ((matter.z > 0.0f) && (matter.w > 0.0f)) || (max(max(light.x, light.y), light.z) > 0.0f);
        if ((!glows) && (matter.x <= 0.0f)) {
            continue;
        }
        float3 extent = parts[at + 1u].xyz * float3(parts[at + 7u].y, 1.0f, parts[at + 7u].z) + room;
        uint bits = sixteenths(through(eye, way, parts[at].xyz - extent, parts[at].xyz + extent, ray.y), ray);
        there = there | bits;
        if (glows) {
            hot = hot | bits;
        }
    }
    return uint2(there, hot);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float shadow_on_buf15(int kind, const device float4* cells, const device float4* parts, const device float4* masks, Params params, float3 p) {
    float3 way = params.sun.xyz;
    float2 ray = through(p, way, params.box.xyz, top_of_buf12(kind, parts, params), params.controls.z);
    if (ray.y <= ray.x) {
        return 1.0f;
    }
    float long_ = ray.y - ray.x;
    int count = int(clamp(ceil(long_ / params.box.w), 1.0f, params.limits.x * 16.0f));
    float ds = long_ / float(count);
    float3 axis = float3(1.0f, 0.0f, 0.0f);
    if (abs(way.y) < 0.9f) {
        axis = float3(0.0f, 1.0f, 0.0f);
    }
    float3 side = normalize(cross(way, axis));
    float3 up = cross(side, way);
    float thick = 0.0f;
    for (int i = 0, i_end9 = count; i < i_end9; i++) {
        float t = ray.x + (float(i) + 0.5f) * ds;
        float radius = params.box.w * 0.35f + t * 0.045f;
        float3 q = p + way * t;
        float sum = 0.0f;
        for (int k = 0, k_end10 = 4; k < k_end10; k++) {
            float3 off = side;
            if (k >= 2) {
                off = up;
            }
            sum += medium_at_buf11(kind, cells, parts, masks, params, q + off * (radius * float(1 - 2 * (k % 2))), 255u).optical.x;
        }
        float density = 0.25f * sum;
        if (density > 0.0f) {
            thick += density * params.smoke.w * ds * billows(q - params.detail.xyz, params.limits.z * 0.25f);
        }
        if (thick > 10.0f) {
            break;
        }
    }
    return exp(-thick);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 seen_buf16(int kind, const device float4* cells, const device float4* parts, const device float4* masks, Params params, uint2 id, float4 behind, float depth) {
    if (!((depth >= 0.0f) && (depth <= 1.0f))) {
        return behind;
    }
    float2 place = (float2(float2(id)) + float2(0.5f)) / float2(float2(params.info.xy));
    if (params.camera.x > 0.5f) {
        place.y = 1.0f - place.y;
    }
    float2 clip = place * 2.0f - 1.0f;
    float4 near_var = params.inverse * float4(clip, 1.0f - params.camera.y, 1.0f);
    float4 far = params.inverse * float4(clip, min(depth, 0.99999f) * params.camera.y + 1.0f - params.camera.y, 1.0f);
    if ((abs(near_var.w) < 1e-8f) || (abs(far.w) < 1e-8f)) {
        return behind;
    }
    float3 eye = near_var.xyz / near_var.w;
    float3 end = far.xyz / far.w;
    float reach = length(end - eye);
    if (!(reach > 1e-6f)) {
        return behind;
    }
    float3 way = (end - eye) / reach;
    bool on_scene = depth < 0.99999f;
    if (on_scene) {
        reach = min(reach, params.camera.z);
    } else {
        reach = params.camera.z;
    }
    float4 back = behind;
    if ((on_scene && (params.sun.w > 0.0f)) && (params.limits.x > 0.0f)) {
        float direct = params.sun.w / (1.0f + params.controls.y + params.sun.w);
        back = float4(behind.xyz * (1.0f - direct * (1.0f - shadow_on_buf15(kind, cells, parts, masks, params, end))), behind.w);
    }
    uint wanted = uint(255);
    if (kind == 2) {
        uint first = uint(parts[0].w);
        if (first != 0u) {
            uint2 tile = uint2(uint2(clamp(floor(place * 16.0f), float2(0.0f), float2(15.0f))));
            uint n = tile.x + (16u * tile.y);
            wanted = uint(parts[first + n / 4u][int(n % 4u)]);
        }
        if (wanted == 0u) {
            return back;
        }
    }
    float2 ray = through(eye, way, params.box.xyz, top_of_buf12(kind, parts, params), reach);
    if (ray.y <= ray.x) {
        return back;
    }
    float step_ = params.box.w * 0.5f;
    if (kind != 0) {
        step_ = max(1e-6f, params.detail.w * 0.5f);
    }
    uint steps = uint(clamp(ceil((ray.y - ray.x) / step_), 1.0f, float(params.info.w)));
    float ds = (ray.y - ray.x) / float(steps);
    float jitter = (hash(float3(float(id.x), float(id.y), 0.0f)) - 0.5f) * 0.7f;
    float through_ = 1.0f;
    float3 light = float3(0.0f);
    uint hot = uint(clamp(params.controls.x, 1.0f, 8.0f));
    bool adaptive = (kind != 0) && (params.controls.x >= 1.0f);
    uint2 rays = uint2(0u);
    uint runs = uint(0);
    uint total = uint(0);
    if (adaptive) {
        rays = occupied_buf14(kind == 2, kind == 3, parts, eye, way, ray);
        if (rays.x == 0u) {
            return back;
        }
        uint last = uint(0);
        for (int k = 0, k_end11 = 16; k < k_end11; k++) {
            uint w = share(rays, uint(k), hot);
            total = total + w;
            if ((w > 0u) && (w != last)) {
                runs = runs + 1u;
            }
            last = w;
        }
        adaptive = (runs > 0u) && (runs <= steps);
    }
    uint before = uint(0);
    uint spent = uint(0);
    uint bin = uint(0);
    uint left = uint(0);
    uint run_steps = uint(0);
    float run_from = ray.x;
    float run_ds = ds;
    for (int i = 0, i_end12 = int(steps); i < i_end12; i++) {
        if (through_ <= 0.0001f) {
            break;
        }
        float t = ray.x + (float(i) + 0.5f + jitter) * ds;
        float dt = ds;
        if (adaptive) {
            if (left == 0u) {
                while (bin < 16u) {
                    if (share(rays, bin, hot) != 0u) {
                        break;
                    }
                    bin = bin + 1u;
                }
                if (bin >= 16u) {
                    break;
                }
                uint from = bin;
                uint w = share(rays, bin, hot);
                bin = bin + 1u;
                while (bin < 16u) {
                    if (share(rays, bin, hot) != w) {
                        break;
                    }
                    bin = bin + 1u;
                }
                before = before + ((bin - from) * w);
                uint so_far = ((steps - runs) * before) / total;
                run_steps = (1u + so_far) - spent;
                spent = so_far;
                left = run_steps;
                float sixteenth = (ray.y - ray.x) / 16.0f;
                run_from = ray.x + sixteenth * float(from);
                float run_to = ray.y;
                if (bin != 16u) {
                    run_to = ray.x + sixteenth * float(bin);
                }
                run_ds = (run_to - run_from) / float(run_steps);
            }
            t = run_from + (float(run_steps - left) + 0.5f + jitter) * run_ds;
            dt = run_ds;
            left = left - 1u;
        }
        float3 p = eye + way * t;
        S1_Medium medium = medium_at_buf11(kind, cells, parts, masks, params, p, wanted);
        float density = medium.optical.x;
        float sigma = max(0.0f, density) * params.smoke.w * billows(p - params.detail.xyz, params.limits.z);
        float3 glow = medium.optical.yzw;
        if (kind == 0) {
            float heat = max(0.0f, medium.optical.y - params.controls.x) * params.fire.w * flicker(p);
            if ((sigma <= 0.0f) && (heat <= 0.0f)) {
                continue;
            }
            glow = params.fire.xyz * heat;
        } else if ((sigma <= 0.0f) && (max(max(glow.x, glow.y), glow.z) <= 0.0f)) {
            continue;
        }
        float kept = exp((-sigma) * dt);
        float taken = 1.0f - kept;
        float bright = 0.0f;
        if (density > 0.0f) {
            bright = clamp(medium.scatter / density, 0.0f, 1.0f);
        }
        float integral = dt;
        if (sigma > 1e-5f) {
            integral = taken / sigma;
        }
        float3 incident = float3(params.controls.y);
        if (sigma > 0.0f) {
            for (int l = 0, l_end13 = (int(params.limits.y) + 1); l < l_end13; l++) {
                float3 to = params.sun.xyz;
                float far_ = params.controls.z;
                float3 color = params.sun_color.xyz;
                float strength = params.sun.w;
                if (l == 0) {
                    if (params.sun.w <= 0.0f) {
                        continue;
                    }
                } else {
                    float4 lamp = pick(params.light0, params.light1, params.light2, params.light3, l - 1);
                    float3 away = lamp.xyz - p;
                    far_ = length(away);
                    if ((far_ <= 1e-5f) || (far_ >= lamp.w)) {
                        continue;
                    }
                    to = away / far_;
                    float fades = 1.0f - far_ / lamp.w;
                    fades = fades * fades / (1.0f + far_ * far_);
                    float4 shine = pick(params.color0, params.color1, params.color2, params.color3, l - 1);
                    color = shine.xyz;
                    strength = shine.w * fades;
                }
                float clear = clamp(shadow_buf13(kind, cells, parts, masks, params, p, to, far_), 0.0f, 1.0f);
                incident = incident + color * (strength * phase(dot(way, to), params.controls.w) * mix(clear, sqrt(sqrt(clear)), params.camera.w));
            }
        }
        uint bytes = uint(params.sun_color.w + 0.5f);
        float3 tint = float3(float(bytes & 255u), float((bytes >> 8) & 255u), float((bytes >> 16) & 255u)) * (1.0f / 255.0f);
        float ember = max(0.0f, hash(floor(p * 8.0f)) - 0.999f) * 1000.0f * params.limits.w * min(1.0f, max(0.0f, density)) * dt;
        light = light + through_ * (params.smoke.xyz * incident * (taken * bright) + glow * integral + float3(8.0f, 1.4f, 0.15f) * tint * ember);
        through_ *= kept;
    }
    return float4(clamp(back.xyz * through_ + light, float3(0.0f), float3(65504.0f)), back.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> target_ [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> depth [[texture(2)]], const device float4* cells [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.info.x) || (id.y >= params.info.y)) {
        return;
    }
    int2 at = int2(int2(id.xy));
    target_.write(seen_buf16(0, cells, cells, cells, params, id.xy, scene.read(uint2(at)), depth.read(uint2(at)).x), uint2(at));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> target_ [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> depth [[texture(2)]], const device float4* parts [[buffer(0)]], const device float4* masks [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.info.x) || (id.y >= params.info.y)) {
        return;
    }
    int2 at = int2(int2(id.xy));
    target_.write(seen_buf16(1, parts, parts, masks, params, id.xy, scene.read(uint2(at)), depth.read(uint2(at)).x), uint2(at));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> target_ [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> depth [[texture(2)]], const device float4* parts [[buffer(0)]], const device float4* masks [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.info.x) || (id.y >= params.info.y)) {
        return;
    }
    int2 at = int2(int2(id.xy));
    target_.write(seen_buf16(2, parts, parts, masks, params, id.xy, scene.read(uint2(at)), depth.read(uint2(at)).x), uint2(at));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> target_ [[texture(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> depth [[texture(2)]], const device float4* cells [[buffer(0)]], const device float4* parts [[buffer(1)]], const device float4* masks [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.info.x) || (id.y >= params.info.y)) {
        return;
    }
    int2 at = int2(int2(id.xy));
    target_.write(seen_buf16(3, cells, parts, masks, params, id.xy, scene.read(uint2(at)), depth.read(uint2(at)).x), uint2(at));
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    mat4x4 inverse_;
    uvec4 info;
    vec4 box;
    vec4 camera;
    vec4 smoke;
    vec4 fire;
    vec4 controls;
    vec4 sun;
    vec4 sun_color;
    vec4 limits;
    vec4 detail;
    vec4 light0_;
    vec4 light1_;
    vec4 light2_;
    vec4 light3_;
    vec4 color0_;
    vec4 color1_;
    vec4 color2_;
    vec4 color3_;
};
struct S1_Medium {
    vec4 optical;
    float scatter;
};
struct S1_Air {
    vec3 p;
    float burns;
};
struct S1_Shape {
    float time;
    float seed;
    float taper;
    float bend;
    float warp;
    float rise;
    float detail;
    vec4 sheet;
};
struct S1_Piece {
    float weight;
    float heat;
    float h;
};
layout(binding = 0,rgba16f) writeonly uniform highp image2D t_target_;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_scene;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2D t_depth;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec2 through(vec3 eye, vec3 way, vec3 low, vec3 high, float reach) {
    float a = 0.0;
    float b = 0.0;
    int k = 0;
    bool local = false;
    b = reach;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e58 = k;
            k = (_e58 + 1);
        }
        loop_init = false;
        int _e11 = k;
        if ((_e11 < 3)) {
        } else {
            break;
        }
        {
            int _e13 = k;
            if ((way[_e13] == 0.0)) {
                int _e17 = k;
                int _e19 = k;
                if (!((eye[_e17] < low[_e19]))) {
                    int _e25 = k;
                    int _e27 = k;
                    local = (eye[_e25] > high[_e27]);
                } else {
                    local = true;
                }
                bool _e31 = local;
                if (_e31) {
                    return vec2(1.0, -1.0);
                }
            } else {
                int _e35 = k;
                int _e37 = k;
                int _e40 = k;
                float x_1 = ((low[_e35] - eye[_e37]) / way[_e40]);
                int _e43 = k;
                int _e45 = k;
                int _e48 = k;
                float y = ((high[_e43] - eye[_e45]) / way[_e48]);
                float _e51 = a;
                a = max(_e51, min(x_1, y));
                float _e54 = b;
                b = min(_e54, max(x_1, y));
            }
        }
    }
    float _e60 = a;
    float _e61 = b;
    return vec2(_e60, _e61);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium nothing() {
    return S1_Medium(vec4(0.0), 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float ease(float v) {
    float x_2 = clamp(v, 0.0, 1.0);
    return ((x_2 * x_2) * (3.0 - (2.0 * x_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float sheet_hash(ivec3 p) {
    uint n = 0u;
    n = (((uint(p.x) * 73856093u) ^ (uint(p.y) * 19349663u)) ^ (uint(p.z) * 83492791u));
    uint _e16 = n;
    uint _e17 = n;
    n = ((_e16 ^ (_e17 >> 16u)) * 2146121005u);
    uint _e23 = n;
    uint _e24 = n;
    n = ((_e23 ^ (_e24 >> 15u)) * 2221713035u);
    uint _e30 = n;
    uint _e31 = n;
    return float(((_e30 ^ (_e31 >> 16u)) & 16777215u));
}

)"),
NEMI_COMPUTE_GLSL(R"(float sheet_noise(vec3 p_1) {
    vec3 f = vec3(0.0);
    ivec3 b_2 = ivec3(ivec3(floor(p_1)));
    f = (p_1 - vec3(vec3(b_2)));
    vec3 _e8 = f;
    vec3 _e9 = f;
    vec3 _e11 = f;
    f = ((_e8 * _e9) * (vec3(3.0) - (2.0 * _e11)));
    float _e18 = sheet_hash(b_2);
    float _e24 = sheet_hash((b_2 + ivec3(1, 0, 0)));
    float _e26 = f.x;
    float _e33 = sheet_hash((b_2 + ivec3(0, 1, 0)));
    float _e39 = sheet_hash((b_2 + ivec3(1, 1, 0)));
    float _e41 = f.x;
    float _e44 = f.y;
    float a_2 = mix(mix(_e18, _e24, _e26), mix(_e33, _e39, _e41), _e44);
    float _e51 = sheet_hash((b_2 + ivec3(0, 0, 1)));
    float _e57 = sheet_hash((b_2 + ivec3(1, 0, 1)));
    float _e59 = f.x;
    float _e66 = sheet_hash((b_2 + ivec3(0, 1, 1)));
    float _e72 = sheet_hash((b_2 + ivec3(1, 1, 1)));
    float _e74 = f.x;
    float _e77 = f.y;
    float c_1 = mix(mix(_e51, _e57, _e59), mix(_e66, _e72, _e74), _e77);
    float _e80 = f.z;
    return (mix(a_2, c_1, _e80) * 5.960465e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(float far_noise(vec3 p_2) {
    float _e6 = sheet_noise(clamp(p_2, vec3(-100000000.0), vec3(100000000.0)));
    return _e6;
}

)"),
NEMI_COMPUTE_GLSL(R"(float fade(float detail, float octave) {
    return clamp((detail - octave), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 carried(vec3 p_3, float time, vec4 flow, float detail_1) {
    if (((flow.x <= 0.0) || (detail_1 == 0.0))) {
        return p_3;
    }
    float y_1 = ((p_3.y * flow.y) - (time * flow.z));
    float x_3 = (p_3.x * flow.y);
    float z_1 = (p_3.z * flow.y);
    float _e27 = ease((max(0.0, p_3.y) * flow.y));
    float _e37 = far_noise(vec3(((x_3 * 0.35) + 11.0), y_1, ((z_1 * 0.35) + 3.0)));
    float dx = ((2.0 * _e37) - 1.0);
    float _e53 = far_noise(vec3(((x_3 * 0.35) + 31.0), (y_1 + 7.0), ((z_1 * 0.35) + 17.0)));
    float dz = ((2.0 * _e53) - 1.0);
    float _e59 = fade(detail_1, 0.0);
    float _e65 = fade(detail_1, 0.0);
    return (p_3 - vec3((((_e59 * flow.x) * _e27) * dx), 0.0, (((_e65 * flow.x) * _e27) * dz)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float burning(vec3 p_4, float time_1, vec4 flow_1, vec4 reaction, float detail_2) {
    float shift = 0.0;
    if ((flow_1.w <= 0.0)) {
        return 1.0;
    }
    if ((detail_2 > 0.0)) {
        float _e30 = far_noise(vec3(((p_4.x * flow_1.y) + 9.0), ((p_4.y * flow_1.y) - (time_1 * flow_1.z)), ((p_4.z * flow_1.y) + 27.0)));
        float _e36 = fade(detail_2, 0.0);
        shift = (((_e30 - 0.5) * reaction.y) * _e36);
    }
    float _e41 = shift;
    float _e47 = ease(((((p_4.y - reaction.x) + _e41) / reaction.y) + 0.5));
    return (1.0 - _e47);
}

)"),
NEMI_COMPUTE_GLSL(R"(uint flow_row(bool mixed) {
    if (mixed) {
        return 7u;
    }
    return 2u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint part_row(bool mixed_1) {
    uint _e1 = flow_row(mixed_1);
    return (_e1 + 3u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float hash(vec3 p_5) {
    return fract((sin(dot(p_5, vec3(12.9898, 78.233, 37.719))) * 43758.547));
}

)"),
NEMI_COMPUTE_GLSL(R"(float noise(vec3 p_6) {
    vec3 f_1 = vec3(0.0);
    vec3 b_3 = floor(p_6);
    f_1 = (p_6 - b_3);
    vec3 _e4 = f_1;
    vec3 _e5 = f_1;
    vec3 _e7 = f_1;
    f_1 = ((_e4 * _e5) * (vec3(3.0) - (2.0 * _e7)));
    float _e14 = hash(b_3);
    float _e20 = hash((b_3 + vec3(1.0, 0.0, 0.0)));
    float _e22 = f_1.x;
    float _e29 = hash((b_3 + vec3(0.0, 1.0, 0.0)));
    float _e35 = hash((b_3 + vec3(1.0, 1.0, 0.0)));
    float _e37 = f_1.x;
    float _e40 = f_1.y;
    float a_3 = mix(mix(_e14, _e20, _e22), mix(_e29, _e35, _e37), _e40);
    float _e47 = hash((b_3 + vec3(0.0, 0.0, 1.0)));
    float _e53 = hash((b_3 + vec3(1.0, 0.0, 1.0)));
    float _e55 = f_1.x;
    float _e62 = hash((b_3 + vec3(0.0, 1.0, 1.0)));
    float _e68 = hash((b_3 + vec3(1.0, 1.0, 1.0)));
    float _e70 = f_1.x;
    float _e73 = f_1.y;
    float c_2 = mix(mix(_e47, _e53, _e55), mix(_e62, _e68, _e70), _e73);
    float _e76 = f_1.z;
    return mix(a_3, c_2, _e76);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 swayed(S1_Shape shape, vec3 n_1) {
    float x = 0.0;
    float z = 0.0;
    float detail_19 = shape.detail;
    float h = (0.5 * (n_1.y + 1.0));
    float phase_var = ((shape.seed + (h * 5.2)) - (shape.time * 4.2));
    x = (n_1.x - ((shape.bend * h) * sin(phase_var)));
    z = (n_1.z - ((shape.bend * h) * cos((phase_var * 0.83))));
    if (((shape.warp > 0.0) && (detail_19 > 0.0))) {
        float _e38 = x;
        float _e50 = z;
        vec3 p_60 = vec3(((_e38 * 1.7) + shape.seed), ((n_1.y * 3.1) - (shape.time * 2.7)), (_e50 * 1.7));
        float _e54 = x;
        float _e56 = fade(detail_19, 0.0);
        float _e60 = noise(p_60);
        x = (_e54 - (((_e56 * shape.warp) * h) * ((2.0 * _e60) - 1.0)));
        float _e67 = z;
        float _e69 = fade(detail_19, 0.0);
        float _e78 = noise((p_60 + vec3(19.0, 7.0, 3.0)));
        z = (_e67 - (((_e69 * shape.warp) * h) * ((2.0 * _e78) - 1.0)));
    }
    float _e85 = x;
    float _e87 = z;
    return vec3(_e85, n_1.y, _e87);
}

)"),
NEMI_COMPUTE_GLSL(R"(float front(S1_Shape shape_1, vec3 p_7) {
    float n_2 = 0.0;
    float field = 0.0;
    float coverage = 0.0;
    if ((abs(p_7.y) >= 1.0)) {
        return 0.0;
    }
    float detail_20 = shape_1.detail;
    float seed = shape_1.seed;
    vec4 s = shape_1.sheet;
    float net = s.x;
    float h_1 = (0.5 * (p_7.y + 1.0));
    float along = ((h_1 * 4.6) - (shape_1.time * shape_1.rise));
    float width_1 = (1.0 - ((0.85 * shape_1.taper) * h_1));
    float _e38 = sheet_noise(vec3((seed + 7.0), (along * 0.45), 3.0));
    float dx_1 = ((p_7.x - (((shape_1.bend * h_1) * h_1) * ((2.0 * _e38) - 1.0))) / width_1);
    float _e56 = sheet_noise(vec3((seed + 23.0), (along * 0.45), 9.0));
    float dz_1 = ((p_7.z - (((shape_1.bend * h_1) * h_1) * ((2.0 * _e56) - 1.0))) / width_1);
    float rr = ((dx_1 * dx_1) + (dz_1 * dz_1));
    if ((rr >= 1.0)) {
        return 0.0;
    }
    float _e76 = sheet_noise(vec3(((dx_1 * 2.2) + seed), along, (dz_1 * 2.2)));
    n_2 = _e76;
    if ((detail_20 > 0.0)) {
        float _e80 = n_2;
        float _e89 = sheet_noise(vec3(((dx_1 * 4.7) + seed), (along * 2.2), (dz_1 * 4.7)));
        float _e91 = fade(detail_20, 0.0);
        n_2 = mix(_e80, _e89, (0.32 * _e91));
    }
    if ((detail_20 > 1.0)) {
        float _e97 = n_2;
        float _e106 = sheet_noise(vec3(((dx_1 * 9.3) + seed), (along * 4.3), (dz_1 * 9.3)));
        float _e108 = fade(detail_20, 1.0);
        n_2 = mix(_e97, _e106, (0.18 * _e108));
    }
    if ((detail_20 > 2.0)) {
        float _e114 = n_2;
        float _e123 = sheet_noise(vec3(((dx_1 * 19.1) + seed), (along * 8.7), (dz_1 * 19.1)));
        float _e125 = fade(detail_20, 2.0);
        n_2 = mix(_e114, _e123, (0.1 * _e125));
    }
    float _e134 = n_2;
    field = ((1.0 - rr) + ((shape_1.warp * 2.15) * (_e134 - 0.5)));
    if (((net > 0.0) && (detail_20 > 0.0))) {
        float _e159 = sheet_noise(vec3((((dx_1 * 3.1) + seed) + 27.0), ((along * 1.35) + 11.0), ((dz_1 * 3.1) - 7.0)));
        float ridge = (1.0 - (2.0 * abs((_e159 - 0.5))));
        float _e167 = field;
        float _e172 = n_2;
        float _e184 = fade(detail_20, 0.0);
        float _e188 = ease((h_1 * 4.0));
        field = mix(_e167, (((0.27 * (1.0 - rr)) + (1.2 * (_e172 - 0.5))) + (0.72 * (ridge - 0.5))), ((_e184 * net) * _e188));
    }
    float level = (0.48 + ((0.12 * s.z) * sin(((along * 0.8) + seed))));
    float thickness = (s.y * (1.0 - (0.45 * h_1)));
    float _e207 = field;
    float _e213 = ease((1.0 - (abs((_e207 - level)) / thickness)));
    float _e215 = fade(detail_20, 0.0);
    float _e222 = ease(((h_1 - 0.25) * 1.6));
    float cut = ((_e215 * s.w) * _e222);
    float _e224 = n_2;
    float _e229 = ease(((0.6 - _e224) * 4.0));
    coverage = (1.0 - (cut * _e229));
    if (((net > 0.0) && (detail_20 > 0.0))) {
        float _e251 = sheet_noise(vec3((((dx_1 * 4.2) + seed) + 51.0), (along * 2.6), ((dz_1 * 4.2) + 19.0)));
        float _e252 = coverage;
        float _e254 = fade(detail_20, 0.0);
        float _e258 = ease((h_1 * 3.0));
        float _e264 = ease(((0.34 - _e251) * 5.0));
        coverage = (_e252 * (1.0 - (((_e254 * net) * _e258) * _e264)));
    }
    float _e273 = ease(((1.0 - rr) * 5.0));
    float _e277 = ease((h_1 * 12.0));
    float _e283 = ease(((1.0 - h_1) * 5.0));
    float _e285 = coverage;
    return ((((_e213 * _e273) * _e277) * _e283) * _e285);
}

)"),
NEMI_COMPUTE_GLSL(R"(float ribbon(S1_Shape shape_2, vec3 n_3) {
    float angle = 0.0;
    float bend = 0.0;
    float coverage_1 = 1.0;
    float thin = 1.0;
    float fine = 0.5;
    float detail_21 = shape_2.detail;
    vec4 s_1 = shape_2.sheet;
    float seed_1 = shape_2.seed;
    float h_2 = (0.5 * (n_3.y + 1.0));
    float w = (1.0 - (shape_2.taper * h_2));
    float t_4 = (shape_2.time * shape_2.rise);
    float along_1 = ((h_2 * 3.4) - (t_4 * 0.75));
    angle = (s_1.x + (((shape_2.bend * h_2) * h_2) * (0.8 + (0.2 * sin(((shape_2.time * 0.9) + seed_1))))));
    if (((shape_2.warp > 0.0) && (detail_21 > 0.0))) {
        float radial = ((n_3.x * n_3.x) + (n_3.z * n_3.z));
        float _e59 = sheet_noise(vec3(((radial * 1.7) + seed_1), (along_1 * 1.6), (t_4 * 0.23)));
        float roll = ((2.0 * _e59) - 1.0);
        float _e64 = angle;
        float _e66 = fade(detail_21, 0.0);
        float _e73 = ease((h_2 * 2.5));
        angle = (_e64 + ((((_e66 * shape_2.warp) * 1.65) * _e73) * roll));
    }
    float _e77 = angle;
    float cs = cos(_e77);
    float _e79 = angle;
    float sn = sin(_e79);
    float u = ((cs * n_3.x) + (sn * n_3.z));
    float v_1 = ((-(sn) * n_3.x) + (cs * n_3.z));
    float _e96 = sheet_noise(vec3(seed_1, along_1, 0.0));
    float q_4 = ((u - ((0.24 * h_2) * ((2.0 * _e96) - 1.0))) / w);
    if ((abs(q_4) >= 1.0)) {
        return 0.0;
    }
    float _e120 = sheet_noise(vec3(((q_4 * 1.6) + seed_1), along_1, (0.31 * t_4)));
    bend = ((s_1.z * (0.35 + (0.65 * h_2))) * ((2.0 * _e120) - 1.0));
    if ((detail_21 > 0.0)) {
        float _e129 = bend;
        float _e131 = fade(detail_21, 0.0);
        float _e145 = sheet_noise(vec3(((q_4 * 3.7) + seed_1), (along_1 * 2.7), (0.45 * t_4)));
        bend = (_e129 + ((((_e131 * s_1.z) * 0.55) * h_2) * ((2.0 * _e145) - 1.0)));
    }
    if ((detail_21 > 1.0)) {
        float _e154 = bend;
        float _e156 = fade(detail_21, 1.0);
        float _e170 = sheet_noise(vec3(((q_4 * 8.1) + seed_1), (along_1 * 5.2), (0.57 * t_4)));
        bend = (_e154 + ((((_e156 * s_1.z) * 0.22) * h_2) * ((2.0 * _e170) - 1.0)));
    }
    if ((detail_21 > 2.0)) {
        float _e179 = bend;
        float _e181 = fade(detail_21, 2.0);
        float _e195 = sheet_noise(vec3(((q_4 * 17.0) + seed_1), (along_1 * 11.0), (0.7 * t_4)));
        bend = (_e179 + ((((_e181 * s_1.z) * 0.09) * h_2) * ((2.0 * _e195) - 1.0)));
    }
    float _e203 = fade(detail_21, 0.0);
    float _e210 = ease(((h_2 - 0.16) * 1.5));
    float tear = ((_e203 * s_1.w) * _e210);
    if ((tear > 0.0)) {
        float _e228 = sheet_noise(vec3(((q_4 * 3.4) + seed_1), (along_1 * 3.2), (1.3 + (t_4 * 0.3))));
        if ((detail_21 > 1.0)) {
            float _e243 = sheet_noise(vec3(((q_4 * 8.2) + seed_1), (along_1 * 6.4), (2.1 + (t_4 * 0.5))));
            float _e245 = fade(detail_21, 1.0);
            fine = mix(0.5, _e243, _e245);
        }
        float _e250 = fine;
        float _e258 = ease(((((0.75 * _e228) + (0.25 * _e250)) - 0.43) * 5.0));
        coverage_1 = max(0.0, (1.0 - ((tear * 1.65) * _e258)));
        thin = (1.0 - ((0.65 * tear) * _e258));
    }
    if (((shape_2.warp > 0.0) && (detail_21 > 0.0))) {
        float _e285 = sheet_noise(vec3(((q_4 * 4.3) + seed_1), (along_1 * 4.1), (t_4 * 0.37)));
        float _e286 = thin;
        float _e288 = fade(detail_21, 0.0);
        float _e297 = ease(((_e285 - 0.15) * 1.5));
        thin = (_e286 * (1.0 - (((_e288 * shape_2.warp) * 0.58) * _e297)));
    }
    float _e302 = bend;
    float _e311 = thin;
    float band = (abs((v_1 - _e302)) / ((s_1.y * (1.0 - (0.5 * h_2))) * _e311));
    if ((band >= 1.0)) {
        return 0.0;
    }
    float _e319 = ease((1.0 - band));
    float _e325 = ease(((1.0 - abs(q_4)) * 4.0));
    float _e329 = ease((h_2 * 12.0));
    float _e335 = ease(((1.0 - h_2) * 5.0));
    float _e337 = coverage_1;
    return ((((_e319 * _e325) * _e329) * _e335) * _e337);
}

)"),
NEMI_COMPUTE_GLSL(R"(float tongue(S1_Shape shape_3, vec3 n_4) {
    vec2 both_var = vec2(0.0);
    int k_1 = 0;
    if ((abs(n_4.y) >= 1.0)) {
        return 0.0;
    }
    float seed_2 = shape_3.seed;
    float h_3 = (0.5 * (n_4.y + 1.0));
    float along_2 = ((h_3 * 3.4) - ((shape_3.time * shape_3.rise) * 0.75));
    float _e25 = ease(((h_3 - 0.28) * 2.1));
    float _e35 = sheet_noise(vec3((seed_2 + 41.0), ((shape_3.time * shape_3.rise) * 0.4), 5.0));
    float stretch = (0.83 + (0.17 * _e35));
    float y_2 = (((2.0 * h_3) / stretch) - 1.0);
    if ((abs(y_2) >= 1.0)) {
        return 0.0;
    }
    float _e55 = sheet_noise(vec3((seed_2 + 13.0), along_2, 7.0));
    float off_4 = ((0.48 * _e25) * (0.65 + (0.35 * _e55)));
    float sn_1 = sin(shape_3.sheet.x);
    float cs_1 = cos(shape_3.sheet.x);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e105 = k_1;
            k_1 = (_e105 + 1);
        }
        loop_init_1 = false;
        int _e73 = k_1;
        if ((_e73 < 2)) {
        } else {
            break;
        }
        {
            int _e75 = k_1;
            if (((_e75 == 1) && ((_e25 <= 0.0) || (shape_3.detail == 0.0)))) {
                float _e86 = both_var.x;
                return _e86;
            }
            int _e87 = k_1;
            float side = (float((1 - (2 * _e87))) * off_4);
            int _e94 = k_1;
            float _e103 = ribbon(shape_3, vec3((n_4.x + (sn_1 * side)), y_2, (n_4.z - (cs_1 * side))));
            both_var[_e94] = _e103;
        }
    }
    float _e111 = ease(((h_3 - 0.48) * 3.0));
    float _e119 = ease((1.0 - (abs((h_3 - 0.64)) * 11.0)));
    float _e126 = sheet_noise(vec3((seed_2 + 71.0), (along_2 * 1.5), 3.0));
    float _e131 = ease(((_e126 - 0.45) * 3.0));
    float gate = (1.0 - ((shape_3.sheet.w * _e131) * max(_e119, (0.55 * _e111))));
    float _e142 = both_var.x;
    float _e144 = both_var.y;
    float _e149 = fade(shape_3.detail, 0.0);
    return max(_e142, (((_e144 * _e25) * gate) * _e149));
}

)"),
NEMI_COMPUTE_GLSL(R"(float plume(S1_Shape shape_4, vec3 p_8) {
    float width = 0.0;
    float lobe = 0.0;
    float nx = 0.0;
    float nz = 0.0;
    float flow_2 = 0.0;
    float lobes = 1.0;
    float n_5 = 0.0;
    if ((abs(p_8.y) >= 1.0)) {
        return 0.0;
    }
    float detail_22 = shape_4.detail;
    float seed_3 = shape_4.seed;
    float warp = shape_4.warp;
    float roll_1 = shape_4.sheet.x;
    float edge = shape_4.sheet.z;
    float h_4 = (0.5 * (p_8.y + 1.0));
    float along_3 = ((h_4 * 4.5) - (shape_4.time * shape_4.rise));
    width = (1.0 - ((shape_4.taper * (1.0 - h_4)) * (1.0 - h_4)));
    float _e43 = sheet_noise(vec3(seed_3, (along_3 * 0.52), 1.0));
    float dx_2 = (p_8.x - (((shape_4.bend * h_4) * h_4) * ((2.0 * _e43) - 1.0)));
    float _e60 = sheet_noise(vec3((seed_3 + 19.0), (along_3 * 0.52), 4.0));
    float dz_2 = (p_8.z - (((shape_4.bend * h_4) * h_4) * ((2.0 * _e60) - 1.0)));
    if (((edge > 0.0) && (detail_22 > 0.0))) {
        float radial_1 = sqrt(((dx_2 * dx_2) + (dz_2 * dz_2)));
        float ax = (dx_2 / max(radial_1, 1e-5));
        float az = (dz_2 / max(radial_1, 1e-5));
        float angle_1 = ((roll_1 * (0.4 + (0.6 * h_4))) * sin(((along_3 * 0.65) + seed_3)));
        float cs_2 = cos(angle_1);
        float sn_2 = sin(angle_1);
        float u_1 = ((cs_2 * ax) + (sn_2 * az));
        float v_2 = ((-(sn_2) * ax) + (cs_2 * az));
        float _e109 = sheet_noise(vec3(((u_1 * 1.7) + seed_3), (along_3 * 1.45), (v_2 * 1.7)));
        lobe = ((2.0 * _e109) - 1.0);
        if ((detail_22 > 1.0)) {
            float _e117 = lobe;
            float _e126 = sheet_noise(vec3(((u_1 * 4.3) + seed_3), (along_3 * 3.1), (v_2 * 4.3)));
            float _e132 = fade(detail_22, 1.0);
            lobe = mix(_e117, ((2.0 * _e126) - 1.0), (0.28 * _e132));
        }
        if ((detail_22 > 2.0)) {
            float _e138 = lobe;
            float _e147 = sheet_noise(vec3(((u_1 * 9.1) + seed_3), (along_3 * 6.3), (v_2 * 9.1)));
            float _e153 = fade(detail_22, 2.0);
            lobe = mix(_e138, ((2.0 * _e147) - 1.0), (0.14 * _e153));
        }
        float _e157 = width;
        float _e159 = fade(detail_22, 0.0);
        float _e165 = ease((h_4 * 4.0));
        float _e167 = width;
        float _e171 = ease((radial_1 / (_e167 * 0.35)));
        float _e173 = lobe;
        width = (_e157 * (1.0 + (((((_e159 * edge) * 0.65) * _e165) * _e171) * _e173)));
    }
    float _e181 = width;
    float _e182 = width;
    float rr_1 = (((dx_2 * dx_2) + (dz_2 * dz_2)) / (_e181 * _e182));
    if ((rr_1 >= 1.0)) {
        return 0.0;
    }
    float _e192 = ease((h_4 * 12.0));
    float _e198 = ease(((1.0 - h_4) * 3.2));
    float base = (((1.0 - rr_1) * _e192) * _e198);
    if (((warp <= 0.0) || (detail_22 == 0.0))) {
        return base;
    }
    float _e205 = width;
    nx = (dx_2 / _e205);
    float _e208 = width;
    nz = (dz_2 / _e208);
    flow_2 = along_3;
    if ((roll_1 != 0.0)) {
        float _e232 = sheet_noise(vec3((seed_3 + 37.0), (along_3 * 0.72), 7.0));
        float angle_2 = (((roll_1 * (0.25 + (0.75 * h_4))) * (1.0 - (0.65 * rr_1))) * ((2.0 * _e232) - 1.0));
        float cs_3 = cos(angle_2);
        float sn_3 = sin(angle_2);
        float _e240 = nx;
        float _e242 = nz;
        float rx = ((cs_3 * _e240) + (sn_3 * _e242));
        float _e246 = nx;
        float _e248 = nz;
        nz = ((-(sn_3) * _e246) + (cs_3 * _e248));
        nx = rx;
        float _e251 = flow_2;
        float _e261 = sheet_noise(vec3((seed_3 + 9.0), (along_3 * 0.8), 3.0));
        flow_2 = (_e251 + (((0.65 * roll_1) * rr_1) * ((2.0 * _e261) - 1.0)));
        float _e268 = nx;
        float _e272 = flow_2;
        float _e275 = nz;
        float _e279 = sheet_noise(vec3(((_e268 * 1.35) + seed_3), (_e272 * 0.8), (_e275 * 1.35)));
        float _e289 = ease(((_e279 - 0.18) * 1.8));
        lobes = (1.0 - ((min(1.0, abs(roll_1)) * 0.75) * (1.0 - _e289)));
    }
    float _e295 = nx;
    float _e299 = flow_2;
    float _e300 = nz;
    float _e304 = sheet_noise(vec3(((_e295 * 2.8) + seed_3), _e299, (_e300 * 2.8)));
    n_5 = _e304;
    if ((detail_22 > 1.0)) {
        float _e308 = n_5;
        float _e309 = nx;
        float _e313 = flow_2;
        float _e316 = nz;
        float _e320 = sheet_noise(vec3(((_e309 * 6.2) + seed_3), (_e313 * 2.1), (_e316 * 6.2)));
        float _e322 = fade(detail_22, 1.0);
        n_5 = mix(_e308, _e320, (0.35 * _e322));
    }
    if ((detail_22 > 2.0)) {
        float _e328 = n_5;
        float _e329 = nx;
        float _e333 = flow_2;
        float _e336 = nz;
        float _e340 = sheet_noise(vec3(((_e329 * 13.4) + seed_3), (_e333 * 4.6), (_e336 * 13.4)));
        float _e342 = fade(detail_22, 2.0);
        n_5 = mix(_e328, _e340, (0.2 * _e342));
    }
    float _e348 = n_5;
    float _e355 = ease(((base - ((warp * 0.72) * (1.0 - _e348))) * 3.2));
    float _e365 = n_5;
    float _e371 = lobes;
    float _e374 = fade(detail_22, 0.0);
    return mix(base, (((base * ((1.0 - (warp * 0.88)) + ((warp * 0.88) * _e355))) * (0.72 + (0.28 * _e365))) * _e371), _e374);
}

)"),
NEMI_COMPUTE_GLSL(R"(float billow(S1_Shape shape_5, vec3 p_9) {
    float n_6 = 0.0;
    float detail_23 = shape_5.detail;
    float warp_1 = shape_5.warp;
    float base_1 = max(0.0, (1.0 - dot(p_9, p_9)));
    if ((((base_1 <= 0.0) || (warp_1 <= 0.0)) || (detail_23 == 0.0))) {
        return base_1;
    }
    float t_5 = (shape_5.time * 0.85);
    vec3 q_5 = ((p_9 * 2.7) + vec3(shape_5.seed, -(t_5), 0.0));
    float _e29 = sheet_noise(q_5);
    float _e35 = sheet_noise((q_5 + vec3(17.0, 5.0, 13.0)));
    float _e41 = sheet_noise((q_5 + vec3(7.0, 19.0, 3.0)));
    vec3 d_1 = (p_9 + ((warp_1 * 0.25) * ((2.0 * vec3(_e29, _e35, _e41)) - vec3(1.0))));
    float _e57 = sheet_noise(((d_1 * 3.5) + vec3(shape_5.seed, -(t_5), 0.0)));
    n_6 = _e57;
    if ((detail_23 > 1.0)) {
        float _e61 = n_6;
        float _e71 = sheet_noise(((d_1 * 7.9) + vec3(shape_5.seed, (-(t_5) * 2.0), 0.0)));
        float _e73 = fade(detail_23, 1.0);
        n_6 = mix(_e61, _e71, (0.3 * _e73));
    }
    if ((detail_23 > 2.0)) {
        float _e79 = n_6;
        float _e89 = sheet_noise(((d_1 * 17.1) + vec3(shape_5.seed, (-(t_5) * 4.0), 0.0)));
        float _e91 = fade(detail_23, 2.0);
        n_6 = mix(_e79, _e89, (0.15 * _e91));
    }
    float _e97 = n_6;
    float _e104 = ease(((base_1 - ((warp_1 * 0.8) * (1.0 - _e97))) * 3.0));
    float _e111 = fade(detail_23, 0.0);
    return mix(base_1, (base_1 * ((1.0 - warp_1) + (warp_1 * _e104))), _e111);
}

)"),
NEMI_COMPUTE_GLSL(R"(float support(float kind, S1_Shape shape_6, vec3 n_7) {
    if ((kind > 4.5)) {
        float _e5 = front(shape_6, n_7);
        return _e5;
    }
    if ((kind > 3.5)) {
        float _e8 = tongue(shape_6, n_7);
        return _e8;
    }
    if ((kind > 2.5)) {
        float _e11 = plume(shape_6, n_7);
        return _e11;
    }
    if ((kind > 1.5)) {
        float _e14 = ribbon(shape_6, n_7);
        return _e14;
    }
    if ((kind > 0.5)) {
        float h_5_ = (0.5 * (n_7.y + 1.0));
        float width_6_ = (1.0 - (shape_6.taper * h_5_));
        return ((max(0.0, (1.0 - (((n_7.x * n_7.x) + (n_7.z * n_7.z)) / (width_6_ * width_6_)))) * clamp((4.0 * h_5_), 0.0, 1.0)) * clamp((6.0 * (1.0 - h_5_)), 0.0, 1.0));
    }
    float _e53 = billow(shape_6, n_7);
    return _e53;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 heat_color(float kelvin) {
    if ((kelvin <= 1000.0)) {
        return mix(vec3(0.12, 0.001, 0.0), vec3(1.0, 0.035, 0.002), clamp(((kelvin - 650.0) / 350.0), 0.0, 1.0));
    }
    if ((kelvin <= 1600.0)) {
        return mix(vec3(1.0, 0.035, 0.002), vec3(1.0, 0.29, 0.025), ((kelvin - 1000.0) / 600.0));
    }
    if ((kelvin <= 2400.0)) {
        return mix(vec3(1.0, 0.29, 0.025), vec3(1.0, 0.75, 0.36), ((kelvin - 1600.0) / 800.0));
    }
    return mix(vec3(1.0, 0.75, 0.36), vec3(1.0), clamp(((kelvin - 2400.0) / 1600.0), 0.0, 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float flicker(vec3 p_10) {
    float _e3 = noise((p_10 * 2.3));
    float _e8 = noise((p_10 * 6.1));
    return clamp(((((_e3 * 0.7) + (_e8 * 0.3)) - 0.26) * 2.15), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float billows(vec3 p_11, float strength) {
    if ((strength <= 0.0)) {
        return 1.0;
    }
    float _e7 = noise((p_11 * 0.95));
    float _e14 = noise((p_11 * 3.1));
    return max(0.025, (1.0 + (strength * (((_e7 - 0.5) * 4.4) + ((_e14 - 0.5) * 1.3)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint sixteenths(vec2 part, vec2 ray) {
    float from_4 = max(part.x, ray.x);
    if (((part.y <= from_4) || (ray.y <= ray.x))) {
        return 0u;
    }
    float scale = (16.0 / (ray.y - ray.x));
    uint first_20 = uint(clamp(floor(((from_4 - ray.x) * scale)), 0.0, 15.0));
    uint last_4 = uint(clamp(floor(((part.y - ray.x) * scale)), 0.0, 15.0));
    return ((1u << uint((last_4 + 1u))) - (1u << uint(first_20)));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint share(uvec2 rays, uint k_2, uint hot) {
    uint bit = (1u << uint(k_2));
    if (((rays.x & bit) == 0u)) {
        return 0u;
    }
    if (((rays.y & bit) != 0u)) {
        return hot;
    }
    return 1u;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 pick(vec4 a_1, vec4 b_1, vec4 c, vec4 d, int i) {
    if ((i == 0)) {
        return a_1;
    }
    if ((i == 1)) {
        return b_1;
    }
    if ((i == 2)) {
        return c;
    }
    return d;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 row_between_buf0_(vec3 p_12, vec4 box, int n_8, int row) {
    vec3 q = vec3(0.0);
    q = ((p_12 - box.xyz) / vec3(box.w));
    float _e11 = q.x;
    float _e15 = q.y;
    float _e20 = q.z;
    float _e25 = q.x;
    float _e30 = q.y;
    float _e35 = q.z;
    if (((((((_e11 < 0.0) || (_e15 < 0.0)) || (_e20 < 0.0)) || (_e25 >= float(n_8))) || (_e30 >= float(n_8))) || (_e35 >= float(n_8)))) {
        return vec3(0.0);
    }
    vec3 _e41 = q;
    q = clamp((_e41 - vec3(0.5)), vec3(0.0), vec3(float((n_8 - 1))));
    vec3 _e52 = q;
    ivec3 p_7_ = min(ivec3(ivec3(_e52)), ivec3((n_8 - 2)));
    vec3 _e59 = q;
    vec3 f_2 = (_e59 - vec3(vec3(p_7_)));
    int at_8 = ((2 * ((((p_7_.z * n_8) + p_7_.y) * n_8) + p_7_.x)) + row);
    int y_3 = (2 * n_8);
    int z_2 = ((2 * n_8) * n_8);
    vec4 _e80 = b_cells[at_8];
    vec4 _e86 = b_cells[(at_8 + 2)];
    vec4 _e93 = b_cells[(at_8 + y_3)];
    vec4 _e100 = b_cells[((at_8 + y_3) + 2)];
    vec3 low_1 = mix(mix(_e80.xyz, _e86.xyz, f_2.x), mix(_e93.xyz, _e100.xyz, f_2.x), f_2.y);
    vec4 _e109 = b_cells[(at_8 + z_2)];
    vec4 _e116 = b_cells[((at_8 + z_2) + 2)];
    vec4 _e124 = b_cells[((at_8 + z_2) + y_3)];
    vec4 _e132 = b_cells[(((at_8 + z_2) + y_3) + 2)];
    vec3 high_1 = mix(mix(_e109.xyz, _e116.xyz, f_2.x), mix(_e124.xyz, _e132.xyz, f_2.x), f_2.y);
    return mix(low_1, high_1, f_2.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium matter_of_buf1_(uint at, S1_Piece one, float burns, float spent, vec4 reaction_1) {
    vec3 glow = vec3(0.0);
    float density = 0.0;
    float soot = 0.0;
    vec4 matter = b_cells[(at + 2u)];
    vec4 light_4 = b_cells[(at + 3u)];
    float cooling = (1.0 - burns);
    glow = light_4.xyz;
    if ((matter.z > 0.0)) {
        float _e26 = ease((one.h * 3.5));
        float root = (1.0 - (matter.y * (1.0 - _e26)));
        vec3 _e32 = glow;
        vec3 _e40 = heat_color((650.0 + ((matter.z - 650.0) * one.heat)));
        glow = (_e32 + (_e40 * ((((matter.w * one.heat) * one.heat) * root) * (1.0 - (spent * cooling)))));
    }
    bool hot_5 = ((matter.z > 0.0) && (matter.w > 0.0));
    bool dark = (((!(hot_5) && (light_4.x == 0.0)) && (light_4.y == 0.0)) && (light_4.z == 0.0));
    density = matter.x;
    if (dark) {
        density = (matter.x * (1.0 - (spent * burns)));
    }
    if (hot_5) {
        soot = ((reaction_1.z * spent) * cooling);
    }
    float _e85 = density;
    float _e86 = soot;
    float all_ = (_e85 + _e86);
    if (dark) {
        float _e88 = soot;
        float _e89 = density;
        soot = (_e88 + _e89);
    }
    vec3 _e91 = glow;
    float _e96 = soot;
    return S1_Medium((vec4(all_, _e91) * one.weight), ((all_ - (reaction_1.w * _e96)) * one.weight));
}

)"),
NEMI_COMPUTE_GLSL(R"(float mask_weight_buf2_(vec3 p_13, uint wanted, uint count, uint first) {
    float weight = 1.0;
    int i_1 = 0;
    float far = 0.0;
    float coverage_2 = 0.0;
    int i_end9_ = int(count);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e90 = i_1;
            i_1 = (_e90 + 1);
        }
        loop_init_2 = false;
        int _e9 = i_1;
        if ((_e9 < i_end9_)) {
        } else {
            break;
        }
        {
            int _e11 = i_1;
            uint bits = (wanted >> uint(uint(_e11)));
            if ((bits == 0u)) {
                break;
            }
            if (((bits & 1u) == 0u)) {
                continue;
            }
            int _e21 = i_1;
            uint at_9 = (first + (uint(_e21) * 3u));
            vec4 place_12 = b_cells[at_9];
            vec4 size = b_cells[(at_9 + 1u)];
            vec4 how = b_cells[(at_9 + 2u)];
            vec3 n_16 = ((p_13 - place_12.xyz) / size.xyz);
            far = length(n_16);
            if ((place_12.w > 0.5)) {
                far = max(max(abs(n_16.x), abs(n_16.y)), abs(n_16.z));
            }
            coverage_2 = 0.0;
            if ((size.w > 0.0)) {
                float _e61 = far;
                float _e66 = ease(((1.0 - _e61) / size.w));
                coverage_2 = _e66;
            } else {
                float _e67 = far;
                if ((_e67 < 1.0)) {
                    coverage_2 = 1.0;
                }
            }
            if ((how.y > 0.5)) {
                float _e74 = coverage_2;
                coverage_2 = (1.0 - _e74);
            }
            float _e77 = weight;
            float _e79 = coverage_2;
            weight = (_e77 * (1.0 - (how.x * (1.0 - _e79))));
            float _e86 = weight;
            if ((_e86 <= 0.0)) {
                break;
            }
        }
    }
    float _e92 = weight;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Piece piece_buf3_(uint at_1, vec3 p_14, vec3 unmoved, float detail_3, float whole, vec4 head, uint first_mask) {
    float active_ = 1.0;
    vec3 n_9 = vec3(0.0);
    float weight_1 = 0.0;
    float grain = 0.0;
    S1_Piece none = S1_Piece(0.0, 0.0, 0.0);
    vec4 center = b_cells[at_1];
    vec4 size_1 = b_cells[(at_1 + 1u)];
    vec4 flags = b_cells[(at_1 + 7u)];
    uint part_bits = uint(flags.x);
    uint least = (part_bits >> 16u);
    if ((least != 0u)) {
        float _e35 = fade(detail_3, (float(least) - 1.0));
        active_ = _e35;
    }
    float _e36 = active_;
    if ((_e36 <= 0.0)) {
        return none;
    }
    n_9 = ((p_14 - center.xyz) / size_1.xyz);
    float _e45 = n_9.y;
    float _e50 = n_9.x;
    float _e56 = n_9.z;
    if ((((abs(_e45) >= 1.0) || (abs(_e50) >= flags.y)) || (abs(_e56) >= flags.z))) {
        return none;
    }
    vec4 light_5 = b_cells[(at_1 + 3u)];
    vec4 form = b_cells[(at_1 + 4u)];
    vec4 more = b_cells[(at_1 + 6u)];
    float time_6 = head.w;
    float seed_4 = more.w;
    float _e79 = n_9.y;
    float h_5 = (0.5 * (_e79 + 1.0));
    vec4 _e92 = b_cells[(at_1 + 5u)];
    S1_Shape shape_7 = S1_Shape(time_6, seed_4, form.x, form.y, form.z, more.x, detail_3, _e92);
    if (((center.w > 0.5) && (center.w <= 1.5))) {
        vec3 _e101 = n_9;
        vec3 _e102 = swayed(shape_7, _e101);
        n_9 = _e102;
    }
    vec3 _e104 = n_9;
    float _e105 = support(center.w, shape_7, _e104);
    if ((_e105 <= 0.0)) {
        return none;
    }
    float _e113 = active_;
    weight_1 = (((pow(_e105, form.w) * size_1.w) * whole) * _e113);
    if (((more.y > 0.0) && (detail_3 > 0.0))) {
        vec3 _e122 = n_9;
        vec3 np = ((_e122 * more.z) + vec3(seed_4, ((seed_4 * 0.73) - (time_6 * 2.7)), (seed_4 * 0.31)));
        float _e134 = noise(np);
        grain = _e134;
        if ((detail_3 > 1.0)) {
            float _e138 = grain;
            float _e141 = noise((np * 2.1));
            float _e143 = fade(detail_3, 1.0);
            grain = mix(_e138, _e141, (0.3 * _e143));
        }
        if ((detail_3 > 2.0)) {
            float _e149 = grain;
            float _e152 = noise((np * 4.3));
            float _e154 = fade(detail_3, 2.0);
            grain = mix(_e149, _e152, (0.15 * _e154));
        }
        float _e158 = weight_1;
        float _e160 = fade(detail_3, 0.0);
        float _e166 = grain;
        weight_1 = (_e158 * max(0.0, (1.0 - (((_e160 * more.y) * (1.0 - _e105)) * clamp(((0.55 - _e166) * 2.0), 0.0, 1.0)))));
    }
    float _e180 = weight_1;
    float _e185 = mask_weight_buf2_(unmoved, (part_bits & 65535u), uint(head.y), first_mask);
    weight_1 = (_e180 * _e185);
    float _e187 = weight_1;
    float _e195 = ease(_e105);
    return S1_Piece(_e187, (max(0.0, (1.0 - (light_5.w * h_5))) * (1.0 - (flags.w * (1.0 - _e195)))), h_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 near_buf4_(vec3 p_15, uint count_1, uint first_1, bool mixed_2) {
    uint _e4 = part_row(mixed_2);
    uint at_10 = ((first_1 + _e4) + (count_1 * 8u));
    vec4 _e11 = b_cells[at_10];
    vec4 _e18 = b_cells[(at_10 + 1u)];
    vec3 q_6 = ((p_15 - _e11.xyz) / _e18.xyz);
    if (!(((((((q_6.x >= 0.0) && (q_6.x <= 1.0)) && (q_6.y >= 0.0)) && (q_6.y <= 1.0)) && (q_6.z >= 0.0)) && (q_6.z <= 1.0)))) {
        return uvec2(4294967295u);
    }
    uvec3 cell = uvec3(uvec3(clamp(floor((q_6 * 4.0)), vec3(0.0), vec3(3.0))));
    vec4 _e71 = b_cells[((((at_10 + 2u) + cell.x) + (4u * cell.y)) + (16u * cell.z))];
    uvec4 bits_1 = uvec4(uvec4(_e71));
    return uvec2((bits_1.x | (bits_1.y << 16u)), (bits_1.z | (bits_1.w << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Air air_buf5_(uint row_1, vec3 place, float time_2, float detail_4) {
    vec3 p_16 = vec3(0.0);
    float burns_1 = 1.0;
    vec4 frame = b_cells[row_1];
    vec4 flow_3 = b_cells[(row_1 + 1u)];
    vec4 reaction_5 = b_cells[(row_1 + 2u)];
    p_16 = place;
    if (((flow_3.x > 0.0) || (flow_3.w > 0.0))) {
        vec3 _e27 = p_16;
        vec3 _e33 = carried(((_e27 - frame.xyz) / vec3(frame.w)), time_2, flow_3, detail_4);
        if (((flow_3.x > 0.0) && (detail_4 > 0.0))) {
            p_16 = (frame.xyz + (_e33 * frame.w));
        }
        float _e44 = burning(_e33, time_2, flow_3, reaction_5, detail_4);
        burns_1 = _e44;
    }
    vec3 _e45 = p_16;
    float _e46 = burns_1;
    return S1_Air(_e45, _e46);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium at_detail_buf6_(vec3 place_1, vec3 unmoved_1, float detail_5, uint first_2, uint first_mask_1, bool mixed_3) {
    uvec2 wanted_1 = uvec2(0u);
    vec4 optical = vec4(0.0);
    float scatter = 0.0;
    uint next = 0u;
    uint i_2 = 0u;
    vec4 head_4 = b_cells[first_2];
    uint count_8 = uint(head_4.x);
    uint bits_2 = uint(head_4.z);
    float _e17 = mask_weight_buf2_(unmoved_1, (bits_2 & 65535u), uint(head_4.y), first_mask_1);
    if (((_e17 <= 0.0) || (count_8 == 0u))) {
        S1_Medium _e23 = nothing();
        return _e23;
    }
    uint _e24 = flow_row(mixed_3);
    S1_Air _e27 = air_buf5_((first_2 + _e24), place_1, head_4.w, detail_5);
    uint _e29 = flow_row(mixed_3);
    float spent_8 = b_cells[((first_2 + _e29) + 1u)].w;
    uint _e37 = flow_row(mixed_3);
    vec4 reaction_6 = b_cells[((first_2 + _e37) + 2u)];
    bool indexed = ((bits_2 & 131072u) != 0u);
    if (indexed) {
        uvec2 _e51 = near_buf4_(_e27.p, count_8, first_2, mixed_3);
        wanted_1 = _e51;
    }
    while(true) {
        uint _e59 = next;
        if ((_e59 < count_8)) {
        } else {
            break;
        }
        {
            uint _e61 = next;
            i_2 = _e61;
            if (indexed) {
                uint _e64 = wanted_1.x;
                if ((_e64 != 0u)) {
                    uint _e68 = wanted_1.x;
                    i_2 = min(uint(findLSB(_e68)), 32u);
                    uint _e72 = wanted_1.x;
                    uint _e74 = wanted_1.x;
                    wanted_1.x = (_e72 & (_e74 - 1u));
                } else {
                    uint _e79 = wanted_1.y;
                    if ((_e79 != 0u)) {
                        uint _e84 = wanted_1.y;
                        i_2 = (32u + min(uint(findLSB(_e84)), 32u));
                        uint _e89 = wanted_1.y;
                        uint _e91 = wanted_1.y;
                        wanted_1.y = (_e89 & (_e91 - 1u));
                    } else {
                        break;
                    }
                }
                uint _e95 = i_2;
                if ((_e95 >= count_8)) {
                    break;
                }
            }
            uint _e97 = i_2;
            next = (_e97 + 1u);
            uint _e100 = part_row(mixed_3);
            uint _e102 = i_2;
            uint at_11 = ((first_2 + _e100) + (_e102 * 8u));
            S1_Piece _e107 = piece_buf3_(at_11, _e27.p, unmoved_1, detail_5, _e17, head_4, first_mask_1);
            if ((_e107.weight <= 0.0)) {
                continue;
            }
            S1_Medium _e112 = matter_of_buf1_(at_11, _e107, _e27.burns, spent_8, reaction_6);
            vec4 _e113 = optical;
            optical = (_e113 + _e112.optical);
            float _e116 = scatter;
            scatter = (_e116 + _e112.scatter);
        }
    }
    vec4 _e119 = optical;
    float _e120 = scatter;
    return S1_Medium(_e119, _e120);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_at_buf7_(vec3 p_17, vec3 unmoved_2, float detail_6, bool single, uint first_3, uint first_mask_2, bool mixed_4) {
    float rest = 0.0;
    float from = 0.0;
    S1_Medium medium = S1_Medium(vec4(0.0), 0.0);
    int k_3 = 0;
    float level_1 = clamp(detail_6, 0.0, 3.0);
    float lower = floor(level_1);
    rest = (level_1 - lower);
    from = lower;
    if (single) {
        from = level_1;
        rest = 0.0;
    }
    S1_Medium _e15 = nothing();
    medium = _e15;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e49 = k_3;
            k_3 = (_e49 + 1);
        }
        loop_init_3 = false;
        int _e20 = k_3;
        if ((_e20 < 2)) {
        } else {
            break;
        }
        {
            int _e22 = k_3;
            float _e25 = rest;
            if (((_e22 == 1) && (_e25 <= 0.0))) {
                break;
            }
            float _e29 = from;
            int _e30 = k_3;
            S1_Medium _e33 = at_detail_buf6_(p_17, unmoved_2, (_e29 + float(_e30)), first_3, first_mask_2, mixed_4);
            int _e34 = k_3;
            if ((_e34 == 0)) {
                medium = _e33;
            } else {
                vec4 _e38 = medium.optical;
                float _e40 = rest;
                float _e43 = medium.scatter;
                float _e45 = rest;
                medium = S1_Medium(mix(_e38, _e33.optical, _e40), mix(_e43, _e33.scatter, _e45));
            }
        }
    }
    S1_Medium _e51 = medium;
    return _e51;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_buf8_(vec3 p_18, vec3 unmoved_3, uint first_4, uint first_mask_3, bool mixed_5) {
    float _e10 = b_cells[(first_4 + 1u)].x;
    float _e14 = b_cells[first_4].z;
    S1_Medium _e20 = effect_at_buf7_(p_18, unmoved_3, _e10, ((uint(_e14) & 65536u) != 0u), first_4, first_mask_3, mixed_5);
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium both_buf9_(vec3 p_19) {
    S1_Medium shapes_var = S1_Medium(vec4(0.0), 0.0);
    vec3 away = vec3(0.0);
    float heat = 0.0;
    vec4 weights = b_cells[3];
    vec4 heat_of = b_cells[4];
    vec4 fire = b_cells[5];
    vec4 flow_4 = b_cells[6];
    int n_17 = int(weights.x);
    vec4 _e17 = b_cells[2];
    vec3 _e19 = row_between_buf0_(p_19, _e17, n_17, 1);
    float gate_1 = mix(1.0, smoothstep(0.0, max(0.001, heat_of.w), max(0.0, (_e19.y - heat_of.z))), heat_of.y);
    S1_Medium _e33 = nothing();
    shapes_var = _e33;
    float _e38 = b_cells[0].x;
    if ((((_e38 > 0.0) && (gate_1 > 0.0)) && ((weights.w > 0.0) || (heat_of.x > 0.0)))) {
        if (((flow_4.x > 0.0) && (flow_4.y > 0.0))) {
            vec4 _e64 = b_cells[2];
            vec3 _e66 = row_between_buf0_(p_19, _e64, n_17, 0);
            away = (_e66 * flow_4.x);
            vec3 _e69 = away;
            vec3 _e71 = away;
            away = (_e69 * min(1.0, (flow_4.y / max(1e-6, length(_e71)))));
        }
        vec3 _e79 = away;
        S1_Medium _e84 = effect_buf8_((p_19 - _e79), p_19, 0u, 0u, true);
        shapes_var = _e84;
    }
    heat = (max(0.0, (_e19.y - heat_of.z)) * fire.w);
    float _e93 = heat;
    if (((_e93 > 0.0) && (weights.z > 0.0))) {
        float _e100 = heat;
        float _e101 = flicker(p_19);
        heat = (_e100 * _e101);
    } else {
        heat = 0.0;
    }
    float smoke = (_e19.x * weights.y);
    float _e109 = shapes_var.optical.x;
    float _e115 = heat;
    vec4 _e120 = shapes_var.optical;
    float _e128 = shapes_var.scatter;
    return S1_Medium(vec4((smoke + ((_e109 * weights.w) * gate_1)), ((fire.xyz * (_e115 * weights.z)) + (_e120.yzw * (heat_of.x * gate_1)))), (smoke + ((_e128 * weights.w) * gate_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effects_buf10_(vec3 p_20, uint wanted_2) {
    S1_Medium medium_1 = S1_Medium(vec4(0.0), 0.0);
    int i_3 = 0;
    S1_Medium _e2 = nothing();
    medium_1 = _e2;
    float _e7 = b_cells[0].x;
    int i_end11_ = int(_e7);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e76 = i_3;
            i_3 = (_e76 + 1);
        }
        loop_init_4 = false;
        int _e11 = i_3;
        if ((_e11 < i_end11_)) {
        } else {
            break;
        }
        {
            int _e14 = i_3;
            if (((wanted_2 & (1u << uint(uint(_e14)))) == 0u)) {
                continue;
            }
            int _e22 = i_3;
            vec4 low_2 = b_cells[(2 + (3 * _e22))];
            int _e30 = i_3;
            vec4 high_2 = b_cells[(3 + (3 * _e30))];
            if (((((((p_20.x < low_2.x) || (p_20.y < low_2.y)) || (p_20.z < low_2.z)) || (p_20.x > high_2.x)) || (p_20.y > high_2.y)) || (p_20.z > high_2.z))) {
                continue;
            }
            S1_Medium _e65 = effect_buf8_(p_20, p_20, uint(low_2.w), uint(high_2.w), false);
            vec4 _e67 = medium_1.optical;
            float _e71 = medium_1.scatter;
            medium_1 = S1_Medium((_e67 + _e65.optical), (_e71 + _e65.scatter));
        }
    }
    S1_Medium _e78 = medium_1;
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium medium_at_buf11_(int kind_1, Params params, vec3 p_21, uint wanted_3) {
    if ((kind_1 == 1)) {
        S1_Medium _e9 = effect_buf8_(p_21, p_21, 0u, 0u, false);
        return _e9;
    }
    if ((kind_1 == 2)) {
        S1_Medium _e12 = effects_buf10_(p_21, wanted_3);
        return _e12;
    }
    if ((kind_1 == 3)) {
        S1_Medium _e15 = both_buf9_(p_21);
        return _e15;
    }
    vec3 _e21 = row_between_buf0_(p_21, params.box, int(params.info.z), 1);
    return S1_Medium(vec4(_e21.xy, 0.0, 0.0), _e21.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 top_of_buf12_(int kind_2, Params params_1) {
    if ((kind_2 == 0)) {
        return (params_1.box.xyz + vec3((params_1.box.w * float(params_1.info.z))));
    }
    vec4 _e18 = b_cells[1];
    return (params_1.box.xyz + _e18.yzw);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_buf13_(int kind_3, Params params_2, vec3 p_22, vec3 way_1, float reach_1) {
    float thick = 0.0;
    int i_4 = 0;
    int i_end12_ = int(params_2.limits.x);
    if (((i_end12_ == 0) || (reach_1 <= 0.0))) {
        return 1.0;
    }
    vec3 _e16 = top_of_buf12_(kind_3, params_2);
    vec2 _e17 = through(p_22, way_1, params_2.box.xyz, _e16, reach_1);
    if ((_e17.y <= _e17.x)) {
        return 1.0;
    }
    float ds = ((_e17.y - _e17.x) / float(i_end12_));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e65 = i_4;
            i_4 = (_e65 + 1);
        }
        loop_init_5 = false;
        int _e31 = i_4;
        if ((_e31 < i_end12_)) {
        } else {
            break;
        }
        {
            int _e34 = i_4;
            vec3 q_7 = (p_22 + (way_1 * (_e17.x + ((float(_e34) + 0.5) * ds))));
            S1_Medium _e43 = medium_at_buf11_(kind_3, params_2, q_7, 255u);
            float density_4 = _e43.optical.x;
            if ((density_4 > 0.0)) {
                float _e48 = thick;
                float _e54 = billows((q_7 - params_2.detail.xyz), params_2.limits.z);
                thick = (_e48 + (((density_4 * _e54) * params_2.smoke.w) * ds));
            }
            float _e61 = thick;
            if ((_e61 > 12.0)) {
                break;
            }
        }
    }
    float _e67 = thick;
    return exp(-(_e67));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 occupied_buf14_(bool many, bool mixed_6, vec3 eye_1, vec3 way_2, vec2 ray_1) {
    uint there = 0u;
    uint hot_1 = 0u;
    int i_5 = 0;
    float pad = 0.0;
    vec3 room = vec3(0.0);
    int i_6 = 0;
    if (many) {
        float _e12 = b_cells[0].x;
        int i_end13_ = int(_e12);
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e49 = i_5;
                i_5 = (_e49 + 1);
            }
            loop_init_6 = false;
            int _e16 = i_5;
            if ((_e16 < i_end13_)) {
            } else {
                break;
            }
            {
                int _e18 = i_5;
                int at_12 = (2 + (3 * _e18));
                vec4 _e25 = b_cells[at_12];
                vec4 _e31 = b_cells[(at_12 + 1)];
                vec2 _e34 = through(eye_1, way_2, _e25.xyz, _e31.xyz, ray_1.y);
                uint _e35 = sixteenths(_e34, ray_1);
                uint _e36 = there;
                there = (_e36 | _e35);
                float _e43 = b_cells[(at_12 + 2)].x;
                if ((_e43 > 0.0)) {
                    uint _e46 = hot_1;
                    hot_1 = (_e46 | _e35);
                }
            }
        }
        uint _e51 = there;
        uint _e52 = hot_1;
        return uvec2(_e51, _e52);
    }
    float _e59 = b_cells[1].x;
    if ((_e59 > 0.0)) {
        uint _e63 = flow_row(mixed_6);
        float _e68 = b_cells[(_e63 + 1u)].x;
        uint _e70 = flow_row(mixed_6);
        float _e73 = b_cells[_e70].w;
        pad = (_e68 * _e73);
    }
    float _e75 = pad;
    float _e76 = pad;
    room = vec3(_e75, 0.0, _e76);
    if (mixed_6) {
        vec4 gas_var = b_cells[2];
        vec4 weights_1 = b_cells[3];
        float _e89 = b_cells[6].x;
        if ((_e89 > 0.0)) {
            vec3 _e92 = room;
            float _e96 = b_cells[6].y;
            room = (_e92 + vec3(_e96));
        }
        if (((weights_1.y > 0.0) || (weights_1.z > 0.0))) {
            vec2 _e114 = through(eye_1, way_2, gas_var.xyz, (gas_var.xyz + vec3((gas_var.w * weights_1.x))), ray_1.y);
            uint _e115 = sixteenths(_e114, ray_1);
            uint _e116 = there;
            there = (_e116 | _e115);
            if ((weights_1.z > 0.0)) {
                uint _e121 = hot_1;
                hot_1 = (_e121 | _e115);
            }
        }
    }
    float _e126 = b_cells[0].x;
    int i_end14_ = int(_e126);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e209 = i_6;
            i_6 = (_e209 + 1);
        }
        loop_init_7 = false;
        int _e130 = i_6;
        if ((_e130 < i_end14_)) {
        } else {
            break;
        }
        {
            uint _e132 = part_row(mixed_6);
            int _e133 = i_6;
            uint at_13 = (_e132 + (uint(_e133) * 8u));
            vec4 matter_1 = b_cells[(at_13 + 2u)];
            vec4 light_6 = b_cells[(at_13 + 3u)];
            bool glows = (((matter_1.z > 0.0) && (matter_1.w > 0.0)) || (max(max(light_6.x, light_6.y), light_6.z) > 0.0));
            if ((!(glows) && (matter_1.x <= 0.0))) {
                continue;
            }
            vec4 _e172 = b_cells[(at_13 + 1u)];
            float _e179 = b_cells[(at_13 + 7u)].y;
            float _e185 = b_cells[(at_13 + 7u)].z;
            vec3 _e189 = room;
            vec3 extent = ((_e172.xyz * vec3(_e179, 1.0, _e185)) + _e189);
            vec4 _e193 = b_cells[at_13];
            vec4 _e198 = b_cells[at_13];
            vec2 _e202 = through(eye_1, way_2, (_e193.xyz - extent), (_e198.xyz + extent), ray_1.y);
            uint _e203 = sixteenths(_e202, ray_1);
            uint _e204 = there;
            there = (_e204 | _e203);
            if (glows) {
                uint _e206 = hot_1;
                hot_1 = (_e206 | _e203);
            }
        }
    }
    uint _e211 = there;
    uint _e212 = hot_1;
    return uvec2(_e211, _e212);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_on_buf15_(int kind_4, Params params_3, vec3 p_23) {
    vec3 axis = vec3(1.0, 0.0, 0.0);
    float thick_1 = 0.0;
    int i_7 = 0;
    float sum = 0.0;
    int k_4 = 0;
    vec3 off = vec3(0.0);
    vec3 way_9 = params_3.sun.xyz;
    vec3 _e7 = top_of_buf12_(kind_4, params_3);
    vec2 _e10 = through(p_23, way_9, params_3.box.xyz, _e7, params_3.controls.z);
    if ((_e10.y <= _e10.x)) {
        return 1.0;
    }
    float long_ = (_e10.y - _e10.x);
    int i_end15_ = int(clamp(ceil((long_ / params_3.box.w)), 1.0, (params_3.limits.x * 16.0)));
    float ds_1 = (long_ / float(i_end15_));
    if ((abs(way_9.y) < 0.9)) {
        axis = vec3(0.0, 1.0, 0.0);
    }
    vec3 _e44 = axis;
    vec3 side_1 = normalize(cross(way_9, _e44));
    vec3 up = cross(side_1, way_9);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e126 = i_7;
            i_7 = (_e126 + 1);
        }
        loop_init_8 = false;
        int _e52 = i_7;
        if ((_e52 < i_end15_)) {
        } else {
            break;
        }
        {
            int _e55 = i_7;
            float t_6 = (_e10.x + ((float(_e55) + 0.5) * ds_1));
            float radius = ((params_3.box.w * 0.35) + (t_6 * 0.045));
            vec3 q_8 = (p_23 + (way_9 * t_6));
            sum = 0.0;
            k_4 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e100 = k_4;
                    k_4 = (_e100 + 1);
                }
                loop_init_9 = false;
                int _e75 = k_4;
                if ((_e75 < 4)) {
                } else {
                    break;
                }
                {
                    off = side_1;
                    int _e78 = k_4;
                    if ((_e78 >= 2)) {
                        off = up;
                    }
                    float _e81 = sum;
                    vec3 _e82 = off;
                    int _e83 = k_4;
                    S1_Medium _e95 = medium_at_buf11_(kind_4, params_3, (q_8 + (_e82 * (radius * float((1 - (2 * (_e83 - 2 * (_e83 / 2)))))))), 255u);
                    sum = (_e81 + _e95.optical.x);
                }
            }
            float _e102 = sum;
            float density_5 = (0.25 * _e102);
            if ((density_5 > 0.0)) {
                float _e107 = thick_1;
                float _e119 = billows((q_8 - params_3.detail.xyz), (params_3.limits.z * 0.25));
                thick_1 = (_e107 + (((density_5 * params_3.smoke.w) * ds_1) * _e119));
            }
            float _e122 = thick_1;
            if ((_e122 > 10.0)) {
                break;
            }
        }
    }
    float _e128 = thick_1;
    return exp(-(_e128));
}

)"),
NEMI_COMPUTE_GLSL((R"(vec4 seen_buf16_(int kind_5, Params params_4, uvec2 id_4, vec4 behind, float depth) {
    vec2 place_2 = vec2(0.0);
    float reach_2 = 0.0;
    vec4 back = vec4(0.0);
    uint wanted_4 = 255u;
    float step_ = 0.0;
    float through_1 = 1.0;
    vec3 light = vec3(0.0);
    bool adaptive = false;
    uvec2 rays_1 = uvec2(0u);
    uint runs = 0u;
    uint total = 0u;
    uint last = 0u;
    int k_5 = 0;
    uint before = 0u;
    uint spent_1 = 0u;
    uint bin = 0u;
    uint left = 0u;
    uint run_steps = 0u;
    float run_from = 0.0;
    float run_ds = 0.0;
    int i_8 = 0;
    float t = 0.0;
    float dt = 0.0;
    float run_to = 0.0;
    vec3 glow_1 = vec3(0.0);
    float bright = 0.0;
    float integral = 0.0;
    vec3 incident = vec3(0.0);
    int l = 0;
    vec3 to = vec3(0.0);
    float far_1 = 0.0;
    vec3 color = vec3(0.0);
    float strength_1 = 0.0;
    float fades = 0.0;
    if (!(((depth >= 0.0) && (depth <= 1.0)))) {
        return behind;
    }
    place_2 = ((vec2(vec2(id_4)) + vec2(0.5)) / vec2(vec2(params_4.info.xy)));
    if ((params_4.camera.x > 0.5)) {
        float _e28 = place_2.y;
        place_2.y = (1.0 - _e28);
    }
    vec2 _e31 = place_2;
    vec2 clip = ((_e31 * 2.0) - vec2(1.0));
    vec4 near_var = (params_4.inverse_ * vec4(clip, (1.0 - params_4.camera.y), 1.0));
    vec4 far_8 = (params_4.inverse_ * vec4(clip, (((min(depth, 0.99999) * params_4.camera.y) + 1.0) - params_4.camera.y), 1.0));
    if (((abs(near_var.w) < 1e-8) || (abs(far_8.w) < 1e-8))) {
        return behind;
    }
    vec3 eye_5 = (near_var.xyz / vec3(near_var.w));
    vec3 end = (far_8.xyz / vec3(far_8.w));
    reach_2 = length((end - eye_5));
    float _e79 = reach_2;
    if (!((_e79 > 1e-6))) {
        return behind;
    }
    float _e84 = reach_2;
    vec3 way_10 = ((end - eye_5) / vec3(_e84));
    bool on_scene = (depth < 0.99999);
    if (on_scene) {
        float _e89 = reach_2;
        reach_2 = min(_e89, params_4.camera.z);
    } else {
        reach_2 = params_4.camera.z;
    }
    back = behind;
    if (((on_scene && (params_4.sun.w > 0.0)) && (params_4.limits.x > 0.0))) {
        float direct = (params_4.sun.w / ((1.0 + params_4.controls.y) + params_4.sun.w));
        float _e117 = shadow_on_buf15_(kind_5, params_4, end);
        back = vec4((behind.xyz * (1.0 - (direct * (1.0 - _e117)))), behind.w);
    }
    if ((kind_5 == 2)) {
        float _e133 = b_cells[0].w;
        uint first_21 = uint(_e133);
        if ((first_21 != 0u)) {
            vec2 _e137 = place_2;
            uvec2 tile = uvec2(uvec2(clamp(floor((_e137 * 16.0)), vec2(0.0), vec2(15.0))));
            uint n_18 = (tile.x + (16u * tile.y));
            float _e162 = b_cells[(first_21 + (n_18 / 4u))][int((n_18 - 4u * (n_18 / 4u)))];
            wanted_4 = uint(_e162);
        }
        uint _e164 = wanted_4;
        if ((_e164 == 0u)) {
            vec4 _e167 = back;
            return _e167;
        }
    }
    vec3 _e170 = top_of_buf12_(kind_5, params_4);
    float _e171 = reach_2;
    vec2 _e172 = through(eye_5, way_10, params_4.box.xyz, _e170, _e171);
    if ((_e172.y <= _e172.x)) {
        vec4 _e176 = back;
        return _e176;
    }
    step_ = (params_4.box.w * 0.5);
    if ((kind_5 != 0)) {
        step_ = max(1e-6, (params_4.detail.w * 0.5));
    }
    float _e193 = step_;
    uint steps = uint(clamp(ceil(((_e172.y - _e172.x) / _e193)), 1.0, float(params_4.info.w)));
    float ds_2 = ((_e172.y - _e172.x) / float(steps));
    float _e213 = hash(vec3(float(id_4.x), float(id_4.y), 0.0));
    float jitter = ((_e213 - 0.5) * 0.7);
    uint hot_6 = uint(clamp(params_4.controls.x, 1.0, 8.0));
    adaptive = ((kind_5 != 0) && (params_4.controls.x >= 1.0));
    bool _e244 = adaptive;
    if (_e244) {
        uvec2 _e249 = occupied_buf14_((kind_5 == 2), (kind_5 == 3), eye_5, way_10, _e172);
        rays_1 = _e249;
        uint _e251 = rays_1.x;
        if ((_e251 == 0u)) {
            vec4 _e254 = back;
            return _e254;
        }
        bool loop_init_10 = true;
        while(true) {
            if (!loop_init_10) {
                int _e277 = k_5;
                k_5 = (_e277 + 1);
            }
            loop_init_10 = false;
            int _e260 = k_5;
            if ((_e260 < 16)) {
            } else {
                break;
            }
            {
                uvec2 _e262 = rays_1;
                int _e263 = k_5;
                uint _e265 = share(_e262, uint(_e263), hot_6);
                uint _e266 = total;
                total = (_e266 + _e265);
                uint _e270 = last;
                if (((_e265 > 0u) && (_e265 != _e270))) {
                    uint _e273 = runs;
                    runs = (_e273 + 1u);
                }
                last = _e265;
            }
        }
        uint _e279 = runs;
        uint _e282 = runs;
        adaptive = ((_e279 > 0u) && (_e282 <= steps));
    }
    run_from = _e172.x;
    run_ds = ds_2;
    int i_end18_ = int(steps);
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e674 = i_8;
            i_8 = (_e674 + 1);
        }
        loop_init_11 = false;
        int _e301 = i_8;
        if ((_e301 < i_end18_)) {
        } else {
            break;
        }
        {
            float _e303 = through_1;
            if ((_e303 <= 0.0001)) {
                break;
            }
            int _e307 = i_8;
            t = (_e172.x + (((float(_e307) + 0.5) + jitter) * ds_2));
            dt = ds_2;
            bool _e316 = adaptive;
            if (_e316) {
                uint _e317 = left;
                if ((_e317 == 0u)) {
                    while(true) {
                        uint _e320 = bin;
                        if ((_e320 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e323 = rays_1;
                            uint _e324 = bin;
                            uint _e325 = share(_e323, _e324, hot_6);
                            if ((_e325 != 0u)) {
                                break;
                            }
                            uint _e328 = bin;
                            bin = (_e328 + 1u);
                        }
                    }
                    uint _e331 = bin;
                    if ((_e331 >= 16u)) {
                        break;
                    }
                    uint from_5 = bin;
                    uvec2 _e335 = rays_1;
                    uint _e336 = bin;
                    uint _e337 = share(_e335, _e336, hot_6);
                    uint _e338 = bin;
                    bin = (_e338 + 1u);
                    while(true) {
                        uint _e341 = bin;
                        if ((_e341 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e344 = rays_1;
                            uint _e345 = bin;
                            uint _e346 = share(_e344, _e345, hot_6);
                            if ((_e346 != _e337)) {
                                break;
                            }
                            uint _e348 = bin;
                            bin = (_e348 + 1u);
                        }
                    }
                    uint _e351 = before;
                    uint _e352 = bin;
                    before = (_e351 + ((_e352 - from_5) * _e337));
                    uint _e356 = runs;
                    uint _e358 = before;
                    uint _e360 = total;
                    uint so_far = (((steps - _e356) * _e358) / _e360);
                    uint _e364 = spent_1;
                    run_steps = ((1u + so_far) - _e364);
                    spent_1 = so_far;
                    uint _e366 = run_steps;
                    left = _e366;
                    float sixteenth = ((_e172.y - _e172.x) / 16.0);
                    run_from = (_e172.x + (sixteenth * float(from_5)));
                    run_to = _e172.y;
                    uint _e378 = bin;
                    if ((_e378 != 16u)) {
                        uint _e382 = bin;
                        run_to = (_e172.x + (sixteenth * float(_e382)));
                    }
                    float _e386 = run_to;
                    float _e387 = run_from;
                    uint _e389 = run_steps;
                    run_ds = ((_e386 - _e387) / float(_e389));
                }
                float _e392 = run_from;
                uint _e393 = run_steps;
                uint _e394 = left;
                float _e400 = run_ds;
                t = (_e392 + (((float((_e393 - _e394)) + 0.5) + jitter) * _e400));
                float _e403 = run_ds;
                dt = _e403;
                uint _e404 = left;
                left = (_e404 - 1u);
            }
            float _e407 = t;
            vec3 p_61 = (eye_5 + (way_10 * _e407));
            uint _e410 = wanted_4;
            S1_Medium _e411 = medium_at_buf11_(kind_5, params_4, p_61, _e410);
            float density_6 = _e411.optical.x;
            float _e424 = billows((p_61 - params_4.detail.xyz), params_4.limits.z);
            float sigma = ((max(0.0, density_6) * params_4.smoke.w) * _e424);
            glow_1 = _e411.optical.yzw;
            if ((kind_5 == 0)) {
                float _e441 = flicker(p_61);
                float heat_4 = ((max(0.0, (_e411.optical.y - params_4.controls.x)) * params_4.fire.w) * _e441);
                if (((sigma <= 0.0) && (heat_4 <= 0.0))) {
                    continue;
                }
                glow_1 = (params_4.fire.xyz * heat_4);
            } else {
                float _e454 = glow_1.x;
                float _e456 = glow_1.y;
                float _e459 = glow_1.z;
                if (((sigma <= 0.0) && (max(max(_e454, _e456), _e459) <= 0.0))) {
                    continue;
                }
            }
            float _e465 = dt;
            float kept = exp((-(sigma) * _e465));
            float taken = (1.0 - kept);
            bright = 0.0;
            if ((density_6 > 0.0)) {
                bright = clamp((_e411.scatter / density_6), 0.0, 1.0);
            }
            float _e479 = dt;
            integral = _e479;
            if ((sigma > 1e-5)) {
                integral = (taken / sigma);
            }
            incident = vec3(params_4.controls.y);
            if ((sigma > 0.0)) {
                int l_end19_ = (int(params_4.limits.y) + 1);
                l = 0;
                bool loop_init_12 = true;
                while(true) {
                    if (!loop_init_12) {
                        int _e606 = l;
                        l = (_e606 + 1);
                    }
                    loop_init_12 = false;
                    int _e497 = l;
                    if ((_e497 < l_end19_)) {
                    } else {
                        break;
                    }
                    {
                        to = params_4.sun.xyz;
                        far_1 = params_4.controls.z;
                        color = params_4.sun_color.xyz;
                        strength_1 = params_4.sun.w;
                        int _e511 = l;
                        if ((_e511 == 0)) {
                            if ((params_4.sun.w <= 0.0)) {
                                continue;
                            }
                        } else {
                            int _e522 = l;
                            vec4 _e525 = pick(params_4.light0_, params_4.light1_, params_4.light2_, params_4.light3_, (_e522 - 1));
                            vec3 away_4 = (_e525.xyz - p_61);
                            far_1 = length(away_4);
                            float _e529 = far_1;
                            float _e532 = far_1;
                            if (((_e529 <= 1e-5) || (_e532 >= _e525.w))) {
                                continue;
)"
R"(                            }
                            float _e536 = far_1;
                            to = (away_4 / vec3(_e536));
                            float _e539 = far_1;
                            fades = (1.0 - (_e539 / _e525.w));
                            float _e545 = fades;
                            float _e546 = fades;
                            float _e548 = far_1;
                            float _e549 = far_1;
                            fades = ((_e545 * _e546) / (1.0 + (_e548 * _e549)));
                            int _e558 = l;
                            vec4 _e561 = pick(params_4.color0_, params_4.color1_, params_4.color2_, params_4.color3_, (_e558 - 1));
                            color = _e561.xyz;
                            float _e564 = fades;
                            strength_1 = (_e561.w * _e564);
                        }
                        vec3 _e566 = to;
                        float _e567 = far_1;
                        float _e568 = shadow_buf13_(kind_5, params_4, p_61, _e566, _e567);
                        float clear = clamp(_e568, 0.0, 1.0);
                        vec3 _e572 = to;
                        float cosine_20_ = dot(way_10, _e572);
                        float g_21_ = params_4.controls.w;
                        float v_22_ = max(0.001, ((1.0 + (g_21_ * g_21_)) - ((2.0 * g_21_) * cosine_20_)));
                        vec3 _e585 = incident;
                        vec3 _e586 = color;
                        float _e587 = strength_1;
                        incident = (_e585 + (_e586 * ((_e587 * ((1.0 - (g_21_ * g_21_)) / ((12.566371 * v_22_) * sqrt(v_22_)))) * mix(clear, sqrt(sqrt(clear)), params_4.camera.w))));
                    }
                }
            }
            uint bytes = uint((params_4.sun_color.w + 0.5));
            vec3 tint = (vec3(float((bytes & 255u)), float(((bytes >> 8u) & 255u)), float(((bytes >> 16u) & 255u))) * 0.003921569);
            float _e632 = hash(floor((p_61 * 8.0)));
            float _e647 = dt;
            float ember = ((((max(0.0, (_e632 - 0.999)) * 1000.0) * params_4.limits.w) * min(1.0, max(0.0, density_6))) * _e647);
            vec3 _e649 = light;
            float _e650 = through_1;
            vec3 _e653 = incident;
            float _e655 = bright;
            vec3 _e658 = glow_1;
            float _e659 = integral;
            light = (_e649 + (_e650 * ((((params_4.smoke.xyz * _e653) * (taken * _e655)) + (_e658 * _e659)) + ((vec3(8.0, 1.4, 0.15) * tint) * ember))));
            float _e671 = through_1;
            through_1 = (_e671 * kept);
        }
    }
    vec4 _e676 = back;
    float _e678 = through_1;
    vec3 _e680 = light;
    float _e688 = back.w;
    return vec4(clamp(((_e676.xyz * _e678) + _e680), vec3(0.0), vec3(65504.0)), _e688);
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_20 = b_params;
    if (((id.x >= params_20.info.x) || (id.y >= params_20.info.y))) {
        return;
    }
    ivec2 at_14 = ivec2(ivec2(id.xy));
    vec4 _e20 = texelFetch(t_scene, at_14, 0);
    vec4 _e23 = texelFetch(t_depth, at_14, 0);
    vec4 _e25 = seen_buf16_(0, params_20, id.xy, _e20, _e23.x);
    imageStore(t_target_, at_14, _e25);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { vec4 b_parts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_masks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 row_between_buf0_res(vec3 p_24, vec4 box_1, int n_10, int row_2) {
    vec3 q_1 = vec3(0.0);
    q_1 = ((p_24 - box_1.xyz) / vec3(box_1.w));
    float _e11 = q_1.x;
    float _e15 = q_1.y;
    float _e20 = q_1.z;
    float _e25 = q_1.x;
    float _e30 = q_1.y;
    float _e35 = q_1.z;
    if (((((((_e11 < 0.0) || (_e15 < 0.0)) || (_e20 < 0.0)) || (_e25 >= float(n_10))) || (_e30 >= float(n_10))) || (_e35 >= float(n_10)))) {
        return vec3(0.0);
    }
    vec3 _e41 = q_1;
    q_1 = clamp((_e41 - vec3(0.5)), vec3(0.0), vec3(float((n_10 - 1))));
    vec3 _e52 = q_1;
    ivec3 p_23_ = min(ivec3(ivec3(_e52)), ivec3((n_10 - 2)));
    vec3 _e59 = q_1;
    vec3 f_2 = (_e59 - vec3(vec3(p_23_)));
    int at_8 = ((2 * ((((p_23_.z * n_10) + p_23_.y) * n_10) + p_23_.x)) + row_2);
    int y_3 = (2 * n_10);
    int z_2 = ((2 * n_10) * n_10);
    vec4 _e80 = b_parts[at_8];
    vec4 _e86 = b_parts[(at_8 + 2)];
    vec4 _e93 = b_parts[(at_8 + y_3)];
    vec4 _e100 = b_parts[((at_8 + y_3) + 2)];
    vec3 low_1 = mix(mix(_e80.xyz, _e86.xyz, f_2.x), mix(_e93.xyz, _e100.xyz, f_2.x), f_2.y);
    vec4 _e109 = b_parts[(at_8 + z_2)];
    vec4 _e116 = b_parts[((at_8 + z_2) + 2)];
    vec4 _e124 = b_parts[((at_8 + z_2) + y_3)];
    vec4 _e132 = b_parts[(((at_8 + z_2) + y_3) + 2)];
    vec3 high_1 = mix(mix(_e109.xyz, _e116.xyz, f_2.x), mix(_e124.xyz, _e132.xyz, f_2.x), f_2.y);
    return mix(low_1, high_1, f_2.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium matter_of_buf1_res(uint at_2, S1_Piece one_1, float burns_2, float spent_2, vec4 reaction_2) {
    vec3 glow_2 = vec3(0.0);
    float density_1 = 0.0;
    float soot_1 = 0.0;
    vec4 matter = b_parts[(at_2 + 2u)];
    vec4 light_4 = b_parts[(at_2 + 3u)];
    float cooling = (1.0 - burns_2);
    glow_2 = light_4.xyz;
    if ((matter.z > 0.0)) {
        float _e26 = ease((one_1.h * 3.5));
        float root = (1.0 - (matter.y * (1.0 - _e26)));
        vec3 _e32 = glow_2;
        vec3 _e40 = heat_color((650.0 + ((matter.z - 650.0) * one_1.heat)));
        glow_2 = (_e32 + (_e40 * ((((matter.w * one_1.heat) * one_1.heat) * root) * (1.0 - (spent_2 * cooling)))));
    }
    bool hot_5 = ((matter.z > 0.0) && (matter.w > 0.0));
    bool dark = (((!(hot_5) && (light_4.x == 0.0)) && (light_4.y == 0.0)) && (light_4.z == 0.0));
    density_1 = matter.x;
    if (dark) {
        density_1 = (matter.x * (1.0 - (spent_2 * burns_2)));
    }
    if (hot_5) {
        soot_1 = ((reaction_2.z * spent_2) * cooling);
    }
    float _e85 = density_1;
    float _e86 = soot_1;
    float all_ = (_e85 + _e86);
    if (dark) {
        float _e88 = soot_1;
        float _e89 = density_1;
        soot_1 = (_e88 + _e89);
    }
    vec3 _e91 = glow_2;
    float _e96 = soot_1;
    return S1_Medium((vec4(all_, _e91) * one_1.weight), ((all_ - (reaction_2.w * _e96)) * one_1.weight));
}

)"),
NEMI_COMPUTE_GLSL(R"(float mask_weight_buf2_res(vec3 p_25, uint wanted_5, uint count_2, uint first_5) {
    float weight_2 = 1.0;
    int i_9 = 0;
    float far_2 = 0.0;
    float coverage_3 = 0.0;
    int i_end25_ = int(count_2);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e90 = i_9;
            i_9 = (_e90 + 1);
        }
        loop_init_2 = false;
        int _e9 = i_9;
        if ((_e9 < i_end25_)) {
        } else {
            break;
        }
        {
            int _e11 = i_9;
            uint bits = (wanted_5 >> uint(uint(_e11)));
            if ((bits == 0u)) {
                break;
            }
            if (((bits & 1u) == 0u)) {
                continue;
            }
            int _e21 = i_9;
            uint at_9 = (first_5 + (uint(_e21) * 3u));
            vec4 place_12 = b_masks[at_9];
            vec4 size = b_masks[(at_9 + 1u)];
            vec4 how = b_masks[(at_9 + 2u)];
            vec3 n_16 = ((p_25 - place_12.xyz) / size.xyz);
            far_2 = length(n_16);
            if ((place_12.w > 0.5)) {
                far_2 = max(max(abs(n_16.x), abs(n_16.y)), abs(n_16.z));
            }
            coverage_3 = 0.0;
            if ((size.w > 0.0)) {
                float _e61 = far_2;
                float _e66 = ease(((1.0 - _e61) / size.w));
                coverage_3 = _e66;
            } else {
                float _e67 = far_2;
                if ((_e67 < 1.0)) {
                    coverage_3 = 1.0;
                }
            }
            if ((how.y > 0.5)) {
                float _e74 = coverage_3;
                coverage_3 = (1.0 - _e74);
            }
            float _e77 = weight_2;
            float _e79 = coverage_3;
            weight_2 = (_e77 * (1.0 - (how.x * (1.0 - _e79))));
            float _e86 = weight_2;
            if ((_e86 <= 0.0)) {
                break;
            }
        }
    }
    float _e92 = weight_2;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Piece piece_buf3_res(uint at_3, vec3 p_26, vec3 unmoved_4, float detail_7, float whole_1, vec4 head_1, uint first_mask_4) {
    float active_1 = 1.0;
    vec3 n_11 = vec3(0.0);
    float weight_3 = 0.0;
    float grain_1 = 0.0;
    S1_Piece none = S1_Piece(0.0, 0.0, 0.0);
    vec4 center = b_parts[at_3];
    vec4 size_1 = b_parts[(at_3 + 1u)];
    vec4 flags = b_parts[(at_3 + 7u)];
    uint part_bits = uint(flags.x);
    uint least = (part_bits >> 16u);
    if ((least != 0u)) {
        float _e35 = fade(detail_7, (float(least) - 1.0));
        active_1 = _e35;
    }
    float _e36 = active_1;
    if ((_e36 <= 0.0)) {
        return none;
    }
    n_11 = ((p_26 - center.xyz) / size_1.xyz);
    float _e45 = n_11.y;
    float _e50 = n_11.x;
    float _e56 = n_11.z;
    if ((((abs(_e45) >= 1.0) || (abs(_e50) >= flags.y)) || (abs(_e56) >= flags.z))) {
        return none;
    }
    vec4 light_5 = b_parts[(at_3 + 3u)];
    vec4 form = b_parts[(at_3 + 4u)];
    vec4 more = b_parts[(at_3 + 6u)];
    float time_6 = head_1.w;
    float seed_4 = more.w;
    float _e79 = n_11.y;
    float h_5 = (0.5 * (_e79 + 1.0));
    vec4 _e92 = b_parts[(at_3 + 5u)];
    S1_Shape shape_7 = S1_Shape(time_6, seed_4, form.x, form.y, form.z, more.x, detail_7, _e92);
    if (((center.w > 0.5) && (center.w <= 1.5))) {
        vec3 _e101 = n_11;
        vec3 _e102 = swayed(shape_7, _e101);
        n_11 = _e102;
    }
    vec3 _e104 = n_11;
    float _e105 = support(center.w, shape_7, _e104);
    if ((_e105 <= 0.0)) {
        return none;
    }
    float _e113 = active_1;
    weight_3 = (((pow(_e105, form.w) * size_1.w) * whole_1) * _e113);
    if (((more.y > 0.0) && (detail_7 > 0.0))) {
        vec3 _e122 = n_11;
        vec3 np = ((_e122 * more.z) + vec3(seed_4, ((seed_4 * 0.73) - (time_6 * 2.7)), (seed_4 * 0.31)));
        float _e134 = noise(np);
        grain_1 = _e134;
        if ((detail_7 > 1.0)) {
            float _e138 = grain_1;
            float _e141 = noise((np * 2.1));
            float _e143 = fade(detail_7, 1.0);
            grain_1 = mix(_e138, _e141, (0.3 * _e143));
        }
        if ((detail_7 > 2.0)) {
            float _e149 = grain_1;
            float _e152 = noise((np * 4.3));
            float _e154 = fade(detail_7, 2.0);
            grain_1 = mix(_e149, _e152, (0.15 * _e154));
        }
        float _e158 = weight_3;
        float _e160 = fade(detail_7, 0.0);
        float _e166 = grain_1;
        weight_3 = (_e158 * max(0.0, (1.0 - (((_e160 * more.y) * (1.0 - _e105)) * clamp(((0.55 - _e166) * 2.0), 0.0, 1.0)))));
    }
    float _e180 = weight_3;
    float _e185 = mask_weight_buf2_res(unmoved_4, (part_bits & 65535u), uint(head_1.y), first_mask_4);
    weight_3 = (_e180 * _e185);
    float _e187 = weight_3;
    float _e195 = ease(_e105);
    return S1_Piece(_e187, (max(0.0, (1.0 - (light_5.w * h_5))) * (1.0 - (flags.w * (1.0 - _e195)))), h_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 near_buf4_res(vec3 p_27, uint count_3, uint first_6, bool mixed_7) {
    uint _e4 = part_row(mixed_7);
    uint at_10 = ((first_6 + _e4) + (count_3 * 8u));
    vec4 _e11 = b_parts[at_10];
    vec4 _e18 = b_parts[(at_10 + 1u)];
    vec3 q_6 = ((p_27 - _e11.xyz) / _e18.xyz);
    if (!(((((((q_6.x >= 0.0) && (q_6.x <= 1.0)) && (q_6.y >= 0.0)) && (q_6.y <= 1.0)) && (q_6.z >= 0.0)) && (q_6.z <= 1.0)))) {
        return uvec2(4294967295u);
    }
    uvec3 cell = uvec3(uvec3(clamp(floor((q_6 * 4.0)), vec3(0.0), vec3(3.0))));
    vec4 _e71 = b_parts[((((at_10 + 2u) + cell.x) + (4u * cell.y)) + (16u * cell.z))];
    uvec4 bits_1 = uvec4(uvec4(_e71));
    return uvec2((bits_1.x | (bits_1.y << 16u)), (bits_1.z | (bits_1.w << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Air air_buf5_res(uint row_3, vec3 place_3, float time_3, float detail_8) {
    vec3 p_28 = vec3(0.0);
    float burns_3 = 1.0;
    vec4 frame = b_parts[row_3];
    vec4 flow_3 = b_parts[(row_3 + 1u)];
    vec4 reaction_5 = b_parts[(row_3 + 2u)];
    p_28 = place_3;
    if (((flow_3.x > 0.0) || (flow_3.w > 0.0))) {
        vec3 _e27 = p_28;
        vec3 _e33 = carried(((_e27 - frame.xyz) / vec3(frame.w)), time_3, flow_3, detail_8);
        if (((flow_3.x > 0.0) && (detail_8 > 0.0))) {
            p_28 = (frame.xyz + (_e33 * frame.w));
        }
        float _e44 = burning(_e33, time_3, flow_3, reaction_5, detail_8);
        burns_3 = _e44;
    }
    vec3 _e45 = p_28;
    float _e46 = burns_3;
    return S1_Air(_e45, _e46);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium at_detail_buf6_res(vec3 place_4, vec3 unmoved_5, float detail_9, uint first_7, uint first_mask_5, bool mixed_8) {
    uvec2 wanted_6 = uvec2(0u);
    vec4 optical_1 = vec4(0.0);
    float scatter_1 = 0.0;
    uint next_1 = 0u;
    uint i_10 = 0u;
    vec4 head_4 = b_parts[first_7];
    uint count_8 = uint(head_4.x);
    uint bits_2 = uint(head_4.z);
    float _e17 = mask_weight_buf2_res(unmoved_5, (bits_2 & 65535u), uint(head_4.y), first_mask_5);
    if (((_e17 <= 0.0) || (count_8 == 0u))) {
        S1_Medium _e23 = nothing();
        return _e23;
    }
    uint _e24 = flow_row(mixed_8);
    S1_Air _e27 = air_buf5_res((first_7 + _e24), place_4, head_4.w, detail_9);
    uint _e29 = flow_row(mixed_8);
    float spent_8 = b_parts[((first_7 + _e29) + 1u)].w;
    uint _e37 = flow_row(mixed_8);
    vec4 reaction_6 = b_parts[((first_7 + _e37) + 2u)];
    bool indexed = ((bits_2 & 131072u) != 0u);
    if (indexed) {
        uvec2 _e51 = near_buf4_res(_e27.p, count_8, first_7, mixed_8);
        wanted_6 = _e51;
    }
    while(true) {
        uint _e59 = next_1;
        if ((_e59 < count_8)) {
        } else {
            break;
        }
        {
            uint _e61 = next_1;
            i_10 = _e61;
            if (indexed) {
                uint _e64 = wanted_6.x;
                if ((_e64 != 0u)) {
                    uint _e68 = wanted_6.x;
                    i_10 = min(uint(findLSB(_e68)), 32u);
                    uint _e72 = wanted_6.x;
                    uint _e74 = wanted_6.x;
                    wanted_6.x = (_e72 & (_e74 - 1u));
                } else {
                    uint _e79 = wanted_6.y;
                    if ((_e79 != 0u)) {
                        uint _e84 = wanted_6.y;
                        i_10 = (32u + min(uint(findLSB(_e84)), 32u));
                        uint _e89 = wanted_6.y;
                        uint _e91 = wanted_6.y;
                        wanted_6.y = (_e89 & (_e91 - 1u));
                    } else {
                        break;
                    }
                }
                uint _e95 = i_10;
                if ((_e95 >= count_8)) {
                    break;
                }
            }
            uint _e97 = i_10;
            next_1 = (_e97 + 1u);
            uint _e100 = part_row(mixed_8);
            uint _e102 = i_10;
            uint at_11 = ((first_7 + _e100) + (_e102 * 8u));
            S1_Piece _e107 = piece_buf3_res(at_11, _e27.p, unmoved_5, detail_9, _e17, head_4, first_mask_5);
            if ((_e107.weight <= 0.0)) {
                continue;
            }
            S1_Medium _e112 = matter_of_buf1_res(at_11, _e107, _e27.burns, spent_8, reaction_6);
            vec4 _e113 = optical_1;
            optical_1 = (_e113 + _e112.optical);
            float _e116 = scatter_1;
            scatter_1 = (_e116 + _e112.scatter);
        }
    }
    vec4 _e119 = optical_1;
    float _e120 = scatter_1;
    return S1_Medium(_e119, _e120);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_at_buf7_res(vec3 p_29, vec3 unmoved_6, float detail_10, bool single_1, uint first_8, uint first_mask_6, bool mixed_9) {
    float rest_1 = 0.0;
    float from_1 = 0.0;
    S1_Medium medium_2 = S1_Medium(vec4(0.0), 0.0);
    int k_6 = 0;
    float level_1 = clamp(detail_10, 0.0, 3.0);
    float lower = floor(level_1);
    rest_1 = (level_1 - lower);
    from_1 = lower;
    if (single_1) {
        from_1 = level_1;
        rest_1 = 0.0;
    }
    S1_Medium _e15 = nothing();
    medium_2 = _e15;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e49 = k_6;
            k_6 = (_e49 + 1);
        }
        loop_init_3 = false;
        int _e20 = k_6;
        if ((_e20 < 2)) {
        } else {
            break;
        }
        {
            int _e22 = k_6;
            float _e25 = rest_1;
            if (((_e22 == 1) && (_e25 <= 0.0))) {
                break;
            }
            float _e29 = from_1;
            int _e30 = k_6;
            S1_Medium _e33 = at_detail_buf6_res(p_29, unmoved_6, (_e29 + float(_e30)), first_8, first_mask_6, mixed_9);
            int _e34 = k_6;
            if ((_e34 == 0)) {
                medium_2 = _e33;
            } else {
                vec4 _e38 = medium_2.optical;
                float _e40 = rest_1;
                float _e43 = medium_2.scatter;
                float _e45 = rest_1;
                medium_2 = S1_Medium(mix(_e38, _e33.optical, _e40), mix(_e43, _e33.scatter, _e45));
            }
        }
    }
    S1_Medium _e51 = medium_2;
    return _e51;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_buf8_res(vec3 p_30, vec3 unmoved_7, uint first_9, uint first_mask_7, bool mixed_10) {
    float _e10 = b_parts[(first_9 + 1u)].x;
    float _e14 = b_parts[first_9].z;
    S1_Medium _e20 = effect_at_buf7_res(p_30, unmoved_7, _e10, ((uint(_e14) & 65536u) != 0u), first_9, first_mask_7, mixed_10);
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium both_buf9_res(vec3 p_31) {
    S1_Medium shapes_var_1 = S1_Medium(vec4(0.0), 0.0);
    vec3 away_1 = vec3(0.0);
    float heat_1 = 0.0;
    vec4 weights = b_parts[3];
    vec4 heat_of = b_parts[4];
    vec4 fire = b_parts[5];
    vec4 flow_4 = b_parts[6];
    int n_17 = int(weights.x);
    vec4 _e17 = b_parts[2];
    vec3 _e19 = row_between_buf0_res(p_31, _e17, n_17, 1);
    float gate_1 = mix(1.0, smoothstep(0.0, max(0.001, heat_of.w), max(0.0, (_e19.y - heat_of.z))), heat_of.y);
    S1_Medium _e33 = nothing();
    shapes_var_1 = _e33;
    float _e38 = b_parts[0].x;
    if ((((_e38 > 0.0) && (gate_1 > 0.0)) && ((weights.w > 0.0) || (heat_of.x > 0.0)))) {
        if (((flow_4.x > 0.0) && (flow_4.y > 0.0))) {
            vec4 _e64 = b_parts[2];
            vec3 _e66 = row_between_buf0_res(p_31, _e64, n_17, 0);
            away_1 = (_e66 * flow_4.x);
            vec3 _e69 = away_1;
            vec3 _e71 = away_1;
            away_1 = (_e69 * min(1.0, (flow_4.y / max(1e-6, length(_e71)))));
        }
        vec3 _e79 = away_1;
        S1_Medium _e84 = effect_buf8_res((p_31 - _e79), p_31, 0u, 0u, true);
        shapes_var_1 = _e84;
    }
    heat_1 = (max(0.0, (_e19.y - heat_of.z)) * fire.w);
    float _e93 = heat_1;
    if (((_e93 > 0.0) && (weights.z > 0.0))) {
        float _e100 = heat_1;
        float _e101 = flicker(p_31);
        heat_1 = (_e100 * _e101);
    } else {
        heat_1 = 0.0;
    }
    float smoke = (_e19.x * weights.y);
    float _e109 = shapes_var_1.optical.x;
    float _e115 = heat_1;
    vec4 _e120 = shapes_var_1.optical;
    float _e128 = shapes_var_1.scatter;
    return S1_Medium(vec4((smoke + ((_e109 * weights.w) * gate_1)), ((fire.xyz * (_e115 * weights.z)) + (_e120.yzw * (heat_of.x * gate_1)))), (smoke + ((_e128 * weights.w) * gate_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effects_buf10_res(vec3 p_32, uint wanted_7) {
    S1_Medium medium_3 = S1_Medium(vec4(0.0), 0.0);
    int i_11 = 0;
    S1_Medium _e2 = nothing();
    medium_3 = _e2;
    float _e7 = b_parts[0].x;
    int i_end27_ = int(_e7);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e76 = i_11;
            i_11 = (_e76 + 1);
        }
        loop_init_4 = false;
        int _e11 = i_11;
        if ((_e11 < i_end27_)) {
        } else {
            break;
        }
        {
            int _e14 = i_11;
            if (((wanted_7 & (1u << uint(uint(_e14)))) == 0u)) {
                continue;
            }
            int _e22 = i_11;
            vec4 low_2 = b_parts[(2 + (3 * _e22))];
            int _e30 = i_11;
            vec4 high_2 = b_parts[(3 + (3 * _e30))];
            if (((((((p_32.x < low_2.x) || (p_32.y < low_2.y)) || (p_32.z < low_2.z)) || (p_32.x > high_2.x)) || (p_32.y > high_2.y)) || (p_32.z > high_2.z))) {
                continue;
            }
            S1_Medium _e65 = effect_buf8_res(p_32, p_32, uint(low_2.w), uint(high_2.w), false);
            vec4 _e67 = medium_3.optical;
            float _e71 = medium_3.scatter;
            medium_3 = S1_Medium((_e67 + _e65.optical), (_e71 + _e65.scatter));
        }
    }
    S1_Medium _e78 = medium_3;
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium medium_at_buf11_res(int kind_6, Params params_5, vec3 p_33, uint wanted_8) {
    if ((kind_6 == 1)) {
        S1_Medium _e9 = effect_buf8_res(p_33, p_33, 0u, 0u, false);
        return _e9;
    }
    if ((kind_6 == 2)) {
        S1_Medium _e12 = effects_buf10_res(p_33, wanted_8);
        return _e12;
    }
    if ((kind_6 == 3)) {
        S1_Medium _e15 = both_buf9_res(p_33);
        return _e15;
    }
    vec3 _e21 = row_between_buf0_res(p_33, params_5.box, int(params_5.info.z), 1);
    return S1_Medium(vec4(_e21.xy, 0.0, 0.0), _e21.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 top_of_buf12_res(int kind_7, Params params_6) {
    if ((kind_7 == 0)) {
        return (params_6.box.xyz + vec3((params_6.box.w * float(params_6.info.z))));
    }
    vec4 _e18 = b_parts[1];
    return (params_6.box.xyz + _e18.yzw);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_buf13_res(int kind_8, Params params_7, vec3 p_34, vec3 way_3, float reach_3) {
    float thick_2 = 0.0;
    int i_12 = 0;
    int i_end28_ = int(params_7.limits.x);
    if (((i_end28_ == 0) || (reach_3 <= 0.0))) {
        return 1.0;
    }
    vec3 _e16 = top_of_buf12_res(kind_8, params_7);
    vec2 _e17 = through(p_34, way_3, params_7.box.xyz, _e16, reach_3);
    if ((_e17.y <= _e17.x)) {
        return 1.0;
    }
    float ds = ((_e17.y - _e17.x) / float(i_end28_));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e65 = i_12;
            i_12 = (_e65 + 1);
        }
        loop_init_5 = false;
        int _e31 = i_12;
        if ((_e31 < i_end28_)) {
        } else {
            break;
        }
        {
            int _e34 = i_12;
            vec3 q_7 = (p_34 + (way_3 * (_e17.x + ((float(_e34) + 0.5) * ds))));
            S1_Medium _e43 = medium_at_buf11_res(kind_8, params_7, q_7, 255u);
            float density_4 = _e43.optical.x;
            if ((density_4 > 0.0)) {
                float _e48 = thick_2;
                float _e54 = billows((q_7 - params_7.detail.xyz), params_7.limits.z);
                thick_2 = (_e48 + (((density_4 * _e54) * params_7.smoke.w) * ds));
            }
            float _e61 = thick_2;
            if ((_e61 > 12.0)) {
                break;
            }
        }
    }
    float _e67 = thick_2;
    return exp(-(_e67));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 occupied_buf14_res(bool many_1, bool mixed_11, vec3 eye_2, vec3 way_4, vec2 ray_2) {
    uint there_1 = 0u;
    uint hot_2 = 0u;
    int i_13 = 0;
    float pad_1 = 0.0;
    vec3 room_1 = vec3(0.0);
    int i_14 = 0;
    if (many_1) {
        float _e12 = b_parts[0].x;
        int i_end29_ = int(_e12);
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e49 = i_13;
                i_13 = (_e49 + 1);
            }
            loop_init_6 = false;
            int _e16 = i_13;
            if ((_e16 < i_end29_)) {
            } else {
                break;
            }
            {
                int _e18 = i_13;
                int at_12 = (2 + (3 * _e18));
                vec4 _e25 = b_parts[at_12];
                vec4 _e31 = b_parts[(at_12 + 1)];
                vec2 _e34 = through(eye_2, way_4, _e25.xyz, _e31.xyz, ray_2.y);
                uint _e35 = sixteenths(_e34, ray_2);
                uint _e36 = there_1;
                there_1 = (_e36 | _e35);
                float _e43 = b_parts[(at_12 + 2)].x;
                if ((_e43 > 0.0)) {
                    uint _e46 = hot_2;
                    hot_2 = (_e46 | _e35);
                }
            }
        }
        uint _e51 = there_1;
        uint _e52 = hot_2;
        return uvec2(_e51, _e52);
    }
    float _e59 = b_parts[1].x;
    if ((_e59 > 0.0)) {
        uint _e63 = flow_row(mixed_11);
        float _e68 = b_parts[(_e63 + 1u)].x;
        uint _e70 = flow_row(mixed_11);
        float _e73 = b_parts[_e70].w;
        pad_1 = (_e68 * _e73);
    }
    float _e75 = pad_1;
    float _e76 = pad_1;
    room_1 = vec3(_e75, 0.0, _e76);
    if (mixed_11) {
        vec4 gas_var = b_parts[2];
        vec4 weights_1 = b_parts[3];
        float _e89 = b_parts[6].x;
        if ((_e89 > 0.0)) {
            vec3 _e92 = room_1;
            float _e96 = b_parts[6].y;
            room_1 = (_e92 + vec3(_e96));
        }
        if (((weights_1.y > 0.0) || (weights_1.z > 0.0))) {
            vec2 _e114 = through(eye_2, way_4, gas_var.xyz, (gas_var.xyz + vec3((gas_var.w * weights_1.x))), ray_2.y);
            uint _e115 = sixteenths(_e114, ray_2);
            uint _e116 = there_1;
            there_1 = (_e116 | _e115);
            if ((weights_1.z > 0.0)) {
                uint _e121 = hot_2;
                hot_2 = (_e121 | _e115);
            }
        }
    }
    float _e126 = b_parts[0].x;
    int i_end30_ = int(_e126);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e209 = i_14;
            i_14 = (_e209 + 1);
        }
        loop_init_7 = false;
        int _e130 = i_14;
        if ((_e130 < i_end30_)) {
        } else {
            break;
        }
        {
            uint _e132 = part_row(mixed_11);
            int _e133 = i_14;
            uint at_13 = (_e132 + (uint(_e133) * 8u));
            vec4 matter_1 = b_parts[(at_13 + 2u)];
            vec4 light_6 = b_parts[(at_13 + 3u)];
            bool glows = (((matter_1.z > 0.0) && (matter_1.w > 0.0)) || (max(max(light_6.x, light_6.y), light_6.z) > 0.0));
            if ((!(glows) && (matter_1.x <= 0.0))) {
                continue;
            }
            vec4 _e172 = b_parts[(at_13 + 1u)];
            float _e179 = b_parts[(at_13 + 7u)].y;
            float _e185 = b_parts[(at_13 + 7u)].z;
            vec3 _e189 = room_1;
            vec3 extent = ((_e172.xyz * vec3(_e179, 1.0, _e185)) + _e189);
            vec4 _e193 = b_parts[at_13];
            vec4 _e198 = b_parts[at_13];
            vec2 _e202 = through(eye_2, way_4, (_e193.xyz - extent), (_e198.xyz + extent), ray_2.y);
            uint _e203 = sixteenths(_e202, ray_2);
            uint _e204 = there_1;
            there_1 = (_e204 | _e203);
            if (glows) {
                uint _e206 = hot_2;
                hot_2 = (_e206 | _e203);
            }
        }
    }
    uint _e211 = there_1;
    uint _e212 = hot_2;
    return uvec2(_e211, _e212);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_on_buf15_res(int kind_9, Params params_8, vec3 p_35) {
    vec3 axis_1 = vec3(1.0, 0.0, 0.0);
    float thick_3 = 0.0;
    int i_15 = 0;
    float sum_1 = 0.0;
    int k_7 = 0;
    vec3 off_1 = vec3(0.0);
    vec3 way_9 = params_8.sun.xyz;
    vec3 _e7 = top_of_buf12_res(kind_9, params_8);
    vec2 _e10 = through(p_35, way_9, params_8.box.xyz, _e7, params_8.controls.z);
    if ((_e10.y <= _e10.x)) {
        return 1.0;
    }
    float long_ = (_e10.y - _e10.x);
    int i_end31_ = int(clamp(ceil((long_ / params_8.box.w)), 1.0, (params_8.limits.x * 16.0)));
    float ds_1 = (long_ / float(i_end31_));
    if ((abs(way_9.y) < 0.9)) {
        axis_1 = vec3(0.0, 1.0, 0.0);
    }
    vec3 _e44 = axis_1;
    vec3 side_1 = normalize(cross(way_9, _e44));
    vec3 up = cross(side_1, way_9);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e126 = i_15;
            i_15 = (_e126 + 1);
        }
        loop_init_8 = false;
        int _e52 = i_15;
        if ((_e52 < i_end31_)) {
        } else {
            break;
        }
        {
            int _e55 = i_15;
            float t_6 = (_e10.x + ((float(_e55) + 0.5) * ds_1));
            float radius = ((params_8.box.w * 0.35) + (t_6 * 0.045));
            vec3 q_8 = (p_35 + (way_9 * t_6));
            sum_1 = 0.0;
            k_7 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e100 = k_7;
                    k_7 = (_e100 + 1);
                }
                loop_init_9 = false;
                int _e75 = k_7;
                if ((_e75 < 4)) {
                } else {
                    break;
                }
                {
                    off_1 = side_1;
                    int _e78 = k_7;
                    if ((_e78 >= 2)) {
                        off_1 = up;
                    }
                    float _e81 = sum_1;
                    vec3 _e82 = off_1;
                    int _e83 = k_7;
                    S1_Medium _e95 = medium_at_buf11_res(kind_9, params_8, (q_8 + (_e82 * (radius * float((1 - (2 * (_e83 - 2 * (_e83 / 2)))))))), 255u);
                    sum_1 = (_e81 + _e95.optical.x);
                }
            }
            float _e102 = sum_1;
            float density_5 = (0.25 * _e102);
            if ((density_5 > 0.0)) {
                float _e107 = thick_3;
                float _e119 = billows((q_8 - params_8.detail.xyz), (params_8.limits.z * 0.25));
                thick_3 = (_e107 + (((density_5 * params_8.smoke.w) * ds_1) * _e119));
            }
            float _e122 = thick_3;
            if ((_e122 > 10.0)) {
                break;
            }
        }
    }
    float _e128 = thick_3;
    return exp(-(_e128));
}

)"),
NEMI_COMPUTE_GLSL((R"(vec4 seen_buf16_res(int kind_10, Params params_9, uvec2 id_5, vec4 behind_1, float depth_1) {
    vec2 place_5 = vec2(0.0);
    float reach_4 = 0.0;
    vec4 back_1 = vec4(0.0);
    uint wanted_9 = 255u;
    float step_1 = 0.0;
    float through_2 = 1.0;
    vec3 light_1 = vec3(0.0);
    bool adaptive_1 = false;
    uvec2 rays_2 = uvec2(0u);
    uint runs_1 = 0u;
    uint total_1 = 0u;
    uint last_1 = 0u;
    int k_8 = 0;
    uint before_1 = 0u;
    uint spent_3 = 0u;
    uint bin_1 = 0u;
    uint left_1 = 0u;
    uint run_steps_1 = 0u;
    float run_from_1 = 0.0;
    float run_ds_1 = 0.0;
    int i_16 = 0;
    float t_1 = 0.0;
    float dt_1 = 0.0;
    float run_to_1 = 0.0;
    vec3 glow_3 = vec3(0.0);
    float bright_1 = 0.0;
    float integral_1 = 0.0;
    vec3 incident_1 = vec3(0.0);
    int l_1 = 0;
    vec3 to_1 = vec3(0.0);
    float far_3 = 0.0;
    vec3 color_1 = vec3(0.0);
    float strength_2 = 0.0;
    float fades_1 = 0.0;
    if (!(((depth_1 >= 0.0) && (depth_1 <= 1.0)))) {
        return behind_1;
    }
    place_5 = ((vec2(vec2(id_5)) + vec2(0.5)) / vec2(vec2(params_9.info.xy)));
    if ((params_9.camera.x > 0.5)) {
        float _e28 = place_5.y;
        place_5.y = (1.0 - _e28);
    }
    vec2 _e31 = place_5;
    vec2 clip = ((_e31 * 2.0) - vec2(1.0));
    vec4 near_var = (params_9.inverse_ * vec4(clip, (1.0 - params_9.camera.y), 1.0));
    vec4 far_8 = (params_9.inverse_ * vec4(clip, (((min(depth_1, 0.99999) * params_9.camera.y) + 1.0) - params_9.camera.y), 1.0));
    if (((abs(near_var.w) < 1e-8) || (abs(far_8.w) < 1e-8))) {
        return behind_1;
    }
    vec3 eye_5 = (near_var.xyz / vec3(near_var.w));
    vec3 end = (far_8.xyz / vec3(far_8.w));
    reach_4 = length((end - eye_5));
    float _e79 = reach_4;
    if (!((_e79 > 1e-6))) {
        return behind_1;
    }
    float _e84 = reach_4;
    vec3 way_10 = ((end - eye_5) / vec3(_e84));
    bool on_scene = (depth_1 < 0.99999);
    if (on_scene) {
        float _e89 = reach_4;
        reach_4 = min(_e89, params_9.camera.z);
    } else {
        reach_4 = params_9.camera.z;
    }
    back_1 = behind_1;
    if (((on_scene && (params_9.sun.w > 0.0)) && (params_9.limits.x > 0.0))) {
        float direct = (params_9.sun.w / ((1.0 + params_9.controls.y) + params_9.sun.w));
        float _e117 = shadow_on_buf15_res(kind_10, params_9, end);
        back_1 = vec4((behind_1.xyz * (1.0 - (direct * (1.0 - _e117)))), behind_1.w);
    }
    if ((kind_10 == 2)) {
        float _e133 = b_parts[0].w;
        uint first_21 = uint(_e133);
        if ((first_21 != 0u)) {
            vec2 _e137 = place_5;
            uvec2 tile = uvec2(uvec2(clamp(floor((_e137 * 16.0)), vec2(0.0), vec2(15.0))));
            uint n_18 = (tile.x + (16u * tile.y));
            float _e162 = b_parts[(first_21 + (n_18 / 4u))][int((n_18 - 4u * (n_18 / 4u)))];
            wanted_9 = uint(_e162);
        }
        uint _e164 = wanted_9;
        if ((_e164 == 0u)) {
            vec4 _e167 = back_1;
            return _e167;
        }
    }
    vec3 _e170 = top_of_buf12_res(kind_10, params_9);
    float _e171 = reach_4;
    vec2 _e172 = through(eye_5, way_10, params_9.box.xyz, _e170, _e171);
    if ((_e172.y <= _e172.x)) {
        vec4 _e176 = back_1;
        return _e176;
    }
    step_1 = (params_9.box.w * 0.5);
    if ((kind_10 != 0)) {
        step_1 = max(1e-6, (params_9.detail.w * 0.5));
    }
    float _e193 = step_1;
    uint steps = uint(clamp(ceil(((_e172.y - _e172.x) / _e193)), 1.0, float(params_9.info.w)));
    float ds_2 = ((_e172.y - _e172.x) / float(steps));
    float _e213 = hash(vec3(float(id_5.x), float(id_5.y), 0.0));
    float jitter = ((_e213 - 0.5) * 0.7);
    uint hot_6 = uint(clamp(params_9.controls.x, 1.0, 8.0));
    adaptive_1 = ((kind_10 != 0) && (params_9.controls.x >= 1.0));
    bool _e244 = adaptive_1;
    if (_e244) {
        uvec2 _e249 = occupied_buf14_res((kind_10 == 2), (kind_10 == 3), eye_5, way_10, _e172);
        rays_2 = _e249;
        uint _e251 = rays_2.x;
        if ((_e251 == 0u)) {
            vec4 _e254 = back_1;
            return _e254;
        }
        bool loop_init_10 = true;
        while(true) {
            if (!loop_init_10) {
                int _e277 = k_8;
                k_8 = (_e277 + 1);
            }
            loop_init_10 = false;
            int _e260 = k_8;
            if ((_e260 < 16)) {
            } else {
                break;
            }
            {
                uvec2 _e262 = rays_2;
                int _e263 = k_8;
                uint _e265 = share(_e262, uint(_e263), hot_6);
                uint _e266 = total_1;
                total_1 = (_e266 + _e265);
                uint _e270 = last_1;
                if (((_e265 > 0u) && (_e265 != _e270))) {
                    uint _e273 = runs_1;
                    runs_1 = (_e273 + 1u);
                }
                last_1 = _e265;
            }
        }
        uint _e279 = runs_1;
        uint _e282 = runs_1;
        adaptive_1 = ((_e279 > 0u) && (_e282 <= steps));
    }
    run_from_1 = _e172.x;
    run_ds_1 = ds_2;
    int i_end34_ = int(steps);
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e674 = i_16;
            i_16 = (_e674 + 1);
        }
        loop_init_11 = false;
        int _e301 = i_16;
        if ((_e301 < i_end34_)) {
        } else {
            break;
        }
        {
            float _e303 = through_2;
            if ((_e303 <= 0.0001)) {
                break;
            }
            int _e307 = i_16;
            t_1 = (_e172.x + (((float(_e307) + 0.5) + jitter) * ds_2));
            dt_1 = ds_2;
            bool _e316 = adaptive_1;
            if (_e316) {
                uint _e317 = left_1;
                if ((_e317 == 0u)) {
                    while(true) {
                        uint _e320 = bin_1;
                        if ((_e320 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e323 = rays_2;
                            uint _e324 = bin_1;
                            uint _e325 = share(_e323, _e324, hot_6);
                            if ((_e325 != 0u)) {
                                break;
                            }
                            uint _e328 = bin_1;
                            bin_1 = (_e328 + 1u);
                        }
                    }
                    uint _e331 = bin_1;
                    if ((_e331 >= 16u)) {
                        break;
                    }
                    uint from_5 = bin_1;
                    uvec2 _e335 = rays_2;
                    uint _e336 = bin_1;
                    uint _e337 = share(_e335, _e336, hot_6);
                    uint _e338 = bin_1;
                    bin_1 = (_e338 + 1u);
                    while(true) {
                        uint _e341 = bin_1;
                        if ((_e341 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e344 = rays_2;
                            uint _e345 = bin_1;
                            uint _e346 = share(_e344, _e345, hot_6);
                            if ((_e346 != _e337)) {
                                break;
                            }
                            uint _e348 = bin_1;
                            bin_1 = (_e348 + 1u);
                        }
                    }
                    uint _e351 = before_1;
                    uint _e352 = bin_1;
                    before_1 = (_e351 + ((_e352 - from_5) * _e337));
                    uint _e356 = runs_1;
                    uint _e358 = before_1;
                    uint _e360 = total_1;
                    uint so_far = (((steps - _e356) * _e358) / _e360);
                    uint _e364 = spent_3;
                    run_steps_1 = ((1u + so_far) - _e364);
                    spent_3 = so_far;
                    uint _e366 = run_steps_1;
                    left_1 = _e366;
                    float sixteenth = ((_e172.y - _e172.x) / 16.0);
                    run_from_1 = (_e172.x + (sixteenth * float(from_5)));
                    run_to_1 = _e172.y;
                    uint _e378 = bin_1;
                    if ((_e378 != 16u)) {
                        uint _e382 = bin_1;
                        run_to_1 = (_e172.x + (sixteenth * float(_e382)));
                    }
                    float _e386 = run_to_1;
                    float _e387 = run_from_1;
                    uint _e389 = run_steps_1;
                    run_ds_1 = ((_e386 - _e387) / float(_e389));
                }
                float _e392 = run_from_1;
                uint _e393 = run_steps_1;
                uint _e394 = left_1;
                float _e400 = run_ds_1;
                t_1 = (_e392 + (((float((_e393 - _e394)) + 0.5) + jitter) * _e400));
                float _e403 = run_ds_1;
                dt_1 = _e403;
                uint _e404 = left_1;
                left_1 = (_e404 - 1u);
            }
            float _e407 = t_1;
            vec3 p_61 = (eye_5 + (way_10 * _e407));
            uint _e410 = wanted_9;
            S1_Medium _e411 = medium_at_buf11_res(kind_10, params_9, p_61, _e410);
            float density_6 = _e411.optical.x;
            float _e424 = billows((p_61 - params_9.detail.xyz), params_9.limits.z);
            float sigma = ((max(0.0, density_6) * params_9.smoke.w) * _e424);
            glow_3 = _e411.optical.yzw;
            if ((kind_10 == 0)) {
                float _e441 = flicker(p_61);
                float heat_4 = ((max(0.0, (_e411.optical.y - params_9.controls.x)) * params_9.fire.w) * _e441);
                if (((sigma <= 0.0) && (heat_4 <= 0.0))) {
                    continue;
                }
                glow_3 = (params_9.fire.xyz * heat_4);
            } else {
                float _e454 = glow_3.x;
                float _e456 = glow_3.y;
                float _e459 = glow_3.z;
                if (((sigma <= 0.0) && (max(max(_e454, _e456), _e459) <= 0.0))) {
                    continue;
                }
            }
            float _e465 = dt_1;
            float kept = exp((-(sigma) * _e465));
            float taken = (1.0 - kept);
            bright_1 = 0.0;
            if ((density_6 > 0.0)) {
                bright_1 = clamp((_e411.scatter / density_6), 0.0, 1.0);
            }
            float _e479 = dt_1;
            integral_1 = _e479;
            if ((sigma > 1e-5)) {
                integral_1 = (taken / sigma);
            }
            incident_1 = vec3(params_9.controls.y);
            if ((sigma > 0.0)) {
                int l_end35_ = (int(params_9.limits.y) + 1);
                l_1 = 0;
                bool loop_init_12 = true;
                while(true) {
                    if (!loop_init_12) {
                        int _e606 = l_1;
                        l_1 = (_e606 + 1);
                    }
                    loop_init_12 = false;
                    int _e497 = l_1;
                    if ((_e497 < l_end35_)) {
                    } else {
                        break;
                    }
                    {
                        to_1 = params_9.sun.xyz;
                        far_3 = params_9.controls.z;
                        color_1 = params_9.sun_color.xyz;
                        strength_2 = params_9.sun.w;
                        int _e511 = l_1;
                        if ((_e511 == 0)) {
                            if ((params_9.sun.w <= 0.0)) {
                                continue;
                            }
                        } else {
                            int _e522 = l_1;
                            vec4 _e525 = pick(params_9.light0_, params_9.light1_, params_9.light2_, params_9.light3_, (_e522 - 1));
                            vec3 away_4 = (_e525.xyz - p_61);
)"
R"(                            far_3 = length(away_4);
                            float _e529 = far_3;
                            float _e532 = far_3;
                            if (((_e529 <= 1e-5) || (_e532 >= _e525.w))) {
                                continue;
                            }
                            float _e536 = far_3;
                            to_1 = (away_4 / vec3(_e536));
                            float _e539 = far_3;
                            fades_1 = (1.0 - (_e539 / _e525.w));
                            float _e545 = fades_1;
                            float _e546 = fades_1;
                            float _e548 = far_3;
                            float _e549 = far_3;
                            fades_1 = ((_e545 * _e546) / (1.0 + (_e548 * _e549)));
                            int _e558 = l_1;
                            vec4 _e561 = pick(params_9.color0_, params_9.color1_, params_9.color2_, params_9.color3_, (_e558 - 1));
                            color_1 = _e561.xyz;
                            float _e564 = fades_1;
                            strength_2 = (_e561.w * _e564);
                        }
                        vec3 _e566 = to_1;
                        float _e567 = far_3;
                        float _e568 = shadow_buf13_res(kind_10, params_9, p_61, _e566, _e567);
                        float clear = clamp(_e568, 0.0, 1.0);
                        vec3 _e572 = to_1;
                        float cosine_36_ = dot(way_10, _e572);
                        float g_37_ = params_9.controls.w;
                        float v_38_ = max(0.001, ((1.0 + (g_37_ * g_37_)) - ((2.0 * g_37_) * cosine_36_)));
                        vec3 _e585 = incident_1;
                        vec3 _e586 = color_1;
                        float _e587 = strength_2;
                        incident_1 = (_e585 + (_e586 * ((_e587 * ((1.0 - (g_37_ * g_37_)) / ((12.566371 * v_38_) * sqrt(v_38_)))) * mix(clear, sqrt(sqrt(clear)), params_9.camera.w))));
                    }
                }
            }
            uint bytes = uint((params_9.sun_color.w + 0.5));
            vec3 tint = (vec3(float((bytes & 255u)), float(((bytes >> 8u) & 255u)), float(((bytes >> 16u) & 255u))) * 0.003921569);
            float _e632 = hash(floor((p_61 * 8.0)));
            float _e647 = dt_1;
            float ember = ((((max(0.0, (_e632 - 0.999)) * 1000.0) * params_9.limits.w) * min(1.0, max(0.0, density_6))) * _e647);
            vec3 _e649 = light_1;
            float _e650 = through_2;
            vec3 _e653 = incident_1;
            float _e655 = bright_1;
            vec3 _e658 = glow_3;
            float _e659 = integral_1;
            light_1 = (_e649 + (_e650 * ((((params_9.smoke.xyz * _e653) * (taken * _e655)) + (_e658 * _e659)) + ((vec3(8.0, 1.4, 0.15) * tint) * ember))));
            float _e671 = through_2;
            through_2 = (_e671 * kept);
        }
    }
    vec4 _e676 = back_1;
    float _e678 = through_2;
    vec3 _e680 = light_1;
    float _e688 = back_1.w;
    return vec4(clamp(((_e676.xyz * _e678) + _e680), vec3(0.0), vec3(65504.0)), _e688);
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params_20 = b_params;
    if (((id_1.x >= params_20.info.x) || (id_1.y >= params_20.info.y))) {
        return;
    }
    ivec2 at_14 = ivec2(ivec2(id_1.xy));
    vec4 _e20 = texelFetch(t_scene, at_14, 0);
    vec4 _e23 = texelFetch(t_depth, at_14, 0);
    vec4 _e25 = seen_buf16_res(1, params_20, id_1.xy, _e20, _e23.x);
    imageStore(t_target_, at_14, _e25);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 row_between_buf0_res_res(vec3 p_36, vec4 box_2, int n_12, int row_4) {
    vec3 q_2 = vec3(0.0);
    q_2 = ((p_36 - box_2.xyz) / vec3(box_2.w));
    float _e11 = q_2.x;
    float _e15 = q_2.y;
    float _e20 = q_2.z;
    float _e25 = q_2.x;
    float _e30 = q_2.y;
    float _e35 = q_2.z;
    if (((((((_e11 < 0.0) || (_e15 < 0.0)) || (_e20 < 0.0)) || (_e25 >= float(n_12))) || (_e30 >= float(n_12))) || (_e35 >= float(n_12)))) {
        return vec3(0.0);
    }
    vec3 _e41 = q_2;
    q_2 = clamp((_e41 - vec3(0.5)), vec3(0.0), vec3(float((n_12 - 1))));
    vec3 _e52 = q_2;
    ivec3 p_39_ = min(ivec3(ivec3(_e52)), ivec3((n_12 - 2)));
    vec3 _e59 = q_2;
    vec3 f_2 = (_e59 - vec3(vec3(p_39_)));
    int at_8 = ((2 * ((((p_39_.z * n_12) + p_39_.y) * n_12) + p_39_.x)) + row_4);
    int y_3 = (2 * n_12);
    int z_2 = ((2 * n_12) * n_12);
    vec4 _e80 = b_parts[at_8];
    vec4 _e86 = b_parts[(at_8 + 2)];
    vec4 _e93 = b_parts[(at_8 + y_3)];
    vec4 _e100 = b_parts[((at_8 + y_3) + 2)];
    vec3 low_1 = mix(mix(_e80.xyz, _e86.xyz, f_2.x), mix(_e93.xyz, _e100.xyz, f_2.x), f_2.y);
    vec4 _e109 = b_parts[(at_8 + z_2)];
    vec4 _e116 = b_parts[((at_8 + z_2) + 2)];
    vec4 _e124 = b_parts[((at_8 + z_2) + y_3)];
    vec4 _e132 = b_parts[(((at_8 + z_2) + y_3) + 2)];
    vec3 high_1 = mix(mix(_e109.xyz, _e116.xyz, f_2.x), mix(_e124.xyz, _e132.xyz, f_2.x), f_2.y);
    return mix(low_1, high_1, f_2.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium matter_of_buf1_res_res(uint at_4, S1_Piece one_2, float burns_4, float spent_4, vec4 reaction_3) {
    vec3 glow_4 = vec3(0.0);
    float density_2 = 0.0;
    float soot_2 = 0.0;
    vec4 matter = b_parts[(at_4 + 2u)];
    vec4 light_4 = b_parts[(at_4 + 3u)];
    float cooling = (1.0 - burns_4);
    glow_4 = light_4.xyz;
    if ((matter.z > 0.0)) {
        float _e26 = ease((one_2.h * 3.5));
        float root = (1.0 - (matter.y * (1.0 - _e26)));
        vec3 _e32 = glow_4;
        vec3 _e40 = heat_color((650.0 + ((matter.z - 650.0) * one_2.heat)));
        glow_4 = (_e32 + (_e40 * ((((matter.w * one_2.heat) * one_2.heat) * root) * (1.0 - (spent_4 * cooling)))));
    }
    bool hot_5 = ((matter.z > 0.0) && (matter.w > 0.0));
    bool dark = (((!(hot_5) && (light_4.x == 0.0)) && (light_4.y == 0.0)) && (light_4.z == 0.0));
    density_2 = matter.x;
    if (dark) {
        density_2 = (matter.x * (1.0 - (spent_4 * burns_4)));
    }
    if (hot_5) {
        soot_2 = ((reaction_3.z * spent_4) * cooling);
    }
    float _e85 = density_2;
    float _e86 = soot_2;
    float all_ = (_e85 + _e86);
    if (dark) {
        float _e88 = soot_2;
        float _e89 = density_2;
        soot_2 = (_e88 + _e89);
    }
    vec3 _e91 = glow_4;
    float _e96 = soot_2;
    return S1_Medium((vec4(all_, _e91) * one_2.weight), ((all_ - (reaction_3.w * _e96)) * one_2.weight));
}

)"),
NEMI_COMPUTE_GLSL(R"(float mask_weight_buf2_res_res(vec3 p_37, uint wanted_10, uint count_4, uint first_10) {
    float weight_4 = 1.0;
    int i_17 = 0;
    float far_4 = 0.0;
    float coverage_4 = 0.0;
    int i_end41_ = int(count_4);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e90 = i_17;
            i_17 = (_e90 + 1);
        }
        loop_init_2 = false;
        int _e9 = i_17;
        if ((_e9 < i_end41_)) {
        } else {
            break;
        }
        {
            int _e11 = i_17;
            uint bits = (wanted_10 >> uint(uint(_e11)));
            if ((bits == 0u)) {
                break;
            }
            if (((bits & 1u) == 0u)) {
                continue;
            }
            int _e21 = i_17;
            uint at_9 = (first_10 + (uint(_e21) * 3u));
            vec4 place_12 = b_masks[at_9];
            vec4 size = b_masks[(at_9 + 1u)];
            vec4 how = b_masks[(at_9 + 2u)];
            vec3 n_16 = ((p_37 - place_12.xyz) / size.xyz);
            far_4 = length(n_16);
            if ((place_12.w > 0.5)) {
                far_4 = max(max(abs(n_16.x), abs(n_16.y)), abs(n_16.z));
            }
            coverage_4 = 0.0;
            if ((size.w > 0.0)) {
                float _e61 = far_4;
                float _e66 = ease(((1.0 - _e61) / size.w));
                coverage_4 = _e66;
            } else {
                float _e67 = far_4;
                if ((_e67 < 1.0)) {
                    coverage_4 = 1.0;
                }
            }
            if ((how.y > 0.5)) {
                float _e74 = coverage_4;
                coverage_4 = (1.0 - _e74);
            }
            float _e77 = weight_4;
            float _e79 = coverage_4;
            weight_4 = (_e77 * (1.0 - (how.x * (1.0 - _e79))));
            float _e86 = weight_4;
            if ((_e86 <= 0.0)) {
                break;
            }
        }
    }
    float _e92 = weight_4;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Piece piece_buf3_res_res(uint at_5, vec3 p_38, vec3 unmoved_8, float detail_11, float whole_2, vec4 head_2, uint first_mask_8) {
    float active_2 = 1.0;
    vec3 n_13 = vec3(0.0);
    float weight_5 = 0.0;
    float grain_2 = 0.0;
    S1_Piece none = S1_Piece(0.0, 0.0, 0.0);
    vec4 center = b_parts[at_5];
    vec4 size_1 = b_parts[(at_5 + 1u)];
    vec4 flags = b_parts[(at_5 + 7u)];
    uint part_bits = uint(flags.x);
    uint least = (part_bits >> 16u);
    if ((least != 0u)) {
        float _e35 = fade(detail_11, (float(least) - 1.0));
        active_2 = _e35;
    }
    float _e36 = active_2;
    if ((_e36 <= 0.0)) {
        return none;
    }
    n_13 = ((p_38 - center.xyz) / size_1.xyz);
    float _e45 = n_13.y;
    float _e50 = n_13.x;
    float _e56 = n_13.z;
    if ((((abs(_e45) >= 1.0) || (abs(_e50) >= flags.y)) || (abs(_e56) >= flags.z))) {
        return none;
    }
    vec4 light_5 = b_parts[(at_5 + 3u)];
    vec4 form = b_parts[(at_5 + 4u)];
    vec4 more = b_parts[(at_5 + 6u)];
    float time_6 = head_2.w;
    float seed_4 = more.w;
    float _e79 = n_13.y;
    float h_5 = (0.5 * (_e79 + 1.0));
    vec4 _e92 = b_parts[(at_5 + 5u)];
    S1_Shape shape_7 = S1_Shape(time_6, seed_4, form.x, form.y, form.z, more.x, detail_11, _e92);
    if (((center.w > 0.5) && (center.w <= 1.5))) {
        vec3 _e101 = n_13;
        vec3 _e102 = swayed(shape_7, _e101);
        n_13 = _e102;
    }
    vec3 _e104 = n_13;
    float _e105 = support(center.w, shape_7, _e104);
    if ((_e105 <= 0.0)) {
        return none;
    }
    float _e113 = active_2;
    weight_5 = (((pow(_e105, form.w) * size_1.w) * whole_2) * _e113);
    if (((more.y > 0.0) && (detail_11 > 0.0))) {
        vec3 _e122 = n_13;
        vec3 np = ((_e122 * more.z) + vec3(seed_4, ((seed_4 * 0.73) - (time_6 * 2.7)), (seed_4 * 0.31)));
        float _e134 = noise(np);
        grain_2 = _e134;
        if ((detail_11 > 1.0)) {
            float _e138 = grain_2;
            float _e141 = noise((np * 2.1));
            float _e143 = fade(detail_11, 1.0);
            grain_2 = mix(_e138, _e141, (0.3 * _e143));
        }
        if ((detail_11 > 2.0)) {
            float _e149 = grain_2;
            float _e152 = noise((np * 4.3));
            float _e154 = fade(detail_11, 2.0);
            grain_2 = mix(_e149, _e152, (0.15 * _e154));
        }
        float _e158 = weight_5;
        float _e160 = fade(detail_11, 0.0);
        float _e166 = grain_2;
        weight_5 = (_e158 * max(0.0, (1.0 - (((_e160 * more.y) * (1.0 - _e105)) * clamp(((0.55 - _e166) * 2.0), 0.0, 1.0)))));
    }
    float _e180 = weight_5;
    float _e185 = mask_weight_buf2_res_res(unmoved_8, (part_bits & 65535u), uint(head_2.y), first_mask_8);
    weight_5 = (_e180 * _e185);
    float _e187 = weight_5;
    float _e195 = ease(_e105);
    return S1_Piece(_e187, (max(0.0, (1.0 - (light_5.w * h_5))) * (1.0 - (flags.w * (1.0 - _e195)))), h_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 near_buf4_res_res(vec3 p_39, uint count_5, uint first_11, bool mixed_12) {
    uint _e4 = part_row(mixed_12);
    uint at_10 = ((first_11 + _e4) + (count_5 * 8u));
    vec4 _e11 = b_parts[at_10];
    vec4 _e18 = b_parts[(at_10 + 1u)];
    vec3 q_6 = ((p_39 - _e11.xyz) / _e18.xyz);
    if (!(((((((q_6.x >= 0.0) && (q_6.x <= 1.0)) && (q_6.y >= 0.0)) && (q_6.y <= 1.0)) && (q_6.z >= 0.0)) && (q_6.z <= 1.0)))) {
        return uvec2(4294967295u);
    }
    uvec3 cell = uvec3(uvec3(clamp(floor((q_6 * 4.0)), vec3(0.0), vec3(3.0))));
    vec4 _e71 = b_parts[((((at_10 + 2u) + cell.x) + (4u * cell.y)) + (16u * cell.z))];
    uvec4 bits_1 = uvec4(uvec4(_e71));
    return uvec2((bits_1.x | (bits_1.y << 16u)), (bits_1.z | (bits_1.w << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Air air_buf5_res_res(uint row_5, vec3 place_6, float time_4, float detail_12) {
    vec3 p_40 = vec3(0.0);
    float burns_5 = 1.0;
    vec4 frame = b_parts[row_5];
    vec4 flow_3 = b_parts[(row_5 + 1u)];
    vec4 reaction_5 = b_parts[(row_5 + 2u)];
    p_40 = place_6;
    if (((flow_3.x > 0.0) || (flow_3.w > 0.0))) {
        vec3 _e27 = p_40;
        vec3 _e33 = carried(((_e27 - frame.xyz) / vec3(frame.w)), time_4, flow_3, detail_12);
        if (((flow_3.x > 0.0) && (detail_12 > 0.0))) {
            p_40 = (frame.xyz + (_e33 * frame.w));
        }
        float _e44 = burning(_e33, time_4, flow_3, reaction_5, detail_12);
        burns_5 = _e44;
    }
    vec3 _e45 = p_40;
    float _e46 = burns_5;
    return S1_Air(_e45, _e46);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium at_detail_buf6_res_res(vec3 place_7, vec3 unmoved_9, float detail_13, uint first_12, uint first_mask_9, bool mixed_13) {
    uvec2 wanted_11 = uvec2(0u);
    vec4 optical_2 = vec4(0.0);
    float scatter_2 = 0.0;
    uint next_2 = 0u;
    uint i_18 = 0u;
    vec4 head_4 = b_parts[first_12];
    uint count_8 = uint(head_4.x);
    uint bits_2 = uint(head_4.z);
    float _e17 = mask_weight_buf2_res_res(unmoved_9, (bits_2 & 65535u), uint(head_4.y), first_mask_9);
    if (((_e17 <= 0.0) || (count_8 == 0u))) {
        S1_Medium _e23 = nothing();
        return _e23;
    }
    uint _e24 = flow_row(mixed_13);
    S1_Air _e27 = air_buf5_res_res((first_12 + _e24), place_7, head_4.w, detail_13);
    uint _e29 = flow_row(mixed_13);
    float spent_8 = b_parts[((first_12 + _e29) + 1u)].w;
    uint _e37 = flow_row(mixed_13);
    vec4 reaction_6 = b_parts[((first_12 + _e37) + 2u)];
    bool indexed = ((bits_2 & 131072u) != 0u);
    if (indexed) {
        uvec2 _e51 = near_buf4_res_res(_e27.p, count_8, first_12, mixed_13);
        wanted_11 = _e51;
    }
    while(true) {
        uint _e59 = next_2;
        if ((_e59 < count_8)) {
        } else {
            break;
        }
        {
            uint _e61 = next_2;
            i_18 = _e61;
            if (indexed) {
                uint _e64 = wanted_11.x;
                if ((_e64 != 0u)) {
                    uint _e68 = wanted_11.x;
                    i_18 = min(uint(findLSB(_e68)), 32u);
                    uint _e72 = wanted_11.x;
                    uint _e74 = wanted_11.x;
                    wanted_11.x = (_e72 & (_e74 - 1u));
                } else {
                    uint _e79 = wanted_11.y;
                    if ((_e79 != 0u)) {
                        uint _e84 = wanted_11.y;
                        i_18 = (32u + min(uint(findLSB(_e84)), 32u));
                        uint _e89 = wanted_11.y;
                        uint _e91 = wanted_11.y;
                        wanted_11.y = (_e89 & (_e91 - 1u));
                    } else {
                        break;
                    }
                }
                uint _e95 = i_18;
                if ((_e95 >= count_8)) {
                    break;
                }
            }
            uint _e97 = i_18;
            next_2 = (_e97 + 1u);
            uint _e100 = part_row(mixed_13);
            uint _e102 = i_18;
            uint at_11 = ((first_12 + _e100) + (_e102 * 8u));
            S1_Piece _e107 = piece_buf3_res_res(at_11, _e27.p, unmoved_9, detail_13, _e17, head_4, first_mask_9);
            if ((_e107.weight <= 0.0)) {
                continue;
            }
            S1_Medium _e112 = matter_of_buf1_res_res(at_11, _e107, _e27.burns, spent_8, reaction_6);
            vec4 _e113 = optical_2;
            optical_2 = (_e113 + _e112.optical);
            float _e116 = scatter_2;
            scatter_2 = (_e116 + _e112.scatter);
        }
    }
    vec4 _e119 = optical_2;
    float _e120 = scatter_2;
    return S1_Medium(_e119, _e120);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_at_buf7_res_res(vec3 p_41, vec3 unmoved_10, float detail_14, bool single_2, uint first_13, uint first_mask_10, bool mixed_14) {
    float rest_2 = 0.0;
    float from_2 = 0.0;
    S1_Medium medium_4 = S1_Medium(vec4(0.0), 0.0);
    int k_9 = 0;
    float level_1 = clamp(detail_14, 0.0, 3.0);
    float lower = floor(level_1);
    rest_2 = (level_1 - lower);
    from_2 = lower;
    if (single_2) {
        from_2 = level_1;
        rest_2 = 0.0;
    }
    S1_Medium _e15 = nothing();
    medium_4 = _e15;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e49 = k_9;
            k_9 = (_e49 + 1);
        }
        loop_init_3 = false;
        int _e20 = k_9;
        if ((_e20 < 2)) {
        } else {
            break;
        }
        {
            int _e22 = k_9;
            float _e25 = rest_2;
            if (((_e22 == 1) && (_e25 <= 0.0))) {
                break;
            }
            float _e29 = from_2;
            int _e30 = k_9;
            S1_Medium _e33 = at_detail_buf6_res_res(p_41, unmoved_10, (_e29 + float(_e30)), first_13, first_mask_10, mixed_14);
            int _e34 = k_9;
            if ((_e34 == 0)) {
                medium_4 = _e33;
            } else {
                vec4 _e38 = medium_4.optical;
                float _e40 = rest_2;
                float _e43 = medium_4.scatter;
                float _e45 = rest_2;
                medium_4 = S1_Medium(mix(_e38, _e33.optical, _e40), mix(_e43, _e33.scatter, _e45));
            }
        }
    }
    S1_Medium _e51 = medium_4;
    return _e51;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_buf8_res_res(vec3 p_42, vec3 unmoved_11, uint first_14, uint first_mask_11, bool mixed_15) {
    float _e10 = b_parts[(first_14 + 1u)].x;
    float _e14 = b_parts[first_14].z;
    S1_Medium _e20 = effect_at_buf7_res_res(p_42, unmoved_11, _e10, ((uint(_e14) & 65536u) != 0u), first_14, first_mask_11, mixed_15);
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium both_buf9_res_res(vec3 p_43) {
    S1_Medium shapes_var_2 = S1_Medium(vec4(0.0), 0.0);
    vec3 away_2 = vec3(0.0);
    float heat_2 = 0.0;
    vec4 weights = b_parts[3];
    vec4 heat_of = b_parts[4];
    vec4 fire = b_parts[5];
    vec4 flow_4 = b_parts[6];
    int n_17 = int(weights.x);
    vec4 _e17 = b_parts[2];
    vec3 _e19 = row_between_buf0_res_res(p_43, _e17, n_17, 1);
    float gate_1 = mix(1.0, smoothstep(0.0, max(0.001, heat_of.w), max(0.0, (_e19.y - heat_of.z))), heat_of.y);
    S1_Medium _e33 = nothing();
    shapes_var_2 = _e33;
    float _e38 = b_parts[0].x;
    if ((((_e38 > 0.0) && (gate_1 > 0.0)) && ((weights.w > 0.0) || (heat_of.x > 0.0)))) {
        if (((flow_4.x > 0.0) && (flow_4.y > 0.0))) {
            vec4 _e64 = b_parts[2];
            vec3 _e66 = row_between_buf0_res_res(p_43, _e64, n_17, 0);
            away_2 = (_e66 * flow_4.x);
            vec3 _e69 = away_2;
            vec3 _e71 = away_2;
            away_2 = (_e69 * min(1.0, (flow_4.y / max(1e-6, length(_e71)))));
        }
        vec3 _e79 = away_2;
        S1_Medium _e84 = effect_buf8_res_res((p_43 - _e79), p_43, 0u, 0u, true);
        shapes_var_2 = _e84;
    }
    heat_2 = (max(0.0, (_e19.y - heat_of.z)) * fire.w);
    float _e93 = heat_2;
    if (((_e93 > 0.0) && (weights.z > 0.0))) {
        float _e100 = heat_2;
        float _e101 = flicker(p_43);
        heat_2 = (_e100 * _e101);
    } else {
        heat_2 = 0.0;
    }
    float smoke = (_e19.x * weights.y);
    float _e109 = shapes_var_2.optical.x;
    float _e115 = heat_2;
    vec4 _e120 = shapes_var_2.optical;
    float _e128 = shapes_var_2.scatter;
    return S1_Medium(vec4((smoke + ((_e109 * weights.w) * gate_1)), ((fire.xyz * (_e115 * weights.z)) + (_e120.yzw * (heat_of.x * gate_1)))), (smoke + ((_e128 * weights.w) * gate_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effects_buf10_res_res(vec3 p_44, uint wanted_12) {
    S1_Medium medium_5 = S1_Medium(vec4(0.0), 0.0);
    int i_19 = 0;
    S1_Medium _e2 = nothing();
    medium_5 = _e2;
    float _e7 = b_parts[0].x;
    int i_end43_ = int(_e7);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e76 = i_19;
            i_19 = (_e76 + 1);
        }
        loop_init_4 = false;
        int _e11 = i_19;
        if ((_e11 < i_end43_)) {
        } else {
            break;
        }
        {
            int _e14 = i_19;
            if (((wanted_12 & (1u << uint(uint(_e14)))) == 0u)) {
                continue;
            }
            int _e22 = i_19;
            vec4 low_2 = b_parts[(2 + (3 * _e22))];
            int _e30 = i_19;
            vec4 high_2 = b_parts[(3 + (3 * _e30))];
            if (((((((p_44.x < low_2.x) || (p_44.y < low_2.y)) || (p_44.z < low_2.z)) || (p_44.x > high_2.x)) || (p_44.y > high_2.y)) || (p_44.z > high_2.z))) {
                continue;
            }
            S1_Medium _e65 = effect_buf8_res_res(p_44, p_44, uint(low_2.w), uint(high_2.w), false);
            vec4 _e67 = medium_5.optical;
            float _e71 = medium_5.scatter;
            medium_5 = S1_Medium((_e67 + _e65.optical), (_e71 + _e65.scatter));
        }
    }
    S1_Medium _e78 = medium_5;
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium medium_at_buf11_res_res(int kind_11, Params params_10, vec3 p_45, uint wanted_13) {
    if ((kind_11 == 1)) {
        S1_Medium _e9 = effect_buf8_res_res(p_45, p_45, 0u, 0u, false);
        return _e9;
    }
    if ((kind_11 == 2)) {
        S1_Medium _e12 = effects_buf10_res_res(p_45, wanted_13);
        return _e12;
    }
    if ((kind_11 == 3)) {
        S1_Medium _e15 = both_buf9_res_res(p_45);
        return _e15;
    }
    vec3 _e21 = row_between_buf0_res_res(p_45, params_10.box, int(params_10.info.z), 1);
    return S1_Medium(vec4(_e21.xy, 0.0, 0.0), _e21.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 top_of_buf12_res_res(int kind_12, Params params_11) {
    if ((kind_12 == 0)) {
        return (params_11.box.xyz + vec3((params_11.box.w * float(params_11.info.z))));
    }
    vec4 _e18 = b_parts[1];
    return (params_11.box.xyz + _e18.yzw);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_buf13_res_res(int kind_13, Params params_12, vec3 p_46, vec3 way_5, float reach_5) {
    float thick_4 = 0.0;
    int i_20 = 0;
    int i_end44_ = int(params_12.limits.x);
    if (((i_end44_ == 0) || (reach_5 <= 0.0))) {
        return 1.0;
    }
    vec3 _e16 = top_of_buf12_res_res(kind_13, params_12);
    vec2 _e17 = through(p_46, way_5, params_12.box.xyz, _e16, reach_5);
    if ((_e17.y <= _e17.x)) {
        return 1.0;
    }
    float ds = ((_e17.y - _e17.x) / float(i_end44_));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e65 = i_20;
            i_20 = (_e65 + 1);
        }
        loop_init_5 = false;
        int _e31 = i_20;
        if ((_e31 < i_end44_)) {
        } else {
            break;
        }
        {
            int _e34 = i_20;
            vec3 q_7 = (p_46 + (way_5 * (_e17.x + ((float(_e34) + 0.5) * ds))));
            S1_Medium _e43 = medium_at_buf11_res_res(kind_13, params_12, q_7, 255u);
            float density_4 = _e43.optical.x;
            if ((density_4 > 0.0)) {
                float _e48 = thick_4;
                float _e54 = billows((q_7 - params_12.detail.xyz), params_12.limits.z);
                thick_4 = (_e48 + (((density_4 * _e54) * params_12.smoke.w) * ds));
            }
            float _e61 = thick_4;
            if ((_e61 > 12.0)) {
                break;
            }
        }
    }
    float _e67 = thick_4;
    return exp(-(_e67));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 occupied_buf14_res_res(bool many_2, bool mixed_16, vec3 eye_3, vec3 way_6, vec2 ray_3) {
    uint there_2 = 0u;
    uint hot_3 = 0u;
    int i_21 = 0;
    float pad_2 = 0.0;
    vec3 room_2 = vec3(0.0);
    int i_22 = 0;
    if (many_2) {
        float _e12 = b_parts[0].x;
        int i_end45_ = int(_e12);
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e49 = i_21;
                i_21 = (_e49 + 1);
            }
            loop_init_6 = false;
            int _e16 = i_21;
            if ((_e16 < i_end45_)) {
            } else {
                break;
            }
            {
                int _e18 = i_21;
                int at_12 = (2 + (3 * _e18));
                vec4 _e25 = b_parts[at_12];
                vec4 _e31 = b_parts[(at_12 + 1)];
                vec2 _e34 = through(eye_3, way_6, _e25.xyz, _e31.xyz, ray_3.y);
                uint _e35 = sixteenths(_e34, ray_3);
                uint _e36 = there_2;
                there_2 = (_e36 | _e35);
                float _e43 = b_parts[(at_12 + 2)].x;
                if ((_e43 > 0.0)) {
                    uint _e46 = hot_3;
                    hot_3 = (_e46 | _e35);
                }
            }
        }
        uint _e51 = there_2;
        uint _e52 = hot_3;
        return uvec2(_e51, _e52);
    }
    float _e59 = b_parts[1].x;
    if ((_e59 > 0.0)) {
        uint _e63 = flow_row(mixed_16);
        float _e68 = b_parts[(_e63 + 1u)].x;
        uint _e70 = flow_row(mixed_16);
        float _e73 = b_parts[_e70].w;
        pad_2 = (_e68 * _e73);
    }
    float _e75 = pad_2;
    float _e76 = pad_2;
    room_2 = vec3(_e75, 0.0, _e76);
    if (mixed_16) {
        vec4 gas_var = b_parts[2];
        vec4 weights_1 = b_parts[3];
        float _e89 = b_parts[6].x;
        if ((_e89 > 0.0)) {
            vec3 _e92 = room_2;
            float _e96 = b_parts[6].y;
            room_2 = (_e92 + vec3(_e96));
        }
        if (((weights_1.y > 0.0) || (weights_1.z > 0.0))) {
            vec2 _e114 = through(eye_3, way_6, gas_var.xyz, (gas_var.xyz + vec3((gas_var.w * weights_1.x))), ray_3.y);
            uint _e115 = sixteenths(_e114, ray_3);
            uint _e116 = there_2;
            there_2 = (_e116 | _e115);
            if ((weights_1.z > 0.0)) {
                uint _e121 = hot_3;
                hot_3 = (_e121 | _e115);
            }
        }
    }
    float _e126 = b_parts[0].x;
    int i_end46_ = int(_e126);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e209 = i_22;
            i_22 = (_e209 + 1);
        }
        loop_init_7 = false;
        int _e130 = i_22;
        if ((_e130 < i_end46_)) {
        } else {
            break;
        }
        {
            uint _e132 = part_row(mixed_16);
            int _e133 = i_22;
            uint at_13 = (_e132 + (uint(_e133) * 8u));
            vec4 matter_1 = b_parts[(at_13 + 2u)];
            vec4 light_6 = b_parts[(at_13 + 3u)];
            bool glows = (((matter_1.z > 0.0) && (matter_1.w > 0.0)) || (max(max(light_6.x, light_6.y), light_6.z) > 0.0));
            if ((!(glows) && (matter_1.x <= 0.0))) {
                continue;
            }
            vec4 _e172 = b_parts[(at_13 + 1u)];
            float _e179 = b_parts[(at_13 + 7u)].y;
            float _e185 = b_parts[(at_13 + 7u)].z;
            vec3 _e189 = room_2;
            vec3 extent = ((_e172.xyz * vec3(_e179, 1.0, _e185)) + _e189);
            vec4 _e193 = b_parts[at_13];
            vec4 _e198 = b_parts[at_13];
            vec2 _e202 = through(eye_3, way_6, (_e193.xyz - extent), (_e198.xyz + extent), ray_3.y);
            uint _e203 = sixteenths(_e202, ray_3);
            uint _e204 = there_2;
            there_2 = (_e204 | _e203);
            if (glows) {
                uint _e206 = hot_3;
                hot_3 = (_e206 | _e203);
            }
        }
    }
    uint _e211 = there_2;
    uint _e212 = hot_3;
    return uvec2(_e211, _e212);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_on_buf15_res_res(int kind_14, Params params_13, vec3 p_47) {
    vec3 axis_2 = vec3(1.0, 0.0, 0.0);
    float thick_5 = 0.0;
    int i_23 = 0;
    float sum_2 = 0.0;
    int k_10 = 0;
    vec3 off_2 = vec3(0.0);
    vec3 way_9 = params_13.sun.xyz;
    vec3 _e7 = top_of_buf12_res_res(kind_14, params_13);
    vec2 _e10 = through(p_47, way_9, params_13.box.xyz, _e7, params_13.controls.z);
    if ((_e10.y <= _e10.x)) {
        return 1.0;
    }
    float long_ = (_e10.y - _e10.x);
    int i_end47_ = int(clamp(ceil((long_ / params_13.box.w)), 1.0, (params_13.limits.x * 16.0)));
    float ds_1 = (long_ / float(i_end47_));
    if ((abs(way_9.y) < 0.9)) {
        axis_2 = vec3(0.0, 1.0, 0.0);
    }
    vec3 _e44 = axis_2;
    vec3 side_1 = normalize(cross(way_9, _e44));
    vec3 up = cross(side_1, way_9);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e126 = i_23;
            i_23 = (_e126 + 1);
        }
        loop_init_8 = false;
        int _e52 = i_23;
        if ((_e52 < i_end47_)) {
        } else {
            break;
        }
        {
            int _e55 = i_23;
            float t_6 = (_e10.x + ((float(_e55) + 0.5) * ds_1));
            float radius = ((params_13.box.w * 0.35) + (t_6 * 0.045));
            vec3 q_8 = (p_47 + (way_9 * t_6));
            sum_2 = 0.0;
            k_10 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e100 = k_10;
                    k_10 = (_e100 + 1);
                }
                loop_init_9 = false;
                int _e75 = k_10;
                if ((_e75 < 4)) {
                } else {
                    break;
                }
                {
                    off_2 = side_1;
                    int _e78 = k_10;
                    if ((_e78 >= 2)) {
                        off_2 = up;
                    }
                    float _e81 = sum_2;
                    vec3 _e82 = off_2;
                    int _e83 = k_10;
                    S1_Medium _e95 = medium_at_buf11_res_res(kind_14, params_13, (q_8 + (_e82 * (radius * float((1 - (2 * (_e83 - 2 * (_e83 / 2)))))))), 255u);
                    sum_2 = (_e81 + _e95.optical.x);
                }
            }
            float _e102 = sum_2;
            float density_5 = (0.25 * _e102);
            if ((density_5 > 0.0)) {
                float _e107 = thick_5;
                float _e119 = billows((q_8 - params_13.detail.xyz), (params_13.limits.z * 0.25));
                thick_5 = (_e107 + (((density_5 * params_13.smoke.w) * ds_1) * _e119));
            }
            float _e122 = thick_5;
            if ((_e122 > 10.0)) {
                break;
            }
        }
    }
    float _e128 = thick_5;
    return exp(-(_e128));
}

)"),
NEMI_COMPUTE_GLSL((R"(vec4 seen_buf16_res_res(int kind_15, Params params_14, uvec2 id_6, vec4 behind_2, float depth_2) {
    vec2 place_8 = vec2(0.0);
    float reach_6 = 0.0;
    vec4 back_2 = vec4(0.0);
    uint wanted_14 = 255u;
    float step_2 = 0.0;
    float through_3 = 1.0;
    vec3 light_2 = vec3(0.0);
    bool adaptive_2 = false;
    uvec2 rays_3 = uvec2(0u);
    uint runs_2 = 0u;
    uint total_2 = 0u;
    uint last_2 = 0u;
    int k_11 = 0;
    uint before_2 = 0u;
    uint spent_5 = 0u;
    uint bin_2 = 0u;
    uint left_2 = 0u;
    uint run_steps_2 = 0u;
    float run_from_2 = 0.0;
    float run_ds_2 = 0.0;
    int i_24 = 0;
    float t_2 = 0.0;
    float dt_2 = 0.0;
    float run_to_2 = 0.0;
    vec3 glow_5 = vec3(0.0);
    float bright_2 = 0.0;
    float integral_2 = 0.0;
    vec3 incident_2 = vec3(0.0);
    int l_2 = 0;
    vec3 to_2 = vec3(0.0);
    float far_5 = 0.0;
    vec3 color_2 = vec3(0.0);
    float strength_3 = 0.0;
    float fades_2 = 0.0;
    if (!(((depth_2 >= 0.0) && (depth_2 <= 1.0)))) {
        return behind_2;
    }
    place_8 = ((vec2(vec2(id_6)) + vec2(0.5)) / vec2(vec2(params_14.info.xy)));
    if ((params_14.camera.x > 0.5)) {
        float _e28 = place_8.y;
        place_8.y = (1.0 - _e28);
    }
    vec2 _e31 = place_8;
    vec2 clip = ((_e31 * 2.0) - vec2(1.0));
    vec4 near_var = (params_14.inverse_ * vec4(clip, (1.0 - params_14.camera.y), 1.0));
    vec4 far_8 = (params_14.inverse_ * vec4(clip, (((min(depth_2, 0.99999) * params_14.camera.y) + 1.0) - params_14.camera.y), 1.0));
    if (((abs(near_var.w) < 1e-8) || (abs(far_8.w) < 1e-8))) {
        return behind_2;
    }
    vec3 eye_5 = (near_var.xyz / vec3(near_var.w));
    vec3 end = (far_8.xyz / vec3(far_8.w));
    reach_6 = length((end - eye_5));
    float _e79 = reach_6;
    if (!((_e79 > 1e-6))) {
        return behind_2;
    }
    float _e84 = reach_6;
    vec3 way_10 = ((end - eye_5) / vec3(_e84));
    bool on_scene = (depth_2 < 0.99999);
    if (on_scene) {
        float _e89 = reach_6;
        reach_6 = min(_e89, params_14.camera.z);
    } else {
        reach_6 = params_14.camera.z;
    }
    back_2 = behind_2;
    if (((on_scene && (params_14.sun.w > 0.0)) && (params_14.limits.x > 0.0))) {
        float direct = (params_14.sun.w / ((1.0 + params_14.controls.y) + params_14.sun.w));
        float _e117 = shadow_on_buf15_res_res(kind_15, params_14, end);
        back_2 = vec4((behind_2.xyz * (1.0 - (direct * (1.0 - _e117)))), behind_2.w);
    }
    if ((kind_15 == 2)) {
        float _e133 = b_parts[0].w;
        uint first_21 = uint(_e133);
        if ((first_21 != 0u)) {
            vec2 _e137 = place_8;
            uvec2 tile = uvec2(uvec2(clamp(floor((_e137 * 16.0)), vec2(0.0), vec2(15.0))));
            uint n_18 = (tile.x + (16u * tile.y));
            float _e162 = b_parts[(first_21 + (n_18 / 4u))][int((n_18 - 4u * (n_18 / 4u)))];
            wanted_14 = uint(_e162);
        }
        uint _e164 = wanted_14;
        if ((_e164 == 0u)) {
            vec4 _e167 = back_2;
            return _e167;
        }
    }
    vec3 _e170 = top_of_buf12_res_res(kind_15, params_14);
    float _e171 = reach_6;
    vec2 _e172 = through(eye_5, way_10, params_14.box.xyz, _e170, _e171);
    if ((_e172.y <= _e172.x)) {
        vec4 _e176 = back_2;
        return _e176;
    }
    step_2 = (params_14.box.w * 0.5);
    if ((kind_15 != 0)) {
        step_2 = max(1e-6, (params_14.detail.w * 0.5));
    }
    float _e193 = step_2;
    uint steps = uint(clamp(ceil(((_e172.y - _e172.x) / _e193)), 1.0, float(params_14.info.w)));
    float ds_2 = ((_e172.y - _e172.x) / float(steps));
    float _e213 = hash(vec3(float(id_6.x), float(id_6.y), 0.0));
    float jitter = ((_e213 - 0.5) * 0.7);
    uint hot_6 = uint(clamp(params_14.controls.x, 1.0, 8.0));
    adaptive_2 = ((kind_15 != 0) && (params_14.controls.x >= 1.0));
    bool _e244 = adaptive_2;
    if (_e244) {
        uvec2 _e249 = occupied_buf14_res_res((kind_15 == 2), (kind_15 == 3), eye_5, way_10, _e172);
        rays_3 = _e249;
        uint _e251 = rays_3.x;
        if ((_e251 == 0u)) {
            vec4 _e254 = back_2;
            return _e254;
        }
        bool loop_init_10 = true;
        while(true) {
            if (!loop_init_10) {
                int _e277 = k_11;
                k_11 = (_e277 + 1);
            }
            loop_init_10 = false;
            int _e260 = k_11;
            if ((_e260 < 16)) {
            } else {
                break;
            }
            {
                uvec2 _e262 = rays_3;
                int _e263 = k_11;
                uint _e265 = share(_e262, uint(_e263), hot_6);
                uint _e266 = total_2;
                total_2 = (_e266 + _e265);
                uint _e270 = last_2;
                if (((_e265 > 0u) && (_e265 != _e270))) {
                    uint _e273 = runs_2;
                    runs_2 = (_e273 + 1u);
                }
                last_2 = _e265;
            }
        }
        uint _e279 = runs_2;
        uint _e282 = runs_2;
        adaptive_2 = ((_e279 > 0u) && (_e282 <= steps));
    }
    run_from_2 = _e172.x;
    run_ds_2 = ds_2;
    int i_end50_ = int(steps);
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e674 = i_24;
            i_24 = (_e674 + 1);
        }
        loop_init_11 = false;
        int _e301 = i_24;
        if ((_e301 < i_end50_)) {
        } else {
            break;
        }
        {
            float _e303 = through_3;
            if ((_e303 <= 0.0001)) {
                break;
            }
            int _e307 = i_24;
            t_2 = (_e172.x + (((float(_e307) + 0.5) + jitter) * ds_2));
            dt_2 = ds_2;
            bool _e316 = adaptive_2;
            if (_e316) {
                uint _e317 = left_2;
                if ((_e317 == 0u)) {
                    while(true) {
                        uint _e320 = bin_2;
                        if ((_e320 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e323 = rays_3;
                            uint _e324 = bin_2;
                            uint _e325 = share(_e323, _e324, hot_6);
                            if ((_e325 != 0u)) {
                                break;
                            }
                            uint _e328 = bin_2;
                            bin_2 = (_e328 + 1u);
                        }
                    }
                    uint _e331 = bin_2;
                    if ((_e331 >= 16u)) {
                        break;
                    }
                    uint from_5 = bin_2;
                    uvec2 _e335 = rays_3;
                    uint _e336 = bin_2;
                    uint _e337 = share(_e335, _e336, hot_6);
                    uint _e338 = bin_2;
                    bin_2 = (_e338 + 1u);
                    while(true) {
                        uint _e341 = bin_2;
                        if ((_e341 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e344 = rays_3;
                            uint _e345 = bin_2;
                            uint _e346 = share(_e344, _e345, hot_6);
                            if ((_e346 != _e337)) {
                                break;
                            }
                            uint _e348 = bin_2;
                            bin_2 = (_e348 + 1u);
                        }
                    }
                    uint _e351 = before_2;
                    uint _e352 = bin_2;
                    before_2 = (_e351 + ((_e352 - from_5) * _e337));
                    uint _e356 = runs_2;
                    uint _e358 = before_2;
                    uint _e360 = total_2;
                    uint so_far = (((steps - _e356) * _e358) / _e360);
                    uint _e364 = spent_5;
                    run_steps_2 = ((1u + so_far) - _e364);
                    spent_5 = so_far;
                    uint _e366 = run_steps_2;
                    left_2 = _e366;
                    float sixteenth = ((_e172.y - _e172.x) / 16.0);
                    run_from_2 = (_e172.x + (sixteenth * float(from_5)));
                    run_to_2 = _e172.y;
                    uint _e378 = bin_2;
                    if ((_e378 != 16u)) {
                        uint _e382 = bin_2;
                        run_to_2 = (_e172.x + (sixteenth * float(_e382)));
                    }
                    float _e386 = run_to_2;
                    float _e387 = run_from_2;
                    uint _e389 = run_steps_2;
                    run_ds_2 = ((_e386 - _e387) / float(_e389));
                }
                float _e392 = run_from_2;
                uint _e393 = run_steps_2;
                uint _e394 = left_2;
                float _e400 = run_ds_2;
                t_2 = (_e392 + (((float((_e393 - _e394)) + 0.5) + jitter) * _e400));
                float _e403 = run_ds_2;
                dt_2 = _e403;
                uint _e404 = left_2;
                left_2 = (_e404 - 1u);
            }
            float _e407 = t_2;
            vec3 p_61 = (eye_5 + (way_10 * _e407));
            uint _e410 = wanted_14;
            S1_Medium _e411 = medium_at_buf11_res_res(kind_15, params_14, p_61, _e410);
            float density_6 = _e411.optical.x;
            float _e424 = billows((p_61 - params_14.detail.xyz), params_14.limits.z);
            float sigma = ((max(0.0, density_6) * params_14.smoke.w) * _e424);
            glow_5 = _e411.optical.yzw;
            if ((kind_15 == 0)) {
                float _e441 = flicker(p_61);
                float heat_4 = ((max(0.0, (_e411.optical.y - params_14.controls.x)) * params_14.fire.w) * _e441);
                if (((sigma <= 0.0) && (heat_4 <= 0.0))) {
                    continue;
                }
                glow_5 = (params_14.fire.xyz * heat_4);
            } else {
                float _e454 = glow_5.x;
                float _e456 = glow_5.y;
                float _e459 = glow_5.z;
                if (((sigma <= 0.0) && (max(max(_e454, _e456), _e459) <= 0.0))) {
                    continue;
                }
            }
            float _e465 = dt_2;
            float kept = exp((-(sigma) * _e465));
            float taken = (1.0 - kept);
            bright_2 = 0.0;
            if ((density_6 > 0.0)) {
                bright_2 = clamp((_e411.scatter / density_6), 0.0, 1.0);
            }
            float _e479 = dt_2;
            integral_2 = _e479;
            if ((sigma > 1e-5)) {
                integral_2 = (taken / sigma);
            }
            incident_2 = vec3(params_14.controls.y);
            if ((sigma > 0.0)) {
                int l_end51_ = (int(params_14.limits.y) + 1);
                l_2 = 0;
                bool loop_init_12 = true;
                while(true) {
                    if (!loop_init_12) {
                        int _e606 = l_2;
                        l_2 = (_e606 + 1);
                    }
                    loop_init_12 = false;
                    int _e497 = l_2;
                    if ((_e497 < l_end51_)) {
                    } else {
                        break;
                    }
                    {
                        to_2 = params_14.sun.xyz;
                        far_5 = params_14.controls.z;
                        color_2 = params_14.sun_color.xyz;
                        strength_3 = params_14.sun.w;
                        int _e511 = l_2;
                        if ((_e511 == 0)) {
                            if ((params_14.sun.w <= 0.0)) {
                                continue;
                            }
                        } else {
                            int _e522 = l_2;
                            vec4 _e525 = pick(params_14.light0_, params_14.light1_, params_14.light2_, params_14.light3_, (_e522 - 1));
)"
R"(                            vec3 away_4 = (_e525.xyz - p_61);
                            far_5 = length(away_4);
                            float _e529 = far_5;
                            float _e532 = far_5;
                            if (((_e529 <= 1e-5) || (_e532 >= _e525.w))) {
                                continue;
                            }
                            float _e536 = far_5;
                            to_2 = (away_4 / vec3(_e536));
                            float _e539 = far_5;
                            fades_2 = (1.0 - (_e539 / _e525.w));
                            float _e545 = fades_2;
                            float _e546 = fades_2;
                            float _e548 = far_5;
                            float _e549 = far_5;
                            fades_2 = ((_e545 * _e546) / (1.0 + (_e548 * _e549)));
                            int _e558 = l_2;
                            vec4 _e561 = pick(params_14.color0_, params_14.color1_, params_14.color2_, params_14.color3_, (_e558 - 1));
                            color_2 = _e561.xyz;
                            float _e564 = fades_2;
                            strength_3 = (_e561.w * _e564);
                        }
                        vec3 _e566 = to_2;
                        float _e567 = far_5;
                        float _e568 = shadow_buf13_res_res(kind_15, params_14, p_61, _e566, _e567);
                        float clear = clamp(_e568, 0.0, 1.0);
                        vec3 _e572 = to_2;
                        float cosine_52_ = dot(way_10, _e572);
                        float g_53_ = params_14.controls.w;
                        float v_54_ = max(0.001, ((1.0 + (g_53_ * g_53_)) - ((2.0 * g_53_) * cosine_52_)));
                        vec3 _e585 = incident_2;
                        vec3 _e586 = color_2;
                        float _e587 = strength_3;
                        incident_2 = (_e585 + (_e586 * ((_e587 * ((1.0 - (g_53_ * g_53_)) / ((12.566371 * v_54_) * sqrt(v_54_)))) * mix(clear, sqrt(sqrt(clear)), params_14.camera.w))));
                    }
                }
            }
            uint bytes = uint((params_14.sun_color.w + 0.5));
            vec3 tint = (vec3(float((bytes & 255u)), float(((bytes >> 8u) & 255u)), float(((bytes >> 16u) & 255u))) * 0.003921569);
            float _e632 = hash(floor((p_61 * 8.0)));
            float _e647 = dt_2;
            float ember = ((((max(0.0, (_e632 - 0.999)) * 1000.0) * params_14.limits.w) * min(1.0, max(0.0, density_6))) * _e647);
            vec3 _e649 = light_2;
            float _e650 = through_3;
            vec3 _e653 = incident_2;
            float _e655 = bright_2;
            vec3 _e658 = glow_5;
            float _e659 = integral_2;
            light_2 = (_e649 + (_e650 * ((((params_14.smoke.xyz * _e653) * (taken * _e655)) + (_e658 * _e659)) + ((vec3(8.0, 1.4, 0.15) * tint) * ember))));
            float _e671 = through_3;
            through_3 = (_e671 * kept);
        }
    }
    vec4 _e676 = back_2;
    float _e678 = through_3;
    vec3 _e680 = light_2;
    float _e688 = back_2.w;
    return vec4(clamp(((_e676.xyz * _e678) + _e680), vec3(0.0), vec3(65504.0)), _e688);
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Params params_20 = b_params;
    if (((id_2.x >= params_20.info.x) || (id_2.y >= params_20.info.y))) {
        return;
    }
    ivec2 at_14 = ivec2(ivec2(id_2.xy));
    vec4 _e20 = texelFetch(t_scene, at_14, 0);
    vec4 _e23 = texelFetch(t_depth, at_14, 0);
    vec4 _e25 = seen_buf16_res_res(2, params_20, id_2.xy, _e20, _e23.x);
    imageStore(t_target_, at_14, _e25);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { vec4 b_parts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) readonly buffer Block2 { vec4 b_masks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 row_between_buf0_res_res_res(vec3 p_48, vec4 box_3, int n_14, int row_6) {
    vec3 q_3 = vec3(0.0);
    q_3 = ((p_48 - box_3.xyz) / vec3(box_3.w));
    float _e11 = q_3.x;
    float _e15 = q_3.y;
    float _e20 = q_3.z;
    float _e25 = q_3.x;
    float _e30 = q_3.y;
    float _e35 = q_3.z;
    if (((((((_e11 < 0.0) || (_e15 < 0.0)) || (_e20 < 0.0)) || (_e25 >= float(n_14))) || (_e30 >= float(n_14))) || (_e35 >= float(n_14)))) {
        return vec3(0.0);
    }
    vec3 _e41 = q_3;
    q_3 = clamp((_e41 - vec3(0.5)), vec3(0.0), vec3(float((n_14 - 1))));
    vec3 _e52 = q_3;
    ivec3 p_55_ = min(ivec3(ivec3(_e52)), ivec3((n_14 - 2)));
    vec3 _e59 = q_3;
    vec3 f_2 = (_e59 - vec3(vec3(p_55_)));
    int at_8 = ((2 * ((((p_55_.z * n_14) + p_55_.y) * n_14) + p_55_.x)) + row_6);
    int y_3 = (2 * n_14);
    int z_2 = ((2 * n_14) * n_14);
    vec4 _e80 = b_cells[at_8];
    vec4 _e86 = b_cells[(at_8 + 2)];
    vec4 _e93 = b_cells[(at_8 + y_3)];
    vec4 _e100 = b_cells[((at_8 + y_3) + 2)];
    vec3 low_1 = mix(mix(_e80.xyz, _e86.xyz, f_2.x), mix(_e93.xyz, _e100.xyz, f_2.x), f_2.y);
    vec4 _e109 = b_cells[(at_8 + z_2)];
    vec4 _e116 = b_cells[((at_8 + z_2) + 2)];
    vec4 _e124 = b_cells[((at_8 + z_2) + y_3)];
    vec4 _e132 = b_cells[(((at_8 + z_2) + y_3) + 2)];
    vec3 high_1 = mix(mix(_e109.xyz, _e116.xyz, f_2.x), mix(_e124.xyz, _e132.xyz, f_2.x), f_2.y);
    return mix(low_1, high_1, f_2.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium matter_of_buf1_res_res_res(uint at_6, S1_Piece one_3, float burns_6, float spent_6, vec4 reaction_4) {
    vec3 glow_6 = vec3(0.0);
    float density_3 = 0.0;
    float soot_3 = 0.0;
    vec4 matter = b_parts[(at_6 + 2u)];
    vec4 light_4 = b_parts[(at_6 + 3u)];
    float cooling = (1.0 - burns_6);
    glow_6 = light_4.xyz;
    if ((matter.z > 0.0)) {
        float _e26 = ease((one_3.h * 3.5));
        float root = (1.0 - (matter.y * (1.0 - _e26)));
        vec3 _e32 = glow_6;
        vec3 _e40 = heat_color((650.0 + ((matter.z - 650.0) * one_3.heat)));
        glow_6 = (_e32 + (_e40 * ((((matter.w * one_3.heat) * one_3.heat) * root) * (1.0 - (spent_6 * cooling)))));
    }
    bool hot_5 = ((matter.z > 0.0) && (matter.w > 0.0));
    bool dark = (((!(hot_5) && (light_4.x == 0.0)) && (light_4.y == 0.0)) && (light_4.z == 0.0));
    density_3 = matter.x;
    if (dark) {
        density_3 = (matter.x * (1.0 - (spent_6 * burns_6)));
    }
    if (hot_5) {
        soot_3 = ((reaction_4.z * spent_6) * cooling);
    }
    float _e85 = density_3;
    float _e86 = soot_3;
    float all_ = (_e85 + _e86);
    if (dark) {
        float _e88 = soot_3;
        float _e89 = density_3;
        soot_3 = (_e88 + _e89);
    }
    vec3 _e91 = glow_6;
    float _e96 = soot_3;
    return S1_Medium((vec4(all_, _e91) * one_3.weight), ((all_ - (reaction_4.w * _e96)) * one_3.weight));
}

)"),
NEMI_COMPUTE_GLSL(R"(float mask_weight_buf2_res_res_res(vec3 p_49, uint wanted_15, uint count_6, uint first_15) {
    float weight_6 = 1.0;
    int i_25 = 0;
    float far_6 = 0.0;
    float coverage_5 = 0.0;
    int i_end57_ = int(count_6);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e90 = i_25;
            i_25 = (_e90 + 1);
        }
        loop_init_2 = false;
        int _e9 = i_25;
        if ((_e9 < i_end57_)) {
        } else {
            break;
        }
        {
            int _e11 = i_25;
            uint bits = (wanted_15 >> uint(uint(_e11)));
            if ((bits == 0u)) {
                break;
            }
            if (((bits & 1u) == 0u)) {
                continue;
            }
            int _e21 = i_25;
            uint at_9 = (first_15 + (uint(_e21) * 3u));
            vec4 place_12 = b_masks[at_9];
            vec4 size = b_masks[(at_9 + 1u)];
            vec4 how = b_masks[(at_9 + 2u)];
            vec3 n_16 = ((p_49 - place_12.xyz) / size.xyz);
            far_6 = length(n_16);
            if ((place_12.w > 0.5)) {
                far_6 = max(max(abs(n_16.x), abs(n_16.y)), abs(n_16.z));
            }
            coverage_5 = 0.0;
            if ((size.w > 0.0)) {
                float _e61 = far_6;
                float _e66 = ease(((1.0 - _e61) / size.w));
                coverage_5 = _e66;
            } else {
                float _e67 = far_6;
                if ((_e67 < 1.0)) {
                    coverage_5 = 1.0;
                }
            }
            if ((how.y > 0.5)) {
                float _e74 = coverage_5;
                coverage_5 = (1.0 - _e74);
            }
            float _e77 = weight_6;
            float _e79 = coverage_5;
            weight_6 = (_e77 * (1.0 - (how.x * (1.0 - _e79))));
            float _e86 = weight_6;
            if ((_e86 <= 0.0)) {
                break;
            }
        }
    }
    float _e92 = weight_6;
    return _e92;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Piece piece_buf3_res_res_res(uint at_7, vec3 p_50, vec3 unmoved_12, float detail_15, float whole_3, vec4 head_3, uint first_mask_12) {
    float active_3 = 1.0;
    vec3 n_15 = vec3(0.0);
    float weight_7 = 0.0;
    float grain_3 = 0.0;
    S1_Piece none = S1_Piece(0.0, 0.0, 0.0);
    vec4 center = b_parts[at_7];
    vec4 size_1 = b_parts[(at_7 + 1u)];
    vec4 flags = b_parts[(at_7 + 7u)];
    uint part_bits = uint(flags.x);
    uint least = (part_bits >> 16u);
    if ((least != 0u)) {
        float _e35 = fade(detail_15, (float(least) - 1.0));
        active_3 = _e35;
    }
    float _e36 = active_3;
    if ((_e36 <= 0.0)) {
        return none;
    }
    n_15 = ((p_50 - center.xyz) / size_1.xyz);
    float _e45 = n_15.y;
    float _e50 = n_15.x;
    float _e56 = n_15.z;
    if ((((abs(_e45) >= 1.0) || (abs(_e50) >= flags.y)) || (abs(_e56) >= flags.z))) {
        return none;
    }
    vec4 light_5 = b_parts[(at_7 + 3u)];
    vec4 form = b_parts[(at_7 + 4u)];
    vec4 more = b_parts[(at_7 + 6u)];
    float time_6 = head_3.w;
    float seed_4 = more.w;
    float _e79 = n_15.y;
    float h_5 = (0.5 * (_e79 + 1.0));
    vec4 _e92 = b_parts[(at_7 + 5u)];
    S1_Shape shape_7 = S1_Shape(time_6, seed_4, form.x, form.y, form.z, more.x, detail_15, _e92);
    if (((center.w > 0.5) && (center.w <= 1.5))) {
        vec3 _e101 = n_15;
        vec3 _e102 = swayed(shape_7, _e101);
        n_15 = _e102;
    }
    vec3 _e104 = n_15;
    float _e105 = support(center.w, shape_7, _e104);
    if ((_e105 <= 0.0)) {
        return none;
    }
    float _e113 = active_3;
    weight_7 = (((pow(_e105, form.w) * size_1.w) * whole_3) * _e113);
    if (((more.y > 0.0) && (detail_15 > 0.0))) {
        vec3 _e122 = n_15;
        vec3 np = ((_e122 * more.z) + vec3(seed_4, ((seed_4 * 0.73) - (time_6 * 2.7)), (seed_4 * 0.31)));
        float _e134 = noise(np);
        grain_3 = _e134;
        if ((detail_15 > 1.0)) {
            float _e138 = grain_3;
            float _e141 = noise((np * 2.1));
            float _e143 = fade(detail_15, 1.0);
            grain_3 = mix(_e138, _e141, (0.3 * _e143));
        }
        if ((detail_15 > 2.0)) {
            float _e149 = grain_3;
            float _e152 = noise((np * 4.3));
            float _e154 = fade(detail_15, 2.0);
            grain_3 = mix(_e149, _e152, (0.15 * _e154));
        }
        float _e158 = weight_7;
        float _e160 = fade(detail_15, 0.0);
        float _e166 = grain_3;
        weight_7 = (_e158 * max(0.0, (1.0 - (((_e160 * more.y) * (1.0 - _e105)) * clamp(((0.55 - _e166) * 2.0), 0.0, 1.0)))));
    }
    float _e180 = weight_7;
    float _e185 = mask_weight_buf2_res_res_res(unmoved_12, (part_bits & 65535u), uint(head_3.y), first_mask_12);
    weight_7 = (_e180 * _e185);
    float _e187 = weight_7;
    float _e195 = ease(_e105);
    return S1_Piece(_e187, (max(0.0, (1.0 - (light_5.w * h_5))) * (1.0 - (flags.w * (1.0 - _e195)))), h_5);
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 near_buf4_res_res_res(vec3 p_51, uint count_7, uint first_16, bool mixed_17) {
    uint _e4 = part_row(mixed_17);
    uint at_10 = ((first_16 + _e4) + (count_7 * 8u));
    vec4 _e11 = b_parts[at_10];
    vec4 _e18 = b_parts[(at_10 + 1u)];
    vec3 q_6 = ((p_51 - _e11.xyz) / _e18.xyz);
    if (!(((((((q_6.x >= 0.0) && (q_6.x <= 1.0)) && (q_6.y >= 0.0)) && (q_6.y <= 1.0)) && (q_6.z >= 0.0)) && (q_6.z <= 1.0)))) {
        return uvec2(4294967295u);
    }
    uvec3 cell = uvec3(uvec3(clamp(floor((q_6 * 4.0)), vec3(0.0), vec3(3.0))));
    vec4 _e71 = b_parts[((((at_10 + 2u) + cell.x) + (4u * cell.y)) + (16u * cell.z))];
    uvec4 bits_1 = uvec4(uvec4(_e71));
    return uvec2((bits_1.x | (bits_1.y << 16u)), (bits_1.z | (bits_1.w << 16u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Air air_buf5_res_res_res(uint row_7, vec3 place_9, float time_5, float detail_16) {
    vec3 p_52 = vec3(0.0);
    float burns_7 = 1.0;
    vec4 frame = b_parts[row_7];
    vec4 flow_3 = b_parts[(row_7 + 1u)];
    vec4 reaction_5 = b_parts[(row_7 + 2u)];
    p_52 = place_9;
    if (((flow_3.x > 0.0) || (flow_3.w > 0.0))) {
        vec3 _e27 = p_52;
        vec3 _e33 = carried(((_e27 - frame.xyz) / vec3(frame.w)), time_5, flow_3, detail_16);
        if (((flow_3.x > 0.0) && (detail_16 > 0.0))) {
            p_52 = (frame.xyz + (_e33 * frame.w));
        }
        float _e44 = burning(_e33, time_5, flow_3, reaction_5, detail_16);
        burns_7 = _e44;
    }
    vec3 _e45 = p_52;
    float _e46 = burns_7;
    return S1_Air(_e45, _e46);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium at_detail_buf6_res_res_res(vec3 place_10, vec3 unmoved_13, float detail_17, uint first_17, uint first_mask_13, bool mixed_18) {
    uvec2 wanted_16 = uvec2(0u);
    vec4 optical_3 = vec4(0.0);
    float scatter_3 = 0.0;
    uint next_3 = 0u;
    uint i_26 = 0u;
    vec4 head_4 = b_parts[first_17];
    uint count_8 = uint(head_4.x);
    uint bits_2 = uint(head_4.z);
    float _e17 = mask_weight_buf2_res_res_res(unmoved_13, (bits_2 & 65535u), uint(head_4.y), first_mask_13);
    if (((_e17 <= 0.0) || (count_8 == 0u))) {
        S1_Medium _e23 = nothing();
        return _e23;
    }
    uint _e24 = flow_row(mixed_18);
    S1_Air _e27 = air_buf5_res_res_res((first_17 + _e24), place_10, head_4.w, detail_17);
    uint _e29 = flow_row(mixed_18);
    float spent_8 = b_parts[((first_17 + _e29) + 1u)].w;
    uint _e37 = flow_row(mixed_18);
    vec4 reaction_6 = b_parts[((first_17 + _e37) + 2u)];
    bool indexed = ((bits_2 & 131072u) != 0u);
    if (indexed) {
        uvec2 _e51 = near_buf4_res_res_res(_e27.p, count_8, first_17, mixed_18);
        wanted_16 = _e51;
    }
    while(true) {
        uint _e59 = next_3;
        if ((_e59 < count_8)) {
        } else {
            break;
        }
        {
            uint _e61 = next_3;
            i_26 = _e61;
            if (indexed) {
                uint _e64 = wanted_16.x;
                if ((_e64 != 0u)) {
                    uint _e68 = wanted_16.x;
                    i_26 = min(uint(findLSB(_e68)), 32u);
                    uint _e72 = wanted_16.x;
                    uint _e74 = wanted_16.x;
                    wanted_16.x = (_e72 & (_e74 - 1u));
                } else {
                    uint _e79 = wanted_16.y;
                    if ((_e79 != 0u)) {
                        uint _e84 = wanted_16.y;
                        i_26 = (32u + min(uint(findLSB(_e84)), 32u));
                        uint _e89 = wanted_16.y;
                        uint _e91 = wanted_16.y;
                        wanted_16.y = (_e89 & (_e91 - 1u));
                    } else {
                        break;
                    }
                }
                uint _e95 = i_26;
                if ((_e95 >= count_8)) {
                    break;
                }
            }
            uint _e97 = i_26;
            next_3 = (_e97 + 1u);
            uint _e100 = part_row(mixed_18);
            uint _e102 = i_26;
            uint at_11 = ((first_17 + _e100) + (_e102 * 8u));
            S1_Piece _e107 = piece_buf3_res_res_res(at_11, _e27.p, unmoved_13, detail_17, _e17, head_4, first_mask_13);
            if ((_e107.weight <= 0.0)) {
                continue;
            }
            S1_Medium _e112 = matter_of_buf1_res_res_res(at_11, _e107, _e27.burns, spent_8, reaction_6);
            vec4 _e113 = optical_3;
            optical_3 = (_e113 + _e112.optical);
            float _e116 = scatter_3;
            scatter_3 = (_e116 + _e112.scatter);
        }
    }
    vec4 _e119 = optical_3;
    float _e120 = scatter_3;
    return S1_Medium(_e119, _e120);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_at_buf7_res_res_res(vec3 p_53, vec3 unmoved_14, float detail_18, bool single_3, uint first_18, uint first_mask_14, bool mixed_19) {
    float rest_3 = 0.0;
    float from_3 = 0.0;
    S1_Medium medium_6 = S1_Medium(vec4(0.0), 0.0);
    int k_12 = 0;
    float level_1 = clamp(detail_18, 0.0, 3.0);
    float lower = floor(level_1);
    rest_3 = (level_1 - lower);
    from_3 = lower;
    if (single_3) {
        from_3 = level_1;
        rest_3 = 0.0;
    }
    S1_Medium _e15 = nothing();
    medium_6 = _e15;
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e49 = k_12;
            k_12 = (_e49 + 1);
        }
        loop_init_3 = false;
        int _e20 = k_12;
        if ((_e20 < 2)) {
        } else {
            break;
        }
        {
            int _e22 = k_12;
            float _e25 = rest_3;
            if (((_e22 == 1) && (_e25 <= 0.0))) {
                break;
            }
            float _e29 = from_3;
            int _e30 = k_12;
            S1_Medium _e33 = at_detail_buf6_res_res_res(p_53, unmoved_14, (_e29 + float(_e30)), first_18, first_mask_14, mixed_19);
            int _e34 = k_12;
            if ((_e34 == 0)) {
                medium_6 = _e33;
            } else {
                vec4 _e38 = medium_6.optical;
                float _e40 = rest_3;
                float _e43 = medium_6.scatter;
                float _e45 = rest_3;
                medium_6 = S1_Medium(mix(_e38, _e33.optical, _e40), mix(_e43, _e33.scatter, _e45));
            }
        }
    }
    S1_Medium _e51 = medium_6;
    return _e51;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effect_buf8_res_res_res(vec3 p_54, vec3 unmoved_15, uint first_19, uint first_mask_15, bool mixed_20) {
    float _e10 = b_parts[(first_19 + 1u)].x;
    float _e14 = b_parts[first_19].z;
    S1_Medium _e20 = effect_at_buf7_res_res_res(p_54, unmoved_15, _e10, ((uint(_e14) & 65536u) != 0u), first_19, first_mask_15, mixed_20);
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium both_buf9_res_res_res(vec3 p_55) {
    S1_Medium shapes_var_3 = S1_Medium(vec4(0.0), 0.0);
    vec3 away_3 = vec3(0.0);
    float heat_3 = 0.0;
    vec4 weights = b_parts[3];
    vec4 heat_of = b_parts[4];
    vec4 fire = b_parts[5];
    vec4 flow_4 = b_parts[6];
    int n_17 = int(weights.x);
    vec4 _e17 = b_parts[2];
    vec3 _e19 = row_between_buf0_res_res_res(p_55, _e17, n_17, 1);
    float gate_1 = mix(1.0, smoothstep(0.0, max(0.001, heat_of.w), max(0.0, (_e19.y - heat_of.z))), heat_of.y);
    S1_Medium _e33 = nothing();
    shapes_var_3 = _e33;
    float _e38 = b_parts[0].x;
    if ((((_e38 > 0.0) && (gate_1 > 0.0)) && ((weights.w > 0.0) || (heat_of.x > 0.0)))) {
        if (((flow_4.x > 0.0) && (flow_4.y > 0.0))) {
            vec4 _e64 = b_parts[2];
            vec3 _e66 = row_between_buf0_res_res_res(p_55, _e64, n_17, 0);
            away_3 = (_e66 * flow_4.x);
            vec3 _e69 = away_3;
            vec3 _e71 = away_3;
            away_3 = (_e69 * min(1.0, (flow_4.y / max(1e-6, length(_e71)))));
        }
        vec3 _e79 = away_3;
        S1_Medium _e84 = effect_buf8_res_res_res((p_55 - _e79), p_55, 0u, 0u, true);
        shapes_var_3 = _e84;
    }
    heat_3 = (max(0.0, (_e19.y - heat_of.z)) * fire.w);
    float _e93 = heat_3;
    if (((_e93 > 0.0) && (weights.z > 0.0))) {
        float _e100 = heat_3;
        float _e101 = flicker(p_55);
        heat_3 = (_e100 * _e101);
    } else {
        heat_3 = 0.0;
    }
    float smoke = (_e19.x * weights.y);
    float _e109 = shapes_var_3.optical.x;
    float _e115 = heat_3;
    vec4 _e120 = shapes_var_3.optical;
    float _e128 = shapes_var_3.scatter;
    return S1_Medium(vec4((smoke + ((_e109 * weights.w) * gate_1)), ((fire.xyz * (_e115 * weights.z)) + (_e120.yzw * (heat_of.x * gate_1)))), (smoke + ((_e128 * weights.w) * gate_1)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium effects_buf10_res_res_res(vec3 p_56, uint wanted_17) {
    S1_Medium medium_7 = S1_Medium(vec4(0.0), 0.0);
    int i_27 = 0;
    S1_Medium _e2 = nothing();
    medium_7 = _e2;
    float _e7 = b_parts[0].x;
    int i_end59_ = int(_e7);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e76 = i_27;
            i_27 = (_e76 + 1);
        }
        loop_init_4 = false;
        int _e11 = i_27;
        if ((_e11 < i_end59_)) {
        } else {
            break;
        }
        {
            int _e14 = i_27;
            if (((wanted_17 & (1u << uint(uint(_e14)))) == 0u)) {
                continue;
            }
            int _e22 = i_27;
            vec4 low_2 = b_parts[(2 + (3 * _e22))];
            int _e30 = i_27;
            vec4 high_2 = b_parts[(3 + (3 * _e30))];
            if (((((((p_56.x < low_2.x) || (p_56.y < low_2.y)) || (p_56.z < low_2.z)) || (p_56.x > high_2.x)) || (p_56.y > high_2.y)) || (p_56.z > high_2.z))) {
                continue;
            }
            S1_Medium _e65 = effect_buf8_res_res_res(p_56, p_56, uint(low_2.w), uint(high_2.w), false);
            vec4 _e67 = medium_7.optical;
            float _e71 = medium_7.scatter;
            medium_7 = S1_Medium((_e67 + _e65.optical), (_e71 + _e65.scatter));
        }
    }
    S1_Medium _e78 = medium_7;
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Medium medium_at_buf11_res_res_res(int kind_16, Params params_15, vec3 p_57, uint wanted_18) {
    if ((kind_16 == 1)) {
        S1_Medium _e9 = effect_buf8_res_res_res(p_57, p_57, 0u, 0u, false);
        return _e9;
    }
    if ((kind_16 == 2)) {
        S1_Medium _e12 = effects_buf10_res_res_res(p_57, wanted_18);
        return _e12;
    }
    if ((kind_16 == 3)) {
        S1_Medium _e15 = both_buf9_res_res_res(p_57);
        return _e15;
    }
    vec3 _e21 = row_between_buf0_res_res_res(p_57, params_15.box, int(params_15.info.z), 1);
    return S1_Medium(vec4(_e21.xy, 0.0, 0.0), _e21.x);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 top_of_buf12_res_res_res(int kind_17, Params params_16) {
    if ((kind_17 == 0)) {
        return (params_16.box.xyz + vec3((params_16.box.w * float(params_16.info.z))));
    }
    vec4 _e18 = b_parts[1];
    return (params_16.box.xyz + _e18.yzw);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_buf13_res_res_res(int kind_18, Params params_17, vec3 p_58, vec3 way_7, float reach_7) {
    float thick_6 = 0.0;
    int i_28 = 0;
    int i_end60_ = int(params_17.limits.x);
    if (((i_end60_ == 0) || (reach_7 <= 0.0))) {
        return 1.0;
    }
    vec3 _e16 = top_of_buf12_res_res_res(kind_18, params_17);
    vec2 _e17 = through(p_58, way_7, params_17.box.xyz, _e16, reach_7);
    if ((_e17.y <= _e17.x)) {
        return 1.0;
    }
    float ds = ((_e17.y - _e17.x) / float(i_end60_));
    bool loop_init_5 = true;
    while(true) {
        if (!loop_init_5) {
            int _e65 = i_28;
            i_28 = (_e65 + 1);
        }
        loop_init_5 = false;
        int _e31 = i_28;
        if ((_e31 < i_end60_)) {
        } else {
            break;
        }
        {
            int _e34 = i_28;
            vec3 q_7 = (p_58 + (way_7 * (_e17.x + ((float(_e34) + 0.5) * ds))));
            S1_Medium _e43 = medium_at_buf11_res_res_res(kind_18, params_17, q_7, 255u);
            float density_4 = _e43.optical.x;
            if ((density_4 > 0.0)) {
                float _e48 = thick_6;
                float _e54 = billows((q_7 - params_17.detail.xyz), params_17.limits.z);
                thick_6 = (_e48 + (((density_4 * _e54) * params_17.smoke.w) * ds));
            }
            float _e61 = thick_6;
            if ((_e61 > 12.0)) {
                break;
            }
        }
    }
    float _e67 = thick_6;
    return exp(-(_e67));
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 occupied_buf14_res_res_res(bool many_3, bool mixed_21, vec3 eye_4, vec3 way_8, vec2 ray_4) {
    uint there_3 = 0u;
    uint hot_4 = 0u;
    int i_29 = 0;
    float pad_3 = 0.0;
    vec3 room_3 = vec3(0.0);
    int i_30 = 0;
    if (many_3) {
        float _e12 = b_parts[0].x;
        int i_end61_ = int(_e12);
        bool loop_init_6 = true;
        while(true) {
            if (!loop_init_6) {
                int _e49 = i_29;
                i_29 = (_e49 + 1);
            }
            loop_init_6 = false;
            int _e16 = i_29;
            if ((_e16 < i_end61_)) {
            } else {
                break;
            }
            {
                int _e18 = i_29;
                int at_12 = (2 + (3 * _e18));
                vec4 _e25 = b_parts[at_12];
                vec4 _e31 = b_parts[(at_12 + 1)];
                vec2 _e34 = through(eye_4, way_8, _e25.xyz, _e31.xyz, ray_4.y);
                uint _e35 = sixteenths(_e34, ray_4);
                uint _e36 = there_3;
                there_3 = (_e36 | _e35);
                float _e43 = b_parts[(at_12 + 2)].x;
                if ((_e43 > 0.0)) {
                    uint _e46 = hot_4;
                    hot_4 = (_e46 | _e35);
                }
            }
        }
        uint _e51 = there_3;
        uint _e52 = hot_4;
        return uvec2(_e51, _e52);
    }
    float _e59 = b_parts[1].x;
    if ((_e59 > 0.0)) {
        uint _e63 = flow_row(mixed_21);
        float _e68 = b_parts[(_e63 + 1u)].x;
        uint _e70 = flow_row(mixed_21);
        float _e73 = b_parts[_e70].w;
        pad_3 = (_e68 * _e73);
    }
    float _e75 = pad_3;
    float _e76 = pad_3;
    room_3 = vec3(_e75, 0.0, _e76);
    if (mixed_21) {
        vec4 gas_var = b_parts[2];
        vec4 weights_1 = b_parts[3];
        float _e89 = b_parts[6].x;
        if ((_e89 > 0.0)) {
            vec3 _e92 = room_3;
            float _e96 = b_parts[6].y;
            room_3 = (_e92 + vec3(_e96));
        }
        if (((weights_1.y > 0.0) || (weights_1.z > 0.0))) {
            vec2 _e114 = through(eye_4, way_8, gas_var.xyz, (gas_var.xyz + vec3((gas_var.w * weights_1.x))), ray_4.y);
            uint _e115 = sixteenths(_e114, ray_4);
            uint _e116 = there_3;
            there_3 = (_e116 | _e115);
            if ((weights_1.z > 0.0)) {
                uint _e121 = hot_4;
                hot_4 = (_e121 | _e115);
            }
        }
    }
    float _e126 = b_parts[0].x;
    int i_end62_ = int(_e126);
    bool loop_init_7 = true;
    while(true) {
        if (!loop_init_7) {
            int _e209 = i_30;
            i_30 = (_e209 + 1);
        }
        loop_init_7 = false;
        int _e130 = i_30;
        if ((_e130 < i_end62_)) {
        } else {
            break;
        }
        {
            uint _e132 = part_row(mixed_21);
            int _e133 = i_30;
            uint at_13 = (_e132 + (uint(_e133) * 8u));
            vec4 matter_1 = b_parts[(at_13 + 2u)];
            vec4 light_6 = b_parts[(at_13 + 3u)];
            bool glows = (((matter_1.z > 0.0) && (matter_1.w > 0.0)) || (max(max(light_6.x, light_6.y), light_6.z) > 0.0));
            if ((!(glows) && (matter_1.x <= 0.0))) {
                continue;
            }
            vec4 _e172 = b_parts[(at_13 + 1u)];
            float _e179 = b_parts[(at_13 + 7u)].y;
            float _e185 = b_parts[(at_13 + 7u)].z;
            vec3 _e189 = room_3;
            vec3 extent = ((_e172.xyz * vec3(_e179, 1.0, _e185)) + _e189);
            vec4 _e193 = b_parts[at_13];
            vec4 _e198 = b_parts[at_13];
            vec2 _e202 = through(eye_4, way_8, (_e193.xyz - extent), (_e198.xyz + extent), ray_4.y);
            uint _e203 = sixteenths(_e202, ray_4);
            uint _e204 = there_3;
            there_3 = (_e204 | _e203);
            if (glows) {
                uint _e206 = hot_4;
                hot_4 = (_e206 | _e203);
            }
        }
    }
    uint _e211 = there_3;
    uint _e212 = hot_4;
    return uvec2(_e211, _e212);
}

)"),
NEMI_COMPUTE_GLSL(R"(float shadow_on_buf15_res_res_res(int kind_19, Params params_18, vec3 p_59) {
    vec3 axis_3 = vec3(1.0, 0.0, 0.0);
    float thick_7 = 0.0;
    int i_31 = 0;
    float sum_3 = 0.0;
    int k_13 = 0;
    vec3 off_3 = vec3(0.0);
    vec3 way_9 = params_18.sun.xyz;
    vec3 _e7 = top_of_buf12_res_res_res(kind_19, params_18);
    vec2 _e10 = through(p_59, way_9, params_18.box.xyz, _e7, params_18.controls.z);
    if ((_e10.y <= _e10.x)) {
        return 1.0;
    }
    float long_ = (_e10.y - _e10.x);
    int i_end63_ = int(clamp(ceil((long_ / params_18.box.w)), 1.0, (params_18.limits.x * 16.0)));
    float ds_1 = (long_ / float(i_end63_));
    if ((abs(way_9.y) < 0.9)) {
        axis_3 = vec3(0.0, 1.0, 0.0);
    }
    vec3 _e44 = axis_3;
    vec3 side_1 = normalize(cross(way_9, _e44));
    vec3 up = cross(side_1, way_9);
    bool loop_init_8 = true;
    while(true) {
        if (!loop_init_8) {
            int _e126 = i_31;
            i_31 = (_e126 + 1);
        }
        loop_init_8 = false;
        int _e52 = i_31;
        if ((_e52 < i_end63_)) {
        } else {
            break;
        }
        {
            int _e55 = i_31;
            float t_6 = (_e10.x + ((float(_e55) + 0.5) * ds_1));
            float radius = ((params_18.box.w * 0.35) + (t_6 * 0.045));
            vec3 q_8 = (p_59 + (way_9 * t_6));
            sum_3 = 0.0;
            k_13 = 0;
            bool loop_init_9 = true;
            while(true) {
                if (!loop_init_9) {
                    int _e100 = k_13;
                    k_13 = (_e100 + 1);
                }
                loop_init_9 = false;
                int _e75 = k_13;
                if ((_e75 < 4)) {
                } else {
                    break;
                }
                {
                    off_3 = side_1;
                    int _e78 = k_13;
                    if ((_e78 >= 2)) {
                        off_3 = up;
                    }
                    float _e81 = sum_3;
                    vec3 _e82 = off_3;
                    int _e83 = k_13;
                    S1_Medium _e95 = medium_at_buf11_res_res_res(kind_19, params_18, (q_8 + (_e82 * (radius * float((1 - (2 * (_e83 - 2 * (_e83 / 2)))))))), 255u);
                    sum_3 = (_e81 + _e95.optical.x);
                }
            }
            float _e102 = sum_3;
            float density_5 = (0.25 * _e102);
            if ((density_5 > 0.0)) {
                float _e107 = thick_7;
                float _e119 = billows((q_8 - params_18.detail.xyz), (params_18.limits.z * 0.25));
                thick_7 = (_e107 + (((density_5 * params_18.smoke.w) * ds_1) * _e119));
            }
            float _e122 = thick_7;
            if ((_e122 > 10.0)) {
                break;
            }
        }
    }
    float _e128 = thick_7;
    return exp(-(_e128));
}

)"),
NEMI_COMPUTE_GLSL((R"(vec4 seen_buf16_res_res_res(int kind_20, Params params_19, uvec2 id_7, vec4 behind_3, float depth_3) {
    vec2 place_11 = vec2(0.0);
    float reach_8 = 0.0;
    vec4 back_3 = vec4(0.0);
    uint wanted_19 = 255u;
    float step_3 = 0.0;
    float through_4 = 1.0;
    vec3 light_3 = vec3(0.0);
    bool adaptive_3 = false;
    uvec2 rays_4 = uvec2(0u);
    uint runs_3 = 0u;
    uint total_3 = 0u;
    uint last_3 = 0u;
    int k_14 = 0;
    uint before_3 = 0u;
    uint spent_7 = 0u;
    uint bin_3 = 0u;
    uint left_3 = 0u;
    uint run_steps_3 = 0u;
    float run_from_3 = 0.0;
    float run_ds_3 = 0.0;
    int i_32 = 0;
    float t_3 = 0.0;
    float dt_3 = 0.0;
    float run_to_3 = 0.0;
    vec3 glow_7 = vec3(0.0);
    float bright_3 = 0.0;
    float integral_3 = 0.0;
    vec3 incident_3 = vec3(0.0);
    int l_3 = 0;
    vec3 to_3 = vec3(0.0);
    float far_7 = 0.0;
    vec3 color_3 = vec3(0.0);
    float strength_4 = 0.0;
    float fades_3 = 0.0;
    if (!(((depth_3 >= 0.0) && (depth_3 <= 1.0)))) {
        return behind_3;
    }
    place_11 = ((vec2(vec2(id_7)) + vec2(0.5)) / vec2(vec2(params_19.info.xy)));
    if ((params_19.camera.x > 0.5)) {
        float _e28 = place_11.y;
        place_11.y = (1.0 - _e28);
    }
    vec2 _e31 = place_11;
    vec2 clip = ((_e31 * 2.0) - vec2(1.0));
    vec4 near_var = (params_19.inverse_ * vec4(clip, (1.0 - params_19.camera.y), 1.0));
    vec4 far_8 = (params_19.inverse_ * vec4(clip, (((min(depth_3, 0.99999) * params_19.camera.y) + 1.0) - params_19.camera.y), 1.0));
    if (((abs(near_var.w) < 1e-8) || (abs(far_8.w) < 1e-8))) {
        return behind_3;
    }
    vec3 eye_5 = (near_var.xyz / vec3(near_var.w));
    vec3 end = (far_8.xyz / vec3(far_8.w));
    reach_8 = length((end - eye_5));
    float _e79 = reach_8;
    if (!((_e79 > 1e-6))) {
        return behind_3;
    }
    float _e84 = reach_8;
    vec3 way_10 = ((end - eye_5) / vec3(_e84));
    bool on_scene = (depth_3 < 0.99999);
    if (on_scene) {
        float _e89 = reach_8;
        reach_8 = min(_e89, params_19.camera.z);
    } else {
        reach_8 = params_19.camera.z;
    }
    back_3 = behind_3;
    if (((on_scene && (params_19.sun.w > 0.0)) && (params_19.limits.x > 0.0))) {
        float direct = (params_19.sun.w / ((1.0 + params_19.controls.y) + params_19.sun.w));
        float _e117 = shadow_on_buf15_res_res_res(kind_20, params_19, end);
        back_3 = vec4((behind_3.xyz * (1.0 - (direct * (1.0 - _e117)))), behind_3.w);
    }
    if ((kind_20 == 2)) {
        float _e133 = b_parts[0].w;
        uint first_21 = uint(_e133);
        if ((first_21 != 0u)) {
            vec2 _e137 = place_11;
            uvec2 tile = uvec2(uvec2(clamp(floor((_e137 * 16.0)), vec2(0.0), vec2(15.0))));
            uint n_18 = (tile.x + (16u * tile.y));
            float _e162 = b_parts[(first_21 + (n_18 / 4u))][int((n_18 - 4u * (n_18 / 4u)))];
            wanted_19 = uint(_e162);
        }
        uint _e164 = wanted_19;
        if ((_e164 == 0u)) {
            vec4 _e167 = back_3;
            return _e167;
        }
    }
    vec3 _e170 = top_of_buf12_res_res_res(kind_20, params_19);
    float _e171 = reach_8;
    vec2 _e172 = through(eye_5, way_10, params_19.box.xyz, _e170, _e171);
    if ((_e172.y <= _e172.x)) {
        vec4 _e176 = back_3;
        return _e176;
    }
    step_3 = (params_19.box.w * 0.5);
    if ((kind_20 != 0)) {
        step_3 = max(1e-6, (params_19.detail.w * 0.5));
    }
    float _e193 = step_3;
    uint steps = uint(clamp(ceil(((_e172.y - _e172.x) / _e193)), 1.0, float(params_19.info.w)));
    float ds_2 = ((_e172.y - _e172.x) / float(steps));
    float _e213 = hash(vec3(float(id_7.x), float(id_7.y), 0.0));
    float jitter = ((_e213 - 0.5) * 0.7);
    uint hot_6 = uint(clamp(params_19.controls.x, 1.0, 8.0));
    adaptive_3 = ((kind_20 != 0) && (params_19.controls.x >= 1.0));
    bool _e244 = adaptive_3;
    if (_e244) {
        uvec2 _e249 = occupied_buf14_res_res_res((kind_20 == 2), (kind_20 == 3), eye_5, way_10, _e172);
        rays_4 = _e249;
        uint _e251 = rays_4.x;
        if ((_e251 == 0u)) {
            vec4 _e254 = back_3;
            return _e254;
        }
        bool loop_init_10 = true;
        while(true) {
            if (!loop_init_10) {
                int _e277 = k_14;
                k_14 = (_e277 + 1);
            }
            loop_init_10 = false;
            int _e260 = k_14;
            if ((_e260 < 16)) {
            } else {
                break;
            }
            {
                uvec2 _e262 = rays_4;
                int _e263 = k_14;
                uint _e265 = share(_e262, uint(_e263), hot_6);
                uint _e266 = total_3;
                total_3 = (_e266 + _e265);
                uint _e270 = last_3;
                if (((_e265 > 0u) && (_e265 != _e270))) {
                    uint _e273 = runs_3;
                    runs_3 = (_e273 + 1u);
                }
                last_3 = _e265;
            }
        }
        uint _e279 = runs_3;
        uint _e282 = runs_3;
        adaptive_3 = ((_e279 > 0u) && (_e282 <= steps));
    }
    run_from_3 = _e172.x;
    run_ds_3 = ds_2;
    int i_end66_ = int(steps);
    bool loop_init_11 = true;
    while(true) {
        if (!loop_init_11) {
            int _e674 = i_32;
            i_32 = (_e674 + 1);
        }
        loop_init_11 = false;
        int _e301 = i_32;
        if ((_e301 < i_end66_)) {
        } else {
            break;
        }
        {
            float _e303 = through_4;
            if ((_e303 <= 0.0001)) {
                break;
            }
            int _e307 = i_32;
            t_3 = (_e172.x + (((float(_e307) + 0.5) + jitter) * ds_2));
            dt_3 = ds_2;
            bool _e316 = adaptive_3;
            if (_e316) {
                uint _e317 = left_3;
                if ((_e317 == 0u)) {
                    while(true) {
                        uint _e320 = bin_3;
                        if ((_e320 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e323 = rays_4;
                            uint _e324 = bin_3;
                            uint _e325 = share(_e323, _e324, hot_6);
                            if ((_e325 != 0u)) {
                                break;
                            }
                            uint _e328 = bin_3;
                            bin_3 = (_e328 + 1u);
                        }
                    }
                    uint _e331 = bin_3;
                    if ((_e331 >= 16u)) {
                        break;
                    }
                    uint from_5 = bin_3;
                    uvec2 _e335 = rays_4;
                    uint _e336 = bin_3;
                    uint _e337 = share(_e335, _e336, hot_6);
                    uint _e338 = bin_3;
                    bin_3 = (_e338 + 1u);
                    while(true) {
                        uint _e341 = bin_3;
                        if ((_e341 < 16u)) {
                        } else {
                            break;
                        }
                        {
                            uvec2 _e344 = rays_4;
                            uint _e345 = bin_3;
                            uint _e346 = share(_e344, _e345, hot_6);
                            if ((_e346 != _e337)) {
                                break;
                            }
                            uint _e348 = bin_3;
                            bin_3 = (_e348 + 1u);
                        }
                    }
                    uint _e351 = before_3;
                    uint _e352 = bin_3;
                    before_3 = (_e351 + ((_e352 - from_5) * _e337));
                    uint _e356 = runs_3;
                    uint _e358 = before_3;
                    uint _e360 = total_3;
                    uint so_far = (((steps - _e356) * _e358) / _e360);
                    uint _e364 = spent_7;
                    run_steps_3 = ((1u + so_far) - _e364);
                    spent_7 = so_far;
                    uint _e366 = run_steps_3;
                    left_3 = _e366;
                    float sixteenth = ((_e172.y - _e172.x) / 16.0);
                    run_from_3 = (_e172.x + (sixteenth * float(from_5)));
                    run_to_3 = _e172.y;
                    uint _e378 = bin_3;
                    if ((_e378 != 16u)) {
                        uint _e382 = bin_3;
                        run_to_3 = (_e172.x + (sixteenth * float(_e382)));
                    }
                    float _e386 = run_to_3;
                    float _e387 = run_from_3;
                    uint _e389 = run_steps_3;
                    run_ds_3 = ((_e386 - _e387) / float(_e389));
                }
                float _e392 = run_from_3;
                uint _e393 = run_steps_3;
                uint _e394 = left_3;
                float _e400 = run_ds_3;
                t_3 = (_e392 + (((float((_e393 - _e394)) + 0.5) + jitter) * _e400));
                float _e403 = run_ds_3;
                dt_3 = _e403;
                uint _e404 = left_3;
                left_3 = (_e404 - 1u);
            }
            float _e407 = t_3;
            vec3 p_61 = (eye_5 + (way_10 * _e407));
            uint _e410 = wanted_19;
            S1_Medium _e411 = medium_at_buf11_res_res_res(kind_20, params_19, p_61, _e410);
            float density_6 = _e411.optical.x;
            float _e424 = billows((p_61 - params_19.detail.xyz), params_19.limits.z);
            float sigma = ((max(0.0, density_6) * params_19.smoke.w) * _e424);
            glow_7 = _e411.optical.yzw;
            if ((kind_20 == 0)) {
                float _e441 = flicker(p_61);
                float heat_4 = ((max(0.0, (_e411.optical.y - params_19.controls.x)) * params_19.fire.w) * _e441);
                if (((sigma <= 0.0) && (heat_4 <= 0.0))) {
                    continue;
                }
                glow_7 = (params_19.fire.xyz * heat_4);
            } else {
                float _e454 = glow_7.x;
                float _e456 = glow_7.y;
                float _e459 = glow_7.z;
                if (((sigma <= 0.0) && (max(max(_e454, _e456), _e459) <= 0.0))) {
                    continue;
                }
            }
            float _e465 = dt_3;
            float kept = exp((-(sigma) * _e465));
            float taken = (1.0 - kept);
            bright_3 = 0.0;
            if ((density_6 > 0.0)) {
                bright_3 = clamp((_e411.scatter / density_6), 0.0, 1.0);
            }
            float _e479 = dt_3;
            integral_3 = _e479;
            if ((sigma > 1e-5)) {
                integral_3 = (taken / sigma);
            }
            incident_3 = vec3(params_19.controls.y);
            if ((sigma > 0.0)) {
                int l_end67_ = (int(params_19.limits.y) + 1);
                l_3 = 0;
                bool loop_init_12 = true;
                while(true) {
                    if (!loop_init_12) {
                        int _e606 = l_3;
                        l_3 = (_e606 + 1);
                    }
                    loop_init_12 = false;
                    int _e497 = l_3;
                    if ((_e497 < l_end67_)) {
                    } else {
                        break;
                    }
                    {
                        to_3 = params_19.sun.xyz;
                        far_7 = params_19.controls.z;
                        color_3 = params_19.sun_color.xyz;
                        strength_4 = params_19.sun.w;
                        int _e511 = l_3;
                        if ((_e511 == 0)) {
                            if ((params_19.sun.w <= 0.0)) {
                                continue;
                            }
                        } else {
                            int _e522 = l_3;
                            vec4 _e525 = pick(params_19.light0_, params_19.light1_, params_19.light2_, params_19.light3_, (_e522 - 1));
)"
R"(                            vec3 away_4 = (_e525.xyz - p_61);
                            far_7 = length(away_4);
                            float _e529 = far_7;
                            float _e532 = far_7;
                            if (((_e529 <= 1e-5) || (_e532 >= _e525.w))) {
                                continue;
                            }
                            float _e536 = far_7;
                            to_3 = (away_4 / vec3(_e536));
                            float _e539 = far_7;
                            fades_3 = (1.0 - (_e539 / _e525.w));
                            float _e545 = fades_3;
                            float _e546 = fades_3;
                            float _e548 = far_7;
                            float _e549 = far_7;
                            fades_3 = ((_e545 * _e546) / (1.0 + (_e548 * _e549)));
                            int _e558 = l_3;
                            vec4 _e561 = pick(params_19.color0_, params_19.color1_, params_19.color2_, params_19.color3_, (_e558 - 1));
                            color_3 = _e561.xyz;
                            float _e564 = fades_3;
                            strength_4 = (_e561.w * _e564);
                        }
                        vec3 _e566 = to_3;
                        float _e567 = far_7;
                        float _e568 = shadow_buf13_res_res_res(kind_20, params_19, p_61, _e566, _e567);
                        float clear = clamp(_e568, 0.0, 1.0);
                        vec3 _e572 = to_3;
                        float cosine_68_ = dot(way_10, _e572);
                        float g_69_ = params_19.controls.w;
                        float v_70_ = max(0.001, ((1.0 + (g_69_ * g_69_)) - ((2.0 * g_69_) * cosine_68_)));
                        vec3 _e585 = incident_3;
                        vec3 _e586 = color_3;
                        float _e587 = strength_4;
                        incident_3 = (_e585 + (_e586 * ((_e587 * ((1.0 - (g_69_ * g_69_)) / ((12.566371 * v_70_) * sqrt(v_70_)))) * mix(clear, sqrt(sqrt(clear)), params_19.camera.w))));
                    }
                }
            }
            uint bytes = uint((params_19.sun_color.w + 0.5));
            vec3 tint = (vec3(float((bytes & 255u)), float(((bytes >> 8u) & 255u)), float(((bytes >> 16u) & 255u))) * 0.003921569);
            float _e632 = hash(floor((p_61 * 8.0)));
            float _e647 = dt_3;
            float ember = ((((max(0.0, (_e632 - 0.999)) * 1000.0) * params_19.limits.w) * min(1.0, max(0.0, density_6))) * _e647);
            vec3 _e649 = light_3;
            float _e650 = through_4;
            vec3 _e653 = incident_3;
            float _e655 = bright_3;
            vec3 _e658 = glow_7;
            float _e659 = integral_3;
            light_3 = (_e649 + (_e650 * ((((params_19.smoke.xyz * _e653) * (taken * _e655)) + (_e658 * _e659)) + ((vec3(8.0, 1.4, 0.15) * tint) * ember))));
            float _e671 = through_4;
            through_4 = (_e671 * kept);
        }
    }
    vec4 _e676 = back_3;
    float _e678 = through_4;
    vec3 _e680 = light_3;
    float _e688 = back_3.w;
    return vec4(clamp(((_e676.xyz * _e678) + _e680), vec3(0.0), vec3(65504.0)), _e688);
}

)")),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    Params params_20 = b_params;
    if (((id_3.x >= params_20.info.x) || (id_3.y >= params_20.info.y))) {
        return;
    }
    ivec2 at_14 = ivec2(ivec2(id_3.xy));
    vec4 _e20 = texelFetch(t_scene, at_14, 0);
    vec4 _e23 = texelFetch(t_depth, at_14, 0);
    vec4 _e25 = seen_buf16_res_res_res(3, params_20, id_3.xy, _e20, _e23.x);
    imageStore(t_target_, at_14, _e25);
    return;
}

)")};

inline Kernel gas() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49}), 1, 64, 1, 1, 2};
}

inline Kernel shapes() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 53}),
            joined(kGlsl, {0, 1, 2, 3, 50, 51, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69}), 2, 64, 1, 1, 2};
}

inline Kernel manyShapes() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 54}),
            joined(kGlsl, {0, 1, 2, 3, 50, 51, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87}), 2, 64, 1, 1, 2};
}

inline Kernel shapesInGas() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 55}),
            joined(kGlsl, {0, 1, 2, 3, 4, 88, 89, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107}), 3, 64, 1, 1, 2};
}

} // namespace nemi::compute::volume_view
