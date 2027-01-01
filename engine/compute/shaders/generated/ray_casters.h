// Made by tools/fledge/shaders.py from ray_casters.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ray_casters {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Triangle {
    float4 a;
    float4 b;
    float4 c;
    float4 albedo;
};

)"),
NEMI_MSL_SOURCE(R"(struct Vertices {
    float4x4 world;
    uint4 range;
    uint4 span;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool fits(float x) {
    return abs(x) <= 50000000.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool good(float4 p) {
    return ((fits(p.x) && fits(p.y)) && fits(p.z)) && ((as_type<uint>(p.w) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Triangle nothing() {
    return Triangle{float4(0.0f), float4(0.0f), float4(0.0f), float4(0.0f)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 place_buf0(float4x4 world, const device uint* words, uint at) {
    return world * float4(as_type<float>(words[at]), as_type<float>(words[at + 1u]), as_type<float>(words[at + 2u]), 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Triangle* triangles [[buffer(0)]], const device uint* vertices [[buffer(1)]], const device uint* indices [[buffer(2)]], device atomic_uint* status [[buffer(3)]], constant Vertices& params [[buffer(8)]]) {
    if (id.x >= params.range.y) {
        return;
    }
    float4 corners[3];
    for (int i_1 = 0; i_1 < 3; i_1++) { corners[i_1] = float4(0.0f); }
    bool right = true;
    for (int k = 0, k_end2 = 3; k < k_end2; k++) {
        uint i = indices[(params.range.x + (id.x * 3u)) + uint(k)];
        if (((i >= params.range.w) || (i < params.span.x)) || ((i - params.span.x) >= params.span.y)) {
            right = false;
            break;
        }
        float4 p = place_buf0(params.world, vertices, i * 15u);
        if (!good(p)) {
            right = false;
            break;
        }
        corners[k] = float4(p.xyz, 0.0f);
    }
    Triangle t = nothing();
    if (right) {
        t = Triangle{corners[0], corners[1], corners[2], float4(0.0f)};
    } else {
        atomic_fetch_or_explicit(&status[0], uint(1), memory_order_relaxed);
    }
    triangles[params.range.z + id.x] = t;
}

)"),
NEMI_MSL_SOURCE(R"(struct Cluster {
    uint4 what;
    uint4 from;
};

)"),
NEMI_MSL_SOURCE(R"(struct Clusters {
    float4x4 world;
    uint4 range;
    uint4 identity;
    uint4 indices;
    uint4 vertices;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Cluster* clusters [[buffer(0)]], const device uint* counters [[buffer(1)]], device uint* offsets [[buffer(2)]], device atomic_uint* status [[buffer(3)]], constant Clusters& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    offsets[0] = uint(0);
    uint count = counters[0];
    if ((((counters[1] != 0u) || (counters[3] != 0u)) || (count == 0u)) || (count > params.range.x)) {
        atomic_fetch_or_explicit(&status[0], uint(1), memory_order_relaxed);
        return;
    }
    uint sum = uint(0);
    for (uint i = uint(0), i_end1 = count; i < i_end1; i++) {
        Cluster c = clusters[i];
        bool mine = (((((c.what.x == params.range.w) && (c.from.y == params.identity.x)) && (c.what.w == params.identity.y)) && (c.from.x >= params.identity.z)) && ((c.from.x - params.identity.z) < params.identity.w)) && (c.from.w == 0u);
        bool whole = ((((c.what.z != 0u) && ((c.what.z % 3u) == 0u)) && (c.from.z < params.indices.y)) && (c.what.z <= (params.indices.y - c.from.z))) && (c.what.y == (params.indices.x + c.from.z));
        if (((!mine) || (!whole)) || (c.what.z / 3u > (params.range.z - sum))) {
            atomic_fetch_or_explicit(&status[0], uint(1), memory_order_relaxed);
            return;
        }
        sum = sum + c.what.z / 3u;
        offsets[i + 1u] = sum;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Triangle* triangles [[buffer(0)]], const device uint* pool [[buffer(1)]], const device Cluster* clusters [[buffer(2)]], const device uint* counters [[buffer(3)]], const device uint* offsets [[buffer(4)]], device atomic_uint* status [[buffer(5)]], constant Clusters& params [[buffer(8)]]) {
    if (id.x >= params.range.z) {
        return;
    }
    Triangle t = nothing();
    uint count = counters[0];
    if ((((atomic_load_explicit(&status[0], memory_order_relaxed) == 0u) && (count > 0u)) && (count <= params.range.x)) && (id.x < offsets[min(count, params.range.x)])) {
        uint low = uint(0);
        uint high = count;
        while ((low + 1u) < high) {
            uint middle = low + (high - low) / 2u;
            if (offsets[middle] <= id.x) {
                low = middle;
            } else {
                high = middle;
            }
        }
        uint first = clusters[low].what.y + ((id.x - offsets[low]) * 3u);
        float4 corners[3];
        for (int i_1 = 0; i_1 < 3; i_1++) { corners[i_1] = float4(0.0f); }
        bool right = true;
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            uint i = pool[first + uint(k)];
            if ((i < params.indices.w) || ((i - params.indices.w) >= params.vertices.x)) {
                right = false;
                break;
            }
            float4 p = place_buf0(params.world, pool, (params.indices.z + i) * 15u);
            if (!good(p)) {
                right = false;
                break;
            }
            corners[k] = float4(p.xyz, 0.0f);
        }
        if (right) {
            t = Triangle{corners[0], corners[1], corners[2], float4(0.0f)};
        } else {
            atomic_fetch_or_explicit(&status[0], uint(1), memory_order_relaxed);
        }
    }
    triangles[params.range.y + id.x] = t;
}

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 links;
};

)"),
NEMI_MSL_SOURCE(R"(struct Level {
    uint4 range;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Triangle* triangles [[buffer(0)]], device Node* nodes [[buffer(1)]], device atomic_uint* status [[buffer(2)]], constant Level& params [[buffer(8)]]) {
    if (id.x >= params.range.y) {
        return;
    }
    uint i = params.range.x + id.x;
    uint4 links = nodes[i].links;
    float3 low = float3(1e30f);
    float3 high = float3(-1e30f);
    if (links.w != 0u) {
        for (uint k = uint(0), k_end1 = links.w; k < k_end1; k++) {
            Triangle t = triangles[links.z + k];
            float3 a = t.a.xyz;
            float3 b = t.b.xyz;
            float3 c = t.c.xyz;
            if ((((((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.x == c.x)) && (a.y == c.y)) && (a.z == c.z)) {
                continue;
            }
            low = min(low, min(a, min(b, c)));
            high = max(high, max(a, max(b, c)));
        }
    } else {
        low = min(nodes[links.x].low.xyz, nodes[links.y].low.xyz);
        high = max(nodes[links.x].high.xyz, nodes[links.y].high.xyz);
    }
    nodes[i].low = float4(low, 0.0f);
    nodes[i].high = float4(high, 0.0f);
    if (i == 0u) {
        atomic_fetch_or_explicit(&status[0], uint(1) << 31, memory_order_relaxed);
    }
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
    vec4 albedo;
};
struct Vertices {
    mat4x4 world;
    uvec4 range;
    uvec4 span;
};
layout(std430, binding = 0) buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_indices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_status[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Vertices b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(bool fits(float x) {
    return (abs(x) <= 50000000.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool good(vec4 p) {
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool _e2 = fits(p.x);
    if (_e2) {
        bool _e6 = fits(p.y);
        local_2 = _e6;
    } else {
        local_2 = false;
    }
    bool _e8 = local_2;
    if (_e8) {
        bool _e12 = fits(p.z);
        local_3 = _e12;
    } else {
        local_3 = false;
    }
    bool _e14 = local_3;
    if (_e14) {
        local_4 = ((floatBitsToUint(p.w) & 2147483647u) <= 2139095039u);
    } else {
        local_4 = false;
    }
    bool _e24 = local_4;
    return _e24;
}

)"),
NEMI_COMPUTE_GLSL(R"(Triangle nothing() {
    return Triangle(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 place_buf0_(mat4x4 world, uint at) {
    uint _e4 = b_vertices[at];
    uint _e10 = b_vertices[(at + 1u)];
    uint _e16 = b_vertices[(at + 2u)];
    return (world * vec4(uintBitsToFloat(_e4), uintBitsToFloat(_e10), uintBitsToFloat(_e16), 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 corners[3] = vec4[3](vec4(0.0), vec4(0.0), vec4(0.0));
    bool right = true;
    int k = 0;
    Triangle t = Triangle(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    Vertices params = b_params;
    if ((id.x >= params.range.y)) {
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e62 = k;
            k = (_e62 + 1);
        }
        loop_init = false;
        int _e20 = k;
        if ((_e20 < 3)) {
        } else {
            break;
        }
        {
            int _e29 = k;
            uint i_1 = b_indices[((params.range.x + (id.x * 3u)) + uint(_e29))];
            if ((((i_1 >= params.range.w) || (i_1 < params.span.x)) || ((i_1 - params.span.x) >= params.span.y))) {
                right = false;
                break;
            }
            vec4 _e52 = place_buf0_(params.world, (i_1 * 15u));
            bool _e53 = good(_e52);
            if (!(_e53)) {
                right = false;
                break;
            }
            int _e56 = k;
            corners[_e56] = vec4(_e52.xyz, 0.0);
        }
    }
    Triangle _e64 = nothing();
    t = _e64;
    bool _e66 = right;
    if (_e66) {
        vec4 _e68 = corners[0];
        vec4 _e70 = corners[1];
        vec4 _e72 = corners[2];
        t = Triangle(_e68, _e70, _e72, vec4(0.0));
    } else {
        uint _e79 = atomicOr(b_status[0], 1u);
    }
    Triangle _e86 = t;
    b_triangles[(params.range.z + id.x)] = _e86;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Cluster {
    uvec4 what;
    uvec4 from;
};
struct Clusters {
    mat4x4 world;
    uvec4 range;
    uvec4 identity;
    uvec4 indices;
    uvec4 vertices;
};
layout(std430, binding = 0) readonly buffer Block0 { Cluster b_clusters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_offsets[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Clusters b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    bool local = false;
    uint sum = 0u;
    uint i = 0u;
    Clusters params = b_params;
    if ((id_1.x != 0u)) {
        return;
    }
    b_offsets[0] = 0u;
    uint i_end3_ = b_counters[0];
    uint _e14 = b_counters[1];
    if (!((_e14 != 0u))) {
        uint _e22 = b_counters[3];
        local = (_e22 != 0u);
    } else {
        local = true;
    }
    bool _e26 = local;
    if (((_e26 || (i_end3_ == 0u)) || (i_end3_ > params.range.x))) {
        uint _e37 = atomicOr(b_status[0], 1u);
        return;
    }
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e150 = i;
            i = (_e150 + 1u);
        }
        loop_init = false;
        uint _e42 = i;
        if ((_e42 < i_end3_)) {
        } else {
            break;
        }
        {
            uint _e45 = i;
            Cluster c = b_clusters[_e45];
            bool mine = ((((((c.what.x == params.range.w) && (c.from.y == params.identity.x)) && (c.what.w == params.identity.y)) && (c.from.x >= params.identity.z)) && ((c.from.x - params.identity.z) < params.identity.w)) && (c.from.w == 0u));
            uint _e90 = c.what.z;
            bool whole = (((((c.what.z != 0u) && ((_e90 - 3u * (_e90 / 3u)) == 0u)) && (c.from.z < params.indices.y)) && (c.what.z <= (params.indices.y - c.from.z))) && (c.what.y == (params.indices.x + c.from.z)));
            uint _e129 = sum;
            if (((!(mine) || !(whole)) || ((c.what.z / 3u) > (params.range.z - _e129)))) {
                uint _e136 = atomicOr(b_status[0], 1u);
                return;
            }
            uint _e137 = sum;
            sum = (_e137 + (c.what.z / 3u));
            uint _e144 = i;
            uint _e148 = sum;
            b_offsets[(_e144 + 1u)] = _e148;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Cluster {
    uvec4 what;
    uvec4 from;
};
struct Clusters {
    mat4x4 world;
    uvec4 range;
    uvec4 identity;
    uvec4 indices;
    uvec4 vertices;
};
layout(std430, binding = 0) buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_pool[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { Cluster b_clusters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_counters[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_offsets[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_status[]; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 place_buf0_res(mat4x4 world_1, uint at_1) {
    uint _e4 = b_pool[at_1];
    uint _e10 = b_pool[(at_1 + 1u)];
    uint _e16 = b_pool[(at_1 + 2u)];
    return (world_1 * vec4(uintBitsToFloat(_e4), uintBitsToFloat(_e10), uintBitsToFloat(_e16), 1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Triangle t_1 = Triangle(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    bool local_1 = false;
    uint low = 0u;
    uint high = 0u;
    vec4 corners_1[3] = vec4[3](vec4(0.0), vec4(0.0), vec4(0.0));
    bool right_1 = true;
    int k_1 = 0;
    Clusters params = b_params;
    if ((id_2.x >= params.range.z)) {
        return;
    }
    Triangle _e7 = nothing();
    t_1 = _e7;
    uint count = b_counters[0];
    uint _e14 = b_status[0];
    if ((((_e14 == 0u) && (count > 0u)) && (count <= params.range.x))) {
        uint _e32 = b_offsets[min(count, params.range.x)];
        local_1 = (id_2.x < _e32);
    } else {
        local_1 = false;
    }
    bool _e35 = local_1;
    if (_e35) {
        high = count;
        while(true) {
            uint _e39 = low;
            uint _e42 = high;
            if (((_e39 + 1u) < _e42)) {
            } else {
                break;
            }
            {
                uint _e44 = low;
                uint _e45 = high;
                uint _e46 = low;
                uint middle = (_e44 + ((_e45 - _e46) / 2u));
                uint _e53 = b_offsets[middle];
                if ((_e53 <= id_2.x)) {
                    low = middle;
                } else {
                    high = middle;
                }
            }
        }
        uint _e57 = low;
        uint _e61 = b_clusters[_e57].what.y;
        uint _e64 = low;
        uint _e66 = b_offsets[_e64];
        uint first = (_e61 + ((id_2.x - _e66) * 3u));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e119 = k_1;
                k_1 = (_e119 + 1);
            }
            loop_init = false;
            int _e84 = k_1;
            if ((_e84 < 3)) {
            } else {
                break;
            }
            {
                int _e87 = k_1;
                uint i_1 = b_pool[(first + uint(_e87))];
                if (((i_1 < params.indices.w) || ((i_1 - params.indices.w) >= params.vertices.x))) {
                    right_1 = false;
                    break;
                }
                vec4 _e109 = place_buf0_res(params.world, ((params.indices.z + i_1) * 15u));
                bool _e110 = good(_e109);
                if (!(_e110)) {
                    right_1 = false;
                    break;
                }
                int _e113 = k_1;
                corners_1[_e113] = vec4(_e109.xyz, 0.0);
            }
        }
        bool _e121 = right_1;
        if (_e121) {
            vec4 _e123 = corners_1[0];
            vec4 _e125 = corners_1[1];
            vec4 _e127 = corners_1[2];
            t_1 = Triangle(_e123, _e125, _e127, vec4(0.0));
        } else {
            uint _e134 = atomicOr(b_status[0], 1u);
        }
    }
    Triangle _e141 = t_1;
    b_triangles[(params.range.y + id_2.x)] = _e141;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Triangle {
    vec4 a;
    vec4 b;
    vec4 c;
    vec4 albedo;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 links;
};
struct Level {
    uvec4 range;
};
layout(std430, binding = 0) readonly buffer Block0 { Triangle b_triangles[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_status[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Level b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    vec3 low_1 = vec3(1e30);
    vec3 high_1 = vec3(-1e30);
    uint k_2 = 0u;
    Level params = b_params;
    if ((id_3.x >= params.range.y)) {
        return;
    }
    uint i_1 = (params.range.x + id_3.x);
    uvec4 links = b_nodes[i_1].links;
    if ((links.w != 0u)) {
        uint k_end6_ = links.w;
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                uint _e73 = k_2;
                k_2 = (_e73 + 1u);
            }
            loop_init = false;
            uint _e27 = k_2;
            if ((_e27 < k_end6_)) {
            } else {
                break;
            }
            {
                uint _e31 = k_2;
                Triangle t_2 = b_triangles[(links.z + _e31)];
                vec3 a = t_2.a.xyz;
                vec3 b = t_2.b.xyz;
                vec3 c = t_2.c.xyz;
                if (((((((a.x == b.x) && (a.y == b.y)) && (a.z == b.z)) && (a.x == c.x)) && (a.y == c.y)) && (a.z == c.z))) {
                    continue;
                }
                vec3 _e64 = low_1;
                low_1 = min(_e64, min(a, min(b, c)));
                vec3 _e68 = high_1;
                high_1 = max(_e68, max(a, max(b, c)));
            }
        }
    } else {
        vec4 _e79 = b_nodes[links.x].low;
        vec4 _e85 = b_nodes[links.y].low;
        low_1 = min(_e79.xyz, _e85.xyz);
        vec4 _e92 = b_nodes[links.x].high;
        vec4 _e98 = b_nodes[links.y].high;
        high_1 = max(_e92.xyz, _e98.xyz);
    }
    vec3 _e104 = low_1;
    b_nodes[i_1].low = vec4(_e104, 0.0);
    vec3 _e110 = high_1;
    b_nodes[i_1].high = vec4(_e110, 0.0);
    if ((i_1 == 0u)) {
        uint _e118 = atomicOr(b_status[0], 2147483648u);
        return;
    } else {
        return;
    }
}

)")};

inline Kernel fromVertices() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 4};
}

inline Kernel scan() {
    return {joined(kMetal, {0, 8, 9, 10}),
            joined(kGlsl, {0, 11, 12, 13, 4, 14, 15}), 4};
}

inline Kernel fromClusters() {
    return {joined(kMetal, {0, 1, 8, 9, 5, 3, 4, 6, 11}),
            joined(kGlsl, {0, 16, 17, 18, 19, 20, 21, 14, 6, 7, 8, 22, 23}), 6};
}

inline Kernel refit() {
    return {joined(kMetal, {0, 1, 12, 13, 14}),
            joined(kGlsl, {0, 24, 25, 26, 27, 28}), 3};
}

} // namespace nemi::compute::ray_casters
