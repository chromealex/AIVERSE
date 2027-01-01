// Made by tools/fledge/shaders.py from hybrid_pages.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::hybrid_pages {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S1_Page {
    float2 uv;
    float2 scale;
    int layer;
    int level_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Query {
    float4 place;
    float4 hit;
    float4 bias_;
    uint4 which;
};

)"),
NEMI_MSL_SOURCE(R"(struct Queries {
    uint4 counts;
    float4 settings;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float ray_level(float width, float slope, float distance_, float stretch, float facing, float extent, float bias_, float last) {
    bool good = ((((((((((((((width >= 0.0f) && (width <= 1e20f)) && (slope >= 0.0f)) && (slope <= 1000000.0f)) && (distance_ >= 0.0f)) && (distance_ <= 1e20f)) && (stretch > 0.0f)) && (stretch <= 1e20f)) && (facing >= 0.0f)) && (facing <= 1.0f)) && (extent >= 1.0f)) && (extent <= 65536.0f)) && (abs(bias_) <= 16.0f)) && (last >= 0.0f)) && (last <= 32.0f);
    if (!good) {
        return -1.0f;
    }
    float wide = max(width + slope * distance_, 1e-20f);
    return clamp(log2(wide) + log2(stretch) + log2(extent) - log2(max(facing, 0.001f)) + bias_, 0.0f, last);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool is_small(float x) {
    return abs(x) <= 100000000.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool are_small(float2 v) {
    return is_small(v.x) && is_small(v.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float way_of(float x, int mode) {
    if (mode == 0) {
        return select(0.0f, 1.0f, (x > 0.0f) && (x < 1.0f));
    }
    return select(1.0f, -1.0f, (mode == 2) && (fract(x * 0.5f) >= 0.5f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 colour_of(texture2d_array<float> atlas, sampler smooth_sampler, S1_Page page, float2 x_step, float2 y_step, float4 other) {
    if (page.layer < 0) {
        return other;
    }
    return atlas.sample(smooth_sampler, page.uv, uint(page.layer), gradient2d(x_step * page.scale, y_step * page.scale));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Page page_of(texture2d_array<float> atlas, texture2d_array<float> table, float2 uv, int layer, float rim, int2 modes) {
    S1_Page none = S1_Page{float2(0.5f), float2(0.0f), -1, -1};
    int2 tiles = int2(int(table.get_width()), int(table.get_height()));
    if ((((layer < 0) || (layer >= int(table.get_array_size()))) || (tiles.x <= 0)) || (tiles.y <= 0)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(0.99999994f));
    float4 found = table.read(uint2(clamp(int2(int2(at * float2(float2(tiles)))), int2(0), tiles - 1)), uint(layer));
    int4 number = int4(int4(floor(found * 255.0f + 0.5f)));
    if (number.w < 128) {
        return none;
    }
    int place = number.x + 256 * number.y;
    int2 texels = int2(int(atlas.get_width()), int(atlas.get_height()));
    if (((place >= int(atlas.get_array_size())) || (texels.x <= 0)) || (texels.y <= 0)) {
        return none;
    }
    float2 across = float2(float2(tiles)) / exp2(float(number.z));
    float2 edge = select(0.5f, rim, rim > 0.0f) / float2(float2(texels));
    if ((edge.x >= 0.5f) || (edge.y >= 0.5f)) {
        return none;
    }
    return S1_Page{mix(edge, 1.0f - edge, fract(at * across)), (1.0f - 2.0f * edge) * across, place, number.z};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 between_levels(texture2d_array<float> atlas, sampler smooth_sampler, texture2d_array<float> table, float2 uv, int layer, float rim, float4 other, float2 x_step, float2 y_step, float level_, int levels, int2 modes) {
    if (((((!are_small(uv)) || (!are_small(x_step))) || (!are_small(y_step))) || (!is_small(rim))) || (!is_small(level_))) {
        return other;
    }
    int all_ = int(table.get_array_size());
    if ((((levels < 1) || (levels > 30)) || (layer < 0)) || (all_ < levels)) {
        return other;
    }
    if ((layer >= all_ / levels) || ((all_ % levels) != 0)) {
        return other;
    }
    float l = clamp(level_, 0.0f, float(levels - 1));
    int fine = int(floor(l));
    int coarse = min(fine + 1, levels - 1);
    float2 way = float2(way_of(uv.x, modes.x), way_of(uv.y, modes.y));
    float4 a = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + fine, rim, modes), x_step * way, y_step * way, other);
    if (coarse == fine) {
        return a;
    }
    float4 b = colour_of(atlas, smooth_sampler, page_of(atlas, table, uv, layer * levels + coarse, rim, modes), x_step * way, y_step * way, other);
    return mix(a, b, l - float(fine));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device Query* queries [[buffer(0)]], device float4* colours [[buffer(1)]], texture2d_array<float> atlas [[texture(0)]], texture2d_array<float> table [[texture(1)]], constant Queries& params [[buffer(8)]]) {
    constexpr sampler linear_clamp(filter::linear, mip_filter::linear, address::clamp_to_edge);
    if (id.x >= params.counts.x) {
        return;
    }
    Query q = queries[id.x];
    int levels = int(params.counts.z);
    float level_ = ray_level(q.place.z, q.place.w, q.hit.x, q.hit.y, q.hit.z, q.hit.w, q.bias_.x, float(levels - 1));
    float4 colour = float4(0.0f);
    if (((q.which.x == 1u) && (q.which.y < params.counts.y)) && (level_ >= 0.0f)) {
        float2 still = float2(0.0f);
        colour = between_levels(atlas, linear_clamp, table, q.place.xy, int(q.which.y), params.settings.x, float4(0.0f), still, still, level_, levels, int2(0));
    }
    colours[id.x] = colour;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S1_Page {
    vec2 uv;
    vec2 scale;
    int layer;
    int level;
};
struct Query {
    vec4 place;
    vec4 hit;
    vec4 bias;
    uvec4 which;
};
struct Queries {
    uvec4 counts;
    vec4 settings;
};
layout(std430, binding = 12) readonly buffer Block0 { Query b_queries[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 13) buffer Block1 { vec4 b_colours[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2DArray t_atlas;

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 5) uniform highp sampler2DArray t_table;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Queries b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float ray_level(float width, float slope, float distance_, float stretch, float facing, float extent, float bias, float last) {
    bool good = (((((((((((((((width >= 0.0) && (width <= 1e20)) && (slope >= 0.0)) && (slope <= 1000000.0)) && (distance_ >= 0.0)) && (distance_ <= 1e20)) && (stretch > 0.0)) && (stretch <= 1e20)) && (facing >= 0.0)) && (facing <= 1.0)) && (extent >= 1.0)) && (extent <= 65536.0)) && (abs(bias) <= 16.0)) && (last >= 0.0)) && (last <= 32.0));
    if (!(good)) {
        return -1.0;
    }
    float wide = max((width + (slope * distance_)), 1e-20);
    return clamp(((((log2(wide) + log2(stretch)) + log2(extent)) - log2(max(facing, 0.001))) + bias), 0.0, last);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool is_small(float x) {
    return (abs(x) <= 100000000.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool are_small(vec2 v) {
    bool local = false;
    bool _e2 = is_small(v.x);
    if (_e2) {
        bool _e6 = is_small(v.y);
        local = _e6;
    } else {
        local = false;
    }
    bool _e8 = local;
    return _e8;
}

)"),
NEMI_COMPUTE_GLSL(R"(float way_of(float x_1, int mode) {
    if ((mode == 0)) {
        return (((x_1 > 0.0) && (x_1 < 1.0)) ? 1.0 : 0.0);
    }
    return (((mode == 2) && (fract((x_1 * 0.5)) >= 0.5)) ? -1.0 : 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 colour_of(highp sampler2DArray atlas, S1_Page page, vec2 x_step, vec2 y_step, vec4 other) {
    if ((page.layer < 0)) {
        return other;
    }
    vec4 _e15 = textureGrad(atlas, vec3(page.uv, page.layer), (x_step * page.scale), (y_step * page.scale));
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(float wrapped(float x_2, int mode_1) {
    if ((mode_1 == 1)) {
        return fract(x_2);
    }
    if ((mode_1 == 2)) {
        return (1.0 - abs(((fract((x_2 * 0.5)) * 2.0) - 1.0)));
    }
    return x_2;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Page page_of(highp sampler2DArray atlas_1, highp sampler2DArray table, vec2 uv, int layer, float rim, ivec2 modes) {
    bool local_1 = false;
    S1_Page none = S1_Page(vec2(0.5), vec2(0.0), -1, -1);
    ivec2 tiles = ivec2(uvec2(textureSize(table, 0).xy));
    if (!((layer < 0))) {
        local_1 = (layer >= int(uint(textureSize(table, 0).z)));
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (((_e24 || (tiles.x <= 0)) || (tiles.y <= 0))) {
        return none;
    }
    float _e35 = wrapped(uv.x, modes.x);
    float _e38 = wrapped(uv.y, modes.y);
    vec2 at = clamp(vec2(_e35, _e38), vec2(0.0), vec2(0.99999994));
    vec4 found = texelFetch(table, ivec3(min(max(ivec2(ivec2((at * vec2(vec2(tiles))))), ivec2(0)), (tiles - ivec2(1))), layer), 0);
    ivec4 number = ivec4(ivec4(floor(((found * 255.0) + vec4(0.5)))));
    if ((number.w < 128)) {
        return none;
    }
    int place = (number.x + (256 * number.y));
    ivec2 texels = ivec2(uvec2(textureSize(atlas_1, 0).xy));
    if ((((place >= int(uint(textureSize(atlas_1, 0).z))) || (texels.x <= 0)) || (texels.y <= 0))) {
        return none;
    }
    vec2 across = (vec2(vec2(tiles)) / vec2(exp2(float(number.z))));
    vec2 edge = (vec2(((rim > 0.0) ? rim : 0.5)) / vec2(vec2(texels)));
    if (((edge.x >= 0.5) || (edge.y >= 0.5))) {
        return none;
    }
    return S1_Page(mix(edge, (vec2(1.0) - edge), fract((at * across))), ((vec2(1.0) - (2.0 * edge)) * across), place, number.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 between_levels(highp sampler2DArray atlas_2, highp sampler2DArray table_1, vec2 uv_1, int layer_1, float rim_1, vec4 other_1, vec2 x_step_1, vec2 y_step_1, float level, int levels, ivec2 modes_1) {
    bool local_2 = false;
    bool local_3 = false;
    bool local_4 = false;
    bool local_5 = false;
    bool _e12 = are_small(uv_1);
    if (!(!(_e12))) {
        bool _e17 = are_small(x_step_1);
        local_2 = !(_e17);
    } else {
        local_2 = true;
    }
    bool _e20 = local_2;
    if (!(_e20)) {
        bool _e24 = are_small(y_step_1);
        local_3 = !(_e24);
    } else {
        local_3 = true;
    }
    bool _e27 = local_3;
    if (!(_e27)) {
        bool _e31 = is_small(rim_1);
        local_4 = !(_e31);
    } else {
        local_4 = true;
    }
    bool _e34 = local_4;
    if (!(_e34)) {
        bool _e38 = is_small(level);
        local_5 = !(_e38);
    } else {
        local_5 = true;
    }
    bool _e41 = local_5;
    if (_e41) {
        return other_1;
    }
    int all_ = int(uint(textureSize(table_1, 0).z));
    if (((((levels < 1) || (levels > 30)) || (layer_1 < 0)) || (all_ < levels))) {
        return other_1;
    }
    if (((layer_1 >= (all_ / levels)) || ((all_ - levels * (all_ / levels)) != 0))) {
        return other_1;
    }
    float l = clamp(level, 0.0, float((levels - 1)));
    int fine = int(floor(l));
    int coarse = min((fine + 1), (levels - 1));
    float _e74 = way_of(uv_1.x, modes_1.x);
    float _e77 = way_of(uv_1.y, modes_1.y);
    vec2 way = vec2(_e74, _e77);
    S1_Page _e81 = page_of(atlas_2, table_1, uv_1, ((layer_1 * levels) + fine), rim_1, modes_1);
    vec4 _e84 = colour_of(atlas_2, _e81, (x_step_1 * way), (y_step_1 * way), other_1);
    if ((coarse == fine)) {
        return _e84;
    }
    S1_Page _e88 = page_of(atlas_2, table_1, uv_1, ((layer_1 * levels) + coarse), rim_1, modes_1);
    vec4 _e91 = colour_of(atlas_2, _e88, (x_step_1 * way), (y_step_1 * way), other_1);
    return mix(_e84, _e91, (l - float(fine)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec4 colour = vec4(0.0);
    Queries params = b_params;
    if ((id.x >= params.counts.x)) {
        return;
    }
    Query q = b_queries[id.x];
    int levels_1 = int(params.counts.z);
    float _e31 = ray_level(q.place.z, q.place.w, q.hit.x, q.hit.y, q.hit.z, q.hit.w, q.bias.x, float((levels_1 - 1)));
    if ((((q.which.x == 1u) && (q.which.y < params.counts.y)) && (_e31 >= 0.0))) {
        vec2 still = vec2(0.0);
        vec4 _e64 = between_levels(t_atlas, t_table, q.place.xy, int(q.which.y), params.settings.x, vec4(0.0), still, still, _e31, levels_1, ivec2(0));
        colour = _e64;
    }
    vec4 _e68 = colour;
    b_colours[id.x] = _e68;
    return;
}

)")};

inline Kernel samplePages() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14}), 2, 64, 1, 0, 2};
}

} // namespace nemi::compute::hybrid_pages
