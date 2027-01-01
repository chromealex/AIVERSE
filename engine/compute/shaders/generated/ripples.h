// Made by tools/fledge/shaders.py from ripples.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::ripples {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Piece {
    float4 bounds;
    uint4 range;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 ring_part(texture2d<float> rings, uint ring, uint part) {
    uint t = (ring * 2u) + part;
    return rings.read(uint2(int2(int(t % 256u), int(t / 256u))));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool within(float4 v, float limit) {
    return (((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit)) && (abs(v.w) <= limit);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Piece* pieces [[buffer(0)]], texture2d<float> rings [[texture(1)]], texture2d<float, access::write> out [[texture(0)]], constant uint4& info [[buffer(8)]]) {
    uint i = id.x;
    if (i >= info.x) {
        return;
    }
    float4 bounds = pieces[i].bounds;
    uint4 range = pieces[i].range;
    uint mask = uint(0);
    for (int k = 0, k_end1 = int(min(range.y, 16u)); k < k_end1; k++) {
        bool keep = true;
        uint ring = range.x + uint(k);
        if ((range.z != uint(0)) && (ring < info.y)) {
            float4 r = ring_part(rings, ring, 0u);
            float4 shape = ring_part(rings, ring, 1u);
            if (((((shape.w <= 0.5f) && (r.z >= 0.0f)) && (r.z <= 1000.0f)) && within(float4(r.xy, 0.0f, 0.0f), 100000.0f)) && within(bounds, 100000.0f)) {
                float2 near = max(max(bounds.xy - r.xy, r.xy - bounds.zw), float2(0.0f));
                float2 far = max(abs(bounds.xy - r.xy), abs(bounds.zw - r.xy));
                float outer = r.z + 17.0f;
                float inner = max(0.0f, r.z - 17.0f);
                keep = !((dot(near, near) > outer * outer) || ((inner > 0.0f) && (dot(far, far) < inner * inner)));
            }
        }
        if (keep) {
            mask = mask | (uint(1) << k);
        }
    }
    out.write(float4(float(mask & 15u), float((mask >> 4) & 15u), float((mask >> 8) & 15u), float((mask >> 12) & 15u)), uint2(int2(int(i % 64u), int(i / 64u))));
}

)"),
NEMI_MSL_SOURCE(R"(struct Ring {
    float4 ring;
    float4 shape;
    uint4 body;
};

)"),
NEMI_MSL_SOURCE(R"(struct Question {
    float4 bounds;
    uint4 body_budget;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Ring* rings [[buffer(0)]], const device Question* questions [[buffer(1)]], texture2d<float, access::write> out [[texture(0)]], constant uint4& info [[buffer(8)]]) {
    uint row = id.x;
    if (row >= info.x) {
        return;
    }
    Question q = questions[row];
    uint ids[16];
    for (int i_1 = 0; i_1 < 16; i_1++) { ids[i_1] = uint(0); }
    float scores[16];
    for (int i_2 = 0; i_2 < 16; i_2++) { scores[i_2] = float(3.402823e38f); }
    int budget = int(min(q.body_budget.z, 16u));
    if ((q.body_budget.w != uint(0)) && (budget > 0)) {
        float2 low = q.bounds.xy;
        float2 high = q.bounds.zw;
        float2 middle = (low + high) * 0.5f;
        for (int i = 0, i_end3 = int(min(info.y, 256u)); i < i_end3; i++) {
            Ring e = rings[i];
            if ((e.body.x != q.body_budget.x) || (e.body.y != q.body_budget.y)) {
                continue;
            }
            float2 p = e.ring.xy;
            bool wake = e.shape.w > 0.5f;
            float outer = (e.ring.z + 2.5f) / select(1.0f, 0.75f, wake);
            float inner = (e.ring.z - 2.5f) / select(1.0f, 1.35f, wake);
            if ((length(max(max(low - p, p - high), float2(0.0f))) > outer) || (length(max(abs(low - p), abs(high - p))) < inner)) {
                continue;
            }
            float score = abs(length(p - middle) - e.ring.z);
            int place = budget;
            for (int k = 0, k_end4 = budget; k < k_end4; k++) {
                if (score < scores[k]) {
                    place = k;
                    break;
                }
            }
            if (place < budget) {
                for (int step_ = 0, step__end5 = (budget - 1 - place); step_ < step__end5; step_++) {
                    int j = budget - 1 - step_;
                    scores[j] = scores[j - 1];
                    ids[j] = ids[j - 1];
                }
                scores[place] = score;
                ids[place] = uint(i + 1);
            }
        }
    }
    for (int k = 0, k_end6 = 4; k < k_end6; k++) {
        uint t = (row * 4u) + uint(k);
        out.write(float4(float(ids[k * 4]), float(ids[k * 4 + 1]), float(ids[k * 4 + 2]), float(ids[k * 4 + 3])), uint2(int2(int(t % 256u), int(t / 256u))));
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Piece {
    vec4 bounds;
    uvec4 range;
};
layout(std430, binding = 12) readonly buffer Block0 { Piece b_pieces[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_rings;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 0,rgba16f) writeonly uniform highp image2D t_out;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { uvec4 b_info; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 ring_part(highp sampler2D rings, uint ring, uint part) {
    uint t = ((ring * 2u) + part);
    vec4 _e14 = texelFetch(rings, ivec2(int((t - 256u * (t / 256u))), int((t / 256u))), 0);
    return _e14;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool within(vec4 v, float limit) {
    return ((((abs(v.x) <= limit) && (abs(v.y) <= limit)) && (abs(v.z) <= limit)) && (abs(v.w) <= limit));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint mask = 0u;
    int k = 0;
    bool keep = false;
    bool local = false;
    bool local_1 = false;
    uint i_1 = id.x;
    uint _e4 = b_info.x;
    if ((i_1 >= _e4)) {
        return;
    }
    vec4 bounds = b_pieces[i_1].bounds;
    uvec4 range = b_pieces[i_1].range;
    int k_end1_ = int(min(range.y, 16u));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e117 = k;
            k = (_e117 + 1);
        }
        loop_init = false;
        int _e22 = k;
        if ((_e22 < k_end1_)) {
        } else {
            break;
        }
        {
            keep = true;
            int _e27 = k;
            uint ring_1 = (range.x + uint(_e27));
            uint _e35 = b_info.y;
            if (((range.z != 0u) && (ring_1 < _e35))) {
                vec4 _e40 = ring_part(t_rings, ring_1, 0u);
                vec4 _e43 = ring_part(t_rings, ring_1, 1u);
                if ((((_e43.w <= 0.5) && (_e40.z >= 0.0)) && (_e40.z <= 1000.0))) {
                    bool _e62 = within(vec4(_e40.xy, 0.0, 0.0), 100000.0);
                    local = _e62;
                } else {
                    local = false;
                }
                bool _e64 = local;
                if (_e64) {
                    bool _e68 = within(bounds, 100000.0);
                    local_1 = _e68;
                } else {
                    local_1 = false;
                }
                bool _e70 = local_1;
                if (_e70) {
                    vec2 near = max(max((bounds.xy - _e40.xy), (_e40.xy - bounds.zw)), vec2(0.0));
                    vec2 far = max(abs((bounds.xy - _e40.xy)), abs((bounds.zw - _e40.xy)));
                    float outer = (_e40.z + 17.0);
                    float inner = max(0.0, (_e40.z - 17.0));
                    keep = !(((dot(near, near) > (outer * outer)) || ((inner > 0.0) && (dot(far, far) < (inner * inner)))));
                }
            }
            bool _e109 = keep;
            if (_e109) {
                uint _e110 = mask;
                int _e112 = k;
                mask = (_e110 | (1u << uint(_e112)));
            }
        }
    }
    uint _e127 = mask;
    uint _e131 = mask;
    uint _e137 = mask;
    uint _e143 = mask;
    imageStore(t_out, ivec2(int((i_1 - 64u * (i_1 / 64u))), int((i_1 / 64u))), vec4(float((_e127 & 15u)), float(((_e131 >> 4u) & 15u)), float(((_e137 >> 8u) & 15u)), float(((_e143 >> 12u) & 15u))));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Ring {
    vec4 ring;
    vec4 shape;
    uvec4 body;
};
struct Question {
    vec4 bounds;
    uvec4 body_budget;
};
layout(std430, binding = 12) readonly buffer Block0 { Ring b_rings[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) readonly buffer Block1 { Question b_questions[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint ids[16] = uint[16](0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u);
    float scores[16] = float[16](3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38, 3.402823e38);
    int i = 0;
    int place = 0;
    int k_1 = 0;
    int step_ = 0;
    int k_2 = 0;
    uint row = id_1.x;
    uint _e4 = b_info.x;
    if ((row >= _e4)) {
        return;
    }
    Question q = b_questions[row];
    int k_end5_ = int(min(q.body_budget.z, 16u));
    if (((q.body_budget.w != 0u) && (k_end5_ > 0))) {
        vec2 low = q.bounds.xy;
        vec2 high = q.bounds.zw;
        vec2 middle = ((low + high) * 0.5);
        uint _e66 = b_info.y;
        int i_end4_ = int(min(_e66, 256u));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e182 = i;
                i = (_e182 + 1);
            }
            loop_init = false;
            int _e72 = i;
            if ((_e72 < i_end4_)) {
            } else {
                break;
            }
            {
                int _e75 = i;
                Ring e = b_rings[_e75];
                if (((e.body.x != q.body_budget.x) || (e.body.y != q.body_budget.y))) {
                    continue;
                }
                vec2 p = e.ring.xy;
                bool wake = (e.shape.w > 0.5);
                float outer = ((e.ring.z + 2.5) / (wake ? 0.75 : 1.0));
                float inner = ((e.ring.z - 2.5) / (wake ? 1.35 : 1.0));
                if (((length(max(max((low - p), (p - high)), vec2(0.0))) > outer) || (length(max(abs((low - p)), abs((high - p)))) < inner))) {
                    continue;
                }
                float score = abs((length((p - middle)) - e.ring.z));
                place = k_end5_;
                k_1 = 0;
                bool loop_init_1 = true;
                while(true) {
                    if (!loop_init_1) {
                        int _e144 = k_1;
                        k_1 = (_e144 + 1);
                    }
                    loop_init_1 = false;
                    int _e136 = k_1;
                    if ((_e136 < k_end5_)) {
                    } else {
                        break;
                    }
                    {
                        int _e138 = k_1;
                        float _e140 = scores[_e138];
                        if ((score < _e140)) {
                            int _e142 = k_1;
                            place = _e142;
                            break;
                        }
                    }
                }
                int _e146 = place;
                if ((_e146 < k_end5_)) {
                    int _e150 = place;
                    int step_end6_ = ((k_end5_ - 1) - _e150);
                    step_ = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e171 = step_;
                            step_ = (_e171 + 1);
                        }
                        loop_init_2 = false;
                        int _e154 = step_;
                        if ((_e154 < step_end6_)) {
                        } else {
                            break;
                        }
                        {
                            int _e158 = step_;
                            int j = ((k_end5_ - 1) - _e158);
                            float _e164 = scores[(j - 1)];
                            scores[j] = _e164;
                            uint _e169 = ids[(j - 1)];
                            ids[j] = _e169;
                        }
                    }
                    int _e173 = place;
                    scores[_e173] = score;
                    int _e175 = place;
                    int _e177 = i;
                    ids[_e175] = uint((_e177 + 1));
                }
            }
        }
    }
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e234 = k_2;
            k_2 = (_e234 + 1);
        }
        loop_init_3 = false;
        int _e187 = k_2;
        if ((_e187 < 4)) {
        } else {
            break;
        }
        {
            int _e191 = k_2;
            uint t_1 = ((row * 4u) + uint(_e191));
            int _e202 = k_2;
            uint _e206 = ids[(_e202 * 4)];
            int _e208 = k_2;
            uint _e214 = ids[((_e208 * 4) + 1)];
            int _e216 = k_2;
            uint _e222 = ids[((_e216 * 4) + 2)];
            int _e224 = k_2;
            uint _e230 = ids[((_e224 * 4) + 3)];
            imageStore(t_out, ivec2(int((t_1 - 256u * (t_1 / 256u))), int((t_1 / 256u))), vec4(float(_e206), float(_e214), float(_e222), float(_e230)));
        }
    }
    return;
}

)")};

inline Kernel seen() {
    return {joined(kMetal, {0, 1, 2, 3, 4}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7}), 1, 64, 1, 1, 1};
}

inline Kernel nearest() {
    return {joined(kMetal, {0, 5, 6, 7}),
            joined(kGlsl, {0, 8, 9, 3, 4, 10}), 2, 64, 1, 1, 0};
}

} // namespace nemi::compute::ripples
