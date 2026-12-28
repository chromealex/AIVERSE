// Made by tools/fledge/shaders.py from field_trace.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::field_trace {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from;
    float4 way;
};

)"),
NEMI_MSL_SOURCE(R"(struct Eight {
    bool right;
    float value;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    bool found;
    float value;
    float error;
    uint state;
};

)"),
NEMI_MSL_SOURCE(R"(struct Level {
    float4 origin;
    uint4 shape;
};

)"),
NEMI_MSL_SOURCE(R"(struct Page {
    uint4 identity;
    uint4 facts;
};

)"),
NEMI_MSL_SOURCE(R"(struct Clip {
    uint4 counts;
    uint4 limits;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(struct Hit {
    float4 place;
    uint4 status;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float far() {
    return as_type<float>(uint(2139095039));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_ray(Ray r, float long_) {
    return ((((long_ > 0.0f) && (long_ < far())) && (r.from.w >= 0.0f)) && (r.from.w < far())) && (r.way.w > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Eight decoded(uint word, uint half_, uint state, float scale) {
    Eight none = Eight{false, 0.0f};
    uint bits = (word >> (16u * half_)) & 65535u;
    if (!((scale > 0.0f) && (scale < far()))) {
        return none;
    }
    float v = float(bits) * scale;
    if (state == 1u) {
        if (bits > 32767u) {
            return none;
        }
    } else {
        if ((state != 5u) || ((bits > 32760u) && (bits < 32776u))) {
            return none;
        }
        if (bits >= 32768u) {
            v = float(int(bits) - 65536) * scale;
        }
    }
    return Eight{abs(v) < far(), v};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample no_sample() {
    return Sample{false, 0.0f, 0.0f, 0u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float safe_step(float v, float error, float steepest, uint state) {
    if (!(((((abs(v) < far()) && (error >= 0.0f)) && (error < far())) && (steepest > 0.0f)) && (steepest < far()))) {
        return 0.0f;
    }
    if (state == 5u) {
        return max(0.0f, abs(v) - error) / steepest;
    }
    if (state == 1u) {
        return max(0.0f, v - error) / steepest;
    }
    return 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Eight between_buf0(const device uint* words, uint first, uint last, uint n, uint3 b, float3 f, uint state, float scale) {
    float s[8];
    for (int i_1 = 0; i_1 < 8; i_1++) { s[i_1] = float(0.0f); }
    for (uint k = 0u, k_end2 = uint(8); k < k_end2; k++) {
        uint index = (b.x + (k & 1u)) + (n * ((b.y + ((k >> 1) & 1u)) + (n * (b.z + ((k >> 2) & 1u)))));
        uint at = first + index / 2u;
        if (at >= last) {
            return Eight{false, 0.0f};
        }
        Eight d = decoded(words[at], index % 2u, state, scale);
        if (!d.right) {
            return d;
        }
        s[k] = d.value;
    }
    float low = mix(mix(s[0], s[1], f.x), mix(s[2], s[3], f.x), f.y);
    float high = mix(mix(s[4], s[5], f.x), mix(s[6], s[7], f.x), f.y);
    return Eight{true, mix(low, high, f.z)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample sampled_buf1(const device uint* words, const device Level* levels, const device Page* pages, const device uint4* identities, const device uint* revisions, Clip params, float3 p, bool with_sign) {
    for (uint l = 0u, l_end3 = params.counts.y; l < l_end3; l++) {
        Level level_ = levels[l];
        uint side = level_.shape.x;
        uint cells = level_.shape.z;
        float span = level_.origin.w * float(cells);
        if (((!(span > 0.0f)) || (side < 2u)) || (side > 64u)) {
            continue;
        }
        float3 q = (p - level_.origin.xyz) / span;
        float end = float(side);
        if (!((((((q.x >= 0.0f) && (q.y >= 0.0f)) && (q.z >= 0.0f)) && (q.x < end)) && (q.y < end)) && (q.z < end))) {
            continue;
        }
        uint3 brick = uint3(uint3(floor(q)));
        uint index = (((brick.z * side) + brick.y) * side) + brick.x;
        if ((level_.shape.y >= params.counts.z) || (index >= (params.counts.z - level_.shape.y))) {
            continue;
        }
        uint at = level_.shape.y + index;
        Page page = pages[at];
        uint4 who = page.identity;
        uint4 expected = identities[at];
        uint revision = revisions[at];
        if (((((who.x != expected.x) || (who.y != expected.y)) || (who.z != expected.z)) || (who.x >= params.counts.w)) || ((who.y == 0u) && (who.z == 0u))) {
            continue;
        }
        if ((who.w != 5u) && (with_sign || (who.w != 1u))) {
            continue;
        }
        if ((((((expected.w == 0u) && (revision == 0u)) || (page.facts.z != expected.w)) || (page.facts.w != revision)) || (cells < 4u)) || (cells > 32u)) {
            continue;
        }
        uint n = cells + 3u;
        uint each = (((n * n) * n) + 1u) / 2u;
        if (who.x >= params.limits.y / each) {
            continue;
        }
        float error = as_type<float>(page.facts.y) + params.settings.y;
        if (!((error >= 0.0f) && (error < far()))) {
            continue;
        }
        float3 local = (q - float3(float3(brick))) * float(cells) + float3(1.0f);
        uint3 b = uint3(uint3(floor(local)));
        if (((b.x >= (n - 1u)) || (b.y >= (n - 1u))) || (b.z >= (n - 1u))) {
            continue;
        }
        Eight v = between_buf0(words, who.x * each, params.limits.y, n, b, local - float3(float3(b)), who.w, as_type<float>(page.facts.x));
        if (v.right) {
            return Sample{true, v.value, error, who.w};
        }
    }
    return no_sample();
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device Ray* rays [[buffer(1)]], device Hit* hits [[buffer(2)]], const device Level* levels [[buffer(3)]], const device Page* pages [[buffer(4)]], const device uint4* identities [[buffer(5)]], const device uint* revisions [[buffer(6)]], constant Clip& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Ray ray = rays[i];
    float long_ = length(ray.way.xyz);
    float t = float(0.0f);
    float v = float(0.0f);
    uint status = uint(0);
    uint steps = uint(0);
    if (right_ray(ray, long_)) {
        float3 way = ray.way.xyz / long_;
        for (uint j = 0u, j_end4 = params.limits.x; j < j_end4; j++) {
            steps = j + 1u;
            Sample s = sampled_buf1(words, levels, pages, identities, revisions, params, ray.from.xyz + way * t, false);
            if (!s.found) {
                break;
            }
            v = s.value;
            float go = safe_step(v, s.error, params.settings.x, s.state);
            if (go <= ray.way.w) {
                status = 1u;
                break;
            }
            if (go > ray.from.w - t) {
                t = ray.from.w;
                status = 2u;
                break;
            }
            if (!(t + go > t)) {
                break;
            }
            t += go;
            if ((j + 1u) == params.limits.x) {
                status = 3u;
            }
        }
    }
    hits[i] = Hit{float4(t, v, 0.0f, 0.0f), uint4(status, steps, 0u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(struct Volume {
    float4 origin;
    float4 settings;
    uint4 counts;
    uint4 limits;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device Ray* rays [[buffer(1)]], device Hit* hits [[buffer(2)]], constant Volume& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.y) {
        return;
    }
    Ray ray = rays[i];
    float long_ = length(ray.way.xyz);
    uint n = params.counts.x;
    float end = float(n - 1u);
    float spacing = params.origin.w;
    float t = float(0.0f);
    float v = float(0.0f);
    uint status = uint(0);
    uint steps = uint(0);
    if (right_ray(ray, long_)) {
        float3 way = ray.way.xyz / long_;
        for (uint j = 0u, j_end3 = params.limits.x; j < j_end3; j++) {
            steps = j + 1u;
            float3 p = (ray.from.xyz + way * t - params.origin.xyz) / spacing + float3(1.0f);
            if (!((((((p.x >= 0.0f) && (p.y >= 0.0f)) && (p.z >= 0.0f)) && (p.x < end)) && (p.y < end)) && (p.z < end))) {
                break;
            }
            uint3 b = uint3(uint3(floor(p)));
            Eight s = between_buf0(words, params.counts.z, params.limits.y, n, b, p - float3(float3(b)), params.counts.w, params.settings.x);
            if (!s.right) {
                break;
            }
            v = s.value;
            float go = safe_step(v, params.settings.y, params.settings.z, params.counts.w);
            if (go <= ray.way.w) {
                status = 1u;
                break;
            }
            float out = far();
            for (int k = 0, k_end4 = 3; k < k_end4; k++) {
                if (way[k] > 0.0f) {
                    out = min(out, (end - p[k]) * spacing / way[k]);
                }
                if (way[k] < 0.0f) {
                    out = min(out, (-p[k]) * spacing / way[k]);
                }
            }
            float by = min(go, out);
            if (by > ray.from.w - t) {
                t = ray.from.w;
                status = 2u;
                break;
            }
            if (!((by > 0.0f) && (t + by > t))) {
                break;
            }
            t += by;
            if (by >= out) {
                break;
            }
            if ((j + 1u) == params.limits.x) {
                status = 3u;
            }
        }
    }
    hits[i] = Hit{float4(t, v, 0.0f, 0.0f), uint4(status, steps, 0u, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool right_range(float2 v) {
    return ((v.x <= v.y) && (v.x >= (-far()))) && (v.y <= far());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int side_of(float2 v) {
    if (!right_range(v)) {
        return 0;
    }
    return select(select(0, -1, v.y < 0.0f), 1, v.x > 0.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 range_buf2(const device uint* words, const device Level* levels, const device Page* pages, const device uint4* identities, const device uint* revisions, Clip params, float3 p) {
    Sample s = sampled_buf1(words, levels, pages, identities, revisions, params, p, true);
    if (!s.found) {
        return float2(1.0f, -1.0f);
    }
    return float2(s.value - s.error, s.value + s.error);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* words [[buffer(0)]], const device Ray* rays [[buffer(1)]], device Hit* hits [[buffer(2)]], const device Level* levels [[buffer(3)]], const device Page* pages [[buffer(4)]], const device uint4* identities [[buffer(5)]], const device uint* revisions [[buffer(6)]], constant Clip& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Ray ray = rays[i];
    Hit hit = hits[i];
    float long_ = length(ray.way.xyz);
    float t = hit.place.x;
    float3 normal = float3(0.0f);
    uint flags = uint(0);
    float low = max(0.0f, t - params.settings.z);
    float high = min(ray.from.w, t + params.settings.z);
    if (((((hit.status.x == 1u) && (long_ > 0.0f)) && (long_ < far())) && (high > low)) && (params.settings.w > 0.0f)) {
        float3 way = ray.way.xyz / long_;
        int first = side_of(range_buf2(words, levels, pages, identities, revisions, params, ray.from.xyz + way * low));
        if ((first != 0) && (side_of(range_buf2(words, levels, pages, identities, revisions, params, ray.from.xyz + way * high)) == (-first))) {
            flags = 1u;
            for (uint j = 0u, j_end4 = params.limits.z; j < j_end4; j++) {
                float middle = low + (high - low) * 0.5f;
                if ((!((middle > low) && (middle < high))) || (high - low <= ray.way.w)) {
                    break;
                }
                int side = side_of(range_buf2(words, levels, pages, identities, revisions, params, ray.from.xyz + way * middle));
                if (side == 0) {
                    break;
                }
                if (side == first) {
                    low = middle;
                } else {
                    high = middle;
                }
            }
            t = low + (high - low) * 0.5f;
            if (high - low <= ray.way.w) {
                flags = flags | 2u;
            }
            float3 p = ray.from.xyz + way * t;
            float3 least = float3(0.0f);
            float3 most = float3(0.0f);
            bool known = true;
            for (int k = 0, k_end5 = 3; k < k_end5; k++) {
                float3 step_ = float3(0.0f);
                step_[k] = params.settings.w;
                float2 a = range_buf2(words, levels, pages, identities, revisions, params, p + step_);
                float2 b = range_buf2(words, levels, pages, identities, revisions, params, p - step_);
                if ((!right_range(a)) || (!right_range(b))) {
                    known = false;
                }
                least[k] = a.x - b.y;
                most[k] = a.y - b.x;
            }
            float3 way_out = least * 0.5f + most * 0.5f;
            float size_ = length(way_out);
            if (((known && (size_ > 0.0f)) && (size_ < far())) && (length(most * 0.5f - least * 0.5f) <= 0.25f * size_)) {
                normal = way_out / size_;
                flags = flags | 4u;
            }
        }
    }
    hits[i] = Hit{float4(t, normal), uint4(hit.status.xy, flags, 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(struct Answer {
    float4 place;
    uint4 validity;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 count;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Hit* hits [[buffer(0)]], device Answer* results [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.count.x) {
        return;
    }
    Hit h = hits[i];
    bool there = (h.status.x == 1u) && ((h.status.z & 1u) != 0u);
    uint hit = select(uint(0), uint(1), there);
    bool normal = there && ((h.status.z & 6u) == 6u);
    results[i] = Answer{float4(h.place.x, select(float3(0.0f), h.place.yzw, normal)), uint4(select(hit, uint(1), h.status.x == 2u), hit, select(uint(0), uint(1), normal), hit)};
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Ray {
    vec4 from;
    vec4 way;
};
struct Eight {
    bool right;
    float value;
};
struct Sample {
    bool found;
    float value;
    float error;
    uint state;
};
struct Level {
    vec4 origin;
    uvec4 shape;
};
struct Page {
    uvec4 identity;
    uvec4 facts;
};
struct Clip {
    uvec4 counts;
    uvec4 limits;
    vec4 settings;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Level b_levels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { Page b_pages[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uvec4 b_identities[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) readonly buffer Block6 { uint b_revisions[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Clip b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float far() {
    return uintBitsToFloat(2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_ray(Ray r, float long_) {
    bool local_4 = false;
    bool local_5 = false;
    if ((long_ > 0.0)) {
        float _e6 = far();
        local_4 = (long_ < _e6);
    } else {
        local_4 = false;
    }
    bool _e9 = local_4;
    if ((_e9 && (r.from.w >= 0.0))) {
        float _e19 = far();
        local_5 = (r.from.w < _e19);
    } else {
        local_5 = false;
    }
    bool _e22 = local_5;
    return (_e22 && (r.way.w > 0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Eight decoded(uint word, uint half_, uint state, float scale) {
    bool local_6 = false;
    float v_2 = 0.0;
    Eight none = Eight(false, 0.0);
    uint bits = ((word >> uint((16u * half_))) & 65535u);
    if ((scale > 0.0)) {
        float _e17 = far();
        local_6 = (scale < _e17);
    } else {
        local_6 = false;
    }
    bool _e20 = local_6;
    if (!(_e20)) {
        return none;
    }
    v_2 = (float(bits) * scale);
    if ((state == 1u)) {
        if ((bits > 32767u)) {
            return none;
        }
    } else {
        if (((state != 5u) || ((bits > 32760u) && (bits < 32776u)))) {
            return none;
        }
        if ((bits >= 32768u)) {
            v_2 = (float((int(bits) - 65536)) * scale);
        }
    }
    float _e44 = v_2;
    float _e46 = far();
    float _e48 = v_2;
    return Eight((abs(_e44) < _e46), _e48);
}

)"),
NEMI_COMPUTE_GLSL(R"(float safe_step(float v_3, float error, float steepest, uint state_1) {
    bool local_7 = false;
    bool local_8 = false;
    float _e5 = far();
    if (((abs(v_3) < _e5) && (error >= 0.0))) {
        float _e12 = far();
        local_7 = (error < _e12);
    } else {
        local_7 = false;
    }
    bool _e15 = local_7;
    if ((_e15 && (steepest > 0.0))) {
        float _e21 = far();
        local_8 = (steepest < _e21);
    } else {
        local_8 = false;
    }
    bool _e24 = local_8;
    if (!(_e24)) {
        return 0.0;
    }
    if ((state_1 == 5u)) {
        return (max(0.0, (abs(v_3) - error)) / steepest);
    }
    if ((state_1 == 1u)) {
        return (max(0.0, (v_3 - error)) / steepest);
    }
    return 0.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(Eight between_buf0_(uint first, uint last, uint n, uvec3 b, vec3 f, uint state_2, float scale_1) {
    float s[8] = float[8](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    uint k_2 = 0u;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e64 = k_2;
            k_2 = (_e64 + 1u);
        }
        loop_init = false;
        uint _e20 = k_2;
        if ((_e20 < 8u)) {
        } else {
            break;
        }
        {
            uint _e23 = k_2;
            uint _e28 = k_2;
            uint _e35 = k_2;
            uint index = ((b.x + (_e23 & 1u)) + (n * ((b.y + ((_e28 >> 1u) & 1u)) + (n * (b.z + ((_e35 >> 2u) & 1u))))));
            uint at = (first + (index / 2u));
            if ((at >= last)) {
                return Eight(false, 0.0);
            }
            uint _e54 = b_words[at];
            Eight _e57 = decoded(_e54, (index - 2u * (index / 2u)), state_2, scale_1);
            if (!(_e57.right)) {
                return _e57;
            }
            uint _e60 = k_2;
            s[_e60] = _e57.value;
        }
    }
    float _e67 = s[0];
    float _e69 = s[1];
    float _e73 = s[2];
    float _e75 = s[3];
    float low_1 = mix(mix(_e67, _e69, f.x), mix(_e73, _e75, f.x), f.y);
    float _e81 = s[4];
    float _e83 = s[5];
    float _e87 = s[6];
    float _e89 = s[7];
    float high_1 = mix(mix(_e81, _e83, f.x), mix(_e87, _e89, f.x), f.y);
    return Eight(true, mix(low_1, high_1, f.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample sampled_buf1_(Clip params, vec3 p, bool with_sign) {
    uint l = 0u;
    bool local_9 = false;
    uint l_end3_ = params.counts.y;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e216 = l;
            l = (_e216 + 1u);
        }
        loop_init_1 = false;
        uint _e7 = l;
        if ((_e7 < l_end3_)) {
        } else {
            break;
        }
        {
            uint _e10 = l;
            Level level = b_levels[_e10];
            uint side = level.shape.x;
            uint cells = level.shape.z;
            float span = (level.origin.w * float(cells));
            if (((!((span > 0.0)) || (side < 2u)) || (side > 64u))) {
                continue;
            }
            vec3 q = ((p - level.origin.xyz) / vec3(span));
            float end = float(side);
            if (!(((((((q.x >= 0.0) && (q.y >= 0.0)) && (q.z >= 0.0)) && (q.x < end)) && (q.y < end)) && (q.z < end)))) {
                continue;
            }
            uvec3 brick = uvec3(uvec3(floor(q)));
            uint index_1 = ((((brick.z * side) + brick.y) * side) + brick.x);
            if (((level.shape.y >= params.counts.z) || (index_1 >= (params.counts.z - level.shape.y)))) {
                continue;
            }
            uint at_1 = (level.shape.y + index_1);
            Page page = b_pages[at_1];
            uvec4 who = page.identity;
            uvec4 expected = b_identities[at_1];
            uint revision = b_revisions[at_1];
            if ((((((who.x != expected.x) || (who.y != expected.y)) || (who.z != expected.z)) || (who.x >= params.counts.w)) || ((who.y == 0u) && (who.z == 0u)))) {
                continue;
            }
            if (((who.w != 5u) && (with_sign || (who.w != 1u)))) {
                continue;
            }
            if (((((((expected.w == 0u) && (revision == 0u)) || (page.facts.z != expected.w)) || (page.facts.w != revision)) || (cells < 4u)) || (cells > 32u))) {
                continue;
            }
            uint n_3 = (cells + 3u);
            uint each = ((((n_3 * n_3) * n_3) + 1u) / 2u);
            if ((who.x >= (params.limits.y / each))) {
                continue;
            }
            float error_1 = (uintBitsToFloat(page.facts.y) + params.settings.y);
            if ((error_1 >= 0.0)) {
                float _e168 = far();
                local_9 = (error_1 < _e168);
            } else {
                local_9 = false;
            }
            bool _e171 = local_9;
            if (!(_e171)) {
                continue;
            }
            vec3 local_13 = (((q - vec3(vec3(brick))) * float(cells)) + vec3(1.0));
            uvec3 b_3 = uvec3(uvec3(floor(local_13)));
            if ((((b_3.x >= (n_3 - 1u)) || (b_3.y >= (n_3 - 1u))) || (b_3.z >= (n_3 - 1u)))) {
                continue;
            }
            Eight _e209 = between_buf0_((who.x * each), params.limits.y, n_3, b_3, (local_13 - vec3(vec3(b_3))), who.w, uintBitsToFloat(page.facts.x));
            if (_e209.right) {
                return Sample(true, _e209.value, error_1, who.w);
            }
        }
    }
    return Sample(false, 0.0, 0.0, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    float t = 0.0;
    float v = 0.0;
    uint status = 0u;
    uint steps = 0u;
    uint j = 0u;
    Clip params_3 = b_params;
    uint i = id.x;
    if ((i >= params_3.counts.x)) {
        return;
    }
    Ray ray = b_rays[i];
    float long_1 = length(ray.way.xyz);
    bool _e21 = right_ray(ray, long_1);
    if (_e21) {
        vec3 way = (ray.way.xyz / vec3(long_1));
        uint j_end4_ = params_3.limits.x;
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                uint _e78 = j;
                j = (_e78 + 1u);
            }
            loop_init_2 = false;
            uint _e30 = j;
            if ((_e30 < j_end4_)) {
            } else {
                break;
            }
            {
                uint _e32 = j;
                steps = (_e32 + 1u);
                float _e37 = t;
                Sample _e41 = sampled_buf1_(params_3, (ray.from.xyz + (way * _e37)), false);
                if (!(_e41.found)) {
                    break;
                }
                v = _e41.value;
                float _e45 = v;
                float _e50 = safe_step(_e45, _e41.error, params_3.settings.x, _e41.state);
                if ((_e50 <= ray.way.w)) {
                    status = 1u;
                    break;
                }
                float _e57 = t;
                if ((_e50 > (ray.from.w - _e57))) {
                    t = ray.from.w;
                    status = 2u;
                    break;
                }
                float _e63 = t;
                float _e65 = t;
                if (!(((_e63 + _e50) > _e65))) {
                    break;
                }
                float _e68 = t;
                t = (_e68 + _e50);
                uint _e70 = j;
                if (((_e70 + 1u) == params_3.limits.x)) {
                    status = 3u;
                }
            }
        }
    }
    float _e82 = t;
    float _e83 = v;
    uint _e87 = status;
    uint _e88 = steps;
    b_hits[i] = Hit(vec4(_e82, _e83, 0.0, 0.0), uvec4(_e87, _e88, 0u, 0u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Ray {
    vec4 from;
    vec4 way;
};
struct Eight {
    bool right;
    float value;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
struct Volume {
    vec4 origin;
    vec4 settings;
    uvec4 counts;
    uvec4 limits;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_words[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Volume b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Eight between_buf0_res(uint first_1, uint last_1, uint n_1, uvec3 b_1, vec3 f_1, uint state_3, float scale_2) {
    float s_1[8] = float[8](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    uint k_3 = 0u;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e64 = k_3;
            k_3 = (_e64 + 1u);
        }
        loop_init = false;
        uint _e20 = k_3;
        if ((_e20 < 8u)) {
        } else {
            break;
        }
        {
            uint _e23 = k_3;
            uint _e28 = k_3;
            uint _e35 = k_3;
            uint index = ((b_1.x + (_e23 & 1u)) + (n_1 * ((b_1.y + ((_e28 >> 1u) & 1u)) + (n_1 * (b_1.z + ((_e35 >> 2u) & 1u))))));
            uint at = (first_1 + (index / 2u));
            if ((at >= last_1)) {
                return Eight(false, 0.0);
            }
            uint _e54 = b_words[at];
            Eight _e57 = decoded(_e54, (index - 2u * (index / 2u)), state_3, scale_2);
            if (!(_e57.right)) {
                return _e57;
            }
            uint _e60 = k_3;
            s_1[_e60] = _e57.value;
        }
    }
    float _e67 = s_1[0];
    float _e69 = s_1[1];
    float _e73 = s_1[2];
    float _e75 = s_1[3];
    float low_1 = mix(mix(_e67, _e69, f_1.x), mix(_e73, _e75, f_1.x), f_1.y);
    float _e81 = s_1[4];
    float _e83 = s_1[5];
    float _e87 = s_1[6];
    float _e89 = s_1[7];
    float high_1 = mix(mix(_e81, _e83, f_1.x), mix(_e87, _e89, f_1.x), f_1.y);
    return Eight(true, mix(low_1, high_1, f_1.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    float t_1 = 0.0;
    float v_1 = 0.0;
    uint status_1 = 0u;
    uint steps_1 = 0u;
    uint j_1 = 0u;
    float out_ = 0.0;
    int k = 0;
    Volume params_3 = b_params;
    uint i = id_1.x;
    if ((i >= params_3.counts.y)) {
        return;
    }
    Ray ray = b_rays[i];
    float long_1 = length(ray.way.xyz);
    uint n_3 = params_3.counts.x;
    float end = float((n_3 - 1u));
    float spacing = params_3.origin.w;
    bool _e28 = right_ray(ray, long_1);
    if (_e28) {
        vec3 way = (ray.way.xyz / vec3(long_1));
        uint j_end7_ = params_3.limits.x;
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                uint _e172 = j_1;
                j_1 = (_e172 + 1u);
            }
            loop_init_1 = false;
            uint _e37 = j_1;
            if ((_e37 < j_end7_)) {
            } else {
                break;
            }
            {
                uint _e39 = j_1;
                steps_1 = (_e39 + 1u);
                float _e44 = t_1;
                vec3 p_3 = ((((ray.from.xyz + (way * _e44)) - params_3.origin.xyz) / vec3(spacing)) + vec3(1.0));
                if (!(((((((p_3.x >= 0.0) && (p_3.y >= 0.0)) && (p_3.z >= 0.0)) && (p_3.x < end)) && (p_3.y < end)) && (p_3.z < end)))) {
                    break;
                }
                uvec3 b_3 = uvec3(uvec3(floor(p_3)));
                Eight _e90 = between_buf0_res(params_3.counts.z, params_3.limits.y, n_3, b_3, (p_3 - vec3(vec3(b_3))), params_3.counts.w, params_3.settings.x);
                if (!(_e90.right)) {
                    break;
                }
                v_1 = _e90.value;
                float _e94 = v_1;
                float _e101 = safe_step(_e94, params_3.settings.y, params_3.settings.z, params_3.counts.w);
                if ((_e101 <= ray.way.w)) {
                    status_1 = 1u;
                    break;
                }
                float _e106 = far();
                out_ = _e106;
                k = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e140 = k;
                        k = (_e140 + 1);
                    }
                    loop_init_2 = false;
                    int _e111 = k;
                    if ((_e111 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e113 = k;
                        if ((way[_e113] > 0.0)) {
                            float _e117 = out_;
                            int _e118 = k;
                            int _e122 = k;
                            out_ = min(_e117, (((end - p_3[_e118]) * spacing) / way[_e122]));
                        }
                        int _e126 = k;
                        if ((way[_e126] < 0.0)) {
                            float _e130 = out_;
                            int _e131 = k;
                            int _e135 = k;
                            out_ = min(_e130, ((-(p_3[_e131]) * spacing) / way[_e135]));
                        }
                    }
                }
                float _e142 = out_;
                float by = min(_e101, _e142);
                float _e146 = t_1;
                if ((by > (ray.from.w - _e146))) {
                    t_1 = ray.from.w;
                    status_1 = 2u;
                    break;
                }
                float _e154 = t_1;
                float _e156 = t_1;
                if (!(((by > 0.0) && ((_e154 + by) > _e156)))) {
                    break;
                }
                float _e160 = t_1;
                t_1 = (_e160 + by);
                float _e162 = out_;
                if ((by >= _e162)) {
                    break;
                }
                uint _e164 = j_1;
                if (((_e164 + 1u) == params_3.limits.x)) {
                    status_1 = 3u;
                }
            }
        }
    }
    float _e176 = t_1;
    float _e177 = v_1;
    uint _e181 = status_1;
    uint _e182 = steps_1;
    b_hits[i] = Hit(vec4(_e176, _e177, 0.0, 0.0), uvec4(_e181, _e182, 0u, 0u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool right_range(vec2 v_4) {
    bool local_10 = false;
    bool local_11 = false;
    if ((v_4.x <= v_4.y)) {
        float _e7 = far();
        local_10 = (v_4.x >= -(_e7));
    } else {
        local_10 = false;
    }
    bool _e11 = local_10;
    if (_e11) {
        float _e15 = far();
        local_11 = (v_4.y <= _e15);
    } else {
        local_11 = false;
    }
    bool _e18 = local_11;
    return _e18;
}

)"),
NEMI_COMPUTE_GLSL(R"(int side_of(vec2 v_5) {
    bool _e1 = right_range(v_5);
    if (!(_e1)) {
        return 0;
    }
    return ((v_5.x > 0.0) ? 1 : ((v_5.y < 0.0) ? -1 : 0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Eight between_buf0_res_res(uint first_2, uint last_2, uint n_2, uvec3 b_2, vec3 f_2, uint state_4, float scale_3) {
    float s_2[8] = float[8](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    uint k_4 = 0u;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e64 = k_4;
            k_4 = (_e64 + 1u);
        }
        loop_init = false;
        uint _e20 = k_4;
        if ((_e20 < 8u)) {
        } else {
            break;
        }
        {
            uint _e23 = k_4;
            uint _e28 = k_4;
            uint _e35 = k_4;
            uint index = ((b_2.x + (_e23 & 1u)) + (n_2 * ((b_2.y + ((_e28 >> 1u) & 1u)) + (n_2 * (b_2.z + ((_e35 >> 2u) & 1u))))));
            uint at = (first_2 + (index / 2u));
            if ((at >= last_2)) {
                return Eight(false, 0.0);
            }
            uint _e54 = b_words[at];
            Eight _e57 = decoded(_e54, (index - 2u * (index / 2u)), state_4, scale_3);
            if (!(_e57.right)) {
                return _e57;
            }
            uint _e60 = k_4;
            s_2[_e60] = _e57.value;
        }
    }
    float _e67 = s_2[0];
    float _e69 = s_2[1];
    float _e73 = s_2[2];
    float _e75 = s_2[3];
    float low_1 = mix(mix(_e67, _e69, f_2.x), mix(_e73, _e75, f_2.x), f_2.y);
    float _e81 = s_2[4];
    float _e83 = s_2[5];
    float _e87 = s_2[6];
    float _e89 = s_2[7];
    float high_1 = mix(mix(_e81, _e83, f_2.x), mix(_e87, _e89, f_2.x), f_2.y);
    return Eight(true, mix(low_1, high_1, f_2.z));
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample sampled_buf1_res(Clip params_1, vec3 p_1, bool with_sign_1) {
    uint l_1 = 0u;
    bool local_12 = false;
    uint l_end11_ = params_1.counts.y;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            uint _e216 = l_1;
            l_1 = (_e216 + 1u);
        }
        loop_init_1 = false;
        uint _e7 = l_1;
        if ((_e7 < l_end11_)) {
        } else {
            break;
        }
        {
            uint _e10 = l_1;
            Level level = b_levels[_e10];
            uint side = level.shape.x;
            uint cells = level.shape.z;
            float span = (level.origin.w * float(cells));
            if (((!((span > 0.0)) || (side < 2u)) || (side > 64u))) {
                continue;
            }
            vec3 q = ((p_1 - level.origin.xyz) / vec3(span));
            float end = float(side);
            if (!(((((((q.x >= 0.0) && (q.y >= 0.0)) && (q.z >= 0.0)) && (q.x < end)) && (q.y < end)) && (q.z < end)))) {
                continue;
            }
            uvec3 brick = uvec3(uvec3(floor(q)));
            uint index_1 = ((((brick.z * side) + brick.y) * side) + brick.x);
            if (((level.shape.y >= params_1.counts.z) || (index_1 >= (params_1.counts.z - level.shape.y)))) {
                continue;
            }
            uint at_1 = (level.shape.y + index_1);
            Page page = b_pages[at_1];
            uvec4 who = page.identity;
            uvec4 expected = b_identities[at_1];
            uint revision = b_revisions[at_1];
            if ((((((who.x != expected.x) || (who.y != expected.y)) || (who.z != expected.z)) || (who.x >= params_1.counts.w)) || ((who.y == 0u) && (who.z == 0u)))) {
                continue;
            }
            if (((who.w != 5u) && (with_sign_1 || (who.w != 1u)))) {
                continue;
            }
            if (((((((expected.w == 0u) && (revision == 0u)) || (page.facts.z != expected.w)) || (page.facts.w != revision)) || (cells < 4u)) || (cells > 32u))) {
                continue;
            }
            uint n_3 = (cells + 3u);
            uint each = ((((n_3 * n_3) * n_3) + 1u) / 2u);
            if ((who.x >= (params_1.limits.y / each))) {
                continue;
            }
            float error_1 = (uintBitsToFloat(page.facts.y) + params_1.settings.y);
            if ((error_1 >= 0.0)) {
                float _e168 = far();
                local_12 = (error_1 < _e168);
            } else {
                local_12 = false;
            }
            bool _e171 = local_12;
            if (!(_e171)) {
                continue;
            }
            vec3 local_13 = (((q - vec3(vec3(brick))) * float(cells)) + vec3(1.0));
            uvec3 b_3 = uvec3(uvec3(floor(local_13)));
            if ((((b_3.x >= (n_3 - 1u)) || (b_3.y >= (n_3 - 1u))) || (b_3.z >= (n_3 - 1u)))) {
                continue;
            }
            Eight _e209 = between_buf0_res_res((who.x * each), params_1.limits.y, n_3, b_3, (local_13 - vec3(vec3(b_3))), who.w, uintBitsToFloat(page.facts.x));
            if (_e209.right) {
                return Sample(true, _e209.value, error_1, who.w);
            }
        }
    }
    return Sample(false, 0.0, 0.0, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 range_buf2_(Clip params_2, vec3 p_2) {
    Sample _e3 = sampled_buf1_res(params_2, p_2, true);
    if (!(_e3.found)) {
        return vec2(1.0, -1.0);
    }
    return vec2((_e3.value - _e3.error), (_e3.value + _e3.error));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    float t_2 = 0.0;
    vec3 normal = vec3(0.0);
    uint flags = 0u;
    float low = 0.0;
    float high = 0.0;
    bool local = false;
    bool local_1 = false;
    uint j_2 = 0u;
    vec3 least = vec3(0.0);
    vec3 most = vec3(0.0);
    bool known = true;
    int k_1 = 0;
    vec3 step_ = vec3(0.0);
    bool local_2 = false;
    bool local_3 = false;
    Clip params_3 = b_params;
    uint i = id_2.x;
    if ((i >= params_3.counts.x)) {
        return;
    }
    Ray ray = b_rays[i];
    Hit hit = b_hits[i];
    float long_1 = length(ray.way.xyz);
    t_2 = hit.place.x;
    float _e24 = t_2;
    low = max(0.0, (_e24 - params_3.settings.z));
    float _e33 = t_2;
    high = min(ray.from.w, (_e33 + params_3.settings.z));
    if (((hit.status.x == 1u) && (long_1 > 0.0))) {
        float _e48 = far();
        local = (long_1 < _e48);
    } else {
        local = false;
    }
    bool _e51 = local;
    float _e52 = high;
    float _e53 = low;
    if (((_e51 && (_e52 > _e53)) && (params_3.settings.w > 0.0))) {
        vec3 way = (ray.way.xyz / vec3(long_1));
        float _e67 = low;
        vec2 _e70 = range_buf2_(params_3, (ray.from.xyz + (way * _e67)));
        int _e71 = side_of(_e70);
        if ((_e71 != 0)) {
            float _e78 = high;
            vec2 _e81 = range_buf2_(params_3, (ray.from.xyz + (way * _e78)));
            int _e82 = side_of(_e81);
            local_1 = (_e82 == -(_e71));
        } else {
            local_1 = false;
        }
        bool _e86 = local_1;
        if (_e86) {
            flags = 1u;
            uint j_end12_ = params_3.limits.z;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    uint _e124 = j_2;
                    j_2 = (_e124 + 1u);
                }
                loop_init_2 = false;
                uint _e92 = j_2;
                if ((_e92 < j_end12_)) {
                } else {
                    break;
                }
                {
                    float _e94 = low;
                    float _e95 = high;
                    float _e96 = low;
                    float middle = (_e94 + ((_e95 - _e96) * 0.5));
                    float _e101 = low;
                    float _e103 = high;
                    float _e107 = high;
                    float _e108 = low;
                    if ((!(((middle > _e101) && (middle < _e103))) || ((_e107 - _e108) <= ray.way.w))) {
                        break;
                    }
                    vec2 _e118 = range_buf2_(params_3, (ray.from.xyz + (way * middle)));
                    int _e119 = side_of(_e118);
                    if ((_e119 == 0)) {
                        break;
                    }
                    if ((_e119 == _e71)) {
                        low = middle;
                    } else {
                        high = middle;
                    }
                }
            }
            float _e126 = low;
            float _e127 = high;
            float _e128 = low;
            t_2 = (_e126 + ((_e127 - _e128) * 0.5));
            float _e133 = high;
            float _e134 = low;
            if (((_e133 - _e134) <= ray.way.w)) {
                uint _e139 = flags;
                flags = (_e139 | 2u);
            }
            float _e144 = t_2;
            vec3 p_3 = (ray.from.xyz + (way * _e144));
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e194 = k_1;
                    k_1 = (_e194 + 1);
                }
                loop_init_3 = false;
                int _e158 = k_1;
                if ((_e158 < 3)) {
                } else {
                    break;
                }
                {
                    step_ = vec3(0.0);
                    int _e163 = k_1;
                    step_[_e163] = params_3.settings.w;
                    vec3 _e167 = step_;
                    vec2 _e169 = range_buf2_(params_3, (p_3 + _e167));
                    vec3 _e170 = step_;
                    vec2 _e172 = range_buf2_(params_3, (p_3 - _e170));
                    bool _e173 = right_range(_e169);
                    if (!(!(_e173))) {
                        bool _e178 = right_range(_e172);
                        local_2 = !(_e178);
                    } else {
                        local_2 = true;
                    }
                    bool _e181 = local_2;
                    if (_e181) {
                        known = false;
                    }
                    int _e183 = k_1;
                    least[_e183] = (_e169.x - _e172.y);
                    int _e188 = k_1;
                    most[_e188] = (_e169.y - _e172.x);
                }
            }
            vec3 _e196 = least;
            vec3 _e199 = most;
            vec3 way_out = ((_e196 * 0.5) + (_e199 * 0.5));
            float size = length(way_out);
            bool _e204 = known;
            if ((_e204 && (size > 0.0))) {
                float _e210 = far();
                local_3 = (size < _e210);
            } else {
                local_3 = false;
            }
            bool _e213 = local_3;
            vec3 _e214 = most;
            vec3 _e217 = least;
            if ((_e213 && (length(((_e214 * 0.5) - (_e217 * 0.5))) <= (0.25 * size)))) {
                normal = (way_out / vec3(size));
                uint _e228 = flags;
                flags = (_e228 | 4u);
            }
        }
    }
    float _e233 = t_2;
    vec3 _e234 = normal;
    uint _e238 = flags;
    b_hits[i] = Hit(vec4(_e233, _e234), uvec4(hit.status.xy, _e238, 0u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Hit {
    vec4 place;
    uvec4 status;
};
struct Answer {
    vec4 place;
    uvec4 validity;
};
struct Counts {
    uvec4 count;
};
layout(std430, binding = 0) readonly buffer Block0 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Answer b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint i = id_3.x;
    uint _e5 = b_params.count.x;
    if ((i >= _e5)) {
        return;
    }
    Hit h = b_hits[i];
    bool there = ((h.status.x == 1u) && ((h.status.z & 1u) != 0u));
    uint hit = (there ? 1u : 0u);
    bool normal_1 = (there && ((h.status.z & 6u) == 6u));
    b_results[i] = Answer(vec4(h.place.x, (normal_1 ? h.place.yzw : vec3(0.0))), uvec4(((h.status.x == 2u) ? 1u : hit), hit, (normal_1 ? 1u : 0u), hit));
    return;
}

)")};

inline Kernel traceLevels() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}), 7};
}

inline Kernel traceVolume() {
    return {joined(kMetal, {0, 1, 2, 7, 16, 8, 9, 10, 12, 13, 17}),
            joined(kGlsl, {0, 16, 2, 3, 17, 9, 10, 11, 12, 18, 19}), 3};
}

inline Kernel surface() {
    return {joined(kMetal, {0, 2, 3, 4, 5, 6, 1, 7, 8, 18, 19, 10, 11, 13, 14, 20, 21}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11, 20, 21, 22, 23, 24, 25}), 7};
}

inline Kernel answers() {
    return {joined(kMetal, {0, 7, 22, 23, 24}),
            joined(kGlsl, {0, 26, 27, 28, 29}), 2};
}

} // namespace nemi::compute::field_trace
