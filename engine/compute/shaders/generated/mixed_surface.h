// Made by tools/fledge/shaders.py from mixed_surface.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mixed_surface {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 a;
    float4 b;
    float4 c;
};

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from_far;
    float4 way_near;
};

)"),
NEMI_MSL_SOURCE(R"(struct Hit {
    float4 place;
    uint4 status;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float huge() {
    return 3.402823e38f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool long_right(float l) {
    return (l > 0.0f) && (l < huge());
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], const device Node* nodes [[buffer(1)]], const device Ray* rays [[buffer(2)]], device Hit* hits [[buffer(3)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    hits[i].place = float4(0.0f);
    hits[i].status = uint4(0u);
    float long_ = length(rays[i].way_near.xyz);
    float limit = rays[i].from_far.w;
    if (!(long_right(long_) && long_right(limit))) {
        return;
    }
    float3 o = rays[i].from_far.xyz;
    float3 d = rays[i].way_near.xyz / long_;
    float best = limit;
    float second = huge();
    float2 found = float2(0.0f);
    uint winner = ~uint(0);
    uint stack[64];
    for (int i_1 = 0; i_1 < 64; i_1++) { stack[i_1] = uint(0); }
    uint top = uint(1);
    uint visits = uint(0);
    while (top > 0u) {
        if (visits >= params.counts.w) {
            return;
        }
        visits = visits + 1u;
        top = top - 1u;
        uint n = stack[top];
        if (n >= params.counts.z) {
            return;
        }
        float4 low = nodes[n].low;
        float4 high = nodes[n].high;
        float near = float(0.0f);
        float end = limit;
        bool meets = true;
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            if (!(low[k] <= high[k])) {
                return;
            }
            if (d[k] == 0.0f) {
                if ((o[k] < low[k]) || (o[k] > high[k])) {
                    meets = false;
                }
            } else {
                float a = (low[k] - o[k]) / d[k];
                float b = (high[k] - o[k]) / d[k];
                near = max(near, min(a, b));
                end = min(end, max(a, b));
            }
        }
        if ((!meets) || (near > end)) {
            continue;
        }
        uint4 links = nodes[n].links;
        if (links.y == 0u) {
            if (((top > 62u) || (links.z >= params.counts.z)) || (links.w >= params.counts.z)) {
                return;
            }
            stack[top] = links.z;
            stack[top + 1u] = links.w;
            top = top + 2u;
            continue;
        }
        if (((links.y > 8u) || (links.x >= params.counts.y)) || (links.y > (params.counts.y - links.x))) {
            return;
        }
        for (uint j = links.x, j_end3 = (links.x + links.y); j < j_end3; j++) {
            float3 from = triangles[j].a.xyz;
            float3 a = triangles[j].b.xyz - from;
            float3 b = triangles[j].c.xyz - from;
            float3 h = cross(d, b);
            float det = dot(a, h);
            if (det == 0.0f) {
                continue;
            }
            float3 s = o - from;
            float3 q = cross(s, a);
            float u = dot(s, h) / det;
            float v = dot(d, q) / det;
            float z = dot(b, q) / det;
            if (!(((abs(u) < huge()) && (abs(v) < huge())) && (abs(z) < huge()))) {
                return;
            }
            if (((((u < 0.0f) || (v < 0.0f)) || (u + v > 1.0f)) || (z <= 0.0f)) || (z > limit)) {
                continue;
            }
            if (winner != (~uint(0))) {
                if (z >= best) {
                    second = min(second, z);
                    continue;
                }
                second = best;
            }
            best = z;
            winner = j;
            found = float2(u, v);
        }
    }
    if (winner != (~uint(0))) {
        hits[i].place = float4(best, found.x, found.y, second - best);
        hits[i].status = uint4(1u, winner, 0u, 0u);
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Corner {
    float4 uv01;
    float4 uv2;
    float4 normal0;
    float4 normal1;
    float4 normal2;
    uint4 entity;
    uint4 geometry;
    uint4 material;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Place {
    float4 uv;
    float4 normal;
    uint4 entity;
    uint4 geometry;
    uint4 address;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Hit* hits [[buffer(0)]], const device Corner* corners [[buffer(1)]], device Place* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    out[i].uv = float4(0.0f);
    out[i].normal = float4(0.0f);
    out[i].entity = uint4(0u);
    out[i].geometry = uint4(0u);
    out[i].address = uint4(0u);
    out[i].who = uint4(0u);
    Hit h = hits[i];
    if ((h.status.x == 1u) && (h.status.y < params.counts.y)) {
        uint j = h.status.y;
        float u = h.place.y;
        float v = h.place.z;
        float w = 1.0f - u - v;
        float2 uv = corners[j].uv01.xy * w + corners[j].uv01.zw * u + corners[j].uv2.xy * v;
        float3 n = corners[j].normal0.xyz * w + corners[j].normal1.xyz * u + corners[j].normal2.xyz * v;
        float long_ = length(n);
        if (((((((u >= 0.0f) && (v >= 0.0f)) && (w >= 0.0f)) && long_right(h.place.x)) && (abs(uv.x) < huge())) && (abs(uv.y) < huge())) && long_right(long_)) {
            out[i].uv = float4(uv, h.place.x, 1.0f);
            out[i].normal = float4(n / long_, 0.0f);
            out[i].entity = corners[j].entity;
            out[i].geometry = corners[j].geometry;
            out[i].address = uint4(corners[j].material.x, 0u, 0u, 0u);
            out[i].who = corners[j].who;
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Material {
    float4 base;
    float4 glow;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct MaterialQuery {
    uint4 address;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool shares_right(float4 c) {
    return (((((((c.x >= 0.0f) && (c.x <= 1.0f)) && (c.y >= 0.0f)) && (c.y <= 1.0f)) && (c.z >= 0.0f)) && (c.z <= 1.0f)) && (c.w >= 0.0f)) && (c.w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool colour_right(float3 c, float most) {
    return (((((c.x >= 0.0f) && (c.x <= most)) && (c.y >= 0.0f)) && (c.y <= most)) && (c.z >= 0.0f)) && (c.z <= most);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far() {
    return 1e20f;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Material* materials [[buffer(0)]], const device MaterialQuery* queries [[buffer(1)]], device Material* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    MaterialQuery q = queries[i];
    float4 base = float4(0.0f);
    float4 glow = float4(0.0f);
    uint right = uint(0);
    if ((((q.address.y == 1u) && (q.address.x < params.counts.y)) && ((q.who.x != 0u) || (q.who.y != 0u))) && ((q.who.z != 0u) || (q.who.w != 0u))) {
        Material m = materials[q.address.x];
        if ((((((((m.who.x == q.who.x) && (m.who.y == q.who.y)) && (m.who.z == q.who.z)) && (m.who.w == q.who.w)) && shares_right(m.base)) && colour_right(m.glow.xyz, far())) && (m.glow.w >= 0.0f)) && (m.glow.w <= 1.0f)) {
            base = m.base;
            glow = m.glow;
            right = 1u;
        }
    }
    out[i].base = base;
    out[i].glow = glow;
    out[i].who = uint4(right, 0u, 0u, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(struct Texels {
    float4 base;
    float4 glow;
    float4 shares;
    float4 base_texel;
    float4 orm_texel;
    float4 glow_texel;
    float4 normal_texel;
    float4 normal;
    float4 along;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(struct Shaded {
    float4 base;
    float4 glow;
    float4 normal;
    float4 alpha;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Texels* inputs [[buffer(0)]], device Shaded* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Texels s = inputs[i];
    out[i].base = float4(0.0f);
    out[i].glow = float4(0.0f);
    out[i].normal = float4(0.0f);
    out[i].alpha = float4(0.0f);
    out[i].right = uint4(0u);
    uint has = s.right.y;
    float most = float(10000000000.0f);
    float4 base = s.base * select(float4(1.0f), s.base_texel, (has & 1u) != 0u);
    float4 orm = select(float4(1.0f), s.orm_texel, (has & 2u) != 0u);
    float4 glow = select(float4(1.0f), s.glow_texel, (has & 4u) != 0u);
    float4 relief = select(float4(0.5f, 0.5f, 1.0f, 1.0f), s.normal_texel, (has & 8u) != 0u);
    if ((((((s.right.x != 1u) || ((has & (~uint(15))) != 0u)) || ((has & s.right.z) != has)) || (!shares_right(base))) || (!shares_right(orm))) || (!shares_right(relief))) {
        return;
    }
    if ((((!colour_right(glow.xyz, most)) || (!((glow.w >= 0.0f) && (glow.w <= most)))) || (!colour_right(s.glow.xyz, most))) || (!((s.glow.w >= 0.0f) && (s.glow.w <= 1.0f)))) {
        return;
    }
    if (!((((((((s.shares.x >= 0.0f) && (s.shares.x <= 1.0f)) && (s.shares.y >= 0.0f)) && (s.shares.y <= 1.0f)) && (s.shares.z >= 0.0f)) && (s.shares.z <= 8.0f)) && (s.shares.w >= 0.0f)) && (s.shares.w <= 1.0f))) {
        return;
    }
    float long_ = length(s.normal.xyz);
    if (!long_right(long_)) {
        return;
    }
    float3 n = s.normal.xyz / long_;
    if ((has & 8u) != 0u) {
        float3 across = s.along.xyz - n * dot(n, s.along.xyz);
        float wide = length(across);
        if (!(long_right(wide) && (abs(s.along.w) == 1.0f))) {
            return;
        }
        float3 t = across / wide;
        float3 b = cross(n, t) * s.along.w;
        float3 bend = relief.xyz * 2.0f - float3(1.0f);
        float3 bent = t * (bend.x * s.shares.z) + b * (bend.y * s.shares.z) + n * bend.z;
        float size_ = length(bent);
        if (!long_right(size_)) {
            return;
        }
        n = bent / size_;
    }
    out[i].base = float4(base.xyz, s.glow.w * orm.z);
    out[i].glow = float4(s.glow.xyz * glow.xyz, s.shares.x * orm.y);
    out[i].normal = float4(n, mix(1.0f, orm.x, s.shares.y));
    out[i].alpha = float4(base.w, s.shares.w, 0.0f, 0.0f);
    out[i].right = uint4(1u, 0u, 0u, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(struct Darkened {
    float4 around;
    float4 direct;
    float4 now;
    float4 shade;
    float4 contact;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(struct Light {
    float4 around;
    float4 direct;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Darkened* inputs [[buffer(0)]], device Light* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Darkened s = inputs[i];
    float a = float(1.0f);
    float c = float(1.0f);
    if (((((s.right.x == 1u) && (s.now.x >= 0.0f)) && (s.now.x <= 1.0f)) && (s.now.y >= 0.0f)) && (s.now.y <= 1.0f)) {
        a = s.now.x;
        c = s.now.y;
        if (((((s.right.y == 1u) && (s.shade.x >= 0.0f)) && (s.shade.x <= 1.0f)) && (s.shade.y >= 0.0f)) && (s.shade.y <= 1.0f)) {
            a = mix(a, s.shade.x, s.shade.y * params.settings.x);
        }
        if (((((s.right.z == 1u) && (s.contact.x >= 0.0f)) && (s.contact.x <= 1.0f)) && (s.contact.y >= 0.0f)) && (s.contact.y <= 1.0f)) {
            c = mix(c, min(c, s.contact.x), s.contact.y * params.settings.y);
        }
    }
    out[i].around = float4(s.around.xyz * a, s.around.w);
    out[i].direct = float4(s.direct.xyz * c, s.direct.w);
}

)"),
NEMI_MSL_SOURCE(R"(struct Sampled {
    float3 way;
    float likely;
};

)"),
NEMI_MSL_SOURCE(R"(struct Mirror {
    float4 place;
    float4 normal;
    float4 eye;
    float4 random;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sampled reflected(float3 normal, float3 eye, float rough, float2 random) {
    Sampled none = Sampled{float3(0.0f), 0.0f};
    float nl = length(normal);
    float vl = length(eye);
    if (!(((((((long_right(nl) && long_right(vl)) && (rough >= 0.0f)) && (rough <= 1.0f)) && (random.x >= 0.0f)) && (random.x < 1.0f)) && (random.y >= 0.0f)) && (random.y < 1.0f))) {
        return none;
    }
    float3 n = normal / nl;
    float3 v = eye / vl;
    if (dot(n, v) <= 0.0f) {
        return none;
    }
    float a = max(rough * rough, 0.001f);
    float a2 = a * a;
    float phi = 6.2831855f * random.x;
    float c = sqrt((1.0f - random.y) / (1.0f + (a2 - 1.0f) * random.y));
    float s = sqrt(max(0.0f, 1.0f - c * c));
    float3 axis = select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 1.0f), abs(n.z) < 0.999f);
    float3 t = normalize(cross(axis, n));
    float3 b = cross(n, t);
    float3 h = normalize(t * (s * cos(phi)) + b * (s * sin(phi)) + n * c);
    float vh = dot(v, h);
    float nh = max(dot(n, h), 0.0f);
    if (vh <= 0.0f) {
        return none;
    }
    float3 way = reflect(-v, h);
    if (dot(n, way) <= 0.0f) {
        return none;
    }
    float den = 1.0f - nh * nh + nh * nh * a2;
    float likely = a2 * nh / (3.1415927f * den * den * 4.0f * vh);
    if (!long_right(likely)) {
        return none;
    }
    return Sampled{way, likely};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Mirror* mirrors [[buffer(0)]], device Ray* rays [[buffer(1)]], device float4* samples [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Mirror s = mirrors[i];
    float edge = float(1000000.0f);
    Sampled out = Sampled{float3(0.0f), 0.0f};
    if (((((((long_right(s.place.w) && (s.eye.w > 0.0f)) && (s.eye.w < s.place.w)) && (s.random.z >= 0.0f)) && (s.random.z < s.place.w)) && (abs(s.place.x) <= edge)) && (abs(s.place.y) <= edge)) && (abs(s.place.z) <= edge)) {
        out = reflected(s.normal.xyz, s.eye.xyz, s.normal.w, s.random.xy);
    }
    float4 from_far = float4(0.0f);
    float4 way_near = float4(0.0f);
    if (out.likely > 0.0f) {
        from_far = float4(s.place.xyz + normalize(s.normal.xyz) * s.random.z, s.place.w);
        way_near = float4(out.way, s.eye.w);
    }
    rays[i].from_far = from_far;
    rays[i].way_near = way_near;
    samples[i] = float4(out.way, out.likely);
}

)"),
NEMI_MSL_SOURCE(R"(struct Lit {
    float4 light;
    uint4 state;
};

)"),
NEMI_MSL_SOURCE(R"(struct Bounce {
    float4 normal;
    float4 eye;
    float4 base;
    float4 way;
    float4 light;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Mirror* mirrors [[buffer(0)]], const device Lit* lit [[buffer(1)]], const device float4* base [[buffer(2)]], const device float4* samples [[buffer(3)]], device Bounce* out [[buffer(4)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    out[i].normal = mirrors[i].normal;
    out[i].eye = mirrors[i].eye;
    out[i].base = base[i];
    out[i].way = samples[i];
    out[i].light = select(float4(0.0f), lit[i].light, (lit[i].state.x == 1u) && (lit[i].state.w == 0u));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Bounce* inputs [[buffer(0)]], device float4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Bounce s = inputs[i];
    float cap = params.settings.x;
    float4 result = float4(0.0f);
    float nl = length(s.normal.xyz);
    float vl = length(s.eye.xyz);
    float ll = length(s.way.xyz);
    if (((((((((long_right(s.way.w) && (s.light.w > 0.0f)) && (s.light.w <= 1.0f)) && (s.normal.w >= 0.0f)) && (s.normal.w <= 1.0f)) && shares_right(s.base)) && colour_right(s.light.xyz, far())) && long_right(nl)) && long_right(vl)) && long_right(ll)) {
        float3 n = s.normal.xyz / nl;
        float3 v = s.eye.xyz / vl;
        float3 l = s.way.xyz / ll;
        float nv = dot(n, v);
        float light = dot(n, l);
        if (((nv > 0.0f) && (light > 0.0f)) && (length(v + l) > 0.0f)) {
            float3 h = normalize(v + l);
            float nh = clamp(dot(n, h), 0.0f, 1.0f);
            float vh = clamp(dot(v, h), 0.0f, 1.0f);
            float a = max(s.normal.w * s.normal.w, 0.001f);
            float a2 = a * a;
            float den = 1.0f - nh * nh + nh * nh * a2;
            float spread = a2 / (3.1415927f * den * den);
            float gv = light * sqrt(nv * nv * (1.0f - a2) + a2);
            float gl = nv * sqrt(light * light * (1.0f - a2) + a2);
            float3 f0 = mix(float3(0.04f), s.base.xyz, float3(s.base.w));
            float3 fresnel = f0 + (float3(1.0f) - f0) * powr(1.0f - vh, 5.0f);
            float weight = spread * light / (max(2.0f * (gv + gl), 1e-12f) * s.way.w);
            result = float4(min(s.light.xyz * fresnel * min(weight, cap), float3(cap)), s.light.w);
        }
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct Mirrored {
    float4 scene;
    float4 now;
    float4 new_;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Mirrored* inputs [[buffer(0)]], device float4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Mirrored s = inputs[i];
    float4 result = s.scene;
    if ((((((((((((s.right.x == 1u) && (s.right.y == 1u)) && (s.new_.w > 0.0f)) && (s.new_.w <= 1.0f)) && colour_right(s.scene.xyz, far())) && colour_right(s.new_.xyz, far())) && (s.now.x >= 0.0f)) && (s.now.x <= s.scene.x)) && (s.now.y >= 0.0f)) && (s.now.y <= s.scene.y)) && (s.now.z >= 0.0f)) && (s.now.z <= s.scene.z)) {
        result = float4(s.scene.xyz - s.now.xyz + mix(s.now.xyz, s.new_.xyz, float3(s.new_.w * params.settings.x)), s.scene.w);
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct TexelQuery {
    float4 uv;
    float4 size_;
    float4 levels;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(struct Page {
    uint4 key;
    float4 urgent;
};

)"),
NEMI_MSL_SOURCE(R"(struct Pages {
    uint4 counts;
    uint4 layers_;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float level_of(TexelQuery q, float finest, float coarsest) {
    float width = q.uv.z;
    float slope = q.uv.w;
    float4 s = q.size_;
    if (!((((((((((((((((width >= 0.0f) && (width <= far())) && (slope >= 0.0f)) && (slope <= 1000000.0f)) && (s.x >= 0.0f)) && (s.x <= far())) && (s.y > 0.0f)) && (s.y <= far())) && (s.z >= 0.0f)) && (s.z <= 1.0f)) && (s.w >= 1.0f)) && (s.w <= 65536.0f)) && (abs(q.levels.x) <= 16.0f)) && (finest >= 0.0f)) && (coarsest >= finest)) && (coarsest <= 32.0f))) {
        return -1.0f;
    }
    float level_ = log2(max(width + slope * s.x, 1e-20f)) + log2(s.y) + log2(s.w) - log2(max(s.z, 0.001f)) + q.levels.x;
    return clamp(level_, finest, coarsest);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device TexelQuery* queries [[buffer(0)]], const device float* weights [[buffer(1)]], device Page* out [[buffer(2)]], constant Pages& params [[buffer(8)]]) {
    uint i = id.x;
    uint4 c = params.counts;
    if (i >= c.x) {
        return;
    }
    TexelQuery q = queries[i];
    float weight = weights[i];
    float level_ = level_of(q, 0.0f, float(c.w - 1u));
    uint4 a = uint4(0u);
    uint4 b = uint4(0u);
    float first = float(0.0f);
    float second = float(0.0f);
    if (((((((q.right.x == 1u) && (q.right.y < params.layers_.x)) && (level_ >= 0.0f)) && (weight > 0.0f)) && (weight <= far())) && (abs(q.uv.x) <= 100000000.0f)) && (abs(q.uv.y) <= 100000000.0f)) {
        uint x = min(c.y - 1u, uint(clamp(q.uv.x, 0.0f, 1.0f) * float(c.y)));
        uint y = min(c.z - 1u, uint(clamp(q.uv.y, 0.0f, 1.0f) * float(c.z)));
        uint low = uint(floor(level_));
        uint high = uint(ceil(level_));
        a = uint4(low, x >> low, y >> low, q.right.y);
        b = uint4(high, x >> high, y >> high, q.right.y);
        first = weight;
        second = select(weight, 0.0f, low == high);
    }
    out[i * 2u].key = a;
    out[i * 2u].urgent = float4(first, 0.0f, 0.0f, 0.0f);
    out[(i * 2u) + 1u].key = b;
    out[(i * 2u) + 1u].urgent = float4(second, 0.0f, 0.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool texel_right(TexelQuery q, float level_) {
    return (((q.right.x == 1u) && (level_ >= 0.0f)) && (abs(q.uv.x) <= 1000000.0f)) && (abs(q.uv.y) <= 1000000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float> picture [[texture(0)]], const device TexelQuery* queries [[buffer(0)]], device float4* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    TexelQuery q = queries[i];
    float level_ = level_of(q, q.levels.y, q.levels.z);
    float4 result = float4(0.0f);
    if (texel_right(q, level_)) {
        result = picture.sample(linear_repeat, q.uv.xy, level(level_));
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d_array<float> pictures [[texture(0)]], const device TexelQuery* queries [[buffer(0)]], device float4* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    constexpr sampler linear_repeat(filter::linear, mip_filter::linear, address::repeat);
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    TexelQuery q = queries[i];
    float level_ = level_of(q, q.levels.y, q.levels.z);
    float4 result = float4(0.0f);
    if (texel_right(q, level_) && (q.right.y < params.counts.y)) {
        result = pictures.sample(linear_repeat, q.uv.xy, uint(int(q.right.y)), level(level_));
    }
    out[i] = result;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Ray {
    vec4 from_far;
    vec4 way_near;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float huge() {
    return 3.402823e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool long_right(float l) {
    bool local_23 = false;
    if ((l > 0.0)) {
        float _e5 = huge();
        local_23 = (l < _e5);
    } else {
        local_23 = false;
    }
    bool _e8 = local_23;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool local = false;
    float best = 0.0;
    float second = 0.0;
    vec2 found = vec2(0.0);
    uint winner = 4294967295u;
    uint stack[64] = uint[64](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    uint top = 1u;
    uint visits = 0u;
    float near = 0.0;
    float end = 0.0;
    bool meets = false;
    int k = 0;
    bool local_1 = false;
    uint j = 0u;
    bool local_2 = false;
    bool local_3 = false;
    Counts params = b_params;
    uint i = id.x;
    if ((i >= params.counts.x)) {
        return;
    }
    b_hits[i].place = vec4(0.0);
    b_hits[i].status = uvec4(0u);
    vec4 _e20 = b_rays[i].way_near;
    float long_ = length(_e20.xyz);
    float limit = b_rays[i].from_far.w;
    bool _e28 = long_right(long_);
    if (_e28) {
        bool _e31 = long_right(limit);
        local = _e31;
    } else {
        local = false;
    }
    bool _e33 = local;
    if (!(_e33)) {
        return;
    }
    vec4 _e38 = b_rays[i].from_far;
    vec3 o = _e38.xyz;
    vec4 _e43 = b_rays[i].way_near;
    vec3 d = (_e43.xyz / vec3(long_));
    best = limit;
    float _e48 = huge();
    second = _e48;
    while(true) {
        uint _e125 = top;
        if ((_e125 > 0u)) {
        } else {
            break;
        }
        {
            uint _e128 = visits;
            if ((_e128 >= params.counts.w)) {
                return;
            }
            uint _e132 = visits;
            visits = (_e132 + 1u);
            uint _e135 = top;
            top = (_e135 - 1u);
            uint _e138 = top;
            uint n_2 = stack[_e138];
            if ((n_2 >= params.counts.z)) {
                return;
            }
            vec4 low = b_nodes[n_2].low;
            vec4 high = b_nodes[n_2].high;
            near = 0.0;
            end = limit;
            meets = true;
            k = 0;
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e211 = k;
                    k = (_e211 + 1);
                }
                loop_init = false;
                int _e160 = k;
                if ((_e160 < 3)) {
                } else {
                    break;
                }
                {
                    int _e162 = k;
                    int _e164 = k;
                    if (!((low[_e162] <= high[_e164]))) {
                        return;
                    }
                    int _e168 = k;
                    if ((d[_e168] == 0.0)) {
                        int _e172 = k;
                        int _e174 = k;
                        if (!((o[_e172] < low[_e174]))) {
                            int _e180 = k;
                            int _e182 = k;
                            local_1 = (o[_e180] > high[_e182]);
                        } else {
                            local_1 = true;
                        }
                        bool _e186 = local_1;
                        if (_e186) {
                            meets = false;
                        }
                    } else {
                        int _e188 = k;
                        int _e190 = k;
                        int _e193 = k;
                        float a_3 = ((low[_e188] - o[_e190]) / d[_e193]);
                        int _e196 = k;
                        int _e198 = k;
                        int _e201 = k;
                        float b_2 = ((high[_e196] - o[_e198]) / d[_e201]);
                        float _e204 = near;
                        near = max(_e204, min(a_3, b_2));
                        float _e207 = end;
                        end = min(_e207, max(a_3, b_2));
                    }
                }
            }
            bool _e213 = meets;
            float _e215 = near;
            float _e216 = end;
            if ((!(_e213) || (_e215 > _e216))) {
                continue;
            }
            uvec4 links = b_nodes[n_2].links;
            if ((links.y == 0u)) {
                uint _e226 = top;
                if ((((_e226 > 62u) || (links.z >= params.counts.z)) || (links.w >= params.counts.z))) {
                    return;
                }
                uint _e239 = top;
                stack[_e239] = links.z;
                uint _e242 = top;
                stack[(_e242 + 1u)] = links.w;
                uint _e247 = top;
                top = (_e247 + 2u);
                continue;
            }
            if ((((links.y > 8u) || (links.x >= params.counts.y)) || (links.y > (params.counts.y - links.x)))) {
                return;
            }
            uint j_end3_ = (links.x + links.y);
            j = links.x;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e347 = j;
                    j = (_e347 + 1u);
                }
                loop_init_1 = false;
                uint _e270 = j;
                if ((_e270 < j_end3_)) {
                } else {
                    break;
                }
                {
                    uint _e273 = j;
                    vec4 _e276 = b_triangles[_e273].a;
                    vec3 from = _e276.xyz;
                    uint _e279 = j;
                    vec4 _e282 = b_triangles[_e279].b;
                    vec3 a_4 = (_e282.xyz - from);
                    uint _e286 = j;
                    vec4 _e289 = b_triangles[_e286].c;
                    vec3 b_3 = (_e289.xyz - from);
                    vec3 h_1 = cross(d, b_3);
                    float det = dot(a_4, h_1);
                    if ((det == 0.0)) {
                        continue;
                    }
                    vec3 s_2 = (o - from);
                    vec3 q_2 = cross(s_2, a_4);
                    float u = (dot(s_2, h_1) / det);
                    float v_1 = (dot(d, q_2) / det);
                    float z = (dot(b_3, q_2) / det);
                    float _e305 = huge();
                    if ((abs(u) < _e305)) {
                        float _e310 = huge();
                        local_2 = (abs(v_1) < _e310);
                    } else {
                        local_2 = false;
                    }
                    bool _e313 = local_2;
                    if (_e313) {
                        float _e317 = huge();
                        local_3 = (abs(z) < _e317);
                    } else {
                        local_3 = false;
                    }
                    bool _e320 = local_3;
                    if (!(_e320)) {
                        return;
                    }
                    if ((((((u < 0.0) || (v_1 < 0.0)) || ((u + v_1) > 1.0)) || (z <= 0.0)) || (z > limit))) {
                        continue;
                    }
                    uint _e336 = winner;
                    if ((_e336 != 4294967295u)) {
                        float _e339 = best;
                        if ((z >= _e339)) {
                            float _e341 = second;
                            second = min(_e341, z);
                            continue;
                        }
                        float _e343 = best;
                        second = _e343;
                    }
                    best = z;
                    uint _e344 = j;
                    winner = _e344;
                    found = vec2(u, v_1);
                }
            }
        }
    }
    uint _e349 = winner;
    if ((_e349 != 4294967295u)) {
        float _e355 = best;
        float _e357 = found.x;
        float _e359 = found.y;
        float _e360 = second;
        float _e361 = best;
        b_hits[i].place = vec4(_e355, _e357, _e359, (_e360 - _e361));
        uint _e368 = winner;
        b_hits[i].status = uvec4(1u, _e368, 0u, 0u);
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Hit {
    vec4 place;
    uvec4 status;
};
struct Counts {
    uvec4 counts;
};
struct Corner {
    vec4 uv01_;
    vec4 uv2_;
    vec4 normal0_;
    vec4 normal1_;
    vec4 normal2_;
    uvec4 entity;
    uvec4 geometry;
    uvec4 material;
    uvec4 who;
};
struct Place {
    vec4 uv;
    vec4 normal;
    uvec4 entity;
    uvec4 geometry;
    uvec4 address;
    uvec4 who;
};
layout(std430, binding = 0) readonly buffer Block0 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Corner b_corners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Place b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local_4 = false;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    Counts params = b_params;
    uint i = id_1.x;
    if ((i >= params.counts.x)) {
        return;
    }
    b_out[i].uv = vec4(0.0);
    b_out[i].normal = vec4(0.0);
    b_out[i].entity = uvec4(0u);
    b_out[i].geometry = uvec4(0u);
    b_out[i].address = uvec4(0u);
    b_out[i].who = uvec4(0u);
    Hit h_1 = b_hits[i];
    if (((h_1.status.x == 1u) && (h_1.status.y < params.counts.y))) {
        uint j_1 = h_1.status.y;
        float u = h_1.place.y;
        float v_1 = h_1.place.z;
        float w = ((1.0 - u) - v_1);
        vec4 _e62 = b_corners[j_1].uv01_;
        vec4 _e68 = b_corners[j_1].uv01_;
        vec4 _e75 = b_corners[j_1].uv2_;
        vec2 uv = (((_e62.xy * w) + (_e68.zw * u)) + (_e75.xy * v_1));
        vec4 _e82 = b_corners[j_1].normal0_;
        vec4 _e88 = b_corners[j_1].normal1_;
        vec4 _e95 = b_corners[j_1].normal2_;
        vec3 n_2 = (((_e82.xyz * w) + (_e88.xyz * u)) + (_e95.xyz * v_1));
        float long_ = length(n_2);
        if ((((u >= 0.0) && (v_1 >= 0.0)) && (w >= 0.0))) {
            bool _e112 = long_right(h_1.place.x);
            local_4 = _e112;
        } else {
            local_4 = false;
        }
        bool _e114 = local_4;
        if (_e114) {
            float _e119 = huge();
            local_5 = (abs(uv.x) < _e119);
        } else {
            local_5 = false;
        }
        bool _e122 = local_5;
        if (_e122) {
            float _e127 = huge();
            local_6 = (abs(uv.y) < _e127);
        } else {
            local_6 = false;
        }
        bool _e130 = local_6;
        if (_e130) {
            bool _e133 = long_right(long_);
            local_7 = _e133;
        } else {
            local_7 = false;
        }
        bool _e135 = local_7;
        if (_e135) {
            b_out[i].uv = vec4(uv, h_1.place.x, 1.0);
            b_out[i].normal = vec4((n_2 / vec3(long_)), 0.0);
            uvec4 _e156 = b_corners[j_1].entity;
            b_out[i].entity = _e156;
            uvec4 _e163 = b_corners[j_1].geometry;
            b_out[i].geometry = _e163;
            uint _e171 = b_corners[j_1].material.x;
            b_out[i].address = uvec4(_e171, 0u, 0u, 0u);
            uvec4 _e182 = b_corners[j_1].who;
            b_out[i].who = _e182;
            return;
        } else {
            return;
        }
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct Material {
    vec4 base;
    vec4 glow;
    uvec4 who;
};
struct MaterialQuery {
    uvec4 address;
    uvec4 who;
};
layout(std430, binding = 0) readonly buffer Block0 { Material b_materials[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { MaterialQuery b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Material b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool shares_right(vec4 c_1) {
    return ((((((((c_1.x >= 0.0) && (c_1.x <= 1.0)) && (c_1.y >= 0.0)) && (c_1.y <= 1.0)) && (c_1.z >= 0.0)) && (c_1.z <= 1.0)) && (c_1.w >= 0.0)) && (c_1.w <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool colour_right(vec3 c_2, float most) {
    return ((((((c_2.x >= 0.0) && (c_2.x <= most)) && (c_2.y >= 0.0)) && (c_2.y <= most)) && (c_2.z >= 0.0)) && (c_2.z <= most));
}

)"),
NEMI_COMPUTE_GLSL(R"(float far() {
    return 1e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 base = vec4(0.0);
    vec4 glow = vec4(0.0);
    uint right = 0u;
    bool local_8 = false;
    bool local_9 = false;
    Counts params = b_params;
    uint i = id_2.x;
    if ((i >= params.counts.x)) {
        return;
    }
    MaterialQuery q_2 = b_queries[i];
    if (((((q_2.address.y == 1u) && (q_2.address.x < params.counts.y)) && ((q_2.who.x != 0u) || (q_2.who.y != 0u))) && ((q_2.who.z != 0u) || (q_2.who.w != 0u)))) {
        Material m = b_materials[q_2.address.x];
        if (((((m.who.x == q_2.who.x) && (m.who.y == q_2.who.y)) && (m.who.z == q_2.who.z)) && (m.who.w == q_2.who.w))) {
            bool _e79 = shares_right(m.base);
            local_8 = _e79;
        } else {
            local_8 = false;
        }
        bool _e81 = local_8;
        if (_e81) {
            float _e86 = far();
            bool _e87 = colour_right(m.glow.xyz, _e86);
            local_9 = _e87;
        } else {
            local_9 = false;
        }
        bool _e89 = local_9;
        if (((_e89 && (m.glow.w >= 0.0)) && (m.glow.w <= 1.0))) {
            base = m.base;
            glow = m.glow;
            right = 1u;
        }
    }
    vec4 _e106 = base;
    b_out[i].base = _e106;
    vec4 _e110 = glow;
    b_out[i].glow = _e110;
    uint _e114 = right;
    b_out[i].who = uvec4(_e114, 0u, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct Texels {
    vec4 base;
    vec4 glow;
    vec4 shares;
    vec4 base_texel;
    vec4 orm_texel;
    vec4 glow_texel;
    vec4 normal_texel;
    vec4 normal;
    vec4 along;
    uvec4 right;
};
struct Shaded {
    vec4 base;
    vec4 glow;
    vec4 normal;
    vec4 alpha;
    uvec4 right;
};
layout(std430, binding = 0) readonly buffer Block0 { Texels b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Shaded b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    bool local_10 = false;
    bool local_11 = false;
    bool local_12 = false;
    bool local_13 = false;
    vec3 n = vec3(0.0);
    uint i = id_3.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    Texels s_2 = b_inputs[i];
    b_out[i].base = vec4(0.0);
    b_out[i].glow = vec4(0.0);
    b_out[i].normal = vec4(0.0);
    b_out[i].alpha = vec4(0.0);
    b_out[i].right = uvec4(0u);
    uint has = s_2.right.y;
    vec4 base_1 = (s_2.base * (((has & 1u) != 0u) ? s_2.base_texel : vec4(1.0)));
    vec4 orm = (((has & 2u) != 0u) ? s_2.orm_texel : vec4(1.0));
    vec4 glow_1 = (((has & 4u) != 0u) ? s_2.glow_texel : vec4(1.0));
    vec4 relief = (((has & 8u) != 0u) ? s_2.normal_texel : vec4(0.5, 0.5, 1.0, 1.0));
    if (!((((s_2.right.x != 1u) || ((has & 4294967280u) != 0u)) || ((has & s_2.right.z) != has)))) {
        bool _e92 = shares_right(base_1);
        local_10 = !(_e92);
    } else {
        local_10 = true;
    }
    bool _e95 = local_10;
    if (!(_e95)) {
        bool _e99 = shares_right(orm);
        local_11 = !(_e99);
    } else {
        local_11 = true;
    }
    bool _e102 = local_11;
    if (!(_e102)) {
        bool _e106 = shares_right(relief);
        local_12 = !(_e106);
    } else {
        local_12 = true;
    }
    bool _e109 = local_12;
    if (_e109) {
        return;
    }
    bool _e111 = colour_right(glow_1.xyz, 10000000000.0);
    if (!((!(_e111) || !(((glow_1.w >= 0.0) && (glow_1.w <= 10000000000.0)))))) {
        bool _e126 = colour_right(s_2.glow.xyz, 10000000000.0);
        local_13 = !(_e126);
    } else {
        local_13 = true;
    }
    bool _e129 = local_13;
    if ((_e129 || !(((s_2.glow.w >= 0.0) && (s_2.glow.w <= 1.0))))) {
        return;
    }
    if (!(((((((((s_2.shares.x >= 0.0) && (s_2.shares.x <= 1.0)) && (s_2.shares.y >= 0.0)) && (s_2.shares.y <= 1.0)) && (s_2.shares.z >= 0.0)) && (s_2.shares.z <= 8.0)) && (s_2.shares.w >= 0.0)) && (s_2.shares.w <= 1.0)))) {
        return;
    }
    float long_ = length(s_2.normal.xyz);
    bool _e184 = long_right(long_);
    if (!(_e184)) {
        return;
    }
    n = (s_2.normal.xyz / vec3(long_));
    if (((has & 8u) != 0u)) {
        vec3 _e197 = n;
        vec3 _e198 = n;
        vec3 across = (s_2.along.xyz - (_e197 * dot(_e198, s_2.along.xyz)));
        float wide = length(across);
        bool _e205 = long_right(wide);
        if (!((_e205 && (abs(s_2.along.w) == 1.0)))) {
            return;
        }
        vec3 t_1 = (across / vec3(wide));
        vec3 _e215 = n;
        vec3 b_2 = (cross(_e215, t_1) * s_2.along.w);
        vec3 bend = ((relief.xyz * 2.0) - vec3(1.0));
        vec3 _e237 = n;
        vec3 bent = (((t_1 * (bend.x * s_2.shares.z)) + (b_2 * (bend.y * s_2.shares.z))) + (_e237 * bend.z));
        float size = length(bent);
        bool _e242 = long_right(size);
        if (!(_e242)) {
            return;
        }
        n = (bent / vec3(size));
    }
    b_out[i].base = vec4(base_1.xyz, (s_2.glow.w * orm.z));
    b_out[i].glow = vec4((s_2.glow.xyz * glow_1.xyz), (s_2.shares.x * orm.y));
    vec3 _e270 = n;
    b_out[i].normal = vec4(_e270, mix(1.0, orm.x, s_2.shares.y));
    b_out[i].alpha = vec4(base_1.w, s_2.shares.w, 0.0, 0.0);
    b_out[i].right = uvec4(1u, 0u, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Darkened {
    vec4 around;
    vec4 direct;
    vec4 now;
    vec4 shade;
    vec4 contact;
    uvec4 right;
};
struct Light {
    vec4 around;
    vec4 direct;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Darkened b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Light b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    float a = 1.0;
    float c = 1.0;
    Params params = b_params;
    uint i = id_4.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Darkened s_2 = b_inputs[i];
    if ((((((s_2.right.x == 1u) && (s_2.now.x >= 0.0)) && (s_2.now.x <= 1.0)) && (s_2.now.y >= 0.0)) && (s_2.now.y <= 1.0))) {
        a = s_2.now.x;
        c = s_2.now.y;
        if ((((((s_2.right.y == 1u) && (s_2.shade.x >= 0.0)) && (s_2.shade.x <= 1.0)) && (s_2.shade.y >= 0.0)) && (s_2.shade.y <= 1.0))) {
            float _e66 = a;
            a = mix(_e66, s_2.shade.x, (s_2.shade.y * params.settings.x));
        }
        if ((((((s_2.right.z == 1u) && (s_2.contact.x >= 0.0)) && (s_2.contact.x <= 1.0)) && (s_2.contact.y >= 0.0)) && (s_2.contact.y <= 1.0))) {
            float _e99 = c;
            float _e100 = c;
            c = mix(_e99, min(_e100, s_2.contact.x), (s_2.contact.y * params.settings.y));
        }
    }
    float _e115 = a;
    b_out[i].around = vec4((s_2.around.xyz * _e115), s_2.around.w);
    float _e125 = c;
    b_out[i].direct = vec4((s_2.direct.xyz * _e125), s_2.direct.w);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Ray {
    vec4 from_far;
    vec4 way_near;
};
struct Counts {
    uvec4 counts;
};
struct Sampled {
    vec3 way;
    float likely;
};
struct Mirror {
    vec4 place;
    vec4 normal;
    vec4 eye;
    vec4 random;
};
layout(std430, binding = 0) readonly buffer Block0 { Mirror b_mirrors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(Sampled reflected(vec3 normal, vec3 eye, float rough, vec2 random) {
    bool local_24 = false;
    Sampled none = Sampled(vec3(0.0), 0.0);
    float nl = length(normal);
    float vl = length(eye);
    bool _e10 = long_right(nl);
    if (_e10) {
        bool _e13 = long_right(vl);
        local_24 = _e13;
    } else {
        local_24 = false;
    }
    bool _e15 = local_24;
    if (!(((((((_e15 && (rough >= 0.0)) && (rough <= 1.0)) && (random.x >= 0.0)) && (random.x < 1.0)) && (random.y >= 0.0)) && (random.y < 1.0)))) {
        return none;
    }
    vec3 n_1 = (normal / vec3(nl));
    vec3 v = (eye / vec3(vl));
    if ((dot(n_1, v) <= 0.0)) {
        return none;
    }
    float a_2 = max((rough * rough), 0.001);
    float a2_ = (a_2 * a_2);
    float phi = (6.2831855 * random.x);
    float c_3 = sqrt(((1.0 - random.y) / (1.0 + ((a2_ - 1.0) * random.y))));
    float s = sqrt(max(0.0, (1.0 - (c_3 * c_3))));
    vec3 axis = ((abs(n_1.z) < 0.999) ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0));
    vec3 t = normalize(cross(axis, n_1));
    vec3 b_1 = cross(n_1, t);
    vec3 h = normalize((((t * (s * cos(phi))) + (b_1 * (s * sin(phi)))) + (n_1 * c_3)));
    float vh = dot(v, h);
    float nh = max(dot(n_1, h), 0.0);
    if ((vh <= 0.0)) {
        return none;
    }
    vec3 way = reflect(-(v), h);
    if ((dot(n_1, way) <= 0.0)) {
        return none;
    }
    float den = ((1.0 - (nh * nh)) + ((nh * nh) * a2_));
    float likely = ((a2_ * nh) / ((((3.1415927 * den) * den) * 4.0) * vh));
    bool _e121 = long_right(likely);
    if (!(_e121)) {
        return none;
    }
    return Sampled(way, likely);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    Sampled out_ = Sampled(vec3(0.0), 0.0);
    vec4 from_far = vec4(0.0);
    vec4 way_near = vec4(0.0);
    uint i = id_5.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    Mirror s_2 = b_mirrors[i];
    bool _e18 = long_right(s_2.place.w);
    if ((((((((_e18 && (s_2.eye.w > 0.0)) && (s_2.eye.w < s_2.place.w)) && (s_2.random.z >= 0.0)) && (s_2.random.z < s_2.place.w)) && (abs(s_2.place.x) <= 1000000.0)) && (abs(s_2.place.y) <= 1000000.0)) && (abs(s_2.place.z) <= 1000000.0))) {
        Sampled _e64 = reflected(s_2.normal.xyz, s_2.eye.xyz, s_2.normal.w, s_2.random.xy);
        out_ = _e64;
    }
    float _e72 = out_.likely;
    if ((_e72 > 0.0)) {
        from_far = vec4((s_2.place.xyz + (normalize(s_2.normal.xyz) * s_2.random.z)), s_2.place.w);
        vec3 _e88 = out_.way;
        way_near = vec4(_e88, s_2.eye.w);
    }
    vec4 _e95 = from_far;
    b_rays[i].from_far = _e95;
    vec4 _e99 = way_near;
    b_rays[i].way_near = _e99;
    vec3 _e103 = out_.way;
    float _e105 = out_.likely;
    b_samples[i] = vec4(_e103, _e105);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct Mirror {
    vec4 place;
    vec4 normal;
    vec4 eye;
    vec4 random;
};
struct Lit {
    vec4 light;
    uvec4 state;
};
struct Bounce {
    vec4 normal;
    vec4 eye;
    vec4 base;
    vec4 way;
    vec4 light;
};
layout(std430, binding = 0) readonly buffer Block0 { Mirror b_mirrors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Lit b_lit[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_base[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { vec4 b_samples[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { Bounce b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    bool local_14 = false;
    uint i = id_6.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    vec4 _e13 = b_mirrors[i].normal;
    b_out[i].normal = _e13;
    vec4 _e20 = b_mirrors[i].eye;
    b_out[i].eye = _e20;
    vec4 _e26 = b_base[i];
    b_out[i].base = _e26;
    vec4 _e32 = b_samples[i];
    b_out[i].way = _e32;
    vec4 _e41 = b_lit[i].light;
    uint _e46 = b_lit[i].state.x;
    if ((_e46 == 1u)) {
        uint _e55 = b_lit[i].state.w;
        local_14 = (_e55 == 0u);
    } else {
        local_14 = false;
    }
    bool _e59 = local_14;
    b_out[i].light = (_e59 ? _e41 : vec4(0.0));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
struct Bounce {
    vec4 normal;
    vec4 eye;
    vec4 base;
    vec4 way;
    vec4 light;
};
layout(std430, binding = 0) readonly buffer Block0 { Bounce b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    vec4 result = vec4(0.0);
    bool local_15 = false;
    bool local_16 = false;
    bool local_17 = false;
    bool local_18 = false;
    bool local_19 = false;
    Params params = b_params;
    uint i = id_7.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Bounce s_2 = b_inputs[i];
    float cap = params.settings.x;
    float nl_1 = length(s_2.normal.xyz);
    float vl_1 = length(s_2.eye.xyz);
    float ll = length(s_2.way.xyz);
    bool _e26 = long_right(s_2.way.w);
    if (((((_e26 && (s_2.light.w > 0.0)) && (s_2.light.w <= 1.0)) && (s_2.normal.w >= 0.0)) && (s_2.normal.w <= 1.0))) {
        bool _e50 = shares_right(s_2.base);
        local_15 = _e50;
    } else {
        local_15 = false;
    }
    bool _e52 = local_15;
    if (_e52) {
        float _e57 = far();
        bool _e58 = colour_right(s_2.light.xyz, _e57);
        local_16 = _e58;
    } else {
        local_16 = false;
    }
    bool _e60 = local_16;
    if (_e60) {
        bool _e63 = long_right(nl_1);
        local_17 = _e63;
    } else {
        local_17 = false;
    }
    bool _e65 = local_17;
    if (_e65) {
        bool _e68 = long_right(vl_1);
        local_18 = _e68;
    } else {
        local_18 = false;
    }
    bool _e70 = local_18;
    if (_e70) {
        bool _e73 = long_right(ll);
        local_19 = _e73;
    } else {
        local_19 = false;
    }
    bool _e75 = local_19;
    if (_e75) {
        vec3 n_2 = (s_2.normal.xyz / vec3(nl_1));
        vec3 v_1 = (s_2.eye.xyz / vec3(vl_1));
        vec3 l_1 = (s_2.way.xyz / vec3(ll));
        float nv = dot(n_2, v_1);
        float light = dot(n_2, l_1);
        if ((((nv > 0.0) && (light > 0.0)) && (length((v_1 + l_1)) > 0.0))) {
            vec3 h_1 = normalize((v_1 + l_1));
            float nh_1 = clamp(dot(n_2, h_1), 0.0, 1.0);
            float vh_1 = clamp(dot(v_1, h_1), 0.0, 1.0);
            float a_3 = max((s_2.normal.w * s_2.normal.w), 0.001);
            float a2_1 = (a_3 * a_3);
            float den_1 = ((1.0 - (nh_1 * nh_1)) + ((nh_1 * nh_1) * a2_1));
            float spread = (a2_1 / ((3.1415927 * den_1) * den_1));
            float gv = (light * sqrt((((nv * nv) * (1.0 - a2_1)) + a2_1)));
            float gl = (nv * sqrt((((light * light) * (1.0 - a2_1)) + a2_1)));
            vec3 f0_ = mix(vec3(0.04), s_2.base.xyz, vec3(s_2.base.w));
            vec3 fresnel = (f0_ + ((vec3(1.0) - f0_) * pow((1.0 - vh_1), 5.0)));
            float weight = ((spread * light) / (max((2.0 * (gv + gl)), 1e-12) * s_2.way.w));
            result = vec4(min(((s_2.light.xyz * fresnel) * min(weight, cap)), vec3(cap)), s_2.light.w);
        }
    }
    vec4 _e181 = result;
    b_out[i] = _e181;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
struct Mirrored {
    vec4 scene;
    vec4 now;
    vec4 new;
    uvec4 right;
};
layout(std430, binding = 0) readonly buffer Block0 { Mirrored b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    vec4 result_1 = vec4(0.0);
    bool local_20 = false;
    bool local_21 = false;
    Params params = b_params;
    uint i = id_8.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Mirrored s_2 = b_inputs[i];
    result_1 = s_2.scene;
    if (((((s_2.right.x == 1u) && (s_2.right.y == 1u)) && (s_2.new.w > 0.0)) && (s_2.new.w <= 1.0))) {
        float _e35 = far();
        bool _e36 = colour_right(s_2.scene.xyz, _e35);
        local_20 = _e36;
    } else {
        local_20 = false;
    }
    bool _e38 = local_20;
    if (_e38) {
        float _e43 = far();
        bool _e44 = colour_right(s_2.new.xyz, _e43);
        local_21 = _e44;
    } else {
        local_21 = false;
    }
    bool _e46 = local_21;
    if (((((((_e46 && (s_2.now.x >= 0.0)) && (s_2.now.x <= s_2.scene.x)) && (s_2.now.y >= 0.0)) && (s_2.now.y <= s_2.scene.y)) && (s_2.now.z >= 0.0)) && (s_2.now.z <= s_2.scene.z))) {
        result_1 = vec4(((s_2.scene.xyz - s_2.now.xyz) + mix(s_2.now.xyz, s_2.new.xyz, vec3((s_2.new.w * params.settings.x)))), s_2.scene.w);
    }
    vec4 _e102 = result_1;
    b_out[i] = _e102;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct TexelQuery {
    vec4 uv;
    vec4 size;
    vec4 levels;
    uvec4 right;
};
struct Page {
    uvec4 key;
    vec4 urgent;
};
struct Pages {
    uvec4 counts;
    uvec4 layers;
};
layout(std430, binding = 0) readonly buffer Block0 { TexelQuery b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_weights[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Page b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Pages b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float level_of(TexelQuery q, float finest, float coarsest) {
    bool local_25 = false;
    bool local_26 = false;
    bool local_27 = false;
    float width = q.uv.z;
    float slope = q.uv.w;
    vec4 s_1 = q.size;
    if ((width >= 0.0)) {
        float _e12 = far();
        local_25 = (width <= _e12);
    } else {
        local_25 = false;
    }
    bool _e15 = local_25;
    if ((((_e15 && (slope >= 0.0)) && (slope <= 1000000.0)) && (s_1.x >= 0.0))) {
        float _e29 = far();
        local_26 = (s_1.x <= _e29);
    } else {
        local_26 = false;
    }
    bool _e32 = local_26;
    if ((_e32 && (s_1.y > 0.0))) {
        float _e40 = far();
        local_27 = (s_1.y <= _e40);
    } else {
        local_27 = false;
    }
    bool _e43 = local_27;
    if (!(((((((((_e43 && (s_1.z >= 0.0)) && (s_1.z <= 1.0)) && (s_1.w >= 1.0)) && (s_1.w <= 65536.0)) && (abs(q.levels.x) <= 16.0)) && (finest >= 0.0)) && (coarsest >= finest)) && (coarsest <= 32.0)))) {
        return -1.0;
    }
    float level_1 = ((((log2(max((width + (slope * s_1.x)), 1e-20)) + log2(s_1.y)) + log2(s_1.w)) - log2(max(s_1.z, 0.001))) + q.levels.x);
    return clamp(level_1, finest, coarsest);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    uvec4 a_1 = uvec4(0u);
    uvec4 b = uvec4(0u);
    float first = 0.0;
    float second_1 = 0.0;
    bool local_22 = false;
    Pages params = b_params;
    uint i = id_9.x;
    uvec4 c_4 = params.counts;
    if ((i >= c_4.x)) {
        return;
    }
    TexelQuery q_2 = b_queries[i];
    float weight = b_weights[i];
    float _e18 = level_of(q_2, 0.0, float((c_4.w - 1u)));
    if (((((q_2.right.x == 1u) && (q_2.right.y < params.layers.x)) && (_e18 >= 0.0)) && (weight > 0.0))) {
        float _e47 = far();
        local_22 = (weight <= _e47);
    } else {
        local_22 = false;
    }
    bool _e50 = local_22;
    if (((_e50 && (abs(q_2.uv.x) <= 100000000.0)) && (abs(q_2.uv.y) <= 100000000.0))) {
        uint x = min((c_4.y - 1u), uint((clamp(q_2.uv.x, 0.0, 1.0) * float(c_4.y))));
        uint y = min((c_4.z - 1u), uint((clamp(q_2.uv.y, 0.0, 1.0) * float(c_4.z))));
        uint low = uint(floor(_e18));
        uint high = uint(ceil(_e18));
        a_1 = uvec4(low, (x >> uint(low)), (y >> uint(low)), q_2.right.y);
        b = uvec4(high, (x >> uint(high)), (y >> uint(high)), q_2.right.y);
        first = weight;
        second_1 = ((low == high) ? 0.0 : weight);
    }
    uvec4 _e115 = a_1;
    b_out[(i * 2u)].key = _e115;
    float _e121 = first;
    b_out[(i * 2u)].urgent = vec4(_e121, 0.0, 0.0, 0.0);
    uvec4 _e133 = b;
    b_out[((i * 2u) + 1u)].key = _e133;
    float _e141 = second_1;
    b_out[((i * 2u) + 1u)].urgent = vec4(_e141, 0.0, 0.0, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct TexelQuery {
    vec4 uv;
    vec4 size;
    vec4 levels;
    uvec4 right;
};
layout(binding = 4) uniform highp sampler2D t_picture;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) readonly buffer Block0 { TexelQuery b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool texel_right(TexelQuery q_1, float level) {
    return ((((q_1.right.x == 1u) && (level >= 0.0)) && (abs(q_1.uv.x) <= 1000000.0)) && (abs(q_1.uv.y) <= 1000000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    vec4 result_2 = vec4(0.0);
    uint i = id_10.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    TexelQuery q_2 = b_queries[i];
    float _e14 = level_of(q_2, q_2.levels.y, q_2.levels.z);
    bool _e18 = texel_right(q_2, _e14);
    if (_e18) {
        vec4 _e23 = textureLod(t_picture, vec2(q_2.uv.xy), _e14);
        result_2 = _e23;
    }
    vec4 _e26 = result_2;
    b_out[i] = _e26;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct TexelQuery {
    vec4 uv;
    vec4 size;
    vec4 levels;
    uvec4 right;
};
layout(binding = 4) uniform highp sampler2DArray t_pictures;

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_11 = gl_GlobalInvocationID;
    vec4 result_3 = vec4(0.0);
    Counts params = b_params;
    uint i = id_11.x;
    if ((i >= params.counts.x)) {
        return;
    }
    TexelQuery q_2 = b_queries[i];
    float _e14 = level_of(q_2, q_2.levels.y, q_2.levels.z);
    bool _e18 = texel_right(q_2, _e14);
    if ((_e18 && (q_2.right.y < params.counts.y))) {
        vec4 _e32 = textureLod(t_pictures, vec3(q_2.uv.xy, int(q_2.right.y)), _e14);
        result_3 = _e32;
    }
    vec4 _e35 = result_3;
    b_out[i] = _e35;
    return;
}

)")};

inline Kernel nearest() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8}), 4};
}

inline Kernel places() {
    return {joined(kMetal, {0, 4, 9, 10, 5, 6, 7, 11}),
            joined(kGlsl, {0, 9, 10, 11, 5, 6, 7, 12}), 3};
}

inline Kernel materialsOf() {
    return {joined(kMetal, {0, 12, 13, 5, 14, 15, 16, 17}),
            joined(kGlsl, {0, 13, 14, 15, 5, 16, 17, 18, 19}), 3};
}

inline Kernel surfaces() {
    return {joined(kMetal, {0, 18, 19, 5, 14, 15, 6, 7, 20}),
            joined(kGlsl, {0, 20, 21, 5, 6, 7, 16, 17, 22}), 2};
}

inline Kernel darken() {
    return {joined(kMetal, {0, 21, 22, 23, 24}),
            joined(kGlsl, {0, 23, 24, 25, 26}), 2};
}

inline Kernel mirrorRays() {
    return {joined(kMetal, {0, 25, 26, 3, 5, 6, 7, 27, 28}),
            joined(kGlsl, {0, 27, 28, 29, 5, 6, 7, 30, 31}), 3};
}

inline Kernel mirrorInputs() {
    return {joined(kMetal, {0, 26, 29, 30, 5, 31}),
            joined(kGlsl, {0, 32, 33, 34, 35, 36, 5, 37}), 5};
}

inline Kernel mirrorLight() {
    return {joined(kMetal, {0, 30, 23, 6, 7, 14, 15, 16, 32}),
            joined(kGlsl, {0, 38, 39, 25, 6, 7, 16, 17, 18, 40}), 2};
}

inline Kernel mirrorInto() {
    return {joined(kMetal, {0, 33, 23, 15, 16, 34}),
            joined(kGlsl, {0, 41, 39, 25, 17, 18, 42}), 2};
}

inline Kernel pagesOf() {
    return {joined(kMetal, {0, 35, 36, 37, 16, 38, 39}),
            joined(kGlsl, {0, 43, 44, 45, 46, 18, 47, 48}), 3};
}

inline Kernel texels() {
    return {joined(kMetal, {0, 35, 5, 16, 38, 40, 41}),
            joined(kGlsl, {49, 50, 51, 52, 53, 18, 47, 54, 55}), 2, 64, 1, 0, 1};
}

inline Kernel layerTexels() {
    return {joined(kMetal, {0, 35, 5, 16, 38, 40, 42}),
            joined(kGlsl, {49, 56, 51, 52, 53, 18, 47, 54, 57}), 2, 64, 1, 0, 1};
}

} // namespace nemi::compute::mixed_surface
