// Made by tools/fledge/shaders.py from mixed_filter.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::mixed_filter {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Pixel {
    float4 value;
    float4 normal;
    float4 motion;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Past {
    float4 value;
    float4 normal;
    float4 moments;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool colour_right(float4 c) {
    float most = float(10000000000.0f);
    return (((((((c.w > 0.0f) && (c.w <= 1.0f)) && (c.x >= 0.0f)) && (c.x <= most)) && (c.y >= 0.0f)) && (c.y <= most)) && (c.z >= 0.0f)) && (c.z <= most);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float huge() {
    return 3.402823e38f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool place_right(float4 normal) {
    float long_ = length(normal.xyz);
    return (((long_ > 0.0f) && (long_ < huge())) && (normal.w > 0.0f)) && (normal.w <= 1e20f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float bright(float3 c) {
    return dot(c, float3(0.2126f, 0.7152f, 0.0722f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool same(uint4 a, uint4 b) {
    return (((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool moments_right(float4 m) {
    return (((m.x >= 0.0f) && (m.x <= 10000000000.0f)) && (m.y >= 0.0f)) && (m.y <= 1e20f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Pixel* pixels [[buffer(0)]], const device Past* before [[buffer(1)]], device Past* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint wide = params.counts.x;
    uint high = params.counts.y;
    if (i >= (wide * high)) {
        return;
    }
    Pixel c = pixels[i];
    float4 value = float4(0.0f);
    float4 moments = float4(0.0f);
    if (colour_right(c.value) && place_right(c.normal)) {
        value = c.value;
        float l = bright(c.value.xyz);
        moments = float4(l, l * l, 1.0f, 0.0f);
        float3 n = c.normal.xyz / length(c.normal.xyz);
        float2 p = float2(float(i % wide), float(i / wide)) + c.motion.xy;
        if ((((((((params.counts.z == 1u) && (c.motion.w == 1.0f)) && (c.motion.z > 0.0f)) && (c.motion.z <= 1e20f)) && (p.x >= 0.0f)) && (p.y >= 0.0f)) && (p.x < float(wide))) && (p.y < float(high))) {
            Past h = before[(uint(p.y) * wide) + uint(p.x)];
            float long_ = length(h.normal.xyz);
            if ((((((((same(h.who, c.who) && colour_right(h.value)) && (long_ > 0.0f)) && (long_ < huge())) && (abs(h.normal.w - c.motion.z) <= params.settings.x * max(c.motion.z, 0.0001f))) && (dot(h.normal.xyz / long_, n) >= params.settings.y)) && (h.moments.z >= 1.0f)) && (h.moments.z <= params.settings.w)) && moments_right(h.moments)) {
                float share = min(params.settings.z, h.moments.z / (h.moments.z + 1.0f)) * h.value.w;
                float3 low = c.value.xyz;
                float3 most = c.value.xyz;
                for (int dy = (-1), dy_end1 = 2; dy < dy_end1; dy++) {
                    for (int dx = (-1), dx_end2 = 2; dx < dx_end2; dx++) {
                        int x = int(i % wide) + dx;
                        int y = int(i / wide) + dy;
                        if ((((x < 0) || (y < 0)) || (x >= int(wide))) || (y >= int(high))) {
                            continue;
                        }
                        Pixel q = pixels[(uint(y) * wide) + uint(x)];
                        float far = length(q.normal.xyz);
                        if (((((same(q.who, c.who) && colour_right(q.value)) && (far > 0.0f)) && (far < huge())) && (abs(q.normal.w - c.normal.w) <= params.settings.x * max(c.normal.w, 0.0001f))) && (dot(q.normal.xyz / far, n) >= params.settings.y)) {
                            low = min(low, q.value.xyz);
                            most = max(most, q.value.xyz);
                        }
                    }
                }
                float3 old = clamp(h.value.xyz, low, most);
                value = float4(mix(c.value.xyz, old, share), c.value.w);
                float2 m = h.moments.xy;
                if (((old.x != h.value.x) || (old.y != h.value.y)) || (old.z != h.value.z)) {
                    float b = bright(old);
                    m = float2(b, b * b);
                }
                moments = float4(mix(moments.xy, m, share), min(h.moments.z + 1.0f, params.settings.w), 0.0f);
            }
        }
    }
    out[i].value = value;
    out[i].normal = c.normal;
    out[i].moments = moments;
    out[i].who = c.who;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float step_share(int d) {
    return select(select(0.1666667f, 0.6666667f, abs(d) == 1), 1.0f, d == 0);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Past* guides [[buffer(0)]], const device float4* values [[buffer(1)]], device float4* out [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint wide = params.counts.x;
    uint high = params.counts.y;
    if (i >= (wide * high)) {
        return;
    }
    Past c = guides[i];
    float4 center = values[i];
    float4 result = center;
    if ((colour_right(center) && place_right(c.normal)) && moments_right(c.moments)) {
        float3 n = c.normal.xyz / length(c.normal.xyz);
        float noise = max(params.settings.z * sqrt(max(c.moments.y - c.moments.x * c.moments.x, 0.0f)), params.settings.w);
        float l = bright(center.xyz);
        float3 sum = center.xyz;
        float total = float(1.0f);
        for (int dy = (-2), dy_end1 = 3; dy < dy_end1; dy++) {
            for (int dx = (-2), dx_end2 = 3; dx < dx_end2; dx++) {
                if ((dx == 0) && (dy == 0)) {
                    continue;
                }
                int x = int(i % wide) + dx * int(params.counts.z);
                int y = int(i / wide) + dy * int(params.counts.z);
                if ((((x < 0) || (y < 0)) || (x >= int(wide))) || (y >= int(high))) {
                    continue;
                }
                uint j = (uint(y) * wide) + uint(x);
                Past q = guides[j];
                float4 v = values[j];
                if (((!same(c.who, q.who)) || (!colour_right(v))) || (!place_right(q.normal))) {
                    continue;
                }
                float cosine = max(dot(n, q.normal.xyz / length(q.normal.xyz)), 0.0f);
                float deeper = abs(c.normal.w - q.normal.w) / max(c.normal.w, 0.0001f);
                float w = step_share(dx) * step_share(dy) * exp((-deeper) / params.settings.x) * powr(cosine, params.settings.y) * exp((-abs(bright(v.xyz) - l)) / noise) * v.w;
                sum = sum + v.xyz * w;
                total += w;
            }
        }
        result = float4(sum / total, center.w);
    }
    out[i] = result;
}

)"),
NEMI_MSL_SOURCE(R"(struct Guide {
    float4 normal;
    uint4 who;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Guide* low [[buffer(0)]], const device Guide* full [[buffer(1)]], const device float4* values [[buffer(2)]], device float4* out [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint4 size_ = params.counts;
    if (i >= (size_.z * size_.w)) {
        return;
    }
    Guide c = full[i];
    float4 result = float4(0.0f);
    if (place_right(c.normal)) {
        float3 n = c.normal.xyz / length(c.normal.xyz);
        float2 p = (float2(float(i % size_.z), float(i / size_.z)) + float2(0.5f)) * float2(float(size_.x) / float(size_.z), float(size_.y) / float(size_.w)) - float2(0.5f);
        int2 base = int2(int2(floor(p)));
        float3 sum = float3(0.0f);
        float total = float(0.0f);
        float covered = float(0.0f);
        for (int dy = (-1), dy_end1 = 3; dy < dy_end1; dy++) {
            for (int dx = (-1), dx_end2 = 3; dx < dx_end2; dx++) {
                int x = base.x + dx;
                int y = base.y + dy;
                if ((((x < 0) || (y < 0)) || (x >= int(size_.x))) || (y >= int(size_.y))) {
                    continue;
                }
                float near = max(0.0f, 1.0f - abs(float(x) - p.x) * 0.5f) * max(0.0f, 1.0f - abs(float(y) - p.y) * 0.5f);
                covered += near;
                uint j = (uint(y) * size_.x) + uint(x);
                Guide q = low[j];
                float4 v = values[j];
                if (((!same(c.who, q.who)) || (!colour_right(v))) || (!place_right(q.normal))) {
                    continue;
                }
                float cosine = dot(n, q.normal.xyz / length(q.normal.xyz));
                float deeper = abs(c.normal.w - q.normal.w) / max(c.normal.w, 0.0001f);
                if ((cosine < params.settings.y) || (deeper > params.settings.x)) {
                    continue;
                }
                float w = near * v.w * max(cosine, 0.0f) * exp((-deeper) / params.settings.x);
                sum = sum + v.xyz * w;
                total += w;
            }
        }
        if ((total > 1e-6f) && (covered > 0.0f)) {
            result = float4(sum / total, min(total / covered, 1.0f));
        }
    }
    out[i] = result;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Pixel {
    vec4 value;
    vec4 normal;
    vec4 motion;
    uvec4 who;
};
struct Past {
    vec4 value;
    vec4 normal;
    vec4 moments;
    uvec4 who;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Pixel b_pixels[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Past b_before[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Past b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool colour_right(vec4 c) {
    return ((((((((c.w > 0.0) && (c.w <= 1.0)) && (c.x >= 0.0)) && (c.x <= 10000000000.0)) && (c.y >= 0.0)) && (c.y <= 10000000000.0)) && (c.z >= 0.0)) && (c.z <= 10000000000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(float huge() {
    return 3.402823e38;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool place_right(vec4 normal) {
    bool local_14 = false;
    float long_ = length(normal.xyz);
    if ((long_ > 0.0)) {
        float _e7 = huge();
        local_14 = (long_ < _e7);
    } else {
        local_14 = false;
    }
    bool _e10 = local_14;
    return ((_e10 && (normal.w > 0.0)) && (normal.w <= 1e20));
}

)"),
NEMI_COMPUTE_GLSL(R"(float bright(vec3 c_1) {
    return dot(c_1, vec3(0.2126, 0.7152, 0.0722));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool same(uvec4 a, uvec4 b) {
    return ((((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.w == b.w));
}

)"),
NEMI_COMPUTE_GLSL(R"(bool moments_right(vec4 m_1) {
    return ((((m_1.x >= 0.0) && (m_1.x <= 10000000000.0)) && (m_1.y >= 0.0)) && (m_1.y <= 1e20));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 value = vec4(0.0);
    vec4 moments = vec4(0.0);
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    vec3 low = vec3(0.0);
    vec3 most = vec3(0.0);
    int dy = -1;
    int dx = 0;
    bool local_5 = false;
    bool local_6 = false;
    bool local_7 = false;
    vec2 m = vec2(0.0);
    Params params = b_params;
    uint i = id.x;
    uint wide = params.counts.x;
    uint high = params.counts.y;
    if ((i >= (wide * high))) {
        return;
    }
    Pixel c_2 = b_pixels[i];
    bool _e20 = colour_right(c_2.value);
    if (_e20) {
        bool _e24 = place_right(c_2.normal);
        local = _e24;
    } else {
        local = false;
    }
    bool _e26 = local;
    if (_e26) {
        value = c_2.value;
        float _e30 = bright(c_2.value.xyz);
        moments = vec4(_e30, (_e30 * _e30), 1.0, 0.0);
        vec3 n = (c_2.normal.xyz / vec3(length(c_2.normal.xyz)));
        vec2 p = (vec2(float((i - wide * (i / wide))), float((i / wide))) + c_2.motion.xy);
        if (((((((((params.counts.z == 1u) && (c_2.motion.w == 1.0)) && (c_2.motion.z > 0.0)) && (c_2.motion.z <= 1e20)) && (p.x >= 0.0)) && (p.y >= 0.0)) && (p.x < float(wide))) && (p.y < float(high)))) {
            Past h = b_before[((uint(p.y) * wide) + uint(p.x))];
            float long_1 = length(h.normal.xyz);
            bool _e99 = same(h.who, c_2.who);
            if (_e99) {
                bool _e103 = colour_right(h.value);
                local_1 = _e103;
            } else {
                local_1 = false;
            }
            bool _e105 = local_1;
            if ((_e105 && (long_1 > 0.0))) {
                float _e111 = huge();
                local_2 = (long_1 < _e111);
            } else {
                local_2 = false;
            }
            bool _e114 = local_2;
            if (_e114) {
                local_3 = (abs((h.normal.w - c_2.motion.z)) <= (params.settings.x * max(c_2.motion.z, 0.0001)));
            } else {
                local_3 = false;
            }
            bool _e132 = local_3;
            if ((((_e132 && (dot((h.normal.xyz / vec3(long_1)), n) >= params.settings.y)) && (h.moments.z >= 1.0)) && (h.moments.z <= params.settings.w))) {
                bool _e156 = moments_right(h.moments);
                local_4 = _e156;
            } else {
                local_4 = false;
            }
            bool _e158 = local_4;
            if (_e158) {
                float share = (min(params.settings.z, (h.moments.z / (h.moments.z + 1.0))) * h.value.w);
                low = c_2.value.xyz;
                most = c_2.value.xyz;
                bool loop_init = true;
                while(true) {
                    if (!loop_init) {
                        int _e274 = dy;
                        dy = (_e274 + 1);
                    }
                    loop_init = false;
                    int _e181 = dy;
                    if ((_e181 < 2)) {
                    } else {
                        break;
                    }
                    {
                        dx = -1;
                        bool loop_init_1 = true;
                        while(true) {
                            if (!loop_init_1) {
                                int _e271 = dx;
                                dx = (_e271 + 1);
                            }
                            loop_init_1 = false;
                            int _e186 = dx;
                            if ((_e186 < 2)) {
                            } else {
                                break;
                            }
                            {
                                int _e190 = dx;
                                int x = (int((i - wide * (i / wide))) + _e190);
                                int _e194 = dy;
                                int y = (int((i / wide)) + _e194);
                                if (((((x < 0) || (y < 0)) || (x >= int(wide))) || (y >= int(high)))) {
                                    continue;
                                }
                                Pixel q = b_pixels[((uint(y) * wide) + uint(x))];
                                float far = length(q.normal.xyz);
                                bool _e219 = same(q.who, c_2.who);
                                if (_e219) {
                                    bool _e223 = colour_right(q.value);
                                    local_5 = _e223;
                                } else {
                                    local_5 = false;
                                }
                                bool _e225 = local_5;
                                if ((_e225 && (far > 0.0))) {
                                    float _e231 = huge();
                                    local_6 = (far < _e231);
                                } else {
                                    local_6 = false;
                                }
                                bool _e234 = local_6;
                                if (_e234) {
                                    local_7 = (abs((q.normal.w - c_2.normal.w)) <= (params.settings.x * max(c_2.normal.w, 0.0001)));
                                } else {
                                    local_7 = false;
                                }
                                bool _e252 = local_7;
                                if ((_e252 && (dot((q.normal.xyz / vec3(far)), n) >= params.settings.y))) {
                                    vec3 _e262 = low;
                                    low = min(_e262, q.value.xyz);
                                    vec3 _e266 = most;
                                    most = max(_e266, q.value.xyz);
                                }
                            }
                        }
                    }
                }
                vec3 _e278 = low;
                vec3 _e279 = most;
                vec3 old = clamp(h.value.xyz, _e278, _e279);
                value = vec4(mix(c_2.value.xyz, old, share), c_2.value.w);
                m = h.moments.xy;
                if ((((old.x != h.value.x) || (old.y != h.value.y)) || (old.z != h.value.z))) {
                    float _e304 = bright(old);
                    m = vec2(_e304, (_e304 * _e304));
                }
                vec4 _e307 = moments;
                vec2 _e309 = m;
                moments = vec4(mix(_e307.xy, _e309, share), min((h.moments.z + 1.0), params.settings.w), 0.0);
            }
        }
    }
    vec4 _e323 = value;
    b_out[i].value = _e323;
    b_out[i].normal = c_2.normal;
    vec4 _e331 = moments;
    b_out[i].moments = _e331;
    b_out[i].who = c_2.who;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Past {
    vec4 value;
    vec4 normal;
    vec4 moments;
    uvec4 who;
};
struct Params {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 0) readonly buffer Block0 { Past b_guides[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { vec4 b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float step_share(int d) {
    return ((d == 0) ? 1.0 : ((abs(d) == 1) ? 0.6666667 : 0.1666667));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    vec4 result = vec4(0.0);
    bool local_8 = false;
    bool local_9 = false;
    vec3 sum = vec3(0.0);
    float total = 1.0;
    int dy_1 = -2;
    int dx_1 = 0;
    bool local_10 = false;
    bool local_11 = false;
    Params params = b_params;
    uint i = id_1.x;
    uint wide = params.counts.x;
    uint high = params.counts.y;
    if ((i >= (wide * high))) {
        return;
    }
    Past c_2 = b_guides[i];
    vec4 center = b_values[i];
    result = center;
    bool _e17 = colour_right(center);
    if (_e17) {
        bool _e21 = place_right(c_2.normal);
        local_8 = _e21;
    } else {
        local_8 = false;
    }
    bool _e23 = local_8;
    if (_e23) {
        bool _e27 = moments_right(c_2.moments);
        local_9 = _e27;
    } else {
        local_9 = false;
    }
    bool _e29 = local_9;
    if (_e29) {
        vec3 n = (c_2.normal.xyz / vec3(length(c_2.normal.xyz)));
        float noise = max((params.settings.z * sqrt(max((c_2.moments.y - (c_2.moments.x * c_2.moments.x)), 0.0))), params.settings.w);
        float _e55 = bright(center.xyz);
        sum = center.xyz;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e189 = dy_1;
                dy_1 = (_e189 + 1);
            }
            loop_init = false;
            int _e63 = dy_1;
            if ((_e63 < 3)) {
            } else {
                break;
            }
            {
                dx_1 = -2;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e186 = dx_1;
                        dx_1 = (_e186 + 1);
                    }
                    loop_init_1 = false;
                    int _e68 = dx_1;
                    if ((_e68 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e70 = dx_1;
                        int _e73 = dy_1;
                        if (((_e70 == 0) && (_e73 == 0))) {
                            continue;
                        }
                        int _e79 = dx_1;
                        int x = (int((i - wide * (i / wide))) + (_e79 * int(params.counts.z)));
                        int _e87 = dy_1;
                        int y = (int((i / wide)) + (_e87 * int(params.counts.z)));
                        if (((((x < 0) || (y < 0)) || (x >= int(wide))) || (y >= int(high)))) {
                            continue;
                        }
                        uint j = ((uint(y) * wide) + uint(x));
                        Past q = b_guides[j];
                        vec4 v = b_values[j];
                        bool _e116 = same(c_2.who, q.who);
                        if (!(!(_e116))) {
                            bool _e121 = colour_right(v);
                            local_10 = !(_e121);
                        } else {
                            local_10 = true;
                        }
                        bool _e124 = local_10;
                        if (!(_e124)) {
                            bool _e129 = place_right(q.normal);
                            local_11 = !(_e129);
                        } else {
                            local_11 = true;
                        }
                        bool _e132 = local_11;
                        if (_e132) {
                            continue;
                        }
                        float cosine = max(dot(n, (q.normal.xyz / vec3(length(q.normal.xyz)))), 0.0);
                        float deeper = (abs((c_2.normal.w - q.normal.w)) / max(c_2.normal.w, 0.0001));
                        int _e154 = dx_1;
                        float _e155 = step_share(_e154);
                        int _e156 = dy_1;
                        float _e157 = step_share(_e156);
                        float _e170 = bright(v.xyz);
                        float w = (((((_e155 * _e157) * exp((-(deeper) / params.settings.x))) * pow(cosine, params.settings.y)) * exp((-(abs((_e170 - _e55))) / noise))) * v.w);
                        vec3 _e179 = sum;
                        sum = (_e179 + (v.xyz * w));
                        float _e183 = total;
                        total = (_e183 + w);
                    }
                }
            }
        }
        vec3 _e191 = sum;
        float _e192 = total;
        result = vec4((_e191 / vec3(_e192)), center.w);
    }
    vec4 _e199 = result;
    b_out[i] = _e199;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 counts;
    vec4 settings;
};
struct Guide {
    vec4 normal;
    uvec4 who;
};
layout(std430, binding = 0) readonly buffer Block0 { Guide b_low[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { Guide b_full[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    vec4 result_1 = vec4(0.0);
    vec3 sum_1 = vec3(0.0);
    float total_1 = 0.0;
    float covered = 0.0;
    int dy_2 = -1;
    int dx_2 = 0;
    bool local_12 = false;
    bool local_13 = false;
    Params params = b_params;
    uint i = id_2.x;
    uvec4 size = params.counts;
    if ((i >= (size.z * size.w))) {
        return;
    }
    Guide c_2 = b_full[i];
    bool _e16 = place_right(c_2.normal);
    if (_e16) {
        vec3 n = (c_2.normal.xyz / vec3(length(c_2.normal.xyz)));
        uint _e24 = size.z;
        vec2 p = (((vec2(float((i - _e24 * (i / _e24))), float((i / size.z))) + vec2(0.5)) * vec2((float(size.x) / float(size.z)), (float(size.y) / float(size.w)))) - vec2(0.5));
        ivec2 base = ivec2(ivec2(floor(p)));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e188 = dy_2;
                dy_2 = (_e188 + 1);
            }
            loop_init = false;
            int _e62 = dy_2;
            if ((_e62 < 3)) {
            } else {
                break;
            }
            {
                dx_2 = -1;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e185 = dx_2;
                        dx_2 = (_e185 + 1);
                    }
                    loop_init_1 = false;
                    int _e67 = dx_2;
                    if ((_e67 < 3)) {
                    } else {
                        break;
                    }
                    {
                        int _e70 = dx_2;
                        int x = (base.x + _e70);
                        int _e73 = dy_2;
                        int y = (base.y + _e73);
                        if (((((x < 0) || (y < 0)) || (x >= int(size.x))) || (y >= int(size.y)))) {
                            continue;
                        }
                        float near = (max(0.0, (1.0 - (abs((float(x) - p.x)) * 0.5))) * max(0.0, (1.0 - (abs((float(y) - p.y)) * 0.5))));
                        float _e109 = covered;
                        covered = (_e109 + near);
                        uint j = ((uint(y) * size.x) + uint(x));
                        Guide q = b_low[j];
                        vec4 v = b_values[j];
                        bool _e124 = same(c_2.who, q.who);
                        if (!(!(_e124))) {
                            bool _e129 = colour_right(v);
                            local_12 = !(_e129);
                        } else {
                            local_12 = true;
                        }
                        bool _e132 = local_12;
                        if (!(_e132)) {
                            bool _e137 = place_right(q.normal);
                            local_13 = !(_e137);
                        } else {
                            local_13 = true;
                        }
                        bool _e140 = local_13;
                        if (_e140) {
                            continue;
                        }
                        float cosine = dot(n, (q.normal.xyz / vec3(length(q.normal.xyz))));
                        float deeper = (abs((c_2.normal.w - q.normal.w)) / max(c_2.normal.w, 0.0001));
                        if (((cosine < params.settings.y) || (deeper > params.settings.x))) {
                            continue;
                        }
                        float w = (((near * v.w) * max(cosine, 0.0)) * exp((-(deeper) / params.settings.x)));
                        vec3 _e178 = sum_1;
                        sum_1 = (_e178 + (v.xyz * w));
                        float _e182 = total_1;
                        total_1 = (_e182 + w);
                    }
                }
            }
        }
        float _e190 = total_1;
        float _e193 = covered;
        if (((_e190 > 1e-6) && (_e193 > 0.0))) {
            vec3 _e197 = sum_1;
            float _e198 = total_1;
            float _e201 = total_1;
            float _e202 = covered;
            result_1 = vec4((_e197 / vec3(_e198)), min((_e201 / _e202), 1.0));
        }
    }
    vec4 _e209 = result_1;
    b_out[i] = _e209;
    return;
}

)")};

inline Kernel steady() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}), 3};
}

inline Kernel smoothed() {
    return {joined(kMetal, {0, 2, 3, 4, 5, 6, 9, 7, 8, 11, 12}),
            joined(kGlsl, {0, 12, 13, 14, 4, 5, 6, 7, 8, 9, 10, 15, 16}), 3};
}

inline Kernel larger() {
    return {joined(kMetal, {0, 13, 3, 5, 6, 8, 4, 14}),
            joined(kGlsl, {0, 17, 18, 19, 20, 4, 5, 6, 7, 9, 21}), 4};
}

} // namespace nemi::compute::mixed_filter
