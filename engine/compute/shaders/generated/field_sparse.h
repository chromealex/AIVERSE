// Made by tools/fledge/shaders.py from field_sparse.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::field_sparse {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Sample {
    bool right;
    float value;
    float least;
};

)"),
NEMI_MSL_SOURCE(R"(struct Table {
    uint mask;
    uint places;
    float greatest;
    float error;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 levels[16];
    float4 settings;
    uint4 counts;
    uint4 limits;
    float4 rows[3];
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample no_sample() {
    return Sample{false, 0.0f, 0.0f};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int below(int p) {
    return select(p / 8, (p - 7) / 8, p < 0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint place_of_buf0(const device uint4* pages, int3 brick, uint level_, Table table) {
    uint3 b = uint3(uint3(brick));
    uint h = (((b.x * 73856093u) ^ (b.y * 19349663u)) ^ (b.z * 83492791u)) ^ (level_ * uint(2654435761u));
    h = (h ^ (h >> 16)) * 2146121005u;
    h = h ^ (h >> 15);
    for (uint i = 0u, i_end1 = (min(uint(31), table.mask) + 1u); i < i_end1; i++) {
        uint k = ((h + i) & table.mask) * 2u;
        uint4 key = pages[k];
        uint place = pages[k + 1u].x;
        if (place == 0u) {
            return 0u;
        }
        if ((((key.x == b.x) && (key.y == b.y)) && (key.z == b.z)) && (key.w == level_)) {
            return select(uint(0), place, place <= table.places);
        }
    }
    return 0u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float cell_buf1(const device uint4* pages, const device uint* bricks, int3 p, uint level_, Table table) {
    int3 b = int3(below(p.x), below(p.y), below(p.z));
    uint place = place_of_buf0(pages, b, level_, table);
    if (place == 0u) {
        return -1.0f;
    }
    int3 c = p - b * 8;
    uint i = uint(c.x + 8 * (c.y + 8 * c.z));
    return float((bricks[((place - 1u) * 256u) + i / 2u] >> ((i & 1u) * 16u)) & 65535u) * (table.greatest / 65535.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Sample sampled_buf2(const device uint4* pages, const device uint* bricks, float3 at, uint level_, float size_, Table table) {
    if ((((((abs(at.x) > 1048576.0f) || (abs(at.y) > 1048576.0f)) || (abs(at.z) > 1048576.0f)) || (size_ <= 0.0f)) || (table.greatest <= 0.0f)) || (table.error < 0.0f)) {
        return no_sample();
    }
    float3 q = at - float3(0.5f);
    float3 f = q - floor(q);
    int3 base = int3(int3(floor(q)));
    float value = float(0.0f);
    float least = float(0.0f);
    for (int k = 0, k_end2 = 8; k < k_end2; k++) {
        int3 o = int3(k & 1, (k >> 1) & 1, k >> 2);
        float d = cell_buf1(pages, bricks, base + o, level_, table);
        if (d < 0.0f) {
            return no_sample();
        }
        value += d * select(1.0f - f.x, f.x, o.x != 0) * select(1.0f - f.y, f.y, o.y != 0) * select(1.0f - f.z, f.z, o.z != 0);
        least = max(least, d - length(float3(float3(o)) - f) * size_ - table.error);
    }
    return Sample{true, value, least};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 normal_at_buf3(const device uint4* pages, const device uint* bricks, float3 hit, float3 way, uint level_, float4 origin, Table table) {
    float size_ = origin.w;
    float3 p = (hit - origin.xyz) / size_ - way * 0.75f;
    float3 rise = float3(0.0f);
    for (int k = 0, k_end3 = 3; k < k_end3; k++) {
        float3 o = float3(0.0f);
        o[k] = 0.5f;
        Sample a = sampled_buf2(pages, bricks, p + o, level_, size_, table);
        Sample b = sampled_buf2(pages, bricks, p - o, level_, size_, table);
        if ((!a.right) || (!b.right)) {
            return float4(0.0f);
        }
        rise[k] = a.value - b.value;
    }
    float long_ = length(rise);
    if (!(long_ > max(4.0f * table.error, size_ * 0.001f))) {
        return float4(0.0f);
    }
    float3 n = rise / long_;
    return float4(select(n, -n, dot(n, way) > 0.0f), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* pages [[buffer(0)]], const device uint* bricks [[buffer(1)]], const device float4* rays [[buffer(2)]], device float4* hits [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    float3 from = float3(0.0f);
    float3 along = float3(0.0f);
    float limit = params.settings.x;
    {
        if (i >= params.counts.x) {
            return;
        }
        from = rays[i * 2u].xyz;
        along = rays[(i * 2u) + 1u].xyz;
    }
    float long_ = length(along);
    uint levels = params.counts.y;
    Table table = Table{params.counts.z, params.counts.w, params.settings.z, params.settings.w};
    float4 out = float4(0.0f);
    float4 normal = float4(0.0f);
    if (((((((((long_ > 0.0f) && (limit > 0.0f)) && (params.settings.y > 0.0f)) && (table.greatest > 0.0f)) && (table.error >= 0.0f)) && (levels != 0u)) && (levels <= 16u)) && (params.limits.x != 0u)) && (params.limits.x <= 256u)) {
        float3 way = along / long_;
        float far = float(0.0f);
        out = float4(0.0f, 0.0f, 0.0f, float(params.limits.x));
        for (uint j = 0u, j_end4 = params.limits.x; j < j_end4; j++) {
            Sample s = no_sample();
            uint level_ = uint(0);
            for (uint l = 0u, l_end5 = levels; l < l_end5; l++) {
                float4 own = params.levels[l];
                if (!(own.w > 0.0f)) {
                    continue;
                }
                s = sampled_buf2(pages, bricks, (from + way * far - own.xyz) / own.w, l, own.w, table);
                if (s.right) {
                    level_ = l;
                    break;
                }
            }
            float steps = float(j + 1u);
            out = float4(far, 0.0f, float(level_), steps);
            if (!s.right) {
                break;
            }
            if (s.value + table.error <= params.settings.y) {
                out = float4(far, 1.0f, float(level_), steps);
                normal = normal_at_buf3(pages, bricks, from + way * far, way, level_, params.levels[level_], table);
                break;
            }
            float go = s.least * 0.9f;
            if ((!(go > 0.0f)) || (far + go <= far)) {
                break;
            }
            if (go > limit - far) {
                out = float4(limit, 2.0f, float(level_), steps);
                break;
            }
            far += go;
            out = float4(far, 0.0f, 0.0f, float(params.limits.x));
        }
    }
    {
        hits[i * 2u] = out;
        hits[(i * 2u) + 1u] = normal;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Waiting {
    float4 from;
    float4 way;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(struct Found {
    float4 place;
    float4 normal;
    uint4 source;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint4* pages [[buffer(0)]], const device uint* bricks [[buffer(1)]], const device Waiting* queue [[buffer(2)]], const device uint* count [[buffer(3)]], device Found* found [[buffer(4)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    float3 from = float3(0.0f);
    float3 along = float3(0.0f);
    float limit = params.settings.x;
    {
        if (i >= min(count[0], params.counts.x)) {
            return;
        }
        float4 p = float4(queue[i].from.xyz, 1.0f);
        float4 v = float4(queue[i].way.xyz, 0.0f);
        from = float3(dot(params.rows[0], p), dot(params.rows[1], p), dot(params.rows[2], p));
        along = float3(dot(params.rows[0], v), dot(params.rows[1], v), dot(params.rows[2], v));
        limit = min(queue[i].way.w, limit);
    }
    float long_ = length(along);
    uint levels = params.counts.y;
    Table table = Table{params.counts.z, params.counts.w, params.settings.z, params.settings.w};
    float4 out = float4(0.0f);
    float4 normal = float4(0.0f);
    if (((((((((long_ > 0.0f) && (limit > 0.0f)) && (params.settings.y > 0.0f)) && (table.greatest > 0.0f)) && (table.error >= 0.0f)) && (levels != 0u)) && (levels <= 16u)) && (params.limits.x != 0u)) && (params.limits.x <= 256u)) {
        float3 way = along / long_;
        float far = float(0.0f);
        out = float4(0.0f, 0.0f, 0.0f, float(params.limits.x));
        for (uint j = 0u, j_end4 = params.limits.x; j < j_end4; j++) {
            Sample s = no_sample();
            uint level_ = uint(0);
            for (uint l = 0u, l_end5 = levels; l < l_end5; l++) {
                float4 own = params.levels[l];
                if (!(own.w > 0.0f)) {
                    continue;
                }
                s = sampled_buf2(pages, bricks, (from + way * far - own.xyz) / own.w, l, own.w, table);
                if (s.right) {
                    level_ = l;
                    break;
                }
            }
            float steps = float(j + 1u);
            out = float4(far, 0.0f, float(level_), steps);
            if (!s.right) {
                break;
            }
            if (s.value + table.error <= params.settings.y) {
                out = float4(far, 1.0f, float(level_), steps);
                normal = normal_at_buf3(pages, bricks, from + way * far, way, level_, params.levels[level_], table);
                break;
            }
            float go = s.least * 0.9f;
            if ((!(go > 0.0f)) || (far + go <= far)) {
                break;
            }
            if (go > limit - far) {
                out = float4(limit, 2.0f, float(level_), steps);
                break;
            }
            far += go;
            out = float4(far, 0.0f, 0.0f, float(params.limits.x));
        }
    }
    {
        found[i].place = out;
        found[i].normal = normal;
        found[i].source = queue[i].source;
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Sample {
    bool right;
    float value;
    float least;
};
struct Table {
    uint mask;
    uint places;
    float greatest;
    float error;
};
struct Params {
    vec4 levels[16];
    vec4 settings;
    uvec4 counts;
    uvec4 limits;
    vec4 rows[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_pages[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_bricks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { vec4 b_rays[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(Sample no_sample() {
    return Sample(false, 0.0, 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(int below(int p) {
    return ((p < 0) ? ((p - 7) / 8) : (p / 8));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint place_of_buf0_(ivec3 brick, uint level_1, Table table) {
    uint h = 0u;
    uint i = 0u;
    uvec3 b = uvec3(uvec3(brick));
    h = ((((b.x * 73856093u) ^ (b.y * 19349663u)) ^ (b.z * 83492791u)) ^ (level_1 * 2654435761u));
    uint _e20 = h;
    uint _e21 = h;
    h = ((_e20 ^ (_e21 >> 16u)) * 2146121005u);
    uint _e27 = h;
    uint _e28 = h;
    h = (_e27 ^ (_e28 >> 15u));
    uint i_end1_ = (min(31u, table.mask) + 1u);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e79 = i;
            i = (_e79 + 1u);
        }
        loop_init = false;
        uint _e39 = i;
        if ((_e39 < i_end1_)) {
        } else {
            break;
        }
        {
            uint _e41 = h;
            uint _e42 = i;
            uint k_2 = (((_e41 + _e42) & table.mask) * 2u);
            uvec4 key = b_pages[k_2];
            uint place = b_pages[(k_2 + 1u)].x;
            if ((place == 0u)) {
                return 0u;
            }
            if (((((key.x == b.x) && (key.y == b.y)) && (key.z == b.z)) && (key.w == level_1))) {
                return ((place <= table.places) ? place : 0u);
            }
        }
    }
    return 0u;
}

)"),
NEMI_COMPUTE_GLSL(R"(float cell_buf1_(ivec3 p_1, uint level_2, Table table_1) {
    int _e4 = below(p_1.x);
    int _e6 = below(p_1.y);
    int _e8 = below(p_1.z);
    ivec3 b_1 = ivec3(_e4, _e6, _e8);
    uint _e10 = place_of_buf0_(b_1, level_2, table_1);
    if ((_e10 == 0u)) {
        return -1.0;
    }
    ivec3 c = (p_1 - (b_1 * 8));
    uint i_1 = uint((c.x + (8 * (c.y + (8 * c.z)))));
    uint _e36 = b_bricks[(((_e10 - 1u) * 256u) + (i_1 / 2u))];
    return (float(((_e36 >> uint(((i_1 & 1u) * 16u))) & 65535u)) * (table_1.greatest / 65535.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Sample sampled_buf2_(vec3 at, uint level_3, float size, Table table_2) {
    float value = 0.0;
    float least = 0.0;
    int k = 0;
    if (((((((abs(at.x) > 1048576.0) || (abs(at.y) > 1048576.0)) || (abs(at.z) > 1048576.0)) || (size <= 0.0)) || (table_2.greatest <= 0.0)) || (table_2.error < 0.0))) {
        Sample _e29 = no_sample();
        return _e29;
    }
    vec3 q = (at - vec3(0.5));
    vec3 f = (q - floor(q));
    ivec3 base = ivec3(ivec3(floor(q)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e104 = k;
            k = (_e104 + 1);
        }
        loop_init_1 = false;
        int _e45 = k;
        if ((_e45 < 8)) {
        } else {
            break;
        }
        {
            int _e47 = k;
            int _e50 = k;
            int _e55 = k;
            ivec3 o_1 = ivec3((_e47 & 1), ((_e50 >> 1u) & 1), (_e55 >> 2u));
            float _e60 = cell_buf1_((base + o_1), level_3, table_2);
            if ((_e60 < 0.0)) {
                Sample _e63 = no_sample();
                return _e63;
            }
            float _e64 = value;
            value = (_e64 + (((_e60 * ((o_1.x != 0) ? f.x : (1.0 - f.x))) * ((o_1.y != 0) ? f.y : (1.0 - f.y))) * ((o_1.z != 0) ? f.z : (1.0 - f.z))));
            float _e93 = least;
            least = max(_e93, ((_e60 - (length((vec3(vec3(o_1)) - f)) * size)) - table_2.error));
        }
    }
    float _e107 = value;
    float _e108 = least;
    return Sample(true, _e107, _e108);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 normal_at_buf3_(vec3 hit, vec3 way, uint level_4, vec4 origin, Table table_3) {
    vec3 rise = vec3(0.0);
    int k_1 = 0;
    vec3 o = vec3(0.0);
    float size_1 = origin.w;
    vec3 p_2 = (((hit - origin.xyz) / vec3(size_1)) - (way * 0.75));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e46 = k_1;
            k_1 = (_e46 + 1);
        }
        loop_init_2 = false;
        int _e19 = k_1;
        if ((_e19 < 3)) {
        } else {
            break;
        }
        {
            o = vec3(0.0);
            int _e24 = k_1;
            o[_e24] = 0.5;
            vec3 _e27 = o;
            Sample _e29 = sampled_buf2_((p_2 + _e27), level_4, size_1, table_3);
            vec3 _e30 = o;
            Sample _e32 = sampled_buf2_((p_2 - _e30), level_4, size_1, table_3);
            if ((!(_e29.right) || !(_e32.right))) {
                return vec4(0.0);
            }
            int _e40 = k_1;
            rise[_e40] = (_e29.value - _e32.value);
        }
    }
    vec3 _e48 = rise;
    float long_ = length(_e48);
    if (!((long_ > max((4.0 * table_3.error), (size_1 * 0.001))))) {
        return vec4(0.0);
    }
    vec3 _e60 = rise;
    vec3 n = (_e60 / vec3(long_));
    return vec4(((dot(n, way) > 0.0) ? -(n) : n), 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 from = vec3(0.0);
    vec3 along = vec3(0.0);
    float limit = 0.0;
    vec4 out_ = vec4(0.0);
    vec4 normal = vec4(0.0);
    float far = 0.0;
    uint j = 0u;
    Sample s = Sample(false, 0.0, 0.0);
    uint level = 0u;
    uint l = 0u;
    uint i_2 = id.x;
    float _e11 = b_params.settings.x;
    limit = _e11;
    {
        uint _e16 = b_params.counts.x;
        if ((i_2 >= _e16)) {
            return;
        }
        vec4 _e22 = b_rays[(i_2 * 2u)];
        from = _e22.xyz;
        vec4 _e30 = b_rays[((i_2 * 2u) + 1u)];
        along = _e30.xyz;
    }
    vec3 _e32 = along;
    float long_1 = length(_e32);
    uint l_end5_ = b_params.counts.y;
    uint _e41 = b_params.counts.z;
    uint _e45 = b_params.counts.w;
    float _e49 = b_params.settings.z;
    float _e53 = b_params.settings.w;
    Table table_4 = Table(_e41, _e45, _e49, _e53);
    float _e63 = limit;
    float _e70 = b_params.settings.y;
    uint _e91 = b_params.limits.x;
    uint _e98 = b_params.limits.x;
    if ((((((((((long_1 > 0.0) && (_e63 > 0.0)) && (_e70 > 0.0)) && (table_4.greatest > 0.0)) && (table_4.error >= 0.0)) && (l_end5_ != 0u)) && (l_end5_ <= 16u)) && (_e91 != 0u)) && (_e98 <= 256u))) {
        vec3 _e102 = along;
        vec3 way_1 = (_e102 / vec3(long_1));
        uint _e110 = b_params.limits.x;
        out_ = vec4(0.0, 0.0, 0.0, float(_e110));
        uint j_end4_ = b_params.limits.x;
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                uint _e229 = j;
                j = (_e229 + 1u);
            }
            loop_init_3 = false;
            uint _e122 = j;
            if ((_e122 < j_end4_)) {
            } else {
                break;
            }
            {
                Sample _e124 = no_sample();
                s = _e124;
                level = 0u;
                l = 0u;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        uint _e157 = l;
                        l = (_e157 + 1u);
                    }
                    loop_init_4 = false;
                    uint _e130 = l;
                    if ((_e130 < l_end5_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e134 = l;
                        vec4 own = b_params.levels[_e134];
                        if (!((own.w > 0.0))) {
                            continue;
                        }
                        vec3 _e141 = from;
                        float _e142 = far;
                        uint _e150 = l;
                        Sample _e152 = sampled_buf2_((((_e141 + (way_1 * _e142)) - own.xyz) / vec3(own.w)), _e150, own.w, table_4);
                        s = _e152;
                        bool _e154 = s.right;
                        if (_e154) {
                            uint _e155 = l;
                            level = _e155;
                            break;
                        }
                    }
                }
                uint _e159 = j;
                float steps = float((_e159 + 1u));
                float _e163 = far;
                uint _e164 = level;
                out_ = vec4(_e163, 0.0, float(_e164), steps);
                bool _e169 = s.right;
                if (!(_e169)) {
                    break;
                }
                float _e172 = s.value;
                float _e178 = b_params.settings.y;
                if (((_e172 + table_4.error) <= _e178)) {
                    float _e180 = far;
                    uint _e181 = level;
                    out_ = vec4(_e180, 1.0, float(_e181), steps);
                    vec3 _e185 = from;
                    float _e186 = far;
                    uint _e189 = level;
                    uint _e192 = level;
                    vec4 _e194 = b_params.levels[_e192];
                    vec4 _e195 = normal_at_buf3_((_e185 + (way_1 * _e186)), way_1, _e189, _e194, table_4);
                    normal = _e195;
                    break;
                }
                float _e197 = s.least;
                float go = (_e197 * 0.9);
                float _e203 = far;
                float _e205 = far;
                if ((!((go > 0.0)) || ((_e203 + go) <= _e205))) {
                    break;
                }
                float _e208 = limit;
                float _e209 = far;
                if ((go > (_e208 - _e209))) {
                    float _e212 = limit;
                    uint _e213 = level;
                    out_ = vec4(_e212, 2.0, float(_e213), steps);
                    break;
                }
                float _e217 = far;
                far = (_e217 + go);
                float _e219 = far;
                uint _e223 = b_params.limits.x;
                out_ = vec4(_e219, 0.0, 0.0, float(_e223));
            }
        }
    }
    {
        vec4 _e235 = out_;
        b_hits[(i_2 * 2u)] = _e235;
        vec4 _e242 = normal;
        b_hits[((i_2 * 2u) + 1u)] = _e242;
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Sample {
    bool right;
    float value;
    float least;
};
struct Table {
    uint mask;
    uint places;
    float greatest;
    float error;
};
struct Waiting {
    vec4 from;
    vec4 way;
    uvec4 source;
};
struct Found {
    vec4 place;
    vec4 normal;
    uvec4 source;
};
struct Params {
    vec4 levels[16];
    vec4 settings;
    uvec4 counts;
    uvec4 limits;
    vec4 rows[3];
};
layout(std430, binding = 0) readonly buffer Block0 { uvec4 b_pages[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Waiting b_queue[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { Found b_found[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 from = vec3(0.0);
    vec3 along = vec3(0.0);
    float limit = 0.0;
    vec4 out_ = vec4(0.0);
    vec4 normal = vec4(0.0);
    float far = 0.0;
    uint j = 0u;
    Sample s = Sample(false, 0.0, 0.0);
    uint level = 0u;
    uint l = 0u;
    uint i_2 = id.x;
    float _e11 = b_params.settings.x;
    limit = _e11;
    {
        uint _e15 = b_count[0];
        uint _e19 = b_params.counts.x;
        if ((i_2 >= min(_e15, _e19))) {
            return;
        }
        vec4 _e25 = b_queue[i_2].from;
        vec4 p_3 = vec4(_e25.xyz, 1.0);
        vec4 _e32 = b_queue[i_2].way;
        vec4 v = vec4(_e32.xyz, 0.0);
        vec4 _e39 = b_params.rows[0];
        vec4 _e44 = b_params.rows[1];
        vec4 _e49 = b_params.rows[2];
        from = vec3(dot(_e39, p_3), dot(_e44, p_3), dot(_e49, p_3));
        vec4 _e55 = b_params.rows[0];
        vec4 _e60 = b_params.rows[1];
        vec4 _e65 = b_params.rows[2];
        along = vec3(dot(_e55, v), dot(_e60, v), dot(_e65, v));
        float _e72 = b_queue[i_2].way.w;
        float _e73 = limit;
        limit = min(_e72, _e73);
    }
    vec3 _e75 = along;
    float long_1 = length(_e75);
    uint l_end5_ = b_params.counts.y;
    uint _e84 = b_params.counts.z;
    uint _e88 = b_params.counts.w;
    float _e92 = b_params.settings.z;
    float _e96 = b_params.settings.w;
    Table table_4 = Table(_e84, _e88, _e92, _e96);
    float _e106 = limit;
    float _e113 = b_params.settings.y;
    uint _e134 = b_params.limits.x;
    uint _e141 = b_params.limits.x;
    if ((((((((((long_1 > 0.0) && (_e106 > 0.0)) && (_e113 > 0.0)) && (table_4.greatest > 0.0)) && (table_4.error >= 0.0)) && (l_end5_ != 0u)) && (l_end5_ <= 16u)) && (_e134 != 0u)) && (_e141 <= 256u))) {
        vec3 _e145 = along;
        vec3 way_1 = (_e145 / vec3(long_1));
        uint _e153 = b_params.limits.x;
        out_ = vec4(0.0, 0.0, 0.0, float(_e153));
        uint j_end4_ = b_params.limits.x;
        bool loop_init_3 = true;
        while(true) {
            if (!loop_init_3) {
                uint _e272 = j;
                j = (_e272 + 1u);
            }
            loop_init_3 = false;
            uint _e165 = j;
            if ((_e165 < j_end4_)) {
            } else {
                break;
            }
            {
                Sample _e167 = no_sample();
                s = _e167;
                level = 0u;
                l = 0u;
                bool loop_init_4 = true;
                while(true) {
                    if (!loop_init_4) {
                        uint _e200 = l;
                        l = (_e200 + 1u);
                    }
                    loop_init_4 = false;
                    uint _e173 = l;
                    if ((_e173 < l_end5_)) {
                    } else {
                        break;
                    }
                    {
                        uint _e177 = l;
                        vec4 own = b_params.levels[_e177];
                        if (!((own.w > 0.0))) {
                            continue;
                        }
                        vec3 _e184 = from;
                        float _e185 = far;
                        uint _e193 = l;
                        Sample _e195 = sampled_buf2_((((_e184 + (way_1 * _e185)) - own.xyz) / vec3(own.w)), _e193, own.w, table_4);
                        s = _e195;
                        bool _e197 = s.right;
                        if (_e197) {
                            uint _e198 = l;
                            level = _e198;
                            break;
                        }
                    }
                }
                uint _e202 = j;
                float steps = float((_e202 + 1u));
                float _e206 = far;
                uint _e207 = level;
                out_ = vec4(_e206, 0.0, float(_e207), steps);
                bool _e212 = s.right;
                if (!(_e212)) {
                    break;
                }
                float _e215 = s.value;
                float _e221 = b_params.settings.y;
                if (((_e215 + table_4.error) <= _e221)) {
                    float _e223 = far;
                    uint _e224 = level;
                    out_ = vec4(_e223, 1.0, float(_e224), steps);
                    vec3 _e228 = from;
                    float _e229 = far;
                    uint _e232 = level;
                    uint _e235 = level;
                    vec4 _e237 = b_params.levels[_e235];
                    vec4 _e238 = normal_at_buf3_((_e228 + (way_1 * _e229)), way_1, _e232, _e237, table_4);
                    normal = _e238;
                    break;
                }
                float _e240 = s.least;
                float go = (_e240 * 0.9);
                float _e246 = far;
                float _e248 = far;
                if ((!((go > 0.0)) || ((_e246 + go) <= _e248))) {
                    break;
                }
                float _e251 = limit;
                float _e252 = far;
                if ((go > (_e251 - _e252))) {
                    float _e255 = limit;
                    uint _e256 = level;
                    out_ = vec4(_e255, 2.0, float(_e256), steps);
                    break;
                }
                float _e260 = far;
                far = (_e260 + go);
                float _e262 = far;
                uint _e266 = b_params.limits.x;
                out_ = vec4(_e262, 0.0, 0.0, float(_e266));
            }
        }
    }
    {
        vec4 _e277 = out_;
        b_found[i_2].place = _e277;
        vec4 _e281 = normal;
        b_found[i_2].normal = _e281;
        uvec4 _e288 = b_queue[i_2].source;
        b_found[i_2].source = _e288;
        return;
    }
}

)")};

inline Kernel trace() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 4};
}

inline Kernel traceWaiting() {
    return {joined(kMetal, {0, 1, 2, 11, 12, 3, 4, 5, 6, 7, 8, 9, 13}),
            joined(kGlsl, {0, 13, 2, 14, 15, 16, 5, 6, 7, 8, 9, 10, 11, 17}), 5};
}

} // namespace nemi::compute::field_sparse
