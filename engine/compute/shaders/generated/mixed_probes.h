// Made by tools/fledge/shaders.py from mixed_probes.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mixed_probes {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Lobe {
    float4 light;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Query {
    float4 way;
    uint4 who;
    uint4 range;
};

)"),
NEMI_MSL_SOURCE(R"(struct Candidate {
    uint4 place;
    float4 share;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part(float3 way, uint k) {
    float v = way[int(k / 2u)];
    return max(0.0f, select(-v, v, (k % 2u) == 0u));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool colour_right(float4 c) {
    return (((((c.x >= 0.0f) && (c.y >= 0.0f)) && (c.z >= 0.0f)) && (c.x < huge())) && (c.y < huge())) && (c.z < huge());
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool lobe_right(Lobe l, uint4 who) {
    return ((((((l.who.x == who.x) && (l.who.y == who.y)) && (l.who.z > 0u)) && (who.z >= l.who.z)) && ((who.z - l.who.z) <= who.w)) && long_right(l.light.w)) && colour_right(l.light);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Lobe* probes [[buffer(0)]], const device Query* queries [[buffer(1)]], const device Candidate* candidates [[buffer(2)]], device float4* out [[buffer(3)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Query q = queries[i];
    float long_ = length(q.way.xyz);
    float4 result = float4(0.0f);
    if (((long_right(long_) && (q.range.x <= params.counts.z)) && (q.range.y <= (params.counts.z - q.range.x))) && (q.range.y <= params.counts.w)) {
        float3 way = q.way.xyz / long_;
        float parts = float(1.0f);
        uint finest = ~uint(0);
        float total = float(0.0f);
        float3 mean = float3(0.0f);
        for (uint j = 0u, j_end1 = q.range.y; j < j_end1; j++) {
            Candidate c = candidates[q.range.x + j];
            if (((c.place.x >= params.counts.y) || (c.place.y > finest)) || (!((((c.share.x > 0.0f) && (c.share.x <= 1.0f)) && (c.share.y > 0.0f)) && (c.share.y <= 1.0f)))) {
                continue;
            }
            float3 own = float3(0.0f);
            float sum = float(0.0f);
            bool whole = true;
            for (uint k = uint(0), k_end2 = 6u; k < k_end2; k++) {
                float w = part(way, k) / parts;
                if (w <= 0.0f) {
                    continue;
                }
                Lobe l = probes[(c.place.x * 6u) + k];
                if (!lobe_right(l, q.who)) {
                    continue;
                }
                float3 light = l.light.xyz;
                float next = sum + w;
                own = own * (sum / next) + light * (w / next);
                sum = next;
            }
            if ((!whole) || (sum <= 0.0f)) {
                continue;
            }
            if (c.place.y < finest) {
                finest = c.place.y;
                total = 0.0f;
                mean = float3(0.0f);
            }
            float w = c.share.x * c.share.y;
            {
                w = w * min(sum, 1.0f);
            }
            float next = total + w;
            if (!(next > 0.0f)) {
                continue;
            }
            mean = mean * (total / next) + own * (w / next);
            total = next;
        }
        if (total > 0.0f) {
            result = float4(mean, min(total, 1.0f));
        }
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Lobe* probes [[buffer(0)]], const device Query* queries [[buffer(1)]], const device Candidate* candidates [[buffer(2)]], device float4* out [[buffer(3)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Query q = queries[i];
    float long_ = length(q.way.xyz);
    float4 result = float4(0.0f);
    if (((long_right(long_) && (q.range.x <= params.counts.z)) && (q.range.y <= (params.counts.z - q.range.x))) && (q.range.y <= params.counts.w)) {
        float3 way = q.way.xyz / long_;
        float parts = float(1.0f);
        {
            parts = abs(way.x) + abs(way.y) + abs(way.z);
        }
        uint finest = ~uint(0);
        float total = float(0.0f);
        float3 mean = float3(0.0f);
        for (uint j = 0u, j_end1 = q.range.y; j < j_end1; j++) {
            Candidate c = candidates[q.range.x + j];
            if (((c.place.x >= params.counts.y) || (c.place.y > finest)) || (!((((c.share.x > 0.0f) && (c.share.x <= 1.0f)) && (c.share.y > 0.0f)) && (c.share.y <= 1.0f)))) {
                continue;
            }
            float3 own = float3(0.0f);
            float sum = float(0.0f);
            bool whole = true;
            for (uint k = uint(0), k_end2 = 6u; k < k_end2; k++) {
                float w = part(way, k) / parts;
                if (w <= 0.0f) {
                    continue;
                }
                Lobe l = probes[(c.place.x * 6u) + k];
                if (!lobe_right(l, q.who)) {
                    {
                        whole = false;
                        break;
                    }
                }
                float3 light = l.light.xyz;
                {
                    light = min(light, float3(1e20f));
                }
                float next = sum + w;
                own = own * (sum / next) + light * (w / next);
                sum = next;
            }
            if ((!whole) || (sum <= 0.0f)) {
                continue;
            }
            if (c.place.y < finest) {
                finest = c.place.y;
                total = 0.0f;
                mean = float3(0.0f);
            }
            float w = c.share.x * c.share.y;
            float next = total + w;
            if (!(next > 0.0f)) {
                continue;
            }
            mean = mean * (total / next) + own * (w / next);
            total = next;
        }
        if (total > 0.0f) {
            {
                mean = mean * 3.1415927f;
            }
            result = float4(mean, min(total, 1.0f));
        }
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct Update {
    float4 light;
    float4 way;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Lobe* probes [[buffer(0)]], const device Update* updates [[buffer(1)]], const device uint2* ranges [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    uint2 range = ranges[i];
    if (((range.x > params.counts.y) || (range.y > (params.counts.y - range.x))) || (range.y > params.counts.z)) {
        return;
    }
    for (uint j = 0u, j_end1 = range.y; j < j_end1; j++) {
        Update u = updates[range.x + j];
        float long_ = length(u.way.xyz);
        if (((!((long_right(long_) && long_right(u.light.w)) && colour_right(u.light))) || ((u.who.x == 0u) && (u.who.y == 0u))) || (u.who.z == 0u)) {
            continue;
        }
        float3 way = u.way.xyz / long_;
        for (uint k = uint(0), k_end2 = 6u; k < k_end2; k++) {
            float w = part(way, k) * u.light.w;
            if (!(w > 0.0f)) {
                continue;
            }
            uint at = (i * 6u) + k;
            Lobe l = probes[at];
            if ((l.who.y > u.who.y) || ((l.who.y == u.who.y) && (l.who.x > u.who.x))) {
                continue;
            }
            bool same = (l.who.x == u.who.x) && (l.who.y == u.who.y);
            if (same && (l.who.z > u.who.z)) {
                continue;
            }
            float4 light = select(float4(0.0f), l.light, same);
            w = min(w, params.settings.x);
            float old = min(max(light.w, 0.0f), params.settings.x - w);
            float sum = old + w;
            probes[at].light = float4(light.xyz * (old / sum) + u.light.xyz * (w / sum), sum);
            probes[at].who = u.who;
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Lit {
    float4 light;
    uint4 state;
};

)"),
NEMI_MSL_SOURCE(R"(struct Ray {
    float4 from_far;
    float4 way_near;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Lit* lit [[buffer(0)]], const device Ray* rays [[buffer(1)]], const device uint4* who [[buffer(2)]], device Update* out [[buffer(3)]], constant Counts& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.counts.x) {
        return;
    }
    Lit r = lit[i];
    uint4 own = who[i];
    float4 light = float4(0.0f);
    if ((((((((r.state.x == 1u) && (r.state.w == 0u)) && (((r.state.z == 1u) && (r.state.y == 1u)) || ((r.state.z == 3u) && (r.state.y == 0u)))) && colour_right(r.light)) && (r.light.w > 0.0f)) && (r.light.w <= 1.0f)) && ((own.x != 0u) || (own.y != 0u))) && (own.z != 0u)) {
        light = r.light;
    }
    out[i].light = light;
    out[i].way = rays[i].way_near;
    out[i].who = own;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Lobe {
    vec4 light;
    uvec4 who;
};
struct Query {
    vec4 way;
    uvec4 who;
    uvec4 range;
};
struct Candidate {
    uvec4 place;
    vec4 share;
};
struct Counts {
    uvec4 counts;
};
layout(std430, binding = 0) readonly buffer Block0 { Lobe b_probes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Candidate b_candidates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Counts b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float huge() {
    return 3.402823e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool long_right(float l) {
    bool local_8 = false;
    if ((l > 0.0)) {
        float _e5 = huge();
        local_8 = (l < _e5);
    } else {
        local_8 = false;
    }
    bool _e8 = local_8;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(float part(vec3 way, uint k_2) {
    float v = way[int((k_2 / 2u))];
    return max(0.0, (((k_2 - 2u * (k_2 / 2u)) == 0u) ? v : -(v)));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool colour_right(vec4 c) {
    bool local_9 = false;
    bool local_10 = false;
    bool local_11 = false;
    if ((((c.x >= 0.0) && (c.y >= 0.0)) && (c.z >= 0.0))) {
        float _e15 = huge();
        local_9 = (c.x < _e15);
    } else {
        local_9 = false;
    }
    bool _e18 = local_9;
    if (_e18) {
        float _e22 = huge();
        local_10 = (c.y < _e22);
    } else {
        local_10 = false;
    }
    bool _e25 = local_10;
    if (_e25) {
        float _e29 = huge();
        local_11 = (c.z < _e29);
    } else {
        local_11 = false;
    }
    bool _e32 = local_11;
    return _e32;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 result = vec4(0.0);
    float parts = 1.0;
    uint finest = 4294967295u;
    float total = 0.0;
    vec3 mean = vec3(0.0);
    uint j = 0u;
    bool local = false;
    vec3 own = vec3(0.0);
    float sum = 0.0;
    bool whole = false;
    uint k = 0u;
    float w = 0.0;
    bool local_1 = false;
    bool local_2 = false;
    vec3 light = vec3(0.0);
    float w_1 = 0.0;
    Counts params = b_params;
    uint i = id.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Query q = b_queries[i];
    float long_ = length(q.way.xyz);
    bool _e16 = long_right(long_);
    if ((((_e16 && (q.range.x <= params.counts.z)) && (q.range.y <= (params.counts.z - q.range.x))) && (q.range.y <= params.counts.w))) {
        vec3 way_1 = (q.way.xyz / vec3(long_));
        uint j_end1_ = q.range.y;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e232 = j;
                j = (_e232 + 1u);
            }
            loop_init = false;
            uint _e56 = j;
            if ((_e56 < j_end1_)) {
            } else {
                break;
            }
            {
                uint _e61 = j;
                Candidate c_1 = b_candidates[(q.range.x + _e61)];
                uint _e72 = finest;
                if (!(((c_1.place.x >= params.counts.y) || (c_1.place.y > _e72)))) {
                    local = !(((((c_1.share.x > 0.0) && (c_1.share.x <= 1.0)) && (c_1.share.y > 0.0)) && (c_1.share.y <= 1.0)));
                } else {
                    local = true;
                }
                bool _e99 = local;
                if (_e99) {
                    continue;
                }
                own = vec3(0.0);
                sum = 0.0;
                whole = true;
                k = 0u;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        uint _e188 = k;
                        k = (_e188 + 1u);
                    }
                    loop_init_1 = false;
                    uint _e110 = k;
                    if ((_e110 < 6u)) {
                    } else {
                        break;
                    }
                    {
                        uint _e112 = k;
                        float _e113 = part(way_1, _e112);
                        float _e114 = parts;
                        w = (_e113 / _e114);
                        float _e117 = w;
                        if ((_e117 <= 0.0)) {
                            continue;
                        }
                        uint _e125 = k;
                        Lobe l_3_ = b_probes[((c_1.place.x * 6u) + _e125)];
                        uvec4 who_4_ = q.who;
                        if ((((((l_3_.who.x == who_4_.x) && (l_3_.who.y == who_4_.y)) && (l_3_.who.z > 0u)) && (who_4_.z >= l_3_.who.z)) && ((who_4_.z - l_3_.who.z) <= who_4_.w))) {
                            bool _e160 = long_right(l_3_.light.w);
                            local_1 = _e160;
                        } else {
                            local_1 = false;
                        }
                        bool _e162 = local_1;
                        if (_e162) {
                            bool _e166 = colour_right(l_3_.light);
                            local_2 = _e166;
                        } else {
                            local_2 = false;
                        }
                        bool _e168 = local_2;
                        if (!(_e168)) {
                            continue;
                        }
                        light = l_3_.light.xyz;
                        float _e175 = sum;
                        float _e176 = w;
                        float next = (_e175 + _e176);
                        vec3 _e178 = own;
                        float _e179 = sum;
                        vec3 _e182 = light;
                        float _e183 = w;
                        own = ((_e178 * (_e179 / next)) + (_e182 * (_e183 / next)));
                        sum = next;
                    }
                }
                bool _e190 = whole;
                float _e192 = sum;
                if ((!(_e190) || (_e192 <= 0.0))) {
                    continue;
                }
                uint _e198 = finest;
                if ((c_1.place.y < _e198)) {
                    finest = c_1.place.y;
                    total = 0.0;
                    mean = vec3(0.0);
                }
                w_1 = (c_1.share.x * c_1.share.y);
                {
                    float _e211 = w_1;
                    float _e212 = sum;
                    w_1 = (_e211 * min(_e212, 1.0));
                }
                float _e216 = total;
                float _e217 = w_1;
                float next_1 = (_e216 + _e217);
                if (!((next_1 > 0.0))) {
                    continue;
                }
                vec3 _e222 = mean;
                float _e223 = total;
                vec3 _e226 = own;
                float _e227 = w_1;
                mean = ((_e222 * (_e223 / next_1)) + (_e226 * (_e227 / next_1)));
                total = next_1;
            }
        }
        float _e234 = total;
        if ((_e234 > 0.0)) {
            vec3 _e238 = mean;
            float _e239 = total;
            result = vec4(_e238, min(_e239, 1.0));
        }
    }
    vec4 _e245 = result;
    b_out[i] = _e245;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 result = vec4(0.0);
    float parts = 1.0;
    uint finest = 4294967295u;
    float total = 0.0;
    vec3 mean = vec3(0.0);
    uint j = 0u;
    bool local = false;
    vec3 own = vec3(0.0);
    float sum = 0.0;
    bool whole = false;
    uint k = 0u;
    bool local_1 = false;
    bool local_2 = false;
    vec3 light = vec3(0.0);
    float w = 0.0;
    Counts params = b_params;
    uint i = id.x;
    if ((i >= params.counts.x)) {
        return;
    }
    Query q = b_queries[i];
    float long_ = length(q.way.xyz);
    bool _e16 = long_right(long_);
    if ((((_e16 && (q.range.x <= params.counts.z)) && (q.range.y <= (params.counts.z - q.range.x))) && (q.range.y <= params.counts.w))) {
        vec3 way_1 = (q.way.xyz / vec3(long_));
        {
            parts = ((abs(way_1.x) + abs(way_1.y)) + abs(way_1.z));
        }
        uint j_end1_ = q.range.y;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e234 = j;
                j = (_e234 + 1u);
            }
            loop_init = false;
            uint _e63 = j;
            if ((_e63 < j_end1_)) {
            } else {
                break;
            }
            {
                uint _e68 = j;
                Candidate c_1 = b_candidates[(q.range.x + _e68)];
                uint _e79 = finest;
                if (!(((c_1.place.x >= params.counts.y) || (c_1.place.y > _e79)))) {
                    local = !(((((c_1.share.x > 0.0) && (c_1.share.x <= 1.0)) && (c_1.share.y > 0.0)) && (c_1.share.y <= 1.0)));
                } else {
                    local = true;
                }
                bool _e106 = local;
                if (_e106) {
                    continue;
                }
                own = vec3(0.0);
                sum = 0.0;
                whole = true;
                k = 0u;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        uint _e194 = k;
                        k = (_e194 + 1u);
                    }
                    loop_init_1 = false;
                    uint _e117 = k;
                    if ((_e117 < 6u)) {
                    } else {
                        break;
                    }
                    {
                        uint _e119 = k;
                        float _e120 = part(way_1, _e119);
                        float _e121 = parts;
                        float w_2 = (_e120 / _e121);
                        if ((w_2 <= 0.0)) {
                            continue;
                        }
                        uint _e130 = k;
                        Lobe l_3_ = b_probes[((c_1.place.x * 6u) + _e130)];
                        uvec4 who_4_ = q.who;
                        if ((((((l_3_.who.x == who_4_.x) && (l_3_.who.y == who_4_.y)) && (l_3_.who.z > 0u)) && (who_4_.z >= l_3_.who.z)) && ((who_4_.z - l_3_.who.z) <= who_4_.w))) {
                            bool _e165 = long_right(l_3_.light.w);
                            local_1 = _e165;
                        } else {
                            local_1 = false;
                        }
                        bool _e167 = local_1;
                        if (_e167) {
                            bool _e171 = colour_right(l_3_.light);
                            local_2 = _e171;
                        } else {
                            local_2 = false;
                        }
                        bool _e173 = local_2;
                        if (!(_e173)) {
                            {
                                whole = false;
                                break;
                            }
                        }
                        light = l_3_.light.xyz;
                        {
                            vec3 _e179 = light;
                            light = min(_e179, vec3(1e20));
                        }
                        float _e183 = sum;
                        float next = (_e183 + w_2);
                        vec3 _e185 = own;
                        float _e186 = sum;
                        vec3 _e189 = light;
                        own = ((_e185 * (_e186 / next)) + (_e189 * (w_2 / next)));
                        sum = next;
                    }
                }
                bool _e196 = whole;
                float _e198 = sum;
                if ((!(_e196) || (_e198 <= 0.0))) {
                    continue;
                }
                uint _e204 = finest;
                if ((c_1.place.y < _e204)) {
                    finest = c_1.place.y;
                    total = 0.0;
                    mean = vec3(0.0);
                }
                w = (c_1.share.x * c_1.share.y);
                float _e218 = total;
                float _e219 = w;
                float next_1 = (_e218 + _e219);
                if (!((next_1 > 0.0))) {
                    continue;
                }
                vec3 _e224 = mean;
                float _e225 = total;
                vec3 _e228 = own;
                float _e229 = w;
                mean = ((_e224 * (_e225 / next_1)) + (_e228 * (_e229 / next_1)));
                total = next_1;
            }
        }
        float _e236 = total;
        if ((_e236 > 0.0)) {
            {
                vec3 _e239 = mean;
                mean = (_e239 * 3.1415927);
            }
            vec3 _e242 = mean;
            float _e243 = total;
            result = vec4(_e242, min(_e243, 1.0));
        }
    }
    vec4 _e249 = result;
    b_out[i] = _e249;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Lobe {
    vec4 light;
    uvec4 who;
};
struct Update {
    vec4 light;
    vec4 way;
    uvec4 who;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) buffer Block0 { Lobe b_probes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Update b_updates[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec2 b_ranges[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint j_1 = 0u;
    bool local_3 = false;
    bool local_4 = false;
    uint k_1 = 0u;
    float w_2 = 0.0;
    bool local_5 = false;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.counts.x)) {
        return;
    }
    uvec2 range = b_ranges[i];
    if ((((range.x > params.counts.y) || (range.y > (params.counts.y - range.x))) || (range.y > params.counts.z))) {
        return;
    }
    uint j_end5_ = range.y;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e173 = j_1;
            j_1 = (_e173 + 1u);
        }
        loop_init = false;
        uint _e29 = j_1;
        if ((_e29 < j_end5_)) {
        } else {
            break;
        }
        {
            uint _e33 = j_1;
            Update u = b_updates[(range.x + _e33)];
            float long_ = length(u.way.xyz);
            bool _e40 = long_right(long_);
            if (_e40) {
                bool _e45 = long_right(u.light.w);
                local_3 = _e45;
            } else {
                local_3 = false;
            }
            bool _e47 = local_3;
            if (_e47) {
                bool _e51 = colour_right(u.light);
                local_4 = _e51;
            } else {
                local_4 = false;
            }
            bool _e53 = local_4;
            if (((!(_e53) || ((u.who.x == 0u) && (u.who.y == 0u))) || (u.who.z == 0u))) {
                continue;
            }
            vec3 way_1 = (u.way.xyz / vec3(long_));
            k_1 = 0u;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    uint _e170 = k_1;
                    k_1 = (_e170 + 1u);
                }
                loop_init_1 = false;
                uint _e77 = k_1;
                if ((_e77 < 6u)) {
                } else {
                    break;
                }
                {
                    uint _e79 = k_1;
                    float _e80 = part(way_1, _e79);
                    w_2 = (_e80 * u.light.w);
                    float _e85 = w_2;
                    if (!((_e85 > 0.0))) {
                        continue;
                    }
                    uint _e91 = k_1;
                    uint at = ((i * 6u) + _e91);
                    Lobe l_1 = b_probes[at];
                    if (!((l_1.who.y > u.who.y))) {
                        local_5 = ((l_1.who.y == u.who.y) && (l_1.who.x > u.who.x));
                    } else {
                        local_5 = true;
                    }
                    bool _e116 = local_5;
                    if (_e116) {
                        continue;
                    }
                    bool same = ((l_1.who.x == u.who.x) && (l_1.who.y == u.who.y));
                    if ((same && (l_1.who.z > u.who.z))) {
                        continue;
                    }
                    vec4 light_2 = (same ? l_1.light : vec4(0.0));
                    float _e138 = w_2;
                    w_2 = min(_e138, params.settings.x);
                    float _e147 = w_2;
                    float old = min(max(light_2.w, 0.0), (params.settings.x - _e147));
                    float _e150 = w_2;
                    float sum_1 = (old + _e150);
                    float _e160 = w_2;
                    b_probes[at].light = vec4(((light_2.xyz * (old / sum_1)) + (u.light.xyz * (_e160 / sum_1))), sum_1);
                    b_probes[at].who = u.who;
                }
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Counts {
    uvec4 counts;
};
struct Update {
    vec4 light;
    vec4 way;
    uvec4 who;
};
struct Lit {
    vec4 light;
    uvec4 state;
};
struct Ray {
    vec4 from_far;
    vec4 way_near;
};
layout(std430, binding = 0) readonly buffer Block0 { Lit b_lit[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Ray b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uvec4 b_who[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { Update b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 light_1 = vec4(0.0);
    bool local_6 = false;
    bool local_7 = false;
    uint i = id_2.x;
    uint _e5 = b_params.counts.x;
    if ((i >= _e5)) {
        return;
    }
    Lit r = b_lit[i];
    uvec4 own_1 = b_who[i];
    if (((r.state.x == 1u) && (r.state.w == 0u))) {
        local_6 = (((r.state.z == 1u) && (r.state.y == 1u)) || ((r.state.z == 3u) && (r.state.y == 0u)));
    } else {
        local_6 = false;
    }
    bool _e47 = local_6;
    if (_e47) {
        bool _e51 = colour_right(r.light);
        local_7 = _e51;
    } else {
        local_7 = false;
    }
    bool _e53 = local_7;
    if (((((_e53 && (r.light.w > 0.0)) && (r.light.w <= 1.0)) && ((own_1.x != 0u) || (own_1.y != 0u))) && (own_1.z != 0u))) {
        light_1 = r.light;
    }
    vec4 _e80 = light_1;
    b_out[i].light = _e80;
    vec4 _e87 = b_rays[i].way_near;
    b_out[i].way = _e87;
    b_out[i].who = own_1;
    return;
}

)")};

inline Kernel fromProbes() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 4};
}

inline Kernel fallsFromProbes() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 11}), 4};
}

inline Kernel intoProbes() {
    return {joined(kMetal, {0, 1, 12, 13, 5, 6, 8, 7, 14}),
            joined(kGlsl, {0, 12, 13, 14, 15, 6, 7, 8, 9, 16}), 3};
}

inline Kernel found() {
    return {joined(kMetal, {0, 15, 16, 12, 4, 5, 8, 17}),
            joined(kGlsl, {0, 17, 18, 19, 20, 5, 6, 9, 21}), 4};
}

} // namespace nemi::compute::mixed_probes
