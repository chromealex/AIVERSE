// Made by tools/fledge/shaders.py from ploc_tree.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ploc_tree {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Bounds {
    float4 low;
    float4 high;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    float4 low;
    float4 key_scale;
    float4 cost_scale;
    uint4 info;
    uint4 at;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool valid(float3 low, float3 high) {
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        if ((((as_type<uint>(low[k]) & 2147483647u) > 2139095039u) || ((as_type<uint>(high[k]) & 2147483647u) > 2139095039u)) || (!(((abs(low[k]) <= 1000000000000000.0f) && (abs(high[k]) <= 1000000000000000.0f)) && (low[k] <= high[k])))) {
            return false;
        }
    }
    return true;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float flush(float x) {
    return select(x, 0.0f, abs(x) < 1.1754944e-38f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float on_grid(float v, float low, float scale) {
    return flush(flush(flush(v) - low) * scale);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint key_of(float low, float high, float from, float scale) {
    float center = flush(flush(flush(low) + flush(high)) * 0.5f);
    return uint(clamp(on_grid(center, from, scale), 0.0f, 1023.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint spread(uint x) {
    uint v = x & 1023u;
    v = (v | (v << 16)) & 50331903u;
    v = (v | (v << 8)) & 50393103u;
    v = (v | (v << 4)) & 51130563u;
    return (v | (v << 2)) & 153391689u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint code(uint x, uint y, uint z) {
    return (spread(x) | (spread(y) << 1)) | (spread(z) << 2);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], device uint2* pairs [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    float3 low = boxes[i].low.xyz;
    float3 high = boxes[i].high.xyz;
    uint key = none();
    if (valid(low, high)) {
        uint x = key_of(low.x, high.x, params.low.x, params.key_scale.x);
        uint y = key_of(low.y, high.y, params.low.y, params.key_scale.y);
        uint z = key_of(low.z, high.z, params.low.z, params.key_scale.z);
        key = code(x, y, z);
    }
    pairs[i] = uint2(key, i);
}

)"),
NEMI_MSL_SOURCE(R"(struct Node {
    float4 low;
    float4 high;
    uint4 link;
    uint4 cost;
    uint4 size_;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint sides(float low, float high, float from, float scale) {
    uint l = uint(clamp(floor(on_grid(low, from, scale)), 0.0f, 32767.0f));
    uint h = uint(clamp(ceil(on_grid(high, from, scale)), 0.0f, 32767.0f));
    return l | (h << 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], const device uint2* pairs [[buffer(1)]], device Node* nodes [[buffer(2)]], device uint* work [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint n = params.info.x;
    if (i >= n) {
        return;
    }
    uint j = pairs[i].y;
    if (j >= n) {
        j = i;
    }
    float4 low = boxes[j].low;
    float4 high = boxes[j].high;
    bool good = valid(low.xyz, high.xyz);
    uint4 cost = uint4(2147418112u, 2147418112u, 2147418112u, 1u);
    if (good) {
        for (int k = 0, k_end2 = 3; k < k_end2; k++) {
            cost[k] = sides(low[k], high[k], params.low[k], params.cost_scale[k]);
        }
    }
    nodes[i] = Node{low, high, uint4(j, none(), none(), select(uint(3), uint(2), good)), cost, uint4(1u, 1u, 1u, 0u)};
    work[params.at.y + i] = i;
    if (i == 0u) {
        uint state = params.at.w;
        work[state] = n;
        work[state + 1u] = n;
        work[state + 2u] = uint(0);
        work[state + 3u] = uint(0);
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint pair_cost(uint4 a, uint4 b) {
    uint x = max(a.x >> 16, b.x >> 16) - min(a.x & 65535u, b.x & 65535u);
    uint y = max(a.y >> 16, b.y >> 16) - min(a.y & 65535u, b.y & 65535u);
    uint z = max(a.z >> 16, b.z >> 16) - min(a.z & 65535u, b.z & 65535u);
    return ((x * y) + (y * z)) + (z * x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], device uint* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint m = work[params.at.w];
    if (i >= m) {
        return;
    }
    uint clusters = select(params.at.z, params.at.y, params.info.w == 0u);
    uint4 mine = nodes[work[clusters + i]].cost;
    uint best = none();
    uint best_tie = none();
    uint pick = i;
    uint low = select(uint(0), i - 8u, i > 8u);
    for (int k = int(low), k_end1 = (int(min(m - 1u, i + 8u)) + 1); k < k_end1; k++) {
        uint j = uint(k);
        if (j == i) {
            continue;
        }
        uint cost = pair_cost(mine, nodes[work[clusters + j]].cost);
        uint first = min(i, j);
        uint tie = (((max(i, j) - first) << 22) | ((first & 1u) << 21)) | first;
        if ((cost < best) || ((cost == best) && (tie < best_tie))) {
            best = cost;
            best_tie = tie;
            pick = j;
        }
    }
    work[params.at.x + i] = pick;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* work [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint keep = uint(0);
    if (i < work[params.at.w]) {
        uint j = work[params.at.x + i];
        keep = uint(1);
        if (i > j) {
            if (work[params.at.x + j] == i) {
                keep = uint(0);
            }
        }
    }
    work[i] = keep;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 low_of(Node n) {
    return select(n.low.xyz, float3(1e30f), (n.link.w & 3u) == 3u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 high_of(Node n) {
    return select(n.high.xyz, float3(-1e30f), (n.link.w & 3u) == 3u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Node parent_of(Node a, Node b, uint ia, uint ib) {
    uint4 cost = uint4(0u, 0u, 0u, a.cost.w + b.cost.w);
    for (int k = 0, k_end1 = 3; k < k_end1; k++) {
        cost[k] = min(a.cost[k] & 65535u, b.cost[k] & 65535u) | (max(a.cost[k] >> 16, b.cost[k] >> 16) << 16);
    }
    uint size_ = select((1u + a.size_.x) + b.size_.x, uint(1), cost.w <= 8u);
    bool whole = size_ <= 127u;
    return Node{float4(min(low_of(a), low_of(b)), 0.0f), float4(max(high_of(a), high_of(b)), 0.0f), uint4(ia, ib, none(), (a.link.w | b.link.w) & 1u), cost, uint4(size_, select(a.size_.y + b.size_.y, size_, whole), select(a.size_.z + b.size_.z, uint(1), whole), 0u)};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Node* nodes [[buffer(0)]], device uint* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= work[params.at.w]) {
        return;
    }
    uint from = select(params.at.z, params.at.y, params.info.w == 0u);
    uint to = select(params.at.y, params.at.z, params.info.w == 0u);
    uint j = work[params.at.x + i];
    bool both = (j != i) && (work[params.at.x + j] == i);
    if (both && (i > j)) {
        return;
    }
    uint place = work[i];
    uint a = work[from + i];
    if (!both) {
        work[to + place] = a;
        return;
    }
    uint b = work[from + j];
    uint made = work[params.at.w + 1u] + (j - work[j]);
    nodes[made] = parent_of(nodes[a], nodes[b], a, b);
    nodes[a].link.z = made;
    nodes[b].link.z = made;
    work[to + place] = made;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* work [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    uint state = params.at.w;
    uint m = work[state];
    uint base = work[state + 1u];
    uint joined = uint(0);
    if (m > 1u) {
        uint last = m - 1u;
        uint j = work[params.at.x + last];
        bool gone = (last > j) && (work[params.at.x + j] == last);
        uint left = work[last] + select(uint(1), uint(0), gone);
        joined = m - left;
        work[state] = left;
        work[state + 1u] = base + joined;
    }
    work[(state + 4u) + (4u * params.info.z)] = base;
    work[(state + 5u) + (4u * params.info.z)] = base + joined;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Node* nodes [[buffer(0)]], device uint* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    uint state = params.at.w;
    uint m = work[state];
    uint start = work[state + 1u];
    uint next = start;
    uint clusters = select(params.at.z, params.at.y, params.info.w == 0u);
    for (int r = 0, r_end2 = 32; r < r_end2; r++) {
        if (m <= 1u) {
            break;
        }
        for (int k = 0, k_end3 = int(m / 2u); k < k_end3; k++) {
            uint a = work[clusters + (uint(k) * 2u)];
            uint b = work[(clusters + (uint(k) * 2u)) + 1u];
            nodes[next] = parent_of(nodes[a], nodes[b], a, b);
            nodes[a].link.z = next;
            nodes[b].link.z = next;
            work[clusters + uint(k)] = next;
            next = next + 1u;
        }
        if ((m % 2u) != 0u) {
            work[clusters + m / 2u] = work[(clusters + m) - 1u];
        }
        m = (m + 1u) / 2u;
    }
    work[state] = m;
    work[state + 1u] = next;
    work[(state + 4u) + (4u * params.info.z)] = start;
    work[(state + 5u) + (4u * params.info.z)] = next;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Item {
    float4 low;
    float4 high;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Item empty(uint4 info) {
    return S1_Item{float4(0.0f), float4(0.0f), info};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Node* nodes [[buffer(0)]], device S1_Item* wide [[buffer(1)]], device S1_Item* entries [[buffer(2)]], device uint* work [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint n = params.info.x;
    uint all_ = (2u * n) - 1u;
    uint room = params.info.y;
    if (i >= all_) {
        return;
    }
    uint root = select((2u * n) - 2u, uint(0), n <= 1u);
    uint4 sizes = nodes[root].size_;
    if ((i < room) && (i >= sizes.z)) {
        wide[i] = empty(uint4(0u));
    }
    if (i == root) {
        work[params.at.w + 2u] = room + sizes.y;
        work[params.at.w + 3u] = sizes.z;
    }
    Node node = nodes[i];
    bool top = i == root;
    bool kept = node.size_.x <= 127u;
    if (!top) {
        Node above = nodes[node.link.z];
        top = above.size_.x > 127u;
        kept = kept && (above.cost.w > 8u);
    }
    if ((i >= n) && (!kept)) {
        return;
    }
    uint place = uint(0);
    uint entry = uint(0);
    uint tree = uint(0);
    uint c = i;
    for (int g = 0, g_end1 = int(all_); g < g_end1; g++) {
        if (c == root) {
            break;
        }
        uint parent = nodes[c].link.z;
        if (parent >= all_) {
            break;
        }
        if (c == nodes[parent].link.y) {
            uint left = nodes[parent].link.x;
            entry = entry + nodes[left].cost.w;
            place = place + nodes[left].size_.y;
            tree = tree + nodes[left].size_.z;
        }
        if (nodes[parent].size_.x <= 127u) {
            place = place + 1u;
        }
        c = parent;
    }
    if (i < n) {
        entries[entry] = S1_Item{node.low, node.high, uint4(node.link.x, 0u, 0u, 0u)};
    }
    if (!kept) {
        return;
    }
    uint at = room + place;
    uint flag = node.link.w & 1u;
    bool leaf = node.cost.w <= 8u;
    uint4 info = select(uint4(0u, 0u, at + node.size_.x, flag), uint4(entry, node.cost.w, at + 1u, flag), leaf);
    wide[at] = S1_Item{node.low, node.high, info};
    if (top) {
        wide[tree] = empty(uint4(at, 0u, at + node.size_.x, 0u));
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Bounds* boxes [[buffer(0)]], device Node* nodes [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint j = nodes[i].link.x;
    if (j >= params.info.x) {
        return;
    }
    float4 low = boxes[j].low;
    float4 high = boxes[j].high;
    nodes[i].low = low;
    nodes[i].high = high;
    nodes[i].link.w = select(uint(3), uint(2), valid(low.xyz, high.xyz));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void update_buf0(device Node* nodes, uint at) {
    uint4 link = nodes[at].link;
    Node a = nodes[link.x];
    Node b = nodes[link.y];
    nodes[at].low = float4(min(low_of(a), low_of(b)), 0.0f);
    nodes[at].high = float4(max(high_of(a), high_of(b)), 0.0f);
    nodes[at].link.w = (a.link.w | b.link.w) & 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Node* nodes [[buffer(0)]], const device uint* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    uint round_ = (params.at.w + 4u) + (4u * params.info.z);
    uint first = work[round_];
    uint end = work[round_ + 1u];
    if (end > ((2u * params.info.x) - 1u)) {
        return;
    }
    if (params.info.w != 0u) {
        if (i == 0u) {
            for (int k = int(first), k_end1 = int(end); k < k_end1; k++) {
                update_buf0(nodes, uint(k));
            }
        }
        return;
    }
    if ((first + i) < end) {
        update_buf0(nodes, first + i);
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Bounds {
    vec4 low;
    vec4 high;
};
struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool valid(vec3 low, vec3 high) {
    int k_4 = 0;
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e57 = k_4;
            k_4 = (_e57 + 1);
        }
        loop_init = false;
        int _e5 = k_4;
        if ((_e5 < 3)) {
        } else {
            break;
        }
        {
            int _e7 = k_4;
            if (!(((floatBitsToUint(low[_e7]) & 2147483647u) > 2139095039u))) {
                int _e17 = k_4;
                local_2 = ((floatBitsToUint(high[_e17]) & 2147483647u) > 2139095039u);
            } else {
                local_2 = true;
            }
            bool _e25 = local_2;
            if (!(_e25)) {
                int _e29 = k_4;
                if ((abs(low[_e29]) <= 1000000000000000.0)) {
                    int _e36 = k_4;
                    local_4 = (abs(high[_e36]) <= 1000000000000000.0);
                } else {
                    local_4 = false;
                }
                bool _e42 = local_4;
                if (_e42) {
                    int _e45 = k_4;
                    int _e47 = k_4;
                    local_5 = (low[_e45] <= high[_e47]);
                } else {
                    local_5 = false;
                }
                bool _e51 = local_5;
                local_3 = !(_e51);
            } else {
                local_3 = true;
            }
            bool _e54 = local_3;
            if (_e54) {
                return false;
            }
        }
    }
    return true;
}

)"),
NEMI_COMPUTE_GLSL(R"(float flush(float x) {
    return ((abs(x) < 1.1754944e-38) ? 0.0 : x);
}

)"),
NEMI_COMPUTE_GLSL(R"(float on_grid(float v, float low_1, float scale) {
    float _e3 = flush(v);
    float _e5 = flush((_e3 - low_1));
    float _e7 = flush((_e5 * scale));
    return _e7;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint key_of(float low_2, float high_1, float from, float scale_1) {
    float _e4 = flush(low_2);
    float _e5 = flush(high_1);
    float _e7 = flush((_e4 + _e5));
    float _e10 = flush((_e7 * 0.5));
    float _e11 = on_grid(_e10, from, scale_1);
    return uint(clamp(_e11, 0.0, 1023.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint spread(uint x_1) {
    uint v_1 = 0u;
    v_1 = (x_1 & 1023u);
    uint _e4 = v_1;
    uint _e5 = v_1;
    v_1 = ((_e4 | (_e5 << 16u)) & 50331903u);
    uint _e11 = v_1;
    uint _e12 = v_1;
    v_1 = ((_e11 | (_e12 << 8u)) & 50393103u);
    uint _e18 = v_1;
    uint _e19 = v_1;
    v_1 = ((_e18 | (_e19 << 4u)) & 51130563u);
    uint _e25 = v_1;
    uint _e26 = v_1;
    return ((_e25 | (_e26 << 2u)) & 153391689u);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint key = 0u;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    vec4 _e10 = b_boxes[i].low;
    vec3 low_3 = _e10.xyz;
    vec4 _e15 = b_boxes[i].high;
    vec3 high_2 = _e15.xyz;
    uint _e17 = none();
    key = _e17;
    bool _e19 = valid(low_3, high_2);
    if (_e19) {
        uint _e26 = key_of(low_3.x, high_2.x, params.low.x, params.key_scale.x);
        uint _e33 = key_of(low_3.y, high_2.y, params.low.y, params.key_scale.y);
        uint _e40 = key_of(low_3.z, high_2.z, params.low.z, params.key_scale.z);
        uint _e41 = spread(_e26);
        uint _e42 = spread(_e33);
        uint _e46 = spread(_e40);
        key = ((_e41 | (_e42 << 1u)) | (_e46 << 2u));
    }
    uint _e52 = key;
    b_pairs[i] = uvec2(_e52, i);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Bounds {
    vec4 low;
    vec4 high;
};
struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 link;
    uvec4 cost;
    uvec4 size;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Bounds b_boxes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec2 b_pairs[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint j = 0u;
    uvec4 cost = uvec4(2147418112u, 2147418112u, 2147418112u, 1u);
    int k = 0;
    Params params = b_params;
    uint i = id_1.x;
    uint n_2 = params.info.x;
    if ((i >= n_2)) {
        return;
    }
    uint _e10 = b_pairs[i].y;
    j = _e10;
    uint _e12 = j;
    if ((_e12 >= n_2)) {
        j = i;
    }
    uint _e15 = j;
    vec4 low_3 = b_boxes[_e15].low;
    uint _e20 = j;
    vec4 high_2 = b_boxes[_e20].high;
    bool _e26 = valid(low_3.xyz, high_2.xyz);
    if (_e26) {
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e66 = k;
                k = (_e66 + 1);
            }
            loop_init_2 = false;
            int _e36 = k;
            if ((_e36 < 3)) {
            } else {
                break;
            }
            {
                int _e38 = k;
                float low_6_ = low_3[_e38];
                int _e40 = k;
                float high_7_ = high_2[_e40];
                int _e43 = k;
                float from_8_ = params.low[_e43];
                int _e46 = k;
                float scale_9_ = params.cost_scale[_e46];
                float _e48 = on_grid(low_6_, from_8_, scale_9_);
                uint l_10_ = uint(clamp(floor(_e48), 0.0, 32767.0));
                float _e54 = on_grid(high_7_, from_8_, scale_9_);
                uint h_11_ = uint(clamp(ceil(_e54), 0.0, 32767.0));
                int _e60 = k;
                cost[_e60] = (l_10_ | (h_11_ << 16u));
            }
        }
    }
    uint _e70 = j;
    uint _e71 = none();
    uint _e72 = none();
    uvec4 _e77 = cost;
    b_nodes[i] = Node(low_3, high_2, uvec4(_e70, _e71, _e72, (_e26 ? 2u : 3u)), _e77, uvec4(1u, 1u, 1u, 0u));
    b_work[(params.at.y + i)] = i;
    if ((i == 0u)) {
        uint state = params.at.w;
        b_work[state] = n_2;
        b_work[(state + 1u)] = n_2;
        b_work[(state + 2u)] = 0u;
        b_work[(state + 3u)] = 0u;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 link;
    uvec4 cost;
    uvec4 size;
};
layout(std430, binding = 0) readonly buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    uint best = 0u;
    uint best_tie = 0u;
    uint pick = 0u;
    int k_1 = 0;
    Params params = b_params;
    uint i = id_2.x;
    uint m_1 = b_work[params.at.w];
    if ((i >= m_1)) {
        return;
    }
    uint clusters = ((params.info.w == 0u) ? params.at.y : params.at.z);
    uint _e23 = b_work[(clusters + i)];
    uvec4 a_13_ = b_nodes[_e23].cost;
    uint _e27 = none();
    best = _e27;
    uint _e29 = none();
    best_tie = _e29;
    pick = i;
    uint low_3 = ((i > 8u) ? (i - 8u) : 0u);
    int k_end12_ = (int(min((m_1 - 1u), (i + 8u))) + 1);
    k_1 = int(low_3);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e131 = k_1;
            k_1 = (_e131 + 1);
        }
        loop_init_2 = false;
        int _e48 = k_1;
        if ((_e48 < k_end12_)) {
        } else {
            break;
        }
        {
            int _e50 = k_1;
            uint j_1 = uint(_e50);
            if ((j_1 == i)) {
                continue;
            }
            uint _e57 = b_work[(clusters + j_1)];
            uvec4 b_14_ = b_nodes[_e57].cost;
            uint x_15_ = (max((a_13_.x >> 16u), (b_14_.x >> 16u)) - min((a_13_.x & 65535u), (b_14_.x & 65535u)));
            uint y_16_ = (max((a_13_.y >> 16u), (b_14_.y >> 16u)) - min((a_13_.y & 65535u), (b_14_.y & 65535u)));
            uint z_17_ = (max((a_13_.z >> 16u), (b_14_.z >> 16u)) - min((a_13_.z & 65535u), (b_14_.z & 65535u)));
            uint cost_2 = (((x_15_ * y_16_) + (y_16_ * z_17_)) + (z_17_ * x_15_));
            uint first = min(i, j_1);
            uint tie = ((((max(i, j_1) - first) << 22u) | ((first & 1u) << 21u)) | first);
            uint _e122 = best;
            uint _e124 = best;
            uint _e126 = best_tie;
            if (((cost_2 < _e122) || ((cost_2 == _e124) && (tie < _e126)))) {
                best = cost_2;
                best_tie = tie;
                pick = j_1;
            }
        }
    }
    uint _e138 = pick;
    b_work[(params.at.x + i)] = _e138;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
layout(std430, binding = 0) buffer Block0 { uint b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint keep = 0u;
    Params params = b_params;
    uint i = id_3.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint _e13 = b_work[params.at.w];
    if ((i < _e13)) {
        uint j_1 = b_work[(params.at.x + i)];
        keep = 1u;
        if ((i > j_1)) {
            uint _e28 = b_work[(params.at.x + j_1)];
            if ((_e28 == i)) {
                keep = 0u;
            }
        }
    }
    uint _e33 = keep;
    b_work[i] = _e33;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 link;
    uvec4 cost;
    uvec4 size;
};
layout(std430, binding = 0) buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(vec3 low_of(Node n) {
    return (((n.link.w & 3u) == 3u) ? vec3(1e30) : n.low.xyz);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 high_of(Node n_1) {
    return (((n_1.link.w & 3u) == 3u) ? vec3(-1e30) : n_1.high.xyz);
}

)"),
NEMI_COMPUTE_GLSL(R"(Node parent_of(Node a, Node b, uint ia, uint ib) {
    uvec4 cost_1 = uvec4(0u);
    int k_5 = 0;
    cost_1 = uvec4(0u, 0u, 0u, (a.cost.w + b.cost.w));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e47 = k_5;
            k_5 = (_e47 + 1);
        }
        loop_init_1 = false;
        int _e17 = k_5;
        if ((_e17 < 3)) {
        } else {
            break;
        }
        {
            int _e19 = k_5;
            int _e22 = k_5;
            int _e27 = k_5;
            int _e33 = k_5;
            int _e38 = k_5;
            cost_1[_e19] = (min((a.cost[_e22] & 65535u), (b.cost[_e27] & 65535u)) | (max((a.cost[_e33] >> 16u), (b.cost[_e38] >> 16u)) << 16u));
        }
    }
    uint _e58 = cost_1.w;
    uint size = ((_e58 <= 8u) ? 1u : ((1u + a.size.x) + b.size.x));
    bool whole = (size <= 127u);
    vec3 _e64 = low_of(a);
    vec3 _e65 = low_of(b);
    vec3 _e69 = high_of(a);
    vec3 _e70 = high_of(b);
    uint _e74 = none();
    uvec4 _e83 = cost_1;
    return Node(vec4(min(_e64, _e65), 0.0), vec4(max(_e69, _e70), 0.0), uvec4(ia, ib, _e74, ((a.link.w | b.link.w) & 1u)), _e83, uvec4(size, (whole ? size : (a.size.y + b.size.y)), (whole ? 1u : (a.size.z + b.size.z)), 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    bool local = false;
    Params params = b_params;
    uint i = id_4.x;
    uint _e8 = b_work[params.at.w];
    if ((i >= _e8)) {
        return;
    }
    uint from_1 = ((params.info.w == 0u) ? params.at.y : params.at.z);
    uint to = ((params.info.w == 0u) ? params.at.z : params.at.y);
    uint j_1 = b_work[(params.at.x + i)];
    if ((j_1 != i)) {
        uint _e42 = b_work[(params.at.x + j_1)];
        local = (_e42 == i);
    } else {
        local = false;
    }
    bool both = local;
    if ((both && (i > j_1))) {
        return;
    }
    uint place_1 = b_work[i];
    uint a_1 = b_work[(from_1 + i)];
    if (!(both)) {
        b_work[(to + place_1)] = a_1;
        return;
    }
    uint b_1 = b_work[(from_1 + j_1)];
    uint _e69 = b_work[(params.at.w + 1u)];
    uint _e72 = b_work[j_1];
    uint made = (_e69 + (j_1 - _e72));
    Node _e79 = b_nodes[a_1];
    Node _e82 = b_nodes[b_1];
    Node _e83 = parent_of(_e79, _e82, a_1, b_1);
    b_nodes[made] = _e83;
    b_nodes[a_1].link.z = made;
    b_nodes[b_1].link.z = made;
    b_work[(to + place_1)] = made;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    uint joined = 0u;
    bool local_1 = false;
    Params params = b_params;
    if ((id_5.x != 0u)) {
        return;
    }
    uint state = params.at.w;
    uint m_1 = b_work[state];
    uint base = b_work[(state + 1u)];
    if ((m_1 > 1u)) {
        uint last = (m_1 - 1u);
        uint j_1 = b_work[(params.at.x + last)];
        if ((last > j_1)) {
            uint _e36 = b_work[(params.at.x + j_1)];
            local_1 = (_e36 == last);
        } else {
            local_1 = false;
        }
        bool gone = local_1;
        uint _e42 = b_work[last];
        uint left = (_e42 + (gone ? 0u : 1u));
        joined = (m_1 - left);
        b_work[state] = left;
        uint _e54 = joined;
        b_work[(state + 1u)] = (base + _e54);
    }
    b_work[((state + 4u) + (4u * params.info.z))] = base;
    uint _e74 = joined;
    b_work[((state + 5u) + (4u * params.info.z))] = (base + _e74);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    uint m = 0u;
    uint next = 0u;
    int r = 0;
    int k_2 = 0;
    Params params = b_params;
    if ((id_6.x != 0u)) {
        return;
    }
    uint state = params.at.w;
    uint _e10 = b_work[state];
    m = _e10;
    uint start = b_work[(state + 1u)];
    next = start;
    uint clusters = ((params.info.w == 0u) ? params.at.y : params.at.z);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e117 = r;
            r = (_e117 + 1);
        }
        loop_init_2 = false;
        int _e30 = r;
        if ((_e30 < 32)) {
        } else {
            break;
        }
        {
            uint _e32 = m;
            if ((_e32 <= 1u)) {
                break;
            }
            uint _e35 = m;
            int k_end20_ = int((_e35 / 2u));
            k_2 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e91 = k_2;
                    k_2 = (_e91 + 1);
                }
                loop_init_3 = false;
                int _e41 = k_2;
                if ((_e41 < k_end20_)) {
                } else {
                    break;
                }
                {
                    int _e44 = k_2;
                    uint a_1 = b_work[(clusters + (uint(_e44) * 2u))];
                    int _e52 = k_2;
                    uint b_1 = b_work[((clusters + (uint(_e52) * 2u)) + 1u)];
                    uint _e62 = next;
                    Node _e66 = b_nodes[a_1];
                    Node _e69 = b_nodes[b_1];
                    Node _e70 = parent_of(_e66, _e69, a_1, b_1);
                    b_nodes[_e62] = _e70;
                    uint _e75 = next;
                    b_nodes[a_1].link.z = _e75;
                    uint _e80 = next;
                    b_nodes[b_1].link.z = _e80;
                    int _e82 = k_2;
                    uint _e86 = next;
                    b_work[(clusters + uint(_e82))] = _e86;
                    uint _e87 = next;
                    next = (_e87 + 1u);
                }
            }
            uint _e93 = m;
            if (((_e93 - 2u * (_e93 / 2u)) != 0u)) {
                uint _e99 = m;
                uint _e105 = m;
                uint _e110 = b_work[((clusters + _e105) - 1u)];
                b_work[(clusters + (_e99 / 2u))] = _e110;
            }
            uint _e111 = m;
            m = ((_e111 + 1u) / 2u);
        }
    }
    uint _e121 = m;
    b_work[state] = _e121;
    uint _e126 = next;
    b_work[(state + 1u)] = _e126;
    b_work[((state + 4u) + (4u * params.info.z))] = start;
    uint _e145 = next;
    b_work[((state + 5u) + (4u * params.info.z))] = _e145;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    vec4 low;
    vec4 key_scale;
    vec4 cost_scale;
    uvec4 info;
    uvec4 at;
};
struct Node {
    vec4 low;
    vec4 high;
    uvec4 link;
    uvec4 cost;
    uvec4 size;
};
struct S1_Item {
    vec4 low;
    vec4 high;
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { S1_Item b_wide[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { S1_Item b_entries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S1_Item empty(uvec4 info) {
    return S1_Item(vec4(0.0), vec4(0.0), info);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    bool top = false;
    bool kept = false;
    uint place = 0u;
    uint entry = 0u;
    uint tree = 0u;
    uint c = 0u;
    int g = 0;
    Params params = b_params;
    uint i = id_7.x;
    uint n_2 = params.info.x;
    uint all_ = ((2u * n_2) - 1u);
    uint room = params.info.y;
    if ((i >= all_)) {
        return;
    }
    uint root = ((n_2 <= 1u) ? 0u : ((2u * n_2) - 2u));
    uvec4 sizes = b_nodes[root].size;
    if (((i < room) && (i >= sizes.z))) {
        S1_Item _e33 = empty(uvec4(0u));
        b_wide[i] = _e33;
    }
    if ((i == root)) {
        b_work[(params.at.w + 2u)] = (room + sizes.y);
        b_work[(params.at.w + 3u)] = sizes.z;
    }
    Node node = b_nodes[i];
    top = (i == root);
    kept = (node.size.x <= 127u);
    bool _e60 = top;
    if (!(_e60)) {
        Node above = b_nodes[node.link.z];
        top = (above.size.x > 127u);
        bool _e71 = kept;
        kept = (_e71 && (above.cost.w > 8u));
    }
    bool _e78 = kept;
    if (((i >= n_2) && !(_e78))) {
        return;
    }
    c = i;
    int g_end21_ = int(all_);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e146 = g;
            g = (_e146 + 1);
        }
        loop_init_2 = false;
        int _e91 = g;
        if ((_e91 < g_end21_)) {
        } else {
            break;
        }
        {
            uint _e93 = c;
            if ((_e93 == root)) {
                break;
            }
            uint _e96 = c;
            uint parent = b_nodes[_e96].link.z;
            if ((parent >= all_)) {
                break;
            }
            uint _e102 = c;
            uint _e107 = b_nodes[parent].link.y;
            if ((_e102 == _e107)) {
                uint left = b_nodes[parent].link.x;
                uint _e114 = entry;
                uint _e119 = b_nodes[left].cost.w;
                entry = (_e114 + _e119);
                uint _e121 = place;
                uint _e126 = b_nodes[left].size.y;
                place = (_e121 + _e126);
                uint _e128 = tree;
                uint _e133 = b_nodes[left].size.z;
                tree = (_e128 + _e133);
            }
            uint _e139 = b_nodes[parent].size.x;
            if ((_e139 <= 127u)) {
                uint _e142 = place;
                place = (_e142 + 1u);
            }
            c = parent;
        }
    }
    if ((i < n_2)) {
        uint _e150 = entry;
        b_entries[_e150] = S1_Item(node.low, node.high, uvec4(node.link.x, 0u, 0u, 0u));
    }
    bool _e161 = kept;
    if (!(_e161)) {
        return;
    }
    uint _e163 = place;
    uint at_1 = (room + _e163);
    uint flag = (node.link.w & 1u);
    bool leaf = (node.cost.w <= 8u);
    uint _e179 = entry;
    uvec4 info_1 = (leaf ? uvec4(_e179, node.cost.w, (at_1 + 1u), flag) : uvec4(0u, 0u, (at_1 + node.size.x), flag));
    b_wide[at_1] = S1_Item(node.low, node.high, info_1);
    bool _e191 = top;
    if (_e191) {
        uint _e193 = tree;
        S1_Item _e201 = empty(uvec4(at_1, 0u, (at_1 + node.size.x), 0u));
        b_wide[_e193] = _e201;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { Node b_nodes[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    Params params = b_params;
    uint i = id_8.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint j_1 = b_nodes[i].link.x;
    if ((j_1 >= params.info.x)) {
        return;
    }
    vec4 low_3 = b_boxes[j_1].low;
    vec4 high_2 = b_boxes[j_1].high;
    b_nodes[i].low = low_3;
    b_nodes[i].high = high_2;
    bool _e37 = valid(low_3.xyz, high_2.xyz);
    b_nodes[i].link.w = (_e37 ? 2u : 3u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void update_buf0_(uint at) {
    uvec4 link = b_nodes[at].link;
    Node a_1 = b_nodes[link.x];
    Node b_1 = b_nodes[link.y];
    vec3 _e16 = low_of(a_1);
    vec3 _e17 = low_of(b_1);
    b_nodes[at].low = vec4(min(_e16, _e17), 0.0);
    vec3 _e24 = high_of(a_1);
    vec3 _e25 = high_of(b_1);
    b_nodes[at].high = vec4(max(_e24, _e25), 0.0);
    b_nodes[at].link.w = ((a_1.link.w | b_1.link.w) & 1u);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    int k_3 = 0;
    Params params = b_params;
    uint i = id_9.x;
    uint round_ = ((params.at.w + 4u) + (4u * params.info.z));
    uint first = b_work[round_];
    uint end = b_work[(round_ + 1u)];
    if ((end > ((2u * params.info.x) - 1u))) {
        return;
    }
    if ((params.info.w != 0u)) {
        if ((i == 0u)) {
            int k_end22_ = int(end);
            k_3 = int(first);
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e42 = k_3;
                    k_3 = (_e42 + 1);
                }
                loop_init_2 = false;
                int _e37 = k_3;
                if ((_e37 < k_end22_)) {
                } else {
                    break;
                }
                {
                    int _e39 = k_3;
                    update_buf0_(uint(_e39));
                }
            }
        }
        return;
    }
    if (((first + i) < end)) {
        update_buf0_((first + i));
        return;
    } else {
        return;
    }
}

)")};

inline Kernel keys() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 2};
}

inline Kernel begin() {
    return {joined(kMetal, {0, 1, 11, 2, 4, 5, 6, 12, 3, 13}),
            joined(kGlsl, {0, 11, 12, 13, 14, 3, 4, 5, 6, 7, 15}), 4};
}

inline Kernel findNearest() {
    return {joined(kMetal, {0, 11, 2, 3, 14, 15}),
            joined(kGlsl, {0, 16, 17, 3, 4, 18}), 2};
}

inline Kernel flags() {
    return {joined(kMetal, {0, 2, 16}),
            joined(kGlsl, {0, 19, 3, 20}), 1};
}

inline Kernel join() {
    return {joined(kMetal, {0, 11, 2, 17, 18, 3, 19, 20}),
            joined(kGlsl, {0, 21, 17, 3, 4, 22, 23, 24, 25}), 2};
}

inline Kernel count() {
    return {joined(kMetal, {0, 2, 21}),
            joined(kGlsl, {0, 19, 3, 26}), 1};
}

inline Kernel finish() {
    return {joined(kMetal, {0, 11, 2, 17, 18, 3, 19, 22}),
            joined(kGlsl, {0, 21, 17, 3, 4, 22, 23, 24, 27}), 2};
}

inline Kernel flatten() {
    return {joined(kMetal, {0, 23, 11, 2, 24, 25}),
            joined(kGlsl, {0, 28, 29, 30, 14, 3, 31, 32}), 4};
}

inline Kernel updateLeaves() {
    return {joined(kMetal, {0, 1, 11, 2, 4, 26}),
            joined(kGlsl, {0, 11, 33, 3, 5, 34}), 2};
}

inline Kernel updateRound() {
    return {joined(kMetal, {0, 11, 2, 17, 18, 27, 28}),
            joined(kGlsl, {0, 21, 35, 3, 22, 23, 36, 37}), 2};
}

} // namespace nemi::compute::ploc_tree
