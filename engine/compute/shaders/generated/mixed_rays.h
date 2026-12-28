// Made by tools/fledge/shaders.py from mixed_rays.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mixed_rays {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Answer {
    float4 range;
    uint4 flags;
};

)"),
NEMI_MSL_SOURCE(R"(struct Counts {
    uint4 counts;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Answer* answers [[buffer(0)]], device Answer* out [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    bool blocked = false;
    bool clear = false;
    bool nearest = false;
    bool wrong = false;
    float low = float(0.0f);
    float high = float(0.0f);
    for (uint j = uint(0), j_end1 = 4u; j < j_end1; j++) {
        Answer a = answers[(i * 4u) + j];
        if (a.flags.w != 0u) {
            wrong = true;
            continue;
        }
        if ((a.flags.x != 1u) || (a.flags.y > 1u)) {
            continue;
        }
        if (a.flags.y == 0u) {
            clear = true;
            continue;
        }
        blocked = true;
        if ((((a.flags.z == 1u) && (a.range.x >= 0.0f)) && (a.range.y >= a.range.x)) && (a.range.y <= 1e20f)) {
            if (nearest) {
                low = max(low, a.range.x);
                high = min(high, a.range.y);
                if (low > high) {
                    wrong = true;
                }
            } else {
                low = a.range.x;
                high = a.range.y;
                nearest = true;
            }
        }
    }
    float4 range = float4(0.0f);
    uint4 flags = uint4(0u);
    if (wrong || (blocked && clear)) {
        flags.w = 1u;
    } else if (blocked) {
        flags = uint4(1u, 1u, select(uint(0), uint(1), nearest), 0u);
        if (nearest) {
            range = float4(low, high, 0.0f, 0.0f);
        }
    } else if (clear) {
        flags.x = 1u;
    }
    out[i].range = range;
    out[i].flags = flags;
}

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Answer* answers [[buffer(0)]], device Answer* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Answer a = answers[i];
    float4 range = float4(0.0f);
    uint4 flags = uint4(0u);
    if (a.flags.w != 0u) {
        flags.w = 1u;
    } else if ((a.flags.x == 1u) && (a.flags.y <= 1u)) {
        flags = uint4(1u, a.flags.y, 0u, 0u);
        if ((((((a.flags.y == 1u) && (a.flags.z == 1u)) && (a.range.x >= 0.0f)) && (a.range.y >= a.range.x)) && (a.range.y <= 1e20f)) && (a.range.y - a.range.x <= params.settings.x)) {
            range.x = a.range.x + (a.range.y - a.range.x) * 0.5f;
            flags.z = 1u;
        }
    }
    out[i].range = range;
    out[i].flags = flags;
}

)"),
NEMI_MSL_SOURCE(R"(struct Hit {
    float4 place;
    uint4 status;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from_far;
    float4 way_near;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Hit* hits [[buffer(0)]], const device Ray* rays [[buffer(1)]], device Answer* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    for (uint j = uint(0), j_end1 = 4u; j < j_end1; j++) {
        if (j != 1u) {
            out[(i * 4u) + j].range = float4(0.0f);
            out[(i * 4u) + j].flags = uint4(0u);
        }
    }
    float4 range = float4(0.0f);
    uint4 flags = uint4(0u);
    if (params.counts.y == 1u) {
        float t = hits[i].place.x;
        uint state = hits[i].status.x;
        float far = rays[i].from_far.w;
        if (((((state == 1u) && (t >= rays[i].way_near.w)) && (t <= far)) && (far > 0.0f)) && (far <= 1000000.0f)) {
            flags = uint4(1u, 1u, params.counts.z, 0u);
            if (params.counts.z == 1u) {
                range = float4(max(0.0f, t - params.settings.x), min(far, t + params.settings.x), 0.0f, 0.0f);
            }
        } else if ((state == 2u) && (params.counts.z == 1u)) {
            flags.x = 1u;
        }
    }
    out[(i * 4u) + 1u].range = range;
    out[(i * 4u) + 1u].flags = flags;
}

)"),
NEMI_MSL_SOURCE(R"(struct Lit {
    float4 screen;
    float4 cache;
    float4 sky;
    uint4 known;
};

)"),
NEMI_MSL_SOURCE(R"(struct LitOut {
    float4 light;
    uint4 state;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float huge() {
    return 3.402823e38f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool light_right(float4 c) {
    return (((((((c.x >= 0.0f) && (c.y >= 0.0f)) && (c.z >= 0.0f)) && (c.x < huge())) && (c.y < huge())) && (c.z < huge())) && (c.w > 0.0f)) && (c.w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Lit* inputs [[buffer(0)]], const device Answer* distances [[buffer(1)]], device LitOut* out [[buffer(2)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Lit a = inputs[i];
    uint4 b = distances[i].flags;
    bool near = a.known.x == 1u;
    bool far = b.x == 1u;
    bool near_blocked = a.known.y == 1u;
    bool wrong = (near && far) && (near_blocked != (b.y == 1u));
    bool known = (near || far) && (!wrong);
    bool blocked = known && ((near && near_blocked) || ((!near) && (b.y == 1u)));
    float4 light = float4(0.0f);
    uint source = uint(0);
    if (((((!wrong) && near) && near_blocked) && (a.known.z == 1u)) && light_right(a.screen)) {
        light = a.screen;
        source = 1u;
    } else if (light_right(a.cache)) {
        light = a.cache;
        source = 2u;
    } else if ((known && (!blocked)) && light_right(a.sky)) {
        light = a.sky;
        source = 3u;
    }
    out[i].light = light;
    out[i].state = uint4(select(uint(0), uint(1), known), select(uint(0), uint(1), blocked), source, select(uint(0), uint(1), wrong));
}

)"),
NEMI_MSL_SOURCE(R"(struct Receiver {
    float4 place;
    float4 normal;
    float4 light;
    float4 settings;
    uint4 mode;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool receiver_right(Receiver s, float long_) {
    float edge = float(1000000.0f);
    return ((((((((((((((s.mode.x <= 1u) && (long_ > 0.0f)) && (long_ < huge())) && (s.place.w > 0.0f)) && (s.place.w <= edge)) && (s.normal.w >= 0.0f)) && (s.normal.w < s.place.w)) && (s.settings.x > 0.0f)) && (s.settings.x < s.place.w)) && (abs(s.place.x) <= edge)) && (abs(s.place.y) <= edge)) && (abs(s.place.z) <= edge)) && (abs(s.light.x) <= edge)) && (abs(s.light.y) <= edge)) && (abs(s.light.z) <= edge);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Receiver* receivers [[buffer(0)]], device Ray* rays [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    uint own = i;
    Receiver s = receivers[own];
    float4 from_far = float4(0.0f);
    float4 way_near = float4(0.0f);
    float long_ = length(s.normal.xyz);
    if (receiver_right(s, long_)) {
        float3 n = s.normal.xyz / long_;
        float3 o = s.place.xyz + n * s.normal.w;
        bool lamp = s.mode.x != 0u;
        float3 d = select(s.light.xyz, s.light.xyz - o, lamp);
        float far = length(d);
        if ((far > 0.0f) && (far < huge())) {
            d = d / far;
            float limit = select(s.place.w, min(s.place.w, far - s.settings.x), lamp);
            bool right = true;
            if ((right && (dot(n, d) > 0.0f)) && (limit > s.settings.x)) {
                from_far = float4(o, limit);
                way_near = float4(d, s.settings.x);
            }
        }
    }
    rays[i].from_far = from_far;
    rays[i].way_near = way_near;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Receiver* receivers [[buffer(0)]], device Ray* rays [[buffer(1)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    uint own = i;
    {
        own = i / params.counts.y;
    }
    Receiver s = receivers[own];
    float4 from_far = float4(0.0f);
    float4 way_near = float4(0.0f);
    float long_ = length(s.normal.xyz);
    if (receiver_right(s, long_)) {
        float3 n = s.normal.xyz / long_;
        float3 o = s.place.xyz + n * s.normal.w;
        bool lamp = s.mode.x != 0u;
        float3 d = select(s.light.xyz, s.light.xyz - o, lamp);
        float far = length(d);
        if ((far > 0.0f) && (far < huge())) {
            d = d / far;
            float limit = select(s.place.w, min(s.place.w, far - s.settings.x), lamp);
            bool right = true;
            {
                float radius = s.light.w;
                right = ((radius >= 0.0f) && (radius <= 100000.0f)) && (lamp || (radius <= 1.0f));
                if (right) {
                    float3 axis = select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 0.0f, 1.0f), abs(d.z) < 0.999f);
                    float3 t = normalize(cross(axis, d));
                    float3 b = cross(d, t);
                    uint j = i % params.counts.y;
                    uint seed = own ^ (params.counts.z * 2654435769u);
                    seed = (seed ^ (seed >> 16)) * 2146121005u;
                    seed = seed ^ (seed >> 15);
                    float phi = 6.2831855f * (float(seed >> 8) / 16777216.0f + float(j) * 0.618034f);
                    float rho = sqrt((float(j) + 0.5f) / float(params.counts.y)) * radius;
                    float3 aside = (t * cos(phi) + b * sin(phi)) * rho;
                    if (lamp) {
                        float3 target = s.light.xyz + aside - o;
                        float l = length(target);
                        d = target / max(l, 1e-20f);
                        limit = min(s.place.w, l - s.settings.x);
                    } else {
                        d = normalize(d + aside);
                    }
                }
            }
            if ((right && (dot(n, d) > 0.0f)) && (limit > s.settings.x)) {
                from_far = float4(o, limit);
                way_near = float4(d, s.settings.x);
            }
        }
    }
    rays[i].from_far = from_far;
    rays[i].way_near = way_near;
}

)"),
NEMI_MSL_SOURCE(R"(struct Surface {
    float4 base;
    float4 glow;
    float4 direct;
    float4 before;
    uint4 right;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool shares_right(float4 c) {
    return (((((((c.x >= 0.0f) && (c.x <= 1.0f)) && (c.y >= 0.0f)) && (c.y <= 1.0f)) && (c.z >= 0.0f)) && (c.z <= 1.0f)) && (c.w >= 0.0f)) && (c.w <= 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Surface* surfaces [[buffer(0)]], device float4* out [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Surface s = surfaces[i];
    float cap = params.settings.y;
    float4 light = float4(0.0f);
    if ((((((((((s.right.x == 1u) && (s.right.y == 1u)) && light_right(s.direct)) && shares_right(s.base)) && (s.glow.x >= 0.0f)) && (s.glow.y >= 0.0f)) && (s.glow.z >= 0.0f)) && (s.glow.x <= cap)) && (s.glow.y <= cap)) && (s.glow.z <= cap)) {
        float3 falls = min(s.direct.xyz, float3(cap));
        if ((s.right.z == 1u) && light_right(s.before)) {
            falls = falls + min(s.before.xyz, float3(cap)) * params.settings.x;
        }
        light = float4(min(s.glow.xyz + s.base.xyz * (1.0f - s.base.w) * (falls * 0.31830987f), float3(cap)), s.direct.w);
    }
    out[i] = light;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 range;
    uvec4 flags;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { Answer b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Answer b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    bool blocked = false;
    bool clear = false;
    bool nearest = false;
    bool wrong = false;
    float low = 0.0;
    float high = 0.0;
    uint j = 0u;
    vec4 range = vec4(0.0);
    uvec4 flags = uvec4(0u);
    uint i = id.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e90 = j;
            j = (_e90 + 1u);
        }
        loop_init = false;
        uint _e22 = j;
        if ((_e22 < 4u)) {
        } else {
            break;
        }
        {
            uint _e27 = j;
            Answer a = b_answers[((i * 4u) + _e27)];
            if ((a.flags.w != 0u)) {
                wrong = true;
                continue;
            }
            if (((a.flags.x != 1u) || (a.flags.y > 1u))) {
                continue;
            }
            if ((a.flags.y == 0u)) {
                clear = true;
                continue;
            }
            blocked = true;
            if (((((a.flags.z == 1u) && (a.range.x >= 0.0)) && (a.range.y >= a.range.x)) && (a.range.y <= 1e20))) {
                bool _e71 = nearest;
                if (_e71) {
                    float _e72 = low;
                    low = max(_e72, a.range.x);
                    float _e76 = high;
                    high = min(_e76, a.range.y);
                    float _e80 = low;
                    float _e81 = high;
                    if ((_e80 > _e81)) {
                        wrong = true;
                    }
                } else {
                    low = a.range.x;
                    high = a.range.y;
                    nearest = true;
                }
            }
        }
    }
    bool _e98 = wrong;
    bool _e99 = blocked;
    bool _e100 = clear;
    if ((_e98 || (_e99 && _e100))) {
        flags.w = 1u;
    } else {
        bool _e105 = blocked;
        if (_e105) {
            bool _e110 = nearest;
            flags = uvec4(1u, 1u, (_e110 ? 1u : 0u), 0u);
            bool _e114 = nearest;
            if (_e114) {
                float _e115 = low;
                float _e116 = high;
                range = vec4(_e115, _e116, 0.0, 0.0);
            }
        } else {
            bool _e120 = clear;
            if (_e120) {
                flags.x = 1u;
            }
        }
    }
    vec4 _e126 = range;
    b_out[i].range = _e126;
    uvec4 _e130 = flags;
    b_out[i].flags = _e130;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 range;
    uvec4 flags;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Answer b_answers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 range_1 = vec4(0.0);
    uvec4 flags_1 = uvec4(0u);
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Answer a = b_answers[i];
    if ((a.flags.w != 0u)) {
        flags_1.w = 1u;
    } else {
        if (((a.flags.x == 1u) && (a.flags.y <= 1u))) {
            flags_1 = uvec4(1u, a.flags.y, 0u, 0u);
            if (((((((a.flags.y == 1u) && (a.flags.z == 1u)) && (a.range.x >= 0.0)) && (a.range.y >= a.range.x)) && (a.range.y <= 1e20)) && ((a.range.y - a.range.x) <= params.settings.x))) {
                range_1.x = (a.range.x + ((a.range.y - a.range.x) * 0.5));
                flags_1.z = 1u;
            }
        }
    }
    vec4 _e87 = range_1;
    b_out[i].range = _e87;
    uvec4 _e91 = flags_1;
    b_out[i].flags = _e91;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 range;
    uvec4 flags;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
struct Hit {
    vec4 place;
    uvec4 status;
};
struct Ray {
    vec4 from_far;
    vec4 way_near;
};
layout(std430, binding = 0) readonly buffer Block0 { Hit b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Answer b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint j_1 = 0u;
    vec4 range_2 = vec4(0.0);
    uvec4 flags_2 = uvec4(0u);
    bool local = false;
    Params params = b_params;
    uint i = id_2.x;
    if ((i >= params.counts.x)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e34 = j_1;
            j_1 = (_e34 + 1u);
        }
        loop_init = false;
        uint _e10 = j_1;
        if ((_e10 < 4u)) {
        } else {
            break;
        }
        {
            uint _e12 = j_1;
            if ((_e12 != 1u)) {
                uint _e18 = j_1;
                b_out[((i * 4u) + _e18)].range = vec4(0.0);
                uint _e27 = j_1;
                b_out[((i * 4u) + _e27)].flags = uvec4(0u);
            }
        }
    }
    if ((params.counts.y == 1u)) {
        float t = b_hits[i].place.x;
        uint state = b_hits[i].status.x;
        float far = b_rays[i].from_far.w;
        if ((state == 1u)) {
            float _e69 = b_rays[i].way_near.w;
            local = (t >= _e69);
        } else {
            local = false;
        }
        bool _e72 = local;
        if ((((_e72 && (t <= far)) && (far > 0.0)) && (far <= 1000000.0))) {
            flags_2 = uvec4(1u, 1u, params.counts.z, 0u);
            if ((params.counts.z == 1u)) {
                range_2 = vec4(max(0.0, (t - params.settings.x)), min(far, (t + params.settings.x)), 0.0, 0.0);
            }
        } else {
            if (((state == 2u) && (params.counts.z == 1u))) {
                flags_2.x = 1u;
            }
        }
    }
    vec4 _e119 = range_2;
    b_out[((i * 4u) + 1u)].range = _e119;
    uvec4 _e127 = flags_2;
    b_out[((i * 4u) + 1u)].flags = _e127;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Answer {
    vec4 range;
    uvec4 flags;
};
struct Counts {
    uvec4 counts;
};
struct Lit {
    vec4 screen;
    vec4 cache;
    vec4 sky;
    uvec4 known;
};
struct LitOut {
    vec4 light;
    uvec4 state;
};
layout(std430, binding = 0) readonly buffer Block0 { Lit b_inputs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Answer b_distances[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { LitOut b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float huge() {
    return 3.402823e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool light_right(vec4 c) {
    bool local_8 = false;
    bool local_9 = false;
    bool local_10 = false;
    if ((((c.x >= 0.0) && (c.y >= 0.0)) && (c.z >= 0.0))) {
        float _e15 = huge();
        local_8 = (c.x < _e15);
    } else {
        local_8 = false;
    }
    bool _e18 = local_8;
    if (_e18) {
        float _e22 = huge();
        local_9 = (c.y < _e22);
    } else {
        local_9 = false;
    }
    bool _e25 = local_9;
    if (_e25) {
        float _e29 = huge();
        local_10 = (c.z < _e29);
    } else {
        local_10 = false;
    }
    bool _e32 = local_10;
    return ((_e32 && (c.w > 0.0)) && (c.w <= 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    vec4 light = vec4(0.0);
    uint source = 0u;
    bool local_1 = false;
    bool local_2 = false;
    uint i = id_3.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    Lit a = b_inputs[i];
    uvec4 b = b_distances[i].flags;
    bool near = (a.known.x == 1u);
    bool far = (b.x == 1u);
    bool near_blocked = (a.known.y == 1u);
    bool wrong_1 = ((near && far) && (near_blocked != (b.y == 1u)));
    bool known = ((near || far) && !(wrong_1));
    bool blocked_1 = (known && ((near && near_blocked) || (!(near) && (b.y == 1u))));
    if ((((!(wrong_1) && near) && near_blocked) && (a.known.z == 1u))) {
        bool _e58 = light_right(a.screen);
        local_1 = _e58;
    } else {
        local_1 = false;
    }
    bool _e60 = local_1;
    if (_e60) {
        light = a.screen;
        source = 1u;
    } else {
        bool _e64 = light_right(a.cache);
        if (_e64) {
            light = a.cache;
            source = 2u;
        } else {
            if ((known && !(blocked_1))) {
                bool _e72 = light_right(a.sky);
                local_2 = _e72;
            } else {
                local_2 = false;
            }
            bool _e74 = local_2;
            if (_e74) {
                light = a.sky;
                source = 3u;
            }
        }
    }
    vec4 _e80 = light;
    b_out[i].light = _e80;
    uint _e90 = source;
    b_out[i].state = uvec4((known ? 1u : 0u), (blocked_1 ? 1u : 0u), _e90, (wrong_1 ? 1u : 0u));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct Ray {
    vec4 from_far;
    vec4 way_near;
};
struct Receiver {
    vec4 place;
    vec4 normal;
    vec4 light;
    vec4 settings;
    uvec4 mode;
};
layout(std430, binding = 0) readonly buffer Block0 { Receiver b_receivers[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint own = 0u;
    vec4 from_far = vec4(0.0);
    vec4 way_near = vec4(0.0);
    bool local_3 = false;
    vec3 d = vec3(0.0);
    bool local_4 = false;
    float limit = 0.0;
    bool right = true;
    uint i = id_4.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    own = i;
    uint _e10 = own;
    Receiver s_3_ = b_receivers[_e10];
    float long_4_ = length(s_3_.normal.xyz);
    if (((s_3_.mode.x <= 1u) && (long_4_ > 0.0))) {
        float _e32 = huge();
        local_3 = (long_4_ < _e32);
    } else {
        local_3 = false;
    }
    bool _e35 = local_3;
    if (((((((((((((_e35 && (s_3_.place.w > 0.0)) && (s_3_.place.w <= 1000000.0)) && (s_3_.normal.w >= 0.0)) && (s_3_.normal.w < s_3_.place.w)) && (s_3_.settings.x > 0.0)) && (s_3_.settings.x < s_3_.place.w)) && (abs(s_3_.place.x) <= 1000000.0)) && (abs(s_3_.place.y) <= 1000000.0)) && (abs(s_3_.place.z) <= 1000000.0)) && (abs(s_3_.light.x) <= 1000000.0)) && (abs(s_3_.light.y) <= 1000000.0)) && (abs(s_3_.light.z) <= 1000000.0))) {
        vec3 n = (s_3_.normal.xyz / vec3(long_4_));
        vec3 o = (s_3_.place.xyz + (n * s_3_.normal.w));
        bool lamp = (s_3_.mode.x != 0u);
        d = (lamp ? (s_3_.light.xyz - o) : s_3_.light.xyz);
        vec3 _e118 = d;
        float far = length(_e118);
        if ((far > 0.0)) {
            float _e124 = huge();
            local_4 = (far < _e124);
        } else {
            local_4 = false;
        }
        bool _e127 = local_4;
        if (_e127) {
            vec3 _e128 = d;
            d = (_e128 / vec3(far));
            limit = (lamp ? min(s_3_.place.w, (far - s_3_.settings.x)) : s_3_.place.w);
            bool _e144 = right;
            vec3 _e145 = d;
            float _e150 = limit;
            if (((_e144 && (dot(n, _e145) > 0.0)) && (_e150 > s_3_.settings.x))) {
                float _e155 = limit;
                from_far = vec4(o, _e155);
                vec3 _e157 = d;
                way_near = vec4(_e157, s_3_.settings.x);
            }
        }
    }
    vec4 _e164 = from_far;
    b_rays[i].from_far = _e164;
    vec4 _e168 = way_near;
    b_rays[i].way_near = _e168;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint own = 0u;
    vec4 from_far = vec4(0.0);
    vec4 way_near = vec4(0.0);
    bool local_3 = false;
    vec3 d = vec3(0.0);
    bool local_4 = false;
    float limit = 0.0;
    bool right = true;
    uint seed = 0u;
    Counts params = b_params;
    uint i = id_4.x;
    if ((i >= params.counts.x)) {
        return;
    }
    own = i;
    {
        own = (i / params.counts.y);
    }
    uint _e12 = own;
    Receiver s_3_ = b_receivers[_e12];
    float long_4_ = length(s_3_.normal.xyz);
    if (((s_3_.mode.x <= 1u) && (long_4_ > 0.0))) {
        float _e34 = huge();
        local_3 = (long_4_ < _e34);
    } else {
        local_3 = false;
    }
    bool _e37 = local_3;
    if (((((((((((((_e37 && (s_3_.place.w > 0.0)) && (s_3_.place.w <= 1000000.0)) && (s_3_.normal.w >= 0.0)) && (s_3_.normal.w < s_3_.place.w)) && (s_3_.settings.x > 0.0)) && (s_3_.settings.x < s_3_.place.w)) && (abs(s_3_.place.x) <= 1000000.0)) && (abs(s_3_.place.y) <= 1000000.0)) && (abs(s_3_.place.z) <= 1000000.0)) && (abs(s_3_.light.x) <= 1000000.0)) && (abs(s_3_.light.y) <= 1000000.0)) && (abs(s_3_.light.z) <= 1000000.0))) {
        vec3 n = (s_3_.normal.xyz / vec3(long_4_));
        vec3 o = (s_3_.place.xyz + (n * s_3_.normal.w));
        bool lamp = (s_3_.mode.x != 0u);
        d = (lamp ? (s_3_.light.xyz - o) : s_3_.light.xyz);
        vec3 _e120 = d;
        float far = length(_e120);
        if ((far > 0.0)) {
            float _e126 = huge();
            local_4 = (far < _e126);
        } else {
            local_4 = false;
        }
        bool _e129 = local_4;
        if (_e129) {
            vec3 _e130 = d;
            d = (_e130 / vec3(far));
            limit = (lamp ? min(s_3_.place.w, (far - s_3_.settings.x)) : s_3_.place.w);
            {
                float radius = s_3_.light.w;
                right = (((radius >= 0.0) && (radius <= 100000.0)) && (lamp || (radius <= 1.0)));
                bool _e156 = right;
                if (_e156) {
                    float _e166 = d.z;
                    vec3 axis = ((abs(_e166) < 0.999) ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0));
                    vec3 _e171 = d;
                    vec3 t = normalize(cross(axis, _e171));
                    vec3 _e174 = d;
                    vec3 b = cross(_e174, t);
                    uint _e177 = params.counts.y;
                    uint j_2 = (i - _e177 * (i / _e177));
                    uint _e179 = own;
                    seed = (_e179 ^ (params.counts.z * 2654435769u));
                    uint _e186 = seed;
                    uint _e187 = seed;
                    seed = ((_e186 ^ (_e187 >> 16u)) * 2146121005u);
                    uint _e193 = seed;
                    uint _e194 = seed;
                    seed = (_e193 ^ (_e194 >> 15u));
                    uint _e198 = seed;
                    float phi = (6.2831855 * ((float((_e198 >> 8u)) / 16777216.0) + (float(j_2) * 0.618034)));
                    float rho = (sqrt(((float(j_2) + 0.5) / float(params.counts.y))) * radius);
                    vec3 aside = (((t * cos(phi)) + (b * sin(phi))) * rho);
                    if (lamp) {
                        vec3 target = ((s_3_.light.xyz + aside) - o);
                        float l = length(target);
                        d = (target / vec3(max(l, 1e-20)));
                        limit = min(s_3_.place.w, (l - s_3_.settings.x));
                    } else {
                        vec3 _e240 = d;
                        d = normalize((_e240 + aside));
                    }
                }
            }
            bool _e243 = right;
            vec3 _e244 = d;
            float _e249 = limit;
            if (((_e243 && (dot(n, _e244) > 0.0)) && (_e249 > s_3_.settings.x))) {
                float _e254 = limit;
                from_far = vec4(o, _e254);
                vec3 _e256 = d;
                way_near = vec4(_e256, s_3_.settings.x);
            }
        }
    }
    vec4 _e263 = from_far;
    b_rays[i].from_far = _e263;
    vec4 _e267 = way_near;
    b_rays[i].way_near = _e267;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
struct Surface {
    vec4 base;
    vec4 glow;
    vec4 direct;
    vec4 before;
    uvec4 right;
};
layout(std430, binding = 0) readonly buffer Block0 { Surface b_surfaces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    vec4 light_1 = vec4(0.0);
    bool local_5 = false;
    bool local_6 = false;
    vec3 falls = vec3(0.0);
    bool local_7 = false;
    Params params = b_params;
    uint i = id_5.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Surface s = b_surfaces[i];
    float cap = params.settings.y;
    vec4 c_6_ = s.base;
    if (((s.right.x == 1u) && (s.right.y == 1u))) {
        bool _e28 = light_right(s.direct);
        local_5 = _e28;
    } else {
        local_5 = false;
    }
    bool _e30 = local_5;
    if (_e30) {
        local_6 = ((((((((c_6_.x >= 0.0) && (c_6_.x <= 1.0)) && (c_6_.y >= 0.0)) && (c_6_.y <= 1.0)) && (c_6_.z >= 0.0)) && (c_6_.z <= 1.0)) && (c_6_.w >= 0.0)) && (c_6_.w <= 1.0));
    } else {
        local_6 = false;
    }
    bool _e65 = local_6;
    if (((((((_e65 && (s.glow.x >= 0.0)) && (s.glow.y >= 0.0)) && (s.glow.z >= 0.0)) && (s.glow.x <= cap)) && (s.glow.y <= cap)) && (s.glow.z <= cap))) {
        falls = min(s.direct.xyz, vec3(cap));
        if ((s.right.z == 1u)) {
            bool _e105 = light_right(s.before);
            local_7 = _e105;
        } else {
            local_7 = false;
        }
        bool _e107 = local_7;
        if (_e107) {
            vec3 _e108 = falls;
            falls = (_e108 + (min(s.before.xyz, vec3(cap)) * params.settings.x));
        }
        vec3 _e126 = falls;
        light_1 = vec4(min((s.glow.xyz + ((s.base.xyz * (1.0 - s.base.w)) * (_e126 * 0.31830987))), vec3(cap)), s.direct.w);
    }
    vec4 _e138 = light_1;
    b_out[i] = _e138;
    return;
}

)")};

inline Kernel fuse() {
    return {joined(kMetal, {0, 1, 2, 3}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 2};
}

inline Kernel oneDistance() {
    return {joined(kMetal, {0, 1, 4, 5}),
            joined(kGlsl, {0, 5, 2, 6, 7}), 2};
}

inline Kernel hardwareAnswers() {
    return {joined(kMetal, {0, 6, 7, 1, 4, 8}),
            joined(kGlsl, {0, 8, 9, 10, 6, 11}), 3};
}

inline Kernel lightOf() {
    return {joined(kMetal, {0, 9, 1, 10, 2, 11, 12, 13}),
            joined(kGlsl, {0, 12, 13, 14, 3, 15, 16, 17}), 3};
}

inline Kernel contacts() {
    return {joined(kMetal, {0, 14, 7, 2, 11, 15, 16}),
            joined(kGlsl, {0, 18, 19, 3, 15, 20}), 2};
}

inline Kernel softContacts() {
    return {joined(kMetal, {0, 14, 7, 2, 11, 15, 17}),
            joined(kGlsl, {0, 18, 19, 3, 15, 21}), 2};
}

inline Kernel sentOn() {
    return {joined(kMetal, {0, 18, 4, 11, 12, 19, 20}),
            joined(kGlsl, {0, 22, 23, 6, 15, 16, 24}), 2};
}

} // namespace nemi::compute::mixed_rays
