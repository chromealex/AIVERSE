// Made by tools/fledge/shaders.py from particles.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::particles {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Moved {
    float4 at;
    float4 speed;
    float hit;
};

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint count;
    float step_;
    float keep;
    float report;
    float4 pull;
    float4 ground;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int2 pixel(uint i, int width) {
    return int2(int(i) % width, int(i) / width);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_live(float4 at, float4 speed) {
    return (speed.w > 0.0f) && (at.w < speed.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Moved moved(float4 from, float4 speed, float step_, float keep, float4 pull, float4 ground) {
    float3 v = (speed.xyz + pull.xyz * step_) * keep;
    float4 at = float4(from.xyz + v * step_, min(from.w + step_, speed.w));
    float hit = 0.0f;
    if ((ground.w > 0.5f) && (at.y < ground.x)) {
        at.y = ground.x;
        if (v.y < 0.0f) {
            hit = 1.0f;
            v = float3(v.x * ground.z, (-v.y) * ground.y, v.z * ground.z);
        }
    }
    return S1_Moved{at, float4(v, speed.w), hit};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float life_left(float4 at, float4 speed) {
    if (speed.w <= 0.0f) {
        return 0.0f;
    }
    return clamp((speed.w - at.w) / speed.w, 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 move_one_buf0(device float4* places, device float4* speeds, device float4* hits, Params params, uint i) {
    float4 at = places[i];
    float4 speed = speeds[i];
    float hit = 0.0f;
    if (is_live(at, speed)) {
        S1_Moved next = moved(at, speed, params.step_, params.keep, params.pull, params.ground);
        at = next.at;
        speed = next.speed;
        hit = next.hit;
        places[i] = at;
        speeds[i] = speed;
    }
    if (params.report > 0.5f) {
        hits[i] = float4(at.xyz, hit);
    }
    return float4(at.xyz, life_left(at, speed));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> drawn [[texture(0)]], device float4* places [[buffer(0)]], device float4* speeds [[buffer(1)]], device float4* hits [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.count) || (id.y != 0u)) {
        return;
    }
    drawn.write(move_one_buf0(places, speeds, hits, params, id.x), uint2(pixel(id.x, int2(int(drawn.get_width()), int(drawn.get_height())).x)));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float4* places [[buffer(0)]], device float4* speeds [[buffer(1)]], device float4* hits [[buffer(2)]], device float4* drawn [[buffer(3)]], constant Params& params [[buffer(8)]]) {
    if ((id.x >= params.count) || (id.y != 0u)) {
        return;
    }
    drawn[id.x] = move_one_buf0(places, speeds, hits, params, id.x);
}

)"),
NEMI_MSL_SOURCE(R"(struct draw_indexed_args {
    uint index_count;
    uint instance_count;
    uint first_index;
    int base_vertex;
    uint first_instance;
};

)"),
NEMI_MSL_SOURCE(R"(struct Pack {
    uint count;
    uint width;
    uint mode;
    uint padding;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> packed [[texture(0)]], texture2d<float> drawn [[texture(1)]], device atomic_uint* count [[buffer(0)]], device draw_indexed_args* command [[buffer(1)]], constant Pack& params [[buffer(8)]]) {
    uint i = id.x;
    if (params.mode == 0u) {
        if (i >= params.count) {
            return;
        }
        if (drawn.read(uint2(pixel(i, int(params.width)))).w <= 0.0f) {
            return;
        }
        uint place = (atomic_fetch_add_explicit(&count[0], 1u, memory_order_relaxed) + 1u) - 1u;
        if (place < params.count) {
            packed.write(float4(float(i), 0.0f, 0.0f, 1.0f), uint2(pixel(place, int(params.width))));
        }
    } else if (i == 0u) {
        command[0] = draw_indexed_args{6u, min(atomic_load_explicit(&count[0], memory_order_relaxed), params.count), 0u, 0, 0u};
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Item {
    float depth;
    uint particle;
};

)"),
NEMI_MSL_SOURCE(R"(struct Sort {
    float4 eye;
    float4 forward;
    uint count;
    uint padded;
    uint width;
    uint stage;
    uint step_;
    uint mode;
    uint pad0;
    uint pad1;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], texture2d<float, access::write> sorted [[texture(0)]], texture2d<float> drawn [[texture(1)]], device Item* items [[buffer(0)]], constant Sort& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.padded) {
        return;
    }
    if (params.mode == 0u) {
        float depth = -3.4028235e38f;
        if (i < params.count) {
            float4 p = drawn.read(uint2(pixel(i, int(params.width))));
            if (p.w > 0.0f) {
                depth = dot(p.xyz - params.eye.xyz, params.forward.xyz);
            }
        }
        items[i] = Item{depth, i};
    } else if (params.mode == 1u) {
        if ((i >= params.padded / 2u) || (params.step_ == 0u)) {
            return;
        }
        uint left = (i / params.step_ * (params.step_ * 2u)) + (i % params.step_);
        uint right = left + params.step_;
        Item a = items[left];
        Item b = items[right];
        bool in_order = (a.depth > b.depth) || ((a.depth == b.depth) && (a.particle < b.particle));
        bool farthest_first = (left & params.stage) == 0u;
        if (farthest_first != in_order) {
            items[left] = b;
            items[right] = a;
        }
    } else if (i < params.count) {
        sorted.write(float4(float(items[i].particle), 0.0f, 0.0f, 1.0f), uint2(pixel(i, int(params.width))));
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Moved {
    vec4 at;
    vec4 speed;
    float hit;
};
struct Params {
    uint count;
    float step_;
    float keep;
    float report;
    vec4 pull;
    vec4 ground;
};
layout(binding = 0,rgba32f) writeonly uniform highp image2D t_drawn;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { vec4 b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { vec4 b_speeds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 14) buffer Block2 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(ivec2 pixel(uint i, int width) {
    int _e2 = int(i);
    return ivec2((_e2 - width * (_e2 / width)), (int(i) / width));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Moved moved(vec4 from, vec4 speed, float step_, float keep, vec4 pull, vec4 ground) {
    vec3 v = vec3(0.0);
    vec4 at = vec4(0.0);
    float hit = 0.0;
    v = ((speed.xyz + (pull.xyz * step_)) * keep);
    vec3 _e13 = v;
    at = vec4((from.xyz + (_e13 * step_)), min((from.w + step_), speed.w));
    float _e28 = at.y;
    if (((ground.w > 0.5) && (_e28 < ground.x))) {
        at.y = ground.x;
        float _e35 = v.y;
        if ((_e35 < 0.0)) {
            hit = 1.0;
            float _e40 = v.x;
            float _e44 = v.y;
            float _e49 = v.z;
            v = vec3((_e40 * ground.z), (-(_e44) * ground.y), (_e49 * ground.z));
        }
    }
    vec4 _e53 = at;
    vec3 _e54 = v;
    float _e57 = hit;
    return S1_Moved(_e53, vec4(_e54, speed.w), _e57);
}

)"),
NEMI_COMPUTE_GLSL(R"(float life_left(vec4 at_1, vec4 speed_1) {
    if ((speed_1.w <= 0.0)) {
        return 0.0;
    }
    return clamp(((speed_1.w - at_1.w) / speed_1.w), 0.0, 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 move_one_buf0_(Params params, uint i_1) {
    vec4 at_2 = vec4(0.0);
    vec4 speed_2 = vec4(0.0);
    float hit_1 = 0.0;
    vec4 _e4 = b_places[i_1];
    at_2 = _e4;
    vec4 _e8 = b_speeds[i_1];
    speed_2 = _e8;
    vec4 at_1_ = at_2;
    vec4 speed_2_ = speed_2;
    if (((speed_2_.w > 0.0) && (at_1_.w < speed_2_.w))) {
        vec4 _e21 = at_2;
        vec4 _e22 = speed_2;
        S1_Moved _e27 = moved(_e21, _e22, params.step_, params.keep, params.pull, params.ground);
        at_2 = _e27.at;
        speed_2 = _e27.speed;
        hit_1 = _e27.hit;
        vec4 _e33 = at_2;
        b_places[i_1] = _e33;
        vec4 _e36 = speed_2;
        b_speeds[i_1] = _e36;
    }
    if ((params.report > 0.5)) {
        vec4 _e42 = at_2;
        float _e44 = hit_1;
        b_hits[i_1] = vec4(_e42.xyz, _e44);
    }
    vec4 _e46 = at_2;
    vec4 _e48 = at_2;
    vec4 _e49 = speed_2;
    float _e50 = life_left(_e48, _e49);
    return vec4(_e46.xyz, _e50);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Params params_2 = b_params;
    if (((id.x >= params_2.count) || (id.y != 0u))) {
        return;
    }
    ivec2 _e16 = pixel(id.x, ivec2(uvec2(imageSize(t_drawn).xy)).x);
    vec4 _e18 = move_one_buf0_(params_2, id.x);
    imageStore(t_drawn, _e16, _e18);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Moved {
    vec4 at;
    vec4 speed;
    float hit;
};
struct Params {
    uint count;
    float step_;
    float keep;
    float report;
    vec4 pull;
    vec4 ground;
};
layout(std430, binding = 0) buffer Block0 { vec4 b_places[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { vec4 b_speeds[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { vec4 b_hits[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { vec4 b_drawn[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(vec4 move_one_buf0_res(Params params_1, uint i_2) {
    vec4 at_3 = vec4(0.0);
    vec4 speed_3 = vec4(0.0);
    float hit_2 = 0.0;
    vec4 _e4 = b_places[i_2];
    at_3 = _e4;
    vec4 _e8 = b_speeds[i_2];
    speed_3 = _e8;
    vec4 at_3_ = at_3;
    vec4 speed_4_ = speed_3;
    if (((speed_4_.w > 0.0) && (at_3_.w < speed_4_.w))) {
        vec4 _e21 = at_3;
        vec4 _e22 = speed_3;
        S1_Moved _e27 = moved(_e21, _e22, params_1.step_, params_1.keep, params_1.pull, params_1.ground);
        at_3 = _e27.at;
        speed_3 = _e27.speed;
        hit_2 = _e27.hit;
        vec4 _e33 = at_3;
        b_places[i_2] = _e33;
        vec4 _e36 = speed_3;
        b_speeds[i_2] = _e36;
    }
    if ((params_1.report > 0.5)) {
        vec4 _e42 = at_3;
        float _e44 = hit_2;
        b_hits[i_2] = vec4(_e42.xyz, _e44);
    }
    vec4 _e46 = at_3;
    vec4 _e48 = at_3;
    vec4 _e49 = speed_3;
    float _e50 = life_left(_e48, _e49);
    return vec4(_e46.xyz, _e50);
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    Params params_2 = b_params;
    if (((id_1.x >= params_2.count) || (id_1.y != 0u))) {
        return;
    }
    vec4 _e14 = move_one_buf0_res(params_2, id_1.x);
    b_drawn[id_1.x] = _e14;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct draw_indexed_args {
    uint index_count;
    uint instance_count;
    uint first_index;
    int base_vertex;
    uint first_instance;
};
struct Pack {
    uint count;
    uint width;
    uint mode;
    uint padding;
};
layout(binding = 0,rgba32f) writeonly uniform highp image2D t_packed;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_drawn;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { uint b_count[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { draw_indexed_args b_command[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Pack b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    Pack params_2 = b_params;
    uint i_3 = id_2.x;
    if ((params_2.mode == 0u)) {
        if ((i_3 >= params_2.count)) {
            return;
        }
        ivec2 _e12 = pixel(i_3, int(params_2.width));
        vec4 _e14 = texelFetch(t_drawn, _e12, 0);
        if ((_e14.w <= 0.0)) {
            return;
        }
        uint _e21 = atomicAdd(b_count[0], 1u);
        uint place = ((_e21 + 1u) - 1u);
        if ((place < params_2.count)) {
            ivec2 _e31 = pixel(place, int(params_2.width));
            imageStore(t_packed, _e31, vec4(float(i_3), 0.0, 0.0, 1.0));
            return;
        } else {
            return;
        }
    } else {
        if ((i_3 == 0u)) {
            uint _e44 = b_count[0];
            b_command[0] = draw_indexed_args(6u, min(_e44, params_2.count), 0u, 0, 0u);
            return;
        } else {
            return;
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Item {
    float depth;
    uint particle;
};
struct Sort {
    vec4 eye;
    vec4 forward;
    uint count;
    uint padded;
    uint width;
    uint stage;
    uint step_;
    uint mode;
    uint pad0_;
    uint pad1_;
};
layout(binding = 0,rgba32f) writeonly uniform highp image2D t_sorted;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 12) buffer Block0 { Item b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Sort b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    float depth = -3.4028235e38;
    Sort params_2 = b_params;
    uint i_3 = id_3.x;
    if ((i_3 >= params_2.padded)) {
        return;
    }
    if ((params_2.mode == 0u)) {
        if ((i_3 < params_2.count)) {
            ivec2 _e16 = pixel(i_3, int(params_2.width));
            vec4 p = texelFetch(t_drawn, _e16, 0);
            if ((p.w > 0.0)) {
                depth = dot((p.xyz - params_2.eye.xyz), params_2.forward.xyz);
            }
        }
        float _e31 = depth;
        b_items[i_3] = Item(_e31, i_3);
        return;
    } else {
        if ((params_2.mode == 1u)) {
            if (((i_3 >= (params_2.padded / 2u)) || (params_2.step_ == 0u))) {
                return;
            }
            uint _e50 = params_2.step_;
            uint left = (((i_3 / params_2.step_) * (params_2.step_ * 2u)) + (i_3 - _e50 * (i_3 / _e50)));
            uint right = (left + params_2.step_);
            Item a = b_items[left];
            Item b = b_items[right];
            bool in_order = ((a.depth > b.depth) || ((a.depth == b.depth) && (a.particle < b.particle)));
            bool farthest_first = ((left & params_2.stage) == 0u);
            if ((farthest_first != in_order)) {
                b_items[left] = b;
                b_items[right] = a;
                return;
            } else {
                return;
            }
        } else {
            if ((i_3 < params_2.count)) {
                ivec2 _e86 = pixel(i_3, int(params_2.width));
                uint _e90 = b_items[i_3].particle;
                imageStore(t_sorted, _e86, vec4(float(_e90), 0.0, 0.0, 1.0));
                return;
            } else {
                return;
            }
        }
    }
}

)")};

inline Kernel moveToImage() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}), 3, 64, 1, 1, 0};
}

inline Kernel moveToBuffer() {
    return {joined(kMetal, {0, 1, 2, 4, 5, 6, 7, 9}),
            joined(kGlsl, {11, 12, 13, 14, 15, 16, 7, 8, 17, 18}), 4};
}

inline Kernel packSeen() {
    return {joined(kMetal, {0, 10, 11, 3, 12}),
            joined(kGlsl, {0, 19, 20, 21, 22, 23, 6, 24}), 2, 64, 1, 1, 1};
}

inline Kernel sortByDepth() {
    return {joined(kMetal, {0, 13, 14, 3, 15}),
            joined(kGlsl, {0, 25, 20, 26, 27, 6, 28}), 1, 64, 1, 1, 1};
}

} // namespace nemi::compute::particles
