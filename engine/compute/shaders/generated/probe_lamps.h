// Made by tools/fledge/shaders.py from probe_lamps.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::probe_lamps {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Surface {
    float4 place;
    float4 normal;
    float4 base;
    float4 direct;
    float4 glow;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lamp {
    float4 place;
    float4 way;
    float4 colour;
    float4 shape;
    uint4 kind;
};

)"),
NEMI_MSL_SOURCE(R"(struct Candidate {
    float4 from;
    float4 way;
    float4 light;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 batch;
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Surface* surfaces [[buffer(0)]], const device Lamp* lamps [[buffer(1)]], device Candidate* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.batch.y * params.batch.w)) {
        return;
    }
    uint s = params.batch.x + i / params.batch.w;
    uint j = params.batch.z + (i % params.batch.w);
    float3 p = surfaces[s].place.xyz;
    float3 n = surfaces[s].normal.xyz;
    uint lamp = j;
    float bias_ = params.settings.x;
    bool right = true;
    float4 from = float4(0.0f);
    float4 way = float4(0.0f);
    float4 light = float4(0.0f);
    if (right) {
        Lamp l = lamps[lamp];
        float3 target = l.place.xyz;
        if (l.kind.x == 3u) {
            target = target + l.way.xyz * clamp(dot(p - target, l.way.xyz), -l.way.w, l.way.w);
        }
        float3 d = target - p;
        float long_ = length(d);
        if ((long_ > 2.0f * bias_) && (long_ < l.place.w)) {
            float3 to = d / long_;
            float cosine = max(dot(n, to), 0.0f);
            float t = long_ / l.place.w;
            float a = 1.0f - t * t;
            float share = a * a / max(long_ * long_, max(l.shape.x * l.shape.x, 0.0001f));
            if (l.kind.x == 1u) {
                float c = clamp(((-dot(to, l.way.xyz)) - l.shape.z) / max(l.shape.y - l.shape.z, 1e-5f), 0.0f, 1.0f);
                share = share * (c * c * (3.0f - 2.0f * c));
            }
            float3 start = p + n * bias_;
            float3 ray = target - start;
            float far = length(ray) - bias_;
            if (((cosine > 0.0f) && (far > 0.0f)) && (share > 0.0f)) {
                from = float4(start, 1.0f);
                way = float4(normalize(ray), far);
                light = float4(l.colour.xyz * l.colour.w * share * cosine, select(0.0f, 1.0f, l.kind.y != 0u));
            }
        }
    }
    out[i].from = from;
    out[i].way = way;
    out[i].light = light;
}

)"),
NEMI_MSL_SOURCE(R"(struct Cell {
    int4 place;
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(int3 a, int3 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    return a.z < b.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int cell_of_buf0(const device Cell* cells, float3 p, float size_, uint count) {
    float3 q = floor(p / size_);
    float edge = float(1048576.0f);
    if (((!(size_ > 0.0f)) || (!(((abs(q.x) <= edge) && (abs(q.y) <= edge)) && (abs(q.z) <= edge)))) || (count > 2147483647u)) {
        return -2;
    }
    int3 k = int3(int3(q));
    uint low = uint(0);
    uint high = count;
    for (int i = 0, i_end1 = 32; i < i_end1; i++) {
        if (low >= high) {
            break;
        }
        uint middle = low + (high - low) / 2u;
        int3 c = cells[middle].place.xyz;
        if (((c.x == k.x) && (c.y == k.y)) && (c.z == k.z)) {
            return int(middle);
        }
        if (before(k, c)) {
            high = middle;
        } else {
            low = middle + 1u;
        }
    }
    return -1;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Surface* surfaces [[buffer(0)]], const device Lamp* lamps [[buffer(1)]], device Candidate* out [[buffer(2)]], const device Cell* cells [[buffer(3)]], const device uint* indices [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= (params.batch.y * params.batch.w)) {
        return;
    }
    uint s = params.batch.x + i / params.batch.w;
    uint j = params.batch.z + (i % params.batch.w);
    float3 p = surfaces[s].place.xyz;
    float3 n = surfaces[s].normal.xyz;
    uint lamp = j;
    float bias_ = params.settings.x;
    bool right = true;
    {
        bias_ = params.settings.y;
        lamp = ~uint(0);
        int c = cell_of_buf0(cells, p, params.settings.x, params.counts.y);
        if (c == (-2)) {
            lamp = j;
        } else if (j < params.counts.z) {
            if (j < params.counts.w) {
                lamp = indices[j];
            }
        } else if (c >= 0) {
            uint k = j - params.counts.z;
            uint first = uint(cells[c].place.w);
            if (((k < cells[c].count.x) && (first < params.counts.w)) && (k < (params.counts.w - first))) {
                lamp = indices[first + k];
            }
        }
        right = lamp < params.counts.x;
    }
    float4 from = float4(0.0f);
    float4 way = float4(0.0f);
    float4 light = float4(0.0f);
    if (right) {
        Lamp l = lamps[lamp];
        float3 target = l.place.xyz;
        if (l.kind.x == 3u) {
            target = target + l.way.xyz * clamp(dot(p - target, l.way.xyz), -l.way.w, l.way.w);
        }
        float3 d = target - p;
        float long_ = length(d);
        if ((long_ > 2.0f * bias_) && (long_ < l.place.w)) {
            float3 to = d / long_;
            float cosine = max(dot(n, to), 0.0f);
            float t = long_ / l.place.w;
            float a = 1.0f - t * t;
            float share = a * a / max(long_ * long_, max(l.shape.x * l.shape.x, 0.0001f));
            if (l.kind.x == 1u) {
                float c = clamp(((-dot(to, l.way.xyz)) - l.shape.z) / max(l.shape.y - l.shape.z, 1e-5f), 0.0f, 1.0f);
                share = share * (c * c * (3.0f - 2.0f * c));
            }
            float3 start = p + n * bias_;
            float3 ray = target - start;
            float far = length(ray) - bias_;
            if (((cosine > 0.0f) && (far > 0.0f)) && (share > 0.0f)) {
                from = float4(start, 1.0f);
                way = float4(normalize(ray), far);
                light = float4(l.colour.xyz * l.colour.w * share * cosine, select(0.0f, 1.0f, l.kind.y != 0u));
            }
        }
    }
    out[i].from = from;
    out[i].way = way;
    out[i].light = light;
}

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from;
    float4 way;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Candidate* candidates [[buffer(0)]], device Ray* out [[buffer(1)]], device atomic_uint* count [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Candidate c = candidates[i];
    if ((!(((c.from.w > 0.0f) && (c.way.w > 0.0f)) && (c.light.w > 0.0f))) || (!(dot(c.light.xyz, c.light.xyz) > 0.0f))) {
        return;
    }
    uint place = (atomic_fetch_add_explicit(&count[0], 1u, memory_order_relaxed) + 1u) - 1u;
    if (place >= params.counts.y) {
        return;
    }
    out[place].from = c.from;
    out[place].way = c.way;
    out[place].source = uint4(i, 0u, 0u, 0u);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Candidate* candidates [[buffer(0)]], device float* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Candidate c = candidates[i];
    out[i] = select(-1.0f, 1.0f, ((c.from.w <= 0.0f) || (c.light.w <= 0.0f)) || (dot(c.light.xyz, c.light.xyz) <= 0.0f));
}

)"),
NEMI_MSL_SOURCE(R"(struct Found {
    float4 place;
    float4 normal;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(struct Scatter {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Candidate* candidates [[buffer(0)]], const device Found* found [[buffer(1)]], const device uint* count [[buffer(2)]], device float* out [[buffer(3)]], constant Scatter& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= min(count[0], params.counts.y)) {
        return;
    }
    uint j = found[i].source.x;
    if (j >= params.counts.x) {
        return;
    }
    Candidate c = candidates[j];
    if ((c.from.w <= 0.0f) || (c.light.w <= 0.0f)) {
        return;
    }
    float state = found[i].place.y;
    float seen = float(-1.0f);
    if ((c.way.w > 0.0f) && (params.settings.x > 0.0f)) {
        if (state == 1.0f) {
            seen = 0.0f;
        }
        if ((state == 2.0f) && (c.way.w <= params.settings.x)) {
            seen = 1.0f;
        }
    }
    out[j] = seen;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Candidate* candidates [[buffer(0)]], const device float* seen [[buffer(1)]], device float4* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    float3 sum = float3(0.0f);
    float known = float(0.0f);
    float total = float(0.0f);
    for (uint j = 0u, j_end1 = params.counts.y; j < j_end1; j++) {
        uint k = (i * params.counts.y) + j;
        Candidate c = candidates[k];
        if (c.from.w <= 0.0f) {
            continue;
        }
        float3 light = max(c.light.xyz, float3(0.0f));
        float energy = dot(light, float3(0.2126f, 0.7152f, 0.0722f));
        total += energy;
        float v = seen[k];
        if ((v >= 0.0f) && (v <= 1.0f)) {
            known += energy;
            sum = sum + light * v;
        }
    }
    out[i * 2u] = float4(sum, known);
    out[(i * 2u) + 1u] = float4(total, 0.0f, 0.0f, 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* sums [[buffer(0)]], device float4* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    uint k = (params.counts.x + i) * 2u;
    bool first = params.counts.z != 0u;
    out[k] = select(out[k], float4(0.0f), first) + sums[i * 2u];
    out[k + 1u] = select(out[k + 1u], float4(0.0f), first) + sums[(i * 2u) + 1u];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float4* sums [[buffer(0)]], const device Surface* surfaces [[buffer(1)]], device Surface* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    uint j = params.counts.x + i;
    Surface s = surfaces[j];
    float4 a = sums[j * 2u];
    float total = sums[(j * 2u) + 1u].x;
    float sure = float(1.0f);
    if (total > 0.0f) {
        sure = clamp(a.w / total, 0.0f, 1.0f);
    }
    out[j].place = s.place;
    out[j].normal = s.normal;
    out[j].base = float4(s.base.xyz, select(s.base.w, 0.0f, sure < 0.99999f));
    out[j].direct = float4(a.xyz, sure);
    out[j].glow = s.glow;
}

)"),
NEMI_MSL_SOURCE(R"(struct Query {
    float4 place;
    float4 normal;
    float4 out_way;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lighting {
    float4 base;
    float4 direct;
    float4 glow;
};

)"),
NEMI_MSL_SOURCE(R"(struct Lookup {
    uint4 counts;
    uint4 who;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite3(float3 v) {
    uint e = uint(2139095040);
    return (((as_type<uint>(v.x) & e) != e) && ((as_type<uint>(v.y) & e) != e)) && ((as_type<uint>(v.z) & e) != e);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Query* queries [[buffer(0)]], const device Cell* cells [[buffer(1)]], const device uint* indices [[buffer(2)]], const device Surface* surfaces [[buffer(3)]], device Lighting* out [[buffer(4)]], constant Lookup& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    float4 base = float4(0.0f);
    float4 direct = float4(0.0f);
    float4 glow = float4(0.0f);
    Query q = queries[i];
    float3 f = floor(q.place.xyz / params.settings.x);
    float edge = float(1048576.0f);
    if ((((((((((((q.place.w > 0.0f) && (q.normal.w > 0.0f)) && (q.who.y == params.who.x)) && (q.who.z == params.who.y)) && (q.who.w == params.who.z)) && finite3(q.place.xyz)) && finite3(q.normal.xyz)) && finite3(float3(q.place.w, q.normal.w, 0.0f))) && finite3(f)) && (abs(f.x) <= edge)) && (abs(f.y) <= edge)) && (abs(f.z) <= edge)) {
        int3 c = int3(int3(f));
        uint h = ((uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u)) ^ (uint(c.z) * 83492791u);
        uint mask = params.counts.y - 1u;
        uint slot = (h ^ (h >> 16)) & mask;
        for (int k = 0, k_end1 = 32; k < k_end1; k++) {
            int4 place = cells[slot].place;
            uint count = cells[slot].count.x;
            slot = (slot + 1u) & mask;
            if (count == 0u) {
                break;
            }
            if (((place.x != c.x) || (place.y != c.y)) || (place.z != c.z)) {
                continue;
            }
            uint first = uint(place.w);
            if (((first > params.counts.z) || (count > (params.counts.z - first))) || (count > params.who.w)) {
                break;
            }
            float best = float(0.0f);
            for (uint j = 0u, j_end2 = count; j < j_end2; j++) {
                uint n = indices[first + j];
                if (n >= params.counts.w) {
                    continue;
                }
                float r = surfaces[n].place.w;
                float d = length(q.place.xyz - surfaces[n].place.xyz);
                float facing = dot(q.normal.xyz, surfaces[n].normal.xyz);
                if (((r <= 0.0f) || (d >= r)) || (facing <= params.settings.y)) {
                    continue;
                }
                float score = (1.0f - d / r) * clamp((facing - params.settings.y) / (1.0f - params.settings.y), 0.0f, 1.0f) * surfaces[n].normal.w * surfaces[n].base.w;
                if (score > best) {
                    best = score;
                    base = float4(surfaces[n].base.xyz, score);
                    direct = surfaces[n].direct;
                    glow = surfaces[n].glow;
                }
            }
            break;
        }
    }
    out[i].base = base;
    out[i].direct = direct;
    out[i].glow = glow;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Surface {
    vec4 place;
    vec4 normal;
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Lamp {
    vec4 place;
    vec4 way;
    vec4 colour;
    vec4 shape;
    uvec4 kind;
};
struct Candidate {
    vec4 from;
    vec4 way;
    vec4 light;
};
struct Params {
    uvec4 batch;
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Lamp b_lamps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Candidate b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint lamp = 0u;
    float bias = 0.0;
    bool right = true;
    vec4 from = vec4(0.0);
    vec4 way = vec4(0.0);
    vec4 light = vec4(0.0);
    vec3 target = vec3(0.0);
    float share = 0.0;
    Params params = b_params;
    uint i = id.x;
    if ((i >= (params.batch.y * params.batch.w))) {
        return;
    }
    uint s = (params.batch.x + (i / params.batch.w));
    uint _e19 = params.batch.w;
    uint j_2 = (params.batch.z + (i - _e19 * (i / _e19)));
    vec4 _e25 = b_surfaces[s].place;
    vec3 p = _e25.xyz;
    vec4 _e30 = b_surfaces[s].normal;
    vec3 n = _e30.xyz;
    lamp = j_2;
    bias = params.settings.x;
    bool _e48 = right;
    if (_e48) {
        uint _e50 = lamp;
        Lamp l = b_lamps[_e50];
        target = l.place.xyz;
        if ((l.kind.x == 3u)) {
            vec3 _e60 = target;
            vec3 _e63 = target;
            target = (_e60 + (l.way.xyz * clamp(dot((p - _e63), l.way.xyz), -(l.way.w), l.way.w)));
        }
        vec3 _e76 = target;
        vec3 d = (_e76 - p);
        float long_ = length(d);
        float _e79 = bias;
        if (((long_ > (2.0 * _e79)) && (long_ < l.place.w))) {
            vec3 to = (d / vec3(long_));
            float cosine = max(dot(n, to), 0.0);
            float t = (long_ / l.place.w);
            float a = (1.0 - (t * t));
            share = ((a * a) / max((long_ * long_), max((l.shape.x * l.shape.x), 0.0001)));
            if ((l.kind.x == 1u)) {
                float c = clamp(((-(dot(to, l.way.xyz)) - l.shape.z) / max((l.shape.y - l.shape.z), 1e-5)), 0.0, 1.0);
                float _e132 = share;
                share = (_e132 * ((c * c) * (3.0 - (2.0 * c))));
            }
            float _e140 = bias;
            vec3 start = (p + (n * _e140));
            vec3 _e143 = target;
            vec3 ray = (_e143 - start);
            float _e146 = bias;
            float far = (length(ray) - _e146);
            float _e153 = share;
            if ((((cosine > 0.0) && (far > 0.0)) && (_e153 > 0.0))) {
                from = vec4(start, 1.0);
                way = vec4(normalize(ray), far);
                float _e166 = share;
                light = vec4((((l.colour.xyz * l.colour.w) * _e166) * cosine), ((l.kind.y != 0u) ? 1.0 : 0.0));
            }
        }
    }
    vec4 _e180 = from;
    b_out[i].from = _e180;
    vec4 _e184 = way;
    b_out[i].way = _e184;
    vec4 _e188 = light;
    b_out[i].light = _e188;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Cell {
    ivec4 place;
    uvec4 count;
};
struct Surface {
    vec4 place;
    vec4 normal;
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Lamp {
    vec4 place;
    vec4 way;
    vec4 colour;
    vec4 shape;
    uvec4 kind;
};
struct Candidate {
    vec4 from;
    vec4 way;
    vec4 light;
};
struct Params {
    uvec4 batch;
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Cell b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool before(ivec3 a, ivec3 b) {
    if ((a.x != b.x)) {
        return (a.x < b.x);
    }
    if ((a.y != b.y)) {
        return (a.y < b.y);
    }
    return (a.z < b.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(int cell_of_buf0_(vec3 p, float size, uint count) {
    bool local_4 = false;
    uint low = 0u;
    uint high = 0u;
    int i = 0;
    vec3 q = floor((p / vec3(size)));
    if (!(!((size > 0.0)))) {
        local_4 = !((((abs(q.x) <= 1048576.0) && (abs(q.y) <= 1048576.0)) && (abs(q.z) <= 1048576.0)));
    } else {
        local_4 = true;
    }
    bool _e26 = local_4;
    if ((_e26 || (count > 2147483647u))) {
        return -2;
    }
    ivec3 k_1 = ivec3(ivec3(q));
    high = count;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e72 = i;
            i = (_e72 + 1);
        }
        loop_init = false;
        int _e39 = i;
        if ((_e39 < 32)) {
        } else {
            break;
        }
        {
            uint _e41 = low;
            uint _e42 = high;
            if ((_e41 >= _e42)) {
                break;
            }
            uint _e44 = low;
            uint _e45 = high;
            uint _e46 = low;
            uint middle = (_e44 + ((_e45 - _e46) / 2u));
            ivec4 _e54 = b_cells[middle].place;
            ivec3 c = _e54.xyz;
            if ((((c.x == k_1.x) && (c.y == k_1.y)) && (c.z == k_1.z))) {
                return int(middle);
            }
            bool _e68 = before(k_1, c);
            if (_e68) {
                high = middle;
            } else {
                low = (middle + 1u);
            }
        }
    }
    return -1;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint lamp = 0u;
    float bias = 0.0;
    bool right = true;
    vec4 from = vec4(0.0);
    vec4 way = vec4(0.0);
    vec4 light = vec4(0.0);
    vec3 target = vec3(0.0);
    float share = 0.0;
    Params params = b_params;
    uint i_1 = id.x;
    if ((i_1 >= (params.batch.y * params.batch.w))) {
        return;
    }
    uint s = (params.batch.x + (i_1 / params.batch.w));
    uint _e19 = params.batch.w;
    uint j_2 = (params.batch.z + (i_1 - _e19 * (i_1 / _e19)));
    vec4 _e25 = b_surfaces[s].place;
    vec3 p_1 = _e25.xyz;
    vec4 _e30 = b_surfaces[s].normal;
    vec3 n = _e30.xyz;
    lamp = j_2;
    bias = params.settings.x;
    {
        bias = params.settings.y;
        lamp = 4294967295u;
        int _e45 = cell_of_buf0_(p_1, params.settings.x, params.counts.y);
        if ((_e45 == -2)) {
            lamp = j_2;
        } else {
            if ((j_2 < params.counts.z)) {
                if ((j_2 < params.counts.w)) {
                    uint _e56 = b_indices[j_2];
                    lamp = _e56;
                }
            } else {
                if ((_e45 >= 0)) {
                    uint k_2 = (j_2 - params.counts.z);
                    int _e66 = b_cells[_e45].place.w;
                    uint first = uint(_e66);
                    uint _e72 = b_cells[_e45].count.x;
                    if ((((k_2 < _e72) && (first < params.counts.w)) && (k_2 < (params.counts.w - first)))) {
                        uint _e86 = b_indices[(first + k_2)];
                        lamp = _e86;
                    }
                }
            }
        }
        uint _e87 = lamp;
        right = (_e87 < params.counts.x);
    }
    bool _e100 = right;
    if (_e100) {
        uint _e102 = lamp;
        Lamp l = b_lamps[_e102];
        target = l.place.xyz;
        if ((l.kind.x == 3u)) {
            vec3 _e112 = target;
            vec3 _e115 = target;
            target = (_e112 + (l.way.xyz * clamp(dot((p_1 - _e115), l.way.xyz), -(l.way.w), l.way.w)));
        }
        vec3 _e128 = target;
        vec3 d = (_e128 - p_1);
        float long_ = length(d);
        float _e131 = bias;
        if (((long_ > (2.0 * _e131)) && (long_ < l.place.w))) {
            vec3 to = (d / vec3(long_));
            float cosine = max(dot(n, to), 0.0);
            float t = (long_ / l.place.w);
            float a_1 = (1.0 - (t * t));
            share = ((a_1 * a_1) / max((long_ * long_), max((l.shape.x * l.shape.x), 0.0001)));
            if ((l.kind.x == 1u)) {
                float c_1 = clamp(((-(dot(to, l.way.xyz)) - l.shape.z) / max((l.shape.y - l.shape.z), 1e-5)), 0.0, 1.0);
                float _e184 = share;
                share = (_e184 * ((c_1 * c_1) * (3.0 - (2.0 * c_1))));
            }
            float _e192 = bias;
            vec3 start = (p_1 + (n * _e192));
            vec3 _e195 = target;
            vec3 ray = (_e195 - start);
            float _e198 = bias;
            float far = (length(ray) - _e198);
            float _e205 = share;
            if ((((cosine > 0.0) && (far > 0.0)) && (_e205 > 0.0))) {
                from = vec4(start, 1.0);
                way = vec4(normalize(ray), far);
                float _e218 = share;
                light = vec4((((l.colour.xyz * l.colour.w) * _e218) * cosine), ((l.kind.y != 0u) ? 1.0 : 0.0));
            }
        }
    }
    vec4 _e232 = from;
    b_out[i_1].from = _e232;
    vec4 _e236 = way;
    b_out[i_1].way = _e236;
    vec4 _e240 = light;
    b_out[i_1].light = _e240;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Candidate {
    vec4 from;
    vec4 way;
    vec4 light;
};
struct Ray {
    vec4 from;
    vec4 way;
    uvec4 source;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { Candidate b_candidates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Ray b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Counts params = b_params;
    uint i = id_1.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Candidate c = b_candidates[i];
    if ((!((((c.from.w > 0.0) && (c.way.w > 0.0)) && (c.light.w > 0.0))) || !((dot(c.light.xyz, c.light.xyz) > 0.0)))) {
        return;
    }
    uint _e37 = atomicAdd(b_count[0], 1u);
    uint place = ((_e37 + 1u) - 1u);
    if ((place >= params.counts.y)) {
        return;
    }
    b_out[place].from = c.from;
    b_out[place].way = c.way;
    b_out[place].source = uvec4(i, 0u, 0u, 0u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Candidate {
    vec4 from;
    vec4 way;
    vec4 light;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { Candidate b_candidates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint i = id_2.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    Candidate c = b_candidates[i];
    b_out[i] = ((((c.from.w <= 0.0) || (c.light.w <= 0.0)) || (dot(c.light.xyz, c.light.xyz) <= 0.0)) ? 1.0 : -1.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Candidate {
    vec4 from;
    vec4 way;
    vec4 light;
};
struct Found {
    vec4 place;
    vec4 normal;
    uvec4 source;
};
struct Scatter {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Candidate b_candidates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Found b_found[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { float b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Scatter b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    float seen = -1.0;
    Scatter params = b_params;
    uint i = id_3.x;
    uint _e6 = b_count[0];
    if ((i >= min(_e6, params.counts.y))) {
        return;
    }
    uint j_2 = b_found[i].source.x;
    if ((j_2 >= params.counts.x)) {
        return;
    }
    Candidate c = b_candidates[j_2];
    if (((c.from.w <= 0.0) || (c.light.w <= 0.0))) {
        return;
    }
    float state = b_found[i].place.y;
    if (((c.way.w > 0.0) && (params.settings.x > 0.0))) {
        if ((state == 1.0)) {
            seen = 0.0;
        }
        if (((state == 2.0) && (c.way.w <= params.settings.x))) {
            seen = 1.0;
        }
    }
    float _e61 = seen;
    b_out[j_2] = _e61;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { float b_seen[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    vec3 sum = vec3(0.0);
    float known = 0.0;
    float total = 0.0;
    uint j = 0u;
    Counts params = b_params;
    uint i = id_4.x;
    if ((i >= params.counts.x)) {
        return;
    }
    uint j_end1_ = params.counts.y;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e58 = j;
            j = (_e58 + 1u);
        }
        loop_init = false;
        uint _e18 = j;
        if ((_e18 < j_end1_)) {
        } else {
            break;
        }
        {
            uint _e23 = j;
            uint k_1 = ((i * params.counts.y) + _e23);
            Candidate c = b_candidates[k_1];
            if ((c.from.w <= 0.0)) {
                continue;
            }
            vec3 light_1 = max(c.light.xyz, vec3(0.0));
            float energy = dot(light_1, vec3(0.2126, 0.7152, 0.0722));
            float _e42 = total;
            total = (_e42 + energy);
            float v_1 = b_seen[k_1];
            if (((v_1 >= 0.0) && (v_1 <= 1.0))) {
                float _e52 = known;
                known = (_e52 + energy);
                vec3 _e54 = sum;
                sum = (_e54 + (light_1 * v_1));
            }
        }
    }
    vec3 _e64 = sum;
    float _e65 = known;
    b_out[(i * 2u)] = vec4(_e64, _e65);
    float _e73 = total;
    b_out[((i * 2u) + 1u)] = vec4(_e73, 0.0, 0.0, 0.0);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_sums[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    Counts params = b_params;
    uint i = id_5.x;
    if ((i >= params.counts.y)) {
        return;
    }
    uint k_1 = ((params.counts.x + i) * 2u);
    bool first = (params.counts.z != 0u);
    vec4 _e20 = b_out[k_1];
    vec4 _e28 = b_sums[(i * 2u)];
    b_out[k_1] = ((first ? vec4(0.0) : _e20) + _e28);
    vec4 _e38 = b_out[(k_1 + 1u)];
    vec4 _e48 = b_sums[((i * 2u) + 1u)];
    b_out[(k_1 + 1u)] = ((first ? vec4(0.0) : _e38) + _e48);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Surface {
    vec4 place;
    vec4 normal;
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { vec4 b_sums[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Surface b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    float sure = 1.0;
    Counts params = b_params;
    uint i = id_6.x;
    if ((i >= params.counts.y)) {
        return;
    }
    uint j_2 = (params.counts.x + i);
    Surface s = b_surfaces[j_2];
    vec4 a = b_sums[(j_2 * 2u)];
    float total_1 = b_sums[((j_2 * 2u) + 1u)].x;
    if ((total_1 > 0.0)) {
        sure = clamp((a.w / total_1), 0.0, 1.0);
    }
    b_out[j_2].place = s.place;
    b_out[j_2].normal = s.normal;
    float _e50 = sure;
    b_out[j_2].base = vec4(s.base.xyz, ((_e50 < 0.99999) ? 0.0 : s.base.w));
    float _e60 = sure;
    b_out[j_2].direct = vec4(a.xyz, _e60);
    b_out[j_2].glow = s.glow;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Surface {
    vec4 place;
    vec4 normal;
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Cell {
    ivec4 place;
    uvec4 count;
};
struct Query {
    vec4 place;
    vec4 normal;
    vec4 out_way;
    uvec4 who;
};
struct Lighting {
    vec4 base;
    vec4 direct;
    vec4 glow;
};
struct Lookup {
    uvec4 counts;
    uvec4 who;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Cell b_cells[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { Lighting b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Lookup b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite3_(vec3 v) {
    bool local_4 = false;
    bool local_5 = false;
    if (((floatBitsToUint(v.x) & 2139095040u) != 2139095040u)) {
        local_4 = ((floatBitsToUint(v.y) & 2139095040u) != 2139095040u);
    } else {
        local_4 = false;
    }
    bool _e13 = local_4;
    if (_e13) {
        local_5 = ((floatBitsToUint(v.z) & 2139095040u) != 2139095040u);
    } else {
        local_5 = false;
    }
    bool _e21 = local_5;
    return _e21;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    vec4 base = vec4(0.0);
    vec4 direct = vec4(0.0);
    vec4 glow = vec4(0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    uint slot = 0u;
    int k = 0;
    float best = 0.0;
    uint j_1 = 0u;
    Lookup params = b_params;
    uint i = id_7.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Query q = b_queries[i];
    vec3 f = floor((q.place.xyz / vec3(params.settings.x)));
    if ((((((q.place.w > 0.0) && (q.normal.w > 0.0)) && (q.who.y == params.who.x)) && (q.who.z == params.who.y)) && (q.who.w == params.who.z))) {
        bool _e58 = finite3_(q.place.xyz);
        local = _e58;
    } else {
        local = false;
    }
    bool _e60 = local;
    if (_e60) {
        bool _e65 = finite3_(q.normal.xyz);
        local_1 = _e65;
    } else {
        local_1 = false;
    }
    bool _e67 = local_1;
    if (_e67) {
        bool _e76 = finite3_(vec3(q.place.w, q.normal.w, 0.0));
        local_2 = _e76;
    } else {
        local_2 = false;
    }
    bool _e78 = local_2;
    if (_e78) {
        bool _e81 = finite3_(f);
        local_3 = _e81;
    } else {
        local_3 = false;
    }
    bool _e83 = local_3;
    if ((((_e83 && (abs(f.x) <= 1048576.0)) && (abs(f.y) <= 1048576.0)) && (abs(f.z) <= 1048576.0))) {
        ivec3 c = ivec3(ivec3(f));
        uint h = (((uint(c.x) * 73856093u) ^ (uint(c.y) * 19349663u)) ^ (uint(c.z) * 83492791u));
        uint mask = (params.counts.y - 1u);
        slot = ((h ^ (h >> 16u)) & mask);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e259 = k;
                k = (_e259 + 1);
            }
            loop_init = false;
            int _e124 = k;
            if ((_e124 < 32)) {
            } else {
                break;
            }
            {
                uint _e127 = slot;
                ivec4 place = b_cells[_e127].place;
                uint _e132 = slot;
                uint j_end3_ = b_cells[_e132].count.x;
                uint _e137 = slot;
                slot = ((_e137 + 1u) & mask);
                if ((j_end3_ == 0u)) {
                    break;
                }
                if ((((place.x != c.x) || (place.y != c.y)) || (place.z != c.z))) {
                    continue;
                }
                uint first = uint(place.w);
                if ((((first > params.counts.z) || (j_end3_ > (params.counts.z - first))) || (j_end3_ > params.who.w))) {
                    break;
                }
                best = 0.0;
                j_1 = 0u;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        uint _e256 = j_1;
                        j_1 = (_e256 + 1u);
                    }
                    loop_init_1 = false;
                    uint _e172 = j_1;
                    if ((_e172 < j_end3_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e175 = j_1;
                        uint n = b_indices[(first + _e175)];
                        if ((n >= params.counts.w)) {
                            continue;
                        }
                        float r = b_surfaces[n].place.w;
                        vec4 _e192 = b_surfaces[n].place;
                        float d = length((q.place.xyz - _e192.xyz));
                        vec4 _e201 = b_surfaces[n].normal;
                        float facing = dot(q.normal.xyz, _e201.xyz);
                        if ((((r <= 0.0) || (d >= r)) || (facing <= params.settings.y))) {
                            continue;
                        }
                        float _e231 = b_surfaces[n].normal.w;
                        float _e237 = b_surfaces[n].base.w;
                        float score = ((((1.0 - (d / r)) * clamp(((facing - params.settings.y) / (1.0 - params.settings.y)), 0.0, 1.0)) * _e231) * _e237);
                        float _e239 = best;
                        if ((score > _e239)) {
                            best = score;
                            vec4 _e244 = b_surfaces[n].base;
                            base = vec4(_e244.xyz, score);
                            vec4 _e250 = b_surfaces[n].direct;
                            direct = _e250;
                            vec4 _e254 = b_surfaces[n].glow;
                            glow = _e254;
                        }
                    }
                }
                break;
            }
        }
    }
    vec4 _e264 = base;
    b_out[i].base = _e264;
    vec4 _e268 = direct;
    b_out[i].direct = _e268;
    vec4 _e272 = glow;
    b_out[i].glow = _e272;
    return;
}

)")};

inline Kernel fromLamps() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5}), 3};
}

inline Kernel fromNearLamps() {
    return {joined(kMetal, {0, 6, 1, 2, 3, 4, 7, 8, 9}),
            joined(kGlsl, {0, 6, 2, 3, 7, 8, 4, 9, 10, 11}), 5};
}

inline Kernel shadowRays() {
    return {joined(kMetal, {0, 3, 10, 11, 12}),
            joined(kGlsl, {0, 12, 13, 14, 15, 16}), 3};
}

inline Kernel beforeShadows() {
    return {joined(kMetal, {0, 3, 11, 13}),
            joined(kGlsl, {0, 17, 18, 15, 19}), 2};
}

inline Kernel shadows() {
    return {joined(kMetal, {0, 3, 14, 15, 16}),
            joined(kGlsl, {0, 20, 21, 22, 23, 24, 25}), 4};
}

inline Kernel sumUp() {
    return {joined(kMetal, {0, 3, 11, 17}),
            joined(kGlsl, {0, 17, 26, 27, 15, 28}), 3};
}

inline Kernel addSums() {
    return {joined(kMetal, {0, 11, 18}),
            joined(kGlsl, {0, 29, 30, 15, 31}), 2};
}

inline Kernel publish() {
    return {joined(kMetal, {0, 1, 11, 19}),
            joined(kGlsl, {0, 32, 33, 34, 15, 35}), 3};
}

inline Kernel surfacesOf() {
    return {joined(kMetal, {0, 20, 6, 1, 21, 22, 23, 24}),
            joined(kGlsl, {0, 36, 37, 38, 39, 40, 41, 42, 43}), 5};
}

} // namespace nemi::compute::probe_lamps
