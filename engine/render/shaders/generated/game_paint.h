// Made by tools/fledge/shaders.py from game_paint.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::game_paint {

namespace brush {

inline constexpr const char* kVertex = R"(
struct Brush {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 colour;
    vec4 style;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Brush u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec3 at = _p2vs_location0;
    Brush brush = u0;
    Corner _tmp_return = Corner((brush.view_projection * vec4(at, 1.0)), ((at.xz - brush.bounds.xy) / brush.bounds.zw));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Brush {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 colour;
    vec4 style;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Brush u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c_1) {
    {
        vec3 display_1_ = c_1.xyz;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z)), c_1.w);
    }
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    Brush brush = u0;
    vec4 _e6 = texture(tex0, vec2(corner.uv));
    float v = _e6.w;
    float _e8 = dFdx(v);
    float _e10 = dFdy(v);
    float soft_1 = max((abs(_e8) + abs(_e10)), 0.015);
    vec2 uv_5_ = corner.uv;
    if (((min(uv_5_.x, uv_5_.y) < 0.0) || (max(uv_5_.x, uv_5_.y) > 1.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float edge = (1.0 - smoothstep(brush.style.y, (brush.style.y + soft_1), abs((v - 0.5))));
    vec4 _e57 = shown(vec4(mix(brush.colour.xyz, vec3(1.0), (edge * 0.55)), (smoothstep((0.5 - soft_1), (0.5 + soft_1), v) * brush.style.x)));
    _fs2p_location0 = _e57;
    return;
}
#else
struct Brush {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 colour;
    vec4 style;
};
struct Corner {
    vec4 position;
    vec2 uv;
};
layout(std140) uniform U0 { Brush u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c_1) {
    return c_1;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    Brush brush = u0;
    vec4 _e6 = texture(tex0, vec2(corner.uv));
    float v = _e6.w;
    float _e8 = dFdx(v);
    float _e10 = dFdy(v);
    float soft_1 = max((abs(_e8) + abs(_e10)), 0.015);
    vec2 uv_1_ = corner.uv;
    if (((min(uv_1_.x, uv_1_.y) < 0.0) || (max(uv_1_.x, uv_1_.y) > 1.0))) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float edge = (1.0 - smoothstep(brush.style.y, (brush.style.y + soft_1), abs((v - 0.5))));
    vec4 _e57 = shown(vec4(mix(brush.colour.xyz, vec3(1.0), (edge * 0.55)), (smoothstep((0.5 - soft_1), (0.5 + soft_1), v) * brush.style.x)));
    _fs2p_location0 = _e57;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Brush {
    float4x4 view_projection;
    float4 bounds;
    float4 colour;
    float4 style;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Cells {
    float4x4 view_projection;
    float4 bounds;
    float4 size_;
    float4 line;
    float4 style;
    float4 around;
    float4 grass;
    float4 teams;
    float4 coast;
    float4 beach;
    float4 shallow;
    float4 earth_near;
    float4 earth_far;
    float4 foam;
};

struct Grass {
    float2 at;
    float broad;
    float small;
    float2 spots;
    float spot;
    float soft;
};

struct Found {
    float4 cell;
    float line;
};

struct brush_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(brush_vertex_in in_ [[stage_in]], constant Brush& brush [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{brush.view_projection * float4(at, 1.0f), (at.xz - brush.bounds.xy) / brush.bounds.zw};
}

inline __attribute__((always_inline)) bool outside(float2 uv) {
    return (min(uv.x, uv.y) < 0.0f) || (max(uv.x, uv.y) > 1.0f);
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Brush& brush [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float v = picture.sample(picture_sampler, corner.uv).w;
    float soft = max(abs(dfdx(v)) + abs(dfdy(v)), 0.015f);
    if (outside(corner.uv)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float edge = 1.0f - smoothstep(brush.style.y, brush.style.y + soft, abs(v - 0.5f));
    return shown(float4(mix(brush.colour.xyz, float3(1.0f), edge * 0.55f), smoothstep(0.5f - soft, 0.5f + soft, v) * brush.style.x));
}

inline __attribute__((always_inline)) float random(Cells cells, float2 p) {
    if (cells.style.y < 0.5f) {
        float3 q = fract(float3(p.x, p.y, p.x) * 0.1031f);
        q = q + dot(q, q.yzx + 33.33f);
        return fract((q.x + q.y) * q.z);
    }
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(Cells cells, float2 p) {
    float2 c = floor(p);
    float2 d = p - c;
    float2 f = d * d * (3.0f - 2.0f * d);
    return mix(mix(random(cells, c), random(cells, c + float2(1.0f, 0.0f)), f.x), mix(random(cells, c + float2(0.0f, 1.0f)), random(cells, c + 1.0f), f.x), f.y);
}

inline __attribute__((always_inline)) Grass grass_at(Cells cells, float2 world) {
    float2 p = world / max(cells.grass.x, 0.1f);
    float broad = noise(cells, p + 17.2f);
    float small = noise(cells, p * 2.3f + float2(7.1f, 31.6f));
    float2 spots = p * 3.6f + float2(small, broad) * 0.65f;
    float spot = noise(cells, spots + float2(43.7f, 9.2f));
    return Grass{p, broad, small, spots, spot, max(0.025f, abs(dfdx(spot)) + abs(dfdy(spot)))};
}

inline __attribute__((always_inline)) float4 cell_at(Cells cells, texture2d<float> ids, float2 at) {
    if (((min(at.x, at.y) < 0.0f) || (at.x >= cells.size_.x)) || (at.y >= cells.size_.y)) {
        return cells.around;
    }
    return ids.read(uint2(int2(int2(at))));
}

inline __attribute__((always_inline)) float id_of(float4 cell) {
    return floor(cell.w * 255.0f + 0.5f);
}

inline __attribute__((always_inline)) float same(float4 a, float4 b) {
    return select(0.0f, 1.0f, abs(id_of(a) - id_of(b)) < 0.5f);
}

inline __attribute__((always_inline)) Found found_near(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 corner = floor(at - 0.5f);
    float2 f = at - 0.5f - corner;
    float4 near[4];
    for (int i_1 = 0; i_1 < 4; i_1++) { near[i_1] = float4(0.0f); }
    near[0] = cell_at(cells, ids, corner);
    near[1] = cell_at(cells, ids, corner + float2(1.0f, 0.0f));
    near[2] = cell_at(cells, ids, corner + float2(0.0f, 1.0f));
    near[3] = cell_at(cells, ids, corner + float2(1.0f, 1.0f));
    float4 weights = float4((1.0f - f.x) * (1.0f - f.y), f.x * (1.0f - f.y), (1.0f - f.x) * f.y, f.x * f.y);
    float4 along_x = float4(f.y - 1.0f, 1.0f - f.y, -f.y, f.y);
    float4 along_y = float4(f.x - 1.0f, -f.x, 1.0f - f.x, f.x);
    Found best = Found{near[0], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float4 cell = near[i];
        float4 own = float4(same(near[0], cell), same(near[1], cell), same(near[2], cell), same(near[3], cell));
        float share = dot(weights, own);
        float steep = length(float2(dot(along_x, own), dot(along_y, own)));
        if (share > most) {
            most = share;
            best.cell = cell;
        }
        float far = 4.0f;
        if (steep > 0.0001f) {
            far = abs(share - 0.5f) / steep;
        }
        best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
    }
    return best;
}

inline __attribute__((always_inline)) float slope(float x, float h) {
    float t = clamp((x + h) / (2.0f * h), 0.0f, 1.0f);
    return 6.0f * t * (1.0f - t) / (2.0f * h);
}

inline __attribute__((always_inline)) Found found_wide(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 middle = floor(at);
    float h = cells.size_.z;
    float part_x[5];
    for (int i_3 = 0; i_3 < 5; i_3++) { part_x[i_3] = float(0.0f); }
    float part_y[5];
    for (int i_4 = 0; i_4 < 5; i_4++) { part_y[i_4] = float(0.0f); }
    float slope_x[5];
    for (int i_5 = 0; i_5 < 5; i_5++) { slope_x[i_5] = float(0.0f); }
    float slope_y[5];
    for (int i_6 = 0; i_6 < 5; i_6++) { slope_y[i_6] = float(0.0f); }
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float2 from = middle + float(i - 2) - at;
        part_x[i] = smoothstep(-h, h, from.x + 1.0f) - smoothstep(-h, h, from.x);
        part_y[i] = smoothstep(-h, h, from.y + 1.0f) - smoothstep(-h, h, from.y);
        slope_x[i] = slope(from.x, h) - slope(from.x + 1.0f, h);
        slope_y[i] = slope(from.y, h) - slope(from.y + 1.0f, h);
    }
    float4 near[25];
    for (int i_8 = 0; i_8 < 25; i_8++) { near[i_8] = float4(0.0f); }
    float3 parts[25];
    for (int i_9 = 0; i_9 < 25; i_9++) { parts[i_9] = float3(0.0f); }
    float3 all_ = float3(0.0f);
    for (int y = 0, y_end10 = 5; y < y_end10; y++) {
        for (int x = 0, x_end11 = 5; x < x_end11; x++) {
            int i = y * 5 + x;
            near[i] = cell_at(cells, ids, middle + float2(float(x - 2), float(y - 2)));
            parts[i] = float3(part_x[x] * part_y[y], slope_x[x] * part_y[y], part_x[x] * slope_y[y]);
            all_ = all_ + parts[i];
        }
    }
    float inverse = 1.0f / max(all_.x, 1e-5f);
    int2 corner = int2(int2(floor(at - 0.5f) - middle));
    int first = (corner.y + 2) * 5 + corner.x + 2;
    Found best = Found{near[12], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end12 = 4; i < i_end12; i++) {
        float4 cell = near[first + (i % 2) + i / 2 * 5];
        bool seen = false;
        for (int before = 0, before_end13 = i; before < before_end13; before++) {
            if (same(near[first + (before % 2) + before / 2 * 5], cell) > 0.5f) {
                seen = true;
            }
        }
        if (!seen) {
            float3 own = float3(0.0f);
            for (int n = 0, n_end14 = 25; n < n_end14; n++) {
                own = own + parts[n] * same(near[n], cell);
            }
            float share = own.x * inverse;
            float steep = length((own.yz - share * all_.yz) * inverse);
            float far = select(0.0f, 4.0f, share > 0.5f);
            if (steep > 0.0001f) {
                far = abs(share - 0.5f) / steep;
            }
            if (share > most) {
                most = share;
                best.cell = cell;
            }
            best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
        }
    }
    return best;
}

inline __attribute__((always_inline)) float3 to_light(float3 c) {
    return mix(c / 12.92f, powr((c + 0.055f) / 1.055f, float3(2.4f)), step(float3(0.04045f), c));
}

inline __attribute__((always_inline)) float3 meadow(Cells cells, float3 c, float2 world, float id, Grass grass) {
    if ((id >= cells.teams.z - 0.5f) && (id <= cells.teams.w + 0.5f)) {
        return c * (0.96f + 0.08f * noise(cells, world / max(cells.grass.x * 1.6f, 0.1f)));
    }
    float2 p = grass.at;
    if (cells.foam.w > 0.5f) {
        float ripple = sin(p.x * select(12.0f, 8.0f, cells.foam.w < 1.5f) + p.y * 3.0f + grass.broad * 6.0f) * 0.5f + 0.5f;
        return clamp(c * (0.94f + grass.broad * 0.09f + grass.small * 0.035f + (ripple - 0.5f) * 0.035f), float3(0.0f), float3(1.0f));
    }
    float patches = smoothstep(0.35f, 0.66f, grass.broad * 0.72f + grass.small * 0.28f);
    float spot = smoothstep(0.54f - grass.soft, 0.59f + grass.soft, grass.spot);
    float pale = smoothstep(0.69f - grass.soft, 0.74f + grass.soft, noise(cells, grass.spots * 0.83f + 63.4f));
    float3 green = mix(c, float3(0.46f, 0.61f, 0.19f), patches * 0.62f);
    green = mix(green, float3(0.68f, 0.65f, 0.33f), spot * 0.22f);
    green = mix(green, float3(0.94f, 0.87f, 0.55f), pale * 0.26f);
    float3 dyed = mix(c * (1.08f - patches * 0.22f - spot * 0.15f + pale * 0.12f), float3(0.72f, 0.88f, 1.0f), pale * 0.06f);
    bool nobody = (id < cells.teams.x - 0.5f) || (id > cells.teams.y + 0.5f);
    return clamp(select(dyed, green, nobody) * (1.0f + (grass.small - 0.5f) * cells.grass.y * 0.2f), float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float to_coast(texture2d<float> coast, sampler coast_sampler, float2 uv) {
    return (coast.sample(coast_sampler, uv, level(0.0f)).x - 0.5f) * 64.0f;
}

inline __attribute__((always_inline)) float3 ground(Cells cells, texture2d<float> coast, sampler coast_sampler, float2 uv, float2 world, float3 paint, float id, float pixel, Grass grass) {
    bool land = abs(id - cells.coast.x) > 0.5f;
    float3 c = paint;
    if (land && (cells.grass.z > 0.5f)) {
        c = meadow(cells, c, world, id, grass);
    }
    if (cells.coast.y < 0.5f) {
        return c;
    }
    float here = to_coast(coast, coast_sampler, uv);
    float far = abs(here);
    float unit = max(1.0f, pixel * 1.3f);
    float soft = max(0.3f, pixel * 0.65f);
    if (land) {
        return mix(c, cells.beach.xyz, (1.0f - smoothstep(unit, unit + soft, far)) * 0.8f);
    }
    float lower = to_coast(coast, coast_sampler, uv + float2(0.0f, cells.coast.w * 3.8f * unit) / cells.size_.xy);
    float foot = min(here, lower);
    c = mix(c, cells.shallow.xyz, (1.0f - smoothstep(unit, 8.0f * unit, foot)) * 0.65f);
    c = c * (1.0f - (1.0f - smoothstep(0.0f, 2.2f * unit + soft, foot)) * 0.23f);
    float3 side = mix(cells.earth_near.xyz, cells.earth_far.xyz, clamp(far / max(far - lower, 0.1f), 0.0f, 1.0f));
    c = mix(c, side, 1.0f - smoothstep(-soft, soft, lower));
    float wave = (2.7f + sin(world.x * 0.17f + world.y * 0.11f + cells.coast.z * 0.65f) * 0.35f) * unit;
    float foam = 1.0f - smoothstep(0.12f * unit, 0.27f * unit + soft * 0.65f, abs(foot - wave));
    float broken = 0.6f + 0.4f * noise(cells, world / max(cells.grass.x * 0.16f, 0.1f) + cells.coast.z * 0.025f);
    return mix(c, cells.foam.xyz, foam * broken * 0.94f);
}

inline __attribute__((always_inline)) float3 to_display(float3 light) {
    float3 c = max(light, float3(0.0f));
    return mix(c * 12.92f, 1.055f * powr(c, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), c));
}
#else
struct Brush {
    float4x4 view_projection;
    float4 bounds;
    float4 colour;
    float4 style;
};

)"
R"(struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Cells {
    float4x4 view_projection;
    float4 bounds;
    float4 size_;
    float4 line;
    float4 style;
    float4 around;
    float4 grass;
    float4 teams;
    float4 coast;
    float4 beach;
    float4 shallow;
    float4 earth_near;
    float4 earth_far;
    float4 foam;
};

struct Grass {
    float2 at;
    float broad;
    float small;
    float2 spots;
    float spot;
    float soft;
};

struct Found {
    float4 cell;
    float line;
};

struct brush_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(brush_vertex_in in_ [[stage_in]], constant Brush& brush [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{brush.view_projection * float4(at, 1.0f), (at.xz - brush.bounds.xy) / brush.bounds.zw};
}

inline __attribute__((always_inline)) bool outside(float2 uv) {
    return (min(uv.x, uv.y) < 0.0f) || (max(uv.x, uv.y) > 1.0f);
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Brush& brush [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]]) {
    float v = picture.sample(picture_sampler, corner.uv).w;
    float soft = max(abs(dfdx(v)) + abs(dfdy(v)), 0.015f);
    if (outside(corner.uv)) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float edge = 1.0f - smoothstep(brush.style.y, brush.style.y + soft, abs(v - 0.5f));
    return shown(float4(mix(brush.colour.xyz, float3(1.0f), edge * 0.55f), smoothstep(0.5f - soft, 0.5f + soft, v) * brush.style.x));
}

inline __attribute__((always_inline)) float random(Cells cells, float2 p) {
    if (cells.style.y < 0.5f) {
        float3 q = fract(float3(p.x, p.y, p.x) * 0.1031f);
        q = q + dot(q, q.yzx + 33.33f);
        return fract((q.x + q.y) * q.z);
    }
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(Cells cells, float2 p) {
    float2 c = floor(p);
    float2 d = p - c;
    float2 f = d * d * (3.0f - 2.0f * d);
    return mix(mix(random(cells, c), random(cells, c + float2(1.0f, 0.0f)), f.x), mix(random(cells, c + float2(0.0f, 1.0f)), random(cells, c + 1.0f), f.x), f.y);
}

inline __attribute__((always_inline)) Grass grass_at(Cells cells, float2 world) {
    float2 p = world / max(cells.grass.x, 0.1f);
    float broad = noise(cells, p + 17.2f);
    float small = noise(cells, p * 2.3f + float2(7.1f, 31.6f));
    float2 spots = p * 3.6f + float2(small, broad) * 0.65f;
    float spot = noise(cells, spots + float2(43.7f, 9.2f));
    return Grass{p, broad, small, spots, spot, max(0.025f, abs(dfdx(spot)) + abs(dfdy(spot)))};
}

inline __attribute__((always_inline)) float4 cell_at(Cells cells, texture2d<float> ids, float2 at) {
    if (((min(at.x, at.y) < 0.0f) || (at.x >= cells.size_.x)) || (at.y >= cells.size_.y)) {
        return cells.around;
    }
    return ids.read(uint2(int2(int2(at))));
}

inline __attribute__((always_inline)) float id_of(float4 cell) {
    return floor(cell.w * 255.0f + 0.5f);
}

inline __attribute__((always_inline)) float same(float4 a, float4 b) {
    return select(0.0f, 1.0f, abs(id_of(a) - id_of(b)) < 0.5f);
}

inline __attribute__((always_inline)) Found found_near(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 corner = floor(at - 0.5f);
    float2 f = at - 0.5f - corner;
    float4 near[4];
    for (int i_1 = 0; i_1 < 4; i_1++) { near[i_1] = float4(0.0f); }
    near[0] = cell_at(cells, ids, corner);
    near[1] = cell_at(cells, ids, corner + float2(1.0f, 0.0f));
    near[2] = cell_at(cells, ids, corner + float2(0.0f, 1.0f));
    near[3] = cell_at(cells, ids, corner + float2(1.0f, 1.0f));
    float4 weights = float4((1.0f - f.x) * (1.0f - f.y), f.x * (1.0f - f.y), (1.0f - f.x) * f.y, f.x * f.y);
    float4 along_x = float4(f.y - 1.0f, 1.0f - f.y, -f.y, f.y);
    float4 along_y = float4(f.x - 1.0f, -f.x, 1.0f - f.x, f.x);
    Found best = Found{near[0], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float4 cell = near[i];
        float4 own = float4(same(near[0], cell), same(near[1], cell), same(near[2], cell), same(near[3], cell));
        float share = dot(weights, own);
        float steep = length(float2(dot(along_x, own), dot(along_y, own)));
        if (share > most) {
            most = share;
            best.cell = cell;
        }
        float far = 4.0f;
        if (steep > 0.0001f) {
            far = abs(share - 0.5f) / steep;
        }
        best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
    }
    return best;
}

inline __attribute__((always_inline)) float slope(float x, float h) {
    float t = clamp((x + h) / (2.0f * h), 0.0f, 1.0f);
    return 6.0f * t * (1.0f - t) / (2.0f * h);
}

inline __attribute__((always_inline)) Found found_wide(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 middle = floor(at);
    float h = cells.size_.z;
    float part_x[5];
    for (int i_3 = 0; i_3 < 5; i_3++) { part_x[i_3] = float(0.0f); }
    float part_y[5];
    for (int i_4 = 0; i_4 < 5; i_4++) { part_y[i_4] = float(0.0f); }
    float slope_x[5];
    for (int i_5 = 0; i_5 < 5; i_5++) { slope_x[i_5] = float(0.0f); }
    float slope_y[5];
    for (int i_6 = 0; i_6 < 5; i_6++) { slope_y[i_6] = float(0.0f); }
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float2 from = middle + float(i - 2) - at;
        part_x[i] = smoothstep(-h, h, from.x + 1.0f) - smoothstep(-h, h, from.x);
        part_y[i] = smoothstep(-h, h, from.y + 1.0f) - smoothstep(-h, h, from.y);
        slope_x[i] = slope(from.x, h) - slope(from.x + 1.0f, h);
        slope_y[i] = slope(from.y, h) - slope(from.y + 1.0f, h);
    }
    float4 near[25];
    for (int i_8 = 0; i_8 < 25; i_8++) { near[i_8] = float4(0.0f); }
    float3 parts[25];
    for (int i_9 = 0; i_9 < 25; i_9++) { parts[i_9] = float3(0.0f); }
    float3 all_ = float3(0.0f);
    for (int y = 0, y_end10 = 5; y < y_end10; y++) {
        for (int x = 0, x_end11 = 5; x < x_end11; x++) {
            int i = y * 5 + x;
            near[i] = cell_at(cells, ids, middle + float2(float(x - 2), float(y - 2)));
            parts[i] = float3(part_x[x] * part_y[y], slope_x[x] * part_y[y], part_x[x] * slope_y[y]);
            all_ = all_ + parts[i];
        }
    }
    float inverse = 1.0f / max(all_.x, 1e-5f);
    int2 corner = int2(int2(floor(at - 0.5f) - middle));
    int first = (corner.y + 2) * 5 + corner.x + 2;
    Found best = Found{near[12], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end12 = 4; i < i_end12; i++) {
        float4 cell = near[first + (i % 2) + i / 2 * 5];
        bool seen = false;
        for (int before = 0, before_end13 = i; before < before_end13; before++) {
            if (same(near[first + (before % 2) + before / 2 * 5], cell) > 0.5f) {
                seen = true;
            }
        }
        if (!seen) {
            float3 own = float3(0.0f);
            for (int n = 0, n_end14 = 25; n < n_end14; n++) {
                own = own + parts[n] * same(near[n], cell);
            }
            float share = own.x * inverse;
            float steep = length((own.yz - share * all_.yz) * inverse);
            float far = select(0.0f, 4.0f, share > 0.5f);
            if (steep > 0.0001f) {
                far = abs(share - 0.5f) / steep;
            }
            if (share > most) {
                most = share;
                best.cell = cell;
            }
            best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
        }
    }
    return best;
}

inline __attribute__((always_inline)) float3 to_light(float3 c) {
    return mix(c / 12.92f, powr((c + 0.055f) / 1.055f, float3(2.4f)), step(float3(0.04045f), c));
}

inline __attribute__((always_inline)) float3 meadow(Cells cells, float3 c, float2 world, float id, Grass grass) {
    if ((id >= cells.teams.z - 0.5f) && (id <= cells.teams.w + 0.5f)) {
        return c * (0.96f + 0.08f * noise(cells, world / max(cells.grass.x * 1.6f, 0.1f)));
    }
    float2 p = grass.at;
    if (cells.foam.w > 0.5f) {
        float ripple = sin(p.x * select(12.0f, 8.0f, cells.foam.w < 1.5f) + p.y * 3.0f + grass.broad * 6.0f) * 0.5f + 0.5f;
        return clamp(c * (0.94f + grass.broad * 0.09f + grass.small * 0.035f + (ripple - 0.5f) * 0.035f), float3(0.0f), float3(1.0f));
    }
    float patches = smoothstep(0.35f, 0.66f, grass.broad * 0.72f + grass.small * 0.28f);
    float spot = smoothstep(0.54f - grass.soft, 0.59f + grass.soft, grass.spot);
    float pale = smoothstep(0.69f - grass.soft, 0.74f + grass.soft, noise(cells, grass.spots * 0.83f + 63.4f));
    float3 green = mix(c, float3(0.46f, 0.61f, 0.19f), patches * 0.62f);
    green = mix(green, float3(0.68f, 0.65f, 0.33f), spot * 0.22f);
    green = mix(green, float3(0.94f, 0.87f, 0.55f), pale * 0.26f);
    float3 dyed = mix(c * (1.08f - patches * 0.22f - spot * 0.15f + pale * 0.12f), float3(0.72f, 0.88f, 1.0f), pale * 0.06f);
    bool nobody = (id < cells.teams.x - 0.5f) || (id > cells.teams.y + 0.5f);
    return clamp(select(dyed, green, nobody) * (1.0f + (grass.small - 0.5f) * cells.grass.y * 0.2f), float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float to_coast(texture2d<float> coast, sampler coast_sampler, float2 uv) {
    return (coast.sample(coast_sampler, uv, level(0.0f)).x - 0.5f) * 64.0f;
}

inline __attribute__((always_inline)) float3 ground(Cells cells, texture2d<float> coast, sampler coast_sampler, float2 uv, float2 world, float3 paint, float id, float pixel, Grass grass) {
    bool land = abs(id - cells.coast.x) > 0.5f;
    float3 c = paint;
    if (land && (cells.grass.z > 0.5f)) {
        c = meadow(cells, c, world, id, grass);
    }
    if (cells.coast.y < 0.5f) {
        return c;
    }
    float here = to_coast(coast, coast_sampler, uv);
    float far = abs(here);
    float unit = max(1.0f, pixel * 1.3f);
    float soft = max(0.3f, pixel * 0.65f);
    if (land) {
        return mix(c, cells.beach.xyz, (1.0f - smoothstep(unit, unit + soft, far)) * 0.8f);
    }
    float lower = to_coast(coast, coast_sampler, uv + float2(0.0f, cells.coast.w * 3.8f * unit) / cells.size_.xy);
    float foot = min(here, lower);
    c = mix(c, cells.shallow.xyz, (1.0f - smoothstep(unit, 8.0f * unit, foot)) * 0.65f);
    c = c * (1.0f - (1.0f - smoothstep(0.0f, 2.2f * unit + soft, foot)) * 0.23f);
    float3 side = mix(cells.earth_near.xyz, cells.earth_far.xyz, clamp(far / max(far - lower, 0.1f), 0.0f, 1.0f));
    c = mix(c, side, 1.0f - smoothstep(-soft, soft, lower));
    float wave = (2.7f + sin(world.x * 0.17f + world.y * 0.11f + cells.coast.z * 0.65f) * 0.35f) * unit;
    float foam = 1.0f - smoothstep(0.12f * unit, 0.27f * unit + soft * 0.65f, abs(foot - wave));
    float broken = 0.6f + 0.4f * noise(cells, world / max(cells.grass.x * 0.16f, 0.1f) + cells.coast.z * 0.025f);
    return mix(c, cells.foam.xyz, foam * broken * 0.94f);
}

inline __attribute__((always_inline)) float3 to_display(float3 light) {
    float3 c = max(light, float3(0.0f));
    return mix(c * 12.92f, 1.055f * powr(c, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), c));
}
#endif
)");

} // namespace brush

namespace cells {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Cells {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 size;
    vec4 line;
    vec4 style;
    vec4 around;
    vec4 grass;
    vec4 teams;
    vec4 coast;
    vec4 beach;
    vec4 shallow;
    vec4 earth_near;
    vec4 earth_far;
    vec4 foam;
};
layout(std140) uniform U0 { Cells u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec3 at_1 = _p2vs_location0;
    Cells cells_7 = u0;
    Corner _tmp_return = Corner((cells_7.view_projection * vec4(at_1, 1.0)), ((at_1.xz - cells_7.bounds.xy) / cells_7.bounds.zw));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Cells {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 size;
    vec4 line;
    vec4 style;
    vec4 around;
    vec4 grass;
    vec4 teams;
    vec4 coast;
    vec4 beach;
    vec4 shallow;
    vec4 earth_near;
    vec4 earth_far;
    vec4 foam;
};
struct Grass {
    vec2 at;
    float broad;
    float small;
    vec2 spots;
    float spot;
    float soft;
};
struct Found {
    vec4 cell;
    float line;
};
layout(std140) uniform U0 { Cells u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c_1) {
    {
        vec3 display_1_ = c_1.xyz;
        vec3 c_2_ = max(display_1_, vec3(0.0));
        vec3 low_3_ = (c_2_ / vec3(12.92));
        vec3 high_4_ = pow(((c_2_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        return vec4(vec3(((c_2_.x <= 0.04045) ? low_3_.x : high_4_.x), ((c_2_.y <= 0.04045) ? low_3_.y : high_4_.y), ((c_2_.z <= 0.04045) ? low_3_.z : high_4_.z)), c_1.w);
    }
}

float random(Cells cells, vec2 p) {
    vec3 q = vec3(0.0);
    if ((cells.style.y < 0.5)) {
        q = fract((vec3(p.x, p.y, p.x) * 0.1031));
        vec3 _e14 = q;
        vec3 _e15 = q;
        vec3 _e16 = q;
        q = (_e14 + vec3(dot(_e15, (_e16.yzx + vec3(33.33)))));
        float _e25 = q.x;
        float _e27 = q.y;
        float _e30 = q.z;
        return fract(((_e25 + _e27) * _e30));
    }
    return fract((sin(dot(p, vec2(127.1, 311.7))) * 43758.547));
}

float noise(Cells cells_1, vec2 p_1) {
    vec2 c_4 = floor(p_1);
    vec2 d = (p_1 - c_4);
    vec2 f = ((d * d) * (vec2(3.0) - (2.0 * d)));
    float _e11 = random(cells_1, c_4);
    float _e16 = random(cells_1, (c_4 + vec2(1.0, 0.0)));
    float _e23 = random(cells_1, (c_4 + vec2(0.0, 1.0)));
    float _e27 = random(cells_1, (c_4 + vec2(1.0)));
    return mix(mix(_e11, _e16, f.x), mix(_e23, _e27, f.x), f.y);
}

vec4 cell_at(Cells cells_2, highp sampler2D ids, vec2 at_2) {
    if ((((min(at_2.x, at_2.y) < 0.0) || (at_2.x >= cells_2.size.x)) || (at_2.y >= cells_2.size.y))) {
        return cells_2.around;
    }
    vec4 _e22 = texelFetch(ids, ivec2(ivec2(at_2)), 0);
    return _e22;
}

float id_of(vec4 cell) {
    return floor(((cell.w * 255.0) + 0.5));
}

float same(vec4 a, vec4 b) {
    float _e2 = id_of(a);
    float _e3 = id_of(b);
    return ((abs((_e2 - _e3)) < 0.5) ? 1.0 : 0.0);
}

Found found_near(Cells cells_3, highp sampler2D ids_1, vec2 at_3, float pixel) {
    vec4 near[4] = vec4[4](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    Found best = Found(vec4(0.0), 0.0);
    float most = -1.0;
    int i = 0;
    float far = 0.0;
    vec2 corner_2 = floor((at_3 - vec2(0.5)));
    vec2 f_1 = ((at_3 - vec2(0.5)) - corner_2);
    vec4 _e23 = cell_at(cells_3, ids_1, corner_2);
    near[0] = _e23;
    vec4 _e29 = cell_at(cells_3, ids_1, (corner_2 + vec2(1.0, 0.0)));
    near[1] = _e29;
    vec4 _e35 = cell_at(cells_3, ids_1, (corner_2 + vec2(0.0, 1.0)));
    near[2] = _e35;
    vec4 _e41 = cell_at(cells_3, ids_1, (corner_2 + vec2(1.0, 1.0)));
    near[3] = _e41;
    vec4 weights = vec4(((1.0 - f_1.x) * (1.0 - f_1.y)), (f_1.x * (1.0 - f_1.y)), ((1.0 - f_1.x) * f_1.y), (f_1.x * f_1.y));
    vec4 along_x = vec4((f_1.y - 1.0), (1.0 - f_1.y), -(f_1.y), f_1.y);
    vec4 along_y = vec4((f_1.x - 1.0), -(f_1.x), (1.0 - f_1.x), f_1.x);
    vec4 _e84 = near[0];
    best = Found(_e84, 0.0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e142 = i;
            i = (_e142 + 1);
        }
        loop_init = false;
        int _e93 = i;
        if ((_e93 < 4)) {
        } else {
            break;
        }
        {
            int _e95 = i;
            vec4 cell_1 = near[_e95];
            vec4 _e99 = near[0];
            float _e100 = same(_e99, cell_1);
            vec4 _e102 = near[1];
            float _e103 = same(_e102, cell_1);
            vec4 _e105 = near[2];
            float _e106 = same(_e105, cell_1);
            vec4 _e108 = near[3];
            float _e109 = same(_e108, cell_1);
            vec4 own_1 = vec4(_e100, _e103, _e106, _e109);
            float share = dot(weights, own_1);
            float steep = length(vec2(dot(along_x, own_1), dot(along_y, own_1)));
            float _e116 = most;
            if ((share > _e116)) {
                most = share;
                best.cell = cell_1;
            }
            far = 4.0;
            if ((steep > 0.0001)) {
                far = (abs((share - 0.5)) / steep);
            }
            float _e129 = best.line;
            float _e136 = far;
            best.line = max(_e129, (1.0 - smoothstep((cells_3.size.w - pixel), (cells_3.size.w + pixel), _e136)));
        }
    }
    Found _e144 = best;
    return _e144;
}

float slope(float x, float h) {
    float t = clamp(((x + h) / (2.0 * h)), 0.0, 1.0);
    return (((6.0 * t) * (1.0 - t)) / (2.0 * h));
}

Found found_wide(Cells cells_4, highp sampler2D ids_2, vec2 at_4, float pixel_1) {
    float part_x[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float part_y[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float slope_x[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float slope_y[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    int i_1 = 0;
    vec4 near_1[25] = vec4[25](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    vec3 parts[25] = vec3[25](vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    vec3 all_ = vec3(0.0);
    int y = 0;
    int x_1 = 0;
    Found best_1 = Found(vec4(0.0), 0.0);
    float most_1 = -1.0;
    int i_2 = 0;
    bool seen = false;
    int before = 0;
    vec3 own = vec3(0.0);
    int n = 0;
    float far_1 = 0.0;
    vec2 middle = floor(at_4);
    float h_1 = cells_4.size.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e88 = i_1;
            i_1 = (_e88 + 1);
        }
        loop_init_1 = false;
        int _e38 = i_1;
        if ((_e38 < 5)) {
        } else {
            break;
        }
        {
            int _e40 = i_1;
            vec2 from = ((middle + vec2(float((_e40 - 2)))) - at_4);
            int _e47 = i_1;
            part_x[_e47] = (smoothstep(-(h_1), h_1, (from.x + 1.0)) - smoothstep(-(h_1), h_1, from.x));
            int _e58 = i_1;
            part_y[_e58] = (smoothstep(-(h_1), h_1, (from.y + 1.0)) - smoothstep(-(h_1), h_1, from.y));
            int _e69 = i_1;
            float _e72 = slope(from.x, h_1);
            float _e76 = slope((from.x + 1.0), h_1);
            slope_x[_e69] = (_e72 - _e76);
            int _e78 = i_1;
            float _e81 = slope(from.y, h_1);
            float _e85 = slope((from.y + 1.0), h_1);
            slope_y[_e78] = (_e81 - _e85);
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e255 = y;
            y = (_e255 + 1);
        }
        loop_init_2 = false;
        int _e200 = y;
        if ((_e200 < 5)) {
        } else {
            break;
        }
        {
            x_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e252 = x_1;
                    x_1 = (_e252 + 1);
                }
                loop_init_3 = false;
                int _e205 = x_1;
                if ((_e205 < 5)) {
                } else {
                    break;
                }
                {
                    int _e207 = y;
                    int _e210 = x_1;
                    int i_3 = ((_e207 * 5) + _e210);
                    int _e213 = x_1;
                    int _e217 = y;
                    vec4 _e223 = cell_at(cells_4, ids_2, (middle + vec2(float((_e213 - 2)), float((_e217 - 2)))));
                    near_1[i_3] = _e223;
                    int _e225 = x_1;
                    float _e227 = part_x[_e225];
                    int _e228 = y;
                    float _e230 = part_y[_e228];
                    int _e232 = x_1;
                    float _e234 = slope_x[_e232];
                    int _e235 = y;
                    float _e237 = part_y[_e235];
                    int _e239 = x_1;
                    float _e241 = part_x[_e239];
                    int _e242 = y;
                    float _e244 = slope_y[_e242];
                    parts[i_3] = vec3((_e227 * _e230), (_e234 * _e237), (_e241 * _e244));
                    vec3 _e247 = all_;
                    vec3 _e249 = parts[i_3];
                    all_ = (_e247 + _e249);
                }
            }
        }
    }
    float _e258 = all_.x;
    float inverse_ = (1.0 / max(_e258, 1e-5));
    ivec2 corner_3 = ivec2(ivec2((floor((at_4 - vec2(0.5))) - middle)));
    int first = ((((corner_3.y + 2) * 5) + corner_3.x) + 2);
    vec4 _e280 = near_1[12];
    best_1 = Found(_e280, 0.0);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e393 = i_2;
            i_2 = (_e393 + 1);
        }
        loop_init_4 = false;
        int _e289 = i_2;
        if ((_e289 < 4)) {
        } else {
            break;
        }
        {
            int _e291 = i_2;
            int _e295 = i_2;
            vec4 cell_2 = near_1[((first + (_e291 - 2 * (_e291 / 2))) + ((_e295 / 2) * 5))];
            seen = false;
            int before_end18_ = i_2;
            before = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e327 = before;
                    before = (_e327 + 1);
                }
                loop_init_5 = false;
                int _e308 = before;
                if ((_e308 < before_end18_)) {
                } else {
                    break;
                }
                {
                    int _e310 = before;
                    int _e314 = before;
                    vec4 _e321 = near_1[((first + (_e310 - 2 * (_e310 / 2))) + ((_e314 / 2) * 5))];
                    float _e322 = same(_e321, cell_2);
                    if ((_e322 > 0.5)) {
                        seen = true;
                    }
                }
            }
            bool _e329 = seen;
            if (!(_e329)) {
                own = vec3(0.0);
                n = 0;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e350 = n;
                        n = (_e350 + 1);
                    }
                    loop_init_6 = false;
                    int _e337 = n;
                    if ((_e337 < 25)) {
                    } else {
                        break;
                    }
                    {
                        vec3 _e339 = own;
                        int _e340 = n;
                        vec3 _e342 = parts[_e340];
                        int _e343 = n;
                        vec4 _e345 = near_1[_e343];
                        float _e346 = same(_e345, cell_2);
                        own = (_e339 + (_e342 * _e346));
                    }
                }
                float _e353 = own.x;
                float share_1 = (_e353 * inverse_);
                vec3 _e355 = own;
                vec3 _e357 = all_;
                float steep_1 = length(((_e355.yz - (share_1 * _e357.yz)) * inverse_));
                far_1 = ((share_1 > 0.5) ? 4.0 : 0.0);
                if ((steep_1 > 0.0001)) {
                    far_1 = (abs((share_1 - 0.5)) / steep_1);
                }
                float _e375 = most_1;
)"
R"(                if ((share_1 > _e375)) {
                    most_1 = share_1;
                    best_1.cell = cell_2;
                }
                float _e380 = best_1.line;
                float _e387 = far_1;
                best_1.line = max(_e380, (1.0 - smoothstep((cells_4.size.w - pixel_1), (cells_4.size.w + pixel_1), _e387)));
            }
        }
    }
    Found _e395 = best_1;
    return _e395;
}

vec3 meadow(Cells cells_5, vec3 c_2, vec2 world_1, float id, Grass grass_1) {
    vec3 green = vec3(0.0);
    if (((id >= (cells_5.teams.z - 0.5)) && (id <= (cells_5.teams.w + 0.5)))) {
        float _e24 = noise(cells_5, (world_1 / vec2(max((cells_5.grass.x * 1.6), 0.1))));
        return (c_2 * (0.96 + (0.08 * _e24)));
    }
    vec2 p_2 = grass_1.at;
    if ((cells_5.foam.w > 0.5)) {
        float ripple = ((sin((((p_2.x * ((cells_5.foam.w < 1.5) ? 8.0 : 12.0)) + (p_2.y * 3.0)) + (grass_1.broad * 6.0))) * 0.5) + 0.5);
        return clamp((c_2 * (((0.94 + (grass_1.broad * 0.09)) + (grass_1.small * 0.035)) + ((ripple - 0.5) * 0.035))), vec3(0.0), vec3(1.0));
    }
    float patches = smoothstep(0.35, 0.66, ((grass_1.broad * 0.72) + (grass_1.small * 0.28)));
    float spot = smoothstep((0.54 - grass_1.soft), (0.59 + grass_1.soft), grass_1.spot);
    float _e107 = noise(cells_5, ((grass_1.spots * 0.83) + vec2(63.4)));
    float pale = smoothstep((0.69 - grass_1.soft), (0.74 + grass_1.soft), _e107);
    green = mix(c_2, vec3(0.46, 0.61, 0.19), (patches * 0.62));
    vec3 _e117 = green;
    green = mix(_e117, vec3(0.68, 0.65, 0.33), (spot * 0.22));
    vec3 _e125 = green;
    green = mix(_e125, vec3(0.94, 0.87, 0.55), (pale * 0.26));
    vec3 dyed = mix((c_2 * (((1.08 - (patches * 0.22)) - (spot * 0.15)) + (pale * 0.12))), vec3(0.72, 0.88, 1.0), (pale * 0.06));
    bool nobody = ((id < (cells_5.teams.x - 0.5)) || (id > (cells_5.teams.y + 0.5)));
    vec3 _e162 = green;
    return clamp(((nobody ? _e162 : dyed) * (1.0 + (((grass_1.small - 0.5) * cells_5.grass.y) * 0.2))), vec3(0.0), vec3(1.0));
}

float to_coast(highp sampler2D coast, vec2 uv) {
    vec4 _e4 = textureLod(coast, vec2(uv), 0.0);
    return ((_e4.x - 0.5) * 64.0);
}

vec3 ground(Cells cells_6, highp sampler2D coast_1, vec2 uv_1, vec2 world_2, vec3 paint, float id_1, float pixel_2, Grass grass_2) {
    vec3 c_3 = vec3(0.0);
    bool land = (abs((id_1 - cells_6.coast.x)) > 0.5);
    c_3 = paint;
    if ((land && (cells_6.grass.z > 0.5))) {
        vec3 _e21 = c_3;
        vec3 _e22 = meadow(cells_6, _e21, world_2, id_1, grass_2);
        c_3 = _e22;
    }
    if ((cells_6.coast.y < 0.5)) {
        vec3 _e27 = c_3;
        return _e27;
    }
    float _e28 = to_coast(coast_1, uv_1);
    float far_2 = abs(_e28);
    float unit = max(1.0, (pixel_2 * 1.3));
    float soft = max(0.3, (pixel_2 * 0.65));
    if (land) {
        vec3 _e38 = c_3;
        return mix(_e38, cells_6.beach.xyz, ((1.0 - smoothstep(unit, (unit + soft), far_2)) * 0.8));
    }
    float _e59 = to_coast(coast_1, (uv_1 + (vec2(0.0, ((cells_6.coast.w * 3.8) * unit)) / cells_6.size.xy)));
    float foot = min(_e28, _e59);
    vec3 _e61 = c_3;
    c_3 = mix(_e61, cells_6.shallow.xyz, ((1.0 - smoothstep(unit, (8.0 * unit), foot)) * 0.65));
    vec3 _e72 = c_3;
    c_3 = (_e72 * (1.0 - ((1.0 - smoothstep(0.0, ((2.2 * unit) + soft), foot)) * 0.23)));
    vec3 side = mix(cells_6.earth_near.xyz, cells_6.earth_far.xyz, clamp((far_2 / max((far_2 - _e59), 0.1)), 0.0, 1.0));
    vec3 _e97 = c_3;
    c_3 = mix(_e97, side, (1.0 - smoothstep(-(soft), soft, _e59)));
    float wave = ((2.7 + (sin((((world_2.x * 0.17) + (world_2.y * 0.11)) + (cells_6.coast.z * 0.65))) * 0.35)) * unit);
    float foam = (1.0 - smoothstep((0.12 * unit), ((0.27 * unit) + (soft * 0.65)), abs((foot - wave))));
    float _e147 = noise(cells_6, ((world_2 / vec2(max((cells_6.grass.x * 0.16), 0.1))) + vec2((cells_6.coast.z * 0.025))));
    float broken = (0.6 + (0.4 * _e147));
    vec3 _e152 = c_3;
    return mix(_e152, cells_6.foam.xyz, ((foam * broken) * 0.94));
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    vec2 world = vec2(0.0);
    Grass grass = Grass(vec2(0.0), 0.0, 0.0, vec2(0.0), 0.0, 1.0);
    Found found = Found(vec4(0.0), 0.0);
    vec3 c = vec3(0.0);
    Cells cells_20_ = u0;
    vec2 at_5 = (corner_1.uv * cells_20_.size.xy);
    vec2 dx = dFdx(at_5);
    vec2 dy = dFdy(at_5);
    float pixel_3 = max(max(length(vec2(dx.x, dy.x)), length(vec2(dx.y, dy.y))), 0.0001);
    world = (cells_20_.bounds.xy + (corner_1.uv * cells_20_.bounds.zw));
    if ((cells_20_.grass.w > 0.0)) {
        float _e36 = world.y;
        world.y = (cells_20_.grass.w - _e36);
    }
    if ((cells_20_.grass.z > 0.5)) {
        vec2 world_21_ = world;
        vec2 p_22_ = (world_21_ / vec2(max(cells_20_.grass.x, 0.1)));
        float _e62 = noise(cells_20_, (p_22_ + vec2(17.2)));
        float _e69 = noise(cells_20_, ((p_22_ * 2.3) + vec2(7.1, 31.6)));
        vec2 spots_25_ = ((p_22_ * 3.6) + (vec2(_e69, _e62) * 0.65));
        float _e80 = noise(cells_20_, (spots_25_ + vec2(43.7, 9.2)));
        float _e81 = dFdx(_e80);
        float _e83 = dFdy(_e80);
        grass = Grass(p_22_, _e62, _e69, spots_25_, _e80, max(0.025, (abs(_e81) + abs(_e83))));
    }
    if ((cells_20_.style.y < 0.5)) {
        Found _e99 = found_near(cells_20_, tex0, at_5, pixel_3);
        found = _e99;
    } else {
        Found _e101 = found_wide(cells_20_, tex0, at_5, pixel_3);
        found = _e101;
    }
    vec4 _e103 = found.cell;
    float _e104 = id_of(_e103);
    vec4 _e106 = found.cell;
    c = _e106.xyz;
    if (((cells_20_.grass.z > 0.5) || (cells_20_.coast.y > 0.5))) {
        if ((cells_20_.style.z > 0.5)) {
            vec3 c_27_ = c;
            c = mix((c_27_ / vec3(12.92)), pow(((c_27_ + vec3(0.055)) / vec3(1.055)), vec3(2.4)), step(vec3(0.04045), c_27_));
        }
        vec2 _e142 = world;
        vec3 _e143 = c;
        Grass _e144 = grass;
        vec3 _e145 = ground(cells_20_, tex1, corner_1.uv, _e142, _e143, _e104, pixel_3, _e144);
        c = _e145;
        if ((cells_20_.style.z > 0.5)) {
            vec3 light_28_ = c;
            vec3 c_29_ = max(light_28_, vec3(0.0));
            c = mix((c_29_ * 12.92), ((1.055 * pow(c_29_, vec3(0.41666666))) - vec3(0.055)), step(vec3(0.0031308), c_29_));
        }
    }
    vec3 _e168 = c;
    float _e172 = found.line;
    c = mix(_e168, cells_20_.line.xyz, (_e172 * cells_20_.line.w));
    vec3 _e177 = c;
    vec4 _e189 = shown(vec4(_e177, ((abs((_e104 - cells_20_.style.w)) < 0.5) ? 0.0 : cells_20_.style.x)));
    _fs2p_location0 = _e189;
    return;
}
#else
struct Corner {
    vec4 position;
    vec2 uv;
};
struct Cells {
    mat4x4 view_projection;
    vec4 bounds;
    vec4 size;
    vec4 line;
    vec4 style;
    vec4 around;
    vec4 grass;
    vec4 teams;
    vec4 coast;
    vec4 beach;
    vec4 shallow;
    vec4 earth_near;
    vec4 earth_far;
    vec4 foam;
};
struct Grass {
    vec2 at;
    float broad;
    float small;
    vec2 spots;
    float spot;
    float soft;
};
struct Found {
    vec4 cell;
    float line;
};
layout(std140) uniform U0 { Cells u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec4 shown(vec4 c_1) {
    return c_1;
}

float random(Cells cells, vec2 p) {
    vec3 q = vec3(0.0);
    if ((cells.style.y < 0.5)) {
        q = fract((vec3(p.x, p.y, p.x) * 0.1031));
        vec3 _e14 = q;
        vec3 _e15 = q;
        vec3 _e16 = q;
        q = (_e14 + vec3(dot(_e15, (_e16.yzx + vec3(33.33)))));
        float _e25 = q.x;
        float _e27 = q.y;
        float _e30 = q.z;
        return fract(((_e25 + _e27) * _e30));
    }
    return fract((sin(dot(p, vec2(127.1, 311.7))) * 43758.547));
}

float noise(Cells cells_1, vec2 p_1) {
    vec2 c_4 = floor(p_1);
    vec2 d = (p_1 - c_4);
    vec2 f = ((d * d) * (vec2(3.0) - (2.0 * d)));
    float _e11 = random(cells_1, c_4);
    float _e16 = random(cells_1, (c_4 + vec2(1.0, 0.0)));
    float _e23 = random(cells_1, (c_4 + vec2(0.0, 1.0)));
    float _e27 = random(cells_1, (c_4 + vec2(1.0)));
    return mix(mix(_e11, _e16, f.x), mix(_e23, _e27, f.x), f.y);
}

vec4 cell_at(Cells cells_2, highp sampler2D ids, vec2 at_2) {
    if ((((min(at_2.x, at_2.y) < 0.0) || (at_2.x >= cells_2.size.x)) || (at_2.y >= cells_2.size.y))) {
        return cells_2.around;
    }
    vec4 _e22 = texelFetch(ids, ivec2(ivec2(at_2)), 0);
    return _e22;
}

float id_of(vec4 cell) {
    return floor(((cell.w * 255.0) + 0.5));
}

float same(vec4 a, vec4 b) {
    float _e2 = id_of(a);
    float _e3 = id_of(b);
    return ((abs((_e2 - _e3)) < 0.5) ? 1.0 : 0.0);
}

Found found_near(Cells cells_3, highp sampler2D ids_1, vec2 at_3, float pixel) {
    vec4 near[4] = vec4[4](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
    Found best = Found(vec4(0.0), 0.0);
    float most = -1.0;
    int i = 0;
    float far = 0.0;
    vec2 corner_2 = floor((at_3 - vec2(0.5)));
    vec2 f_1 = ((at_3 - vec2(0.5)) - corner_2);
    vec4 _e23 = cell_at(cells_3, ids_1, corner_2);
    near[0] = _e23;
    vec4 _e29 = cell_at(cells_3, ids_1, (corner_2 + vec2(1.0, 0.0)));
    near[1] = _e29;
    vec4 _e35 = cell_at(cells_3, ids_1, (corner_2 + vec2(0.0, 1.0)));
    near[2] = _e35;
    vec4 _e41 = cell_at(cells_3, ids_1, (corner_2 + vec2(1.0, 1.0)));
    near[3] = _e41;
    vec4 weights = vec4(((1.0 - f_1.x) * (1.0 - f_1.y)), (f_1.x * (1.0 - f_1.y)), ((1.0 - f_1.x) * f_1.y), (f_1.x * f_1.y));
    vec4 along_x = vec4((f_1.y - 1.0), (1.0 - f_1.y), -(f_1.y), f_1.y);
    vec4 along_y = vec4((f_1.x - 1.0), -(f_1.x), (1.0 - f_1.x), f_1.x);
    vec4 _e84 = near[0];
    best = Found(_e84, 0.0);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e142 = i;
            i = (_e142 + 1);
        }
        loop_init = false;
        int _e93 = i;
        if ((_e93 < 4)) {
        } else {
            break;
        }
        {
            int _e95 = i;
            vec4 cell_1 = near[_e95];
            vec4 _e99 = near[0];
            float _e100 = same(_e99, cell_1);
            vec4 _e102 = near[1];
            float _e103 = same(_e102, cell_1);
            vec4 _e105 = near[2];
            float _e106 = same(_e105, cell_1);
            vec4 _e108 = near[3];
            float _e109 = same(_e108, cell_1);
            vec4 own_1 = vec4(_e100, _e103, _e106, _e109);
            float share = dot(weights, own_1);
            float steep = length(vec2(dot(along_x, own_1), dot(along_y, own_1)));
            float _e116 = most;
            if ((share > _e116)) {
                most = share;
                best.cell = cell_1;
            }
            far = 4.0;
            if ((steep > 0.0001)) {
                far = (abs((share - 0.5)) / steep);
            }
            float _e129 = best.line;
            float _e136 = far;
            best.line = max(_e129, (1.0 - smoothstep((cells_3.size.w - pixel), (cells_3.size.w + pixel), _e136)));
        }
    }
    Found _e144 = best;
    return _e144;
}

float slope(float x, float h) {
    float t = clamp(((x + h) / (2.0 * h)), 0.0, 1.0);
    return (((6.0 * t) * (1.0 - t)) / (2.0 * h));
}

Found found_wide(Cells cells_4, highp sampler2D ids_2, vec2 at_4, float pixel_1) {
    float part_x[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float part_y[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float slope_x[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    float slope_y[5] = float[5](0.0, 0.0, 0.0, 0.0, 0.0);
    int i_1 = 0;
    vec4 near_1[25] = vec4[25](vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0));
)"
R"(    vec3 parts[25] = vec3[25](vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0), vec3(0.0));
    vec3 all_ = vec3(0.0);
    int y = 0;
    int x_1 = 0;
    Found best_1 = Found(vec4(0.0), 0.0);
    float most_1 = -1.0;
    int i_2 = 0;
    bool seen = false;
    int before = 0;
    vec3 own = vec3(0.0);
    int n = 0;
    float far_1 = 0.0;
    vec2 middle = floor(at_4);
    float h_1 = cells_4.size.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e88 = i_1;
            i_1 = (_e88 + 1);
        }
        loop_init_1 = false;
        int _e38 = i_1;
        if ((_e38 < 5)) {
        } else {
            break;
        }
        {
            int _e40 = i_1;
            vec2 from = ((middle + vec2(float((_e40 - 2)))) - at_4);
            int _e47 = i_1;
            part_x[_e47] = (smoothstep(-(h_1), h_1, (from.x + 1.0)) - smoothstep(-(h_1), h_1, from.x));
            int _e58 = i_1;
            part_y[_e58] = (smoothstep(-(h_1), h_1, (from.y + 1.0)) - smoothstep(-(h_1), h_1, from.y));
            int _e69 = i_1;
            float _e72 = slope(from.x, h_1);
            float _e76 = slope((from.x + 1.0), h_1);
            slope_x[_e69] = (_e72 - _e76);
            int _e78 = i_1;
            float _e81 = slope(from.y, h_1);
            float _e85 = slope((from.y + 1.0), h_1);
            slope_y[_e78] = (_e81 - _e85);
        }
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e255 = y;
            y = (_e255 + 1);
        }
        loop_init_2 = false;
        int _e200 = y;
        if ((_e200 < 5)) {
        } else {
            break;
        }
        {
            x_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e252 = x_1;
                    x_1 = (_e252 + 1);
                }
                loop_init_3 = false;
                int _e205 = x_1;
                if ((_e205 < 5)) {
                } else {
                    break;
                }
                {
                    int _e207 = y;
                    int _e210 = x_1;
                    int i_3 = ((_e207 * 5) + _e210);
                    int _e213 = x_1;
                    int _e217 = y;
                    vec4 _e223 = cell_at(cells_4, ids_2, (middle + vec2(float((_e213 - 2)), float((_e217 - 2)))));
                    near_1[i_3] = _e223;
                    int _e225 = x_1;
                    float _e227 = part_x[_e225];
                    int _e228 = y;
                    float _e230 = part_y[_e228];
                    int _e232 = x_1;
                    float _e234 = slope_x[_e232];
                    int _e235 = y;
                    float _e237 = part_y[_e235];
                    int _e239 = x_1;
                    float _e241 = part_x[_e239];
                    int _e242 = y;
                    float _e244 = slope_y[_e242];
                    parts[i_3] = vec3((_e227 * _e230), (_e234 * _e237), (_e241 * _e244));
                    vec3 _e247 = all_;
                    vec3 _e249 = parts[i_3];
                    all_ = (_e247 + _e249);
                }
            }
        }
    }
    float _e258 = all_.x;
    float inverse_ = (1.0 / max(_e258, 1e-5));
    ivec2 corner_3 = ivec2(ivec2((floor((at_4 - vec2(0.5))) - middle)));
    int first = ((((corner_3.y + 2) * 5) + corner_3.x) + 2);
    vec4 _e280 = near_1[12];
    best_1 = Found(_e280, 0.0);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e393 = i_2;
            i_2 = (_e393 + 1);
        }
        loop_init_4 = false;
        int _e289 = i_2;
        if ((_e289 < 4)) {
        } else {
            break;
        }
        {
            int _e291 = i_2;
            int _e295 = i_2;
            vec4 cell_2 = near_1[((first + (_e291 - 2 * (_e291 / 2))) + ((_e295 / 2) * 5))];
            seen = false;
            int before_end14_ = i_2;
            before = 0;
            bool loop_init_5 = true;
            while(true) {
                if (!loop_init_5) {
                    int _e327 = before;
                    before = (_e327 + 1);
                }
                loop_init_5 = false;
                int _e308 = before;
                if ((_e308 < before_end14_)) {
                } else {
                    break;
                }
                {
                    int _e310 = before;
                    int _e314 = before;
                    vec4 _e321 = near_1[((first + (_e310 - 2 * (_e310 / 2))) + ((_e314 / 2) * 5))];
                    float _e322 = same(_e321, cell_2);
                    if ((_e322 > 0.5)) {
                        seen = true;
                    }
                }
            }
            bool _e329 = seen;
            if (!(_e329)) {
                own = vec3(0.0);
                n = 0;
                bool loop_init_6 = true;
                while(true) {
                    if (!loop_init_6) {
                        int _e350 = n;
                        n = (_e350 + 1);
                    }
                    loop_init_6 = false;
                    int _e337 = n;
                    if ((_e337 < 25)) {
                    } else {
                        break;
                    }
                    {
                        vec3 _e339 = own;
                        int _e340 = n;
                        vec3 _e342 = parts[_e340];
                        int _e343 = n;
                        vec4 _e345 = near_1[_e343];
                        float _e346 = same(_e345, cell_2);
                        own = (_e339 + (_e342 * _e346));
                    }
                }
                float _e353 = own.x;
                float share_1 = (_e353 * inverse_);
                vec3 _e355 = own;
                vec3 _e357 = all_;
                float steep_1 = length(((_e355.yz - (share_1 * _e357.yz)) * inverse_));
                far_1 = ((share_1 > 0.5) ? 4.0 : 0.0);
                if ((steep_1 > 0.0001)) {
                    far_1 = (abs((share_1 - 0.5)) / steep_1);
                }
                float _e375 = most_1;
                if ((share_1 > _e375)) {
                    most_1 = share_1;
                    best_1.cell = cell_2;
                }
                float _e380 = best_1.line;
                float _e387 = far_1;
                best_1.line = max(_e380, (1.0 - smoothstep((cells_4.size.w - pixel_1), (cells_4.size.w + pixel_1), _e387)));
            }
        }
    }
    Found _e395 = best_1;
    return _e395;
}

vec3 meadow(Cells cells_5, vec3 c_2, vec2 world_1, float id, Grass grass_1) {
    vec3 green = vec3(0.0);
    if (((id >= (cells_5.teams.z - 0.5)) && (id <= (cells_5.teams.w + 0.5)))) {
        float _e24 = noise(cells_5, (world_1 / vec2(max((cells_5.grass.x * 1.6), 0.1))));
        return (c_2 * (0.96 + (0.08 * _e24)));
    }
    vec2 p_2 = grass_1.at;
    if ((cells_5.foam.w > 0.5)) {
        float ripple = ((sin((((p_2.x * ((cells_5.foam.w < 1.5) ? 8.0 : 12.0)) + (p_2.y * 3.0)) + (grass_1.broad * 6.0))) * 0.5) + 0.5);
        return clamp((c_2 * (((0.94 + (grass_1.broad * 0.09)) + (grass_1.small * 0.035)) + ((ripple - 0.5) * 0.035))), vec3(0.0), vec3(1.0));
    }
    float patches = smoothstep(0.35, 0.66, ((grass_1.broad * 0.72) + (grass_1.small * 0.28)));
    float spot = smoothstep((0.54 - grass_1.soft), (0.59 + grass_1.soft), grass_1.spot);
    float _e107 = noise(cells_5, ((grass_1.spots * 0.83) + vec2(63.4)));
    float pale = smoothstep((0.69 - grass_1.soft), (0.74 + grass_1.soft), _e107);
    green = mix(c_2, vec3(0.46, 0.61, 0.19), (patches * 0.62));
    vec3 _e117 = green;
    green = mix(_e117, vec3(0.68, 0.65, 0.33), (spot * 0.22));
    vec3 _e125 = green;
    green = mix(_e125, vec3(0.94, 0.87, 0.55), (pale * 0.26));
    vec3 dyed = mix((c_2 * (((1.08 - (patches * 0.22)) - (spot * 0.15)) + (pale * 0.12))), vec3(0.72, 0.88, 1.0), (pale * 0.06));
    bool nobody = ((id < (cells_5.teams.x - 0.5)) || (id > (cells_5.teams.y + 0.5)));
    vec3 _e162 = green;
    return clamp(((nobody ? _e162 : dyed) * (1.0 + (((grass_1.small - 0.5) * cells_5.grass.y) * 0.2))), vec3(0.0), vec3(1.0));
}

float to_coast(highp sampler2D coast, vec2 uv) {
    vec4 _e4 = textureLod(coast, vec2(uv), 0.0);
    return ((_e4.x - 0.5) * 64.0);
}

vec3 ground(Cells cells_6, highp sampler2D coast_1, vec2 uv_1, vec2 world_2, vec3 paint, float id_1, float pixel_2, Grass grass_2) {
    vec3 c_3 = vec3(0.0);
    bool land = (abs((id_1 - cells_6.coast.x)) > 0.5);
    c_3 = paint;
    if ((land && (cells_6.grass.z > 0.5))) {
        vec3 _e21 = c_3;
        vec3 _e22 = meadow(cells_6, _e21, world_2, id_1, grass_2);
        c_3 = _e22;
    }
    if ((cells_6.coast.y < 0.5)) {
        vec3 _e27 = c_3;
        return _e27;
    }
    float _e28 = to_coast(coast_1, uv_1);
    float far_2 = abs(_e28);
    float unit = max(1.0, (pixel_2 * 1.3));
    float soft = max(0.3, (pixel_2 * 0.65));
    if (land) {
        vec3 _e38 = c_3;
        return mix(_e38, cells_6.beach.xyz, ((1.0 - smoothstep(unit, (unit + soft), far_2)) * 0.8));
    }
    float _e59 = to_coast(coast_1, (uv_1 + (vec2(0.0, ((cells_6.coast.w * 3.8) * unit)) / cells_6.size.xy)));
    float foot = min(_e28, _e59);
    vec3 _e61 = c_3;
    c_3 = mix(_e61, cells_6.shallow.xyz, ((1.0 - smoothstep(unit, (8.0 * unit), foot)) * 0.65));
    vec3 _e72 = c_3;
    c_3 = (_e72 * (1.0 - ((1.0 - smoothstep(0.0, ((2.2 * unit) + soft), foot)) * 0.23)));
    vec3 side = mix(cells_6.earth_near.xyz, cells_6.earth_far.xyz, clamp((far_2 / max((far_2 - _e59), 0.1)), 0.0, 1.0));
    vec3 _e97 = c_3;
    c_3 = mix(_e97, side, (1.0 - smoothstep(-(soft), soft, _e59)));
    float wave = ((2.7 + (sin((((world_2.x * 0.17) + (world_2.y * 0.11)) + (cells_6.coast.z * 0.65))) * 0.35)) * unit);
    float foam = (1.0 - smoothstep((0.12 * unit), ((0.27 * unit) + (soft * 0.65)), abs((foot - wave))));
    float _e147 = noise(cells_6, ((world_2 / vec2(max((cells_6.grass.x * 0.16), 0.1))) + vec2((cells_6.coast.z * 0.025))));
    float broken = (0.6 + (0.4 * _e147));
    vec3 _e152 = c_3;
    return mix(_e152, cells_6.foam.xyz, ((foam * broken) * 0.94));
}

void main() {
    Corner corner_1 = Corner(gl_FragCoord, _vs2fs_location0);
    vec2 world = vec2(0.0);
    Grass grass = Grass(vec2(0.0), 0.0, 0.0, vec2(0.0), 0.0, 1.0);
    Found found = Found(vec4(0.0), 0.0);
    vec3 c = vec3(0.0);
    Cells cells_16_ = u0;
    vec2 at_5 = (corner_1.uv * cells_16_.size.xy);
    vec2 dx = dFdx(at_5);
    vec2 dy = dFdy(at_5);
    float pixel_3 = max(max(length(vec2(dx.x, dy.x)), length(vec2(dx.y, dy.y))), 0.0001);
    world = (cells_16_.bounds.xy + (corner_1.uv * cells_16_.bounds.zw));
    if ((cells_16_.grass.w > 0.0)) {
        float _e36 = world.y;
        world.y = (cells_16_.grass.w - _e36);
    }
    if ((cells_16_.grass.z > 0.5)) {
        vec2 world_17_ = world;
        vec2 p_18_ = (world_17_ / vec2(max(cells_16_.grass.x, 0.1)));
        float _e62 = noise(cells_16_, (p_18_ + vec2(17.2)));
        float _e69 = noise(cells_16_, ((p_18_ * 2.3) + vec2(7.1, 31.6)));
        vec2 spots_21_ = ((p_18_ * 3.6) + (vec2(_e69, _e62) * 0.65));
        float _e80 = noise(cells_16_, (spots_21_ + vec2(43.7, 9.2)));
        float _e81 = dFdx(_e80);
        float _e83 = dFdy(_e80);
        grass = Grass(p_18_, _e62, _e69, spots_21_, _e80, max(0.025, (abs(_e81) + abs(_e83))));
    }
    if ((cells_16_.style.y < 0.5)) {
        Found _e99 = found_near(cells_16_, tex0, at_5, pixel_3);
        found = _e99;
    } else {
        Found _e101 = found_wide(cells_16_, tex0, at_5, pixel_3);
        found = _e101;
    }
    vec4 _e103 = found.cell;
    float _e104 = id_of(_e103);
    vec4 _e106 = found.cell;
    c = _e106.xyz;
)"
R"(    if (((cells_16_.grass.z > 0.5) || (cells_16_.coast.y > 0.5))) {
        if ((cells_16_.style.z > 0.5)) {
            vec3 c_23_ = c;
            c = mix((c_23_ / vec3(12.92)), pow(((c_23_ + vec3(0.055)) / vec3(1.055)), vec3(2.4)), step(vec3(0.04045), c_23_));
        }
        vec2 _e142 = world;
        vec3 _e143 = c;
        Grass _e144 = grass;
        vec3 _e145 = ground(cells_16_, tex1, corner_1.uv, _e142, _e143, _e104, pixel_3, _e144);
        c = _e145;
        if ((cells_16_.style.z > 0.5)) {
            vec3 light_24_ = c;
            vec3 c_25_ = max(light_24_, vec3(0.0));
            c = mix((c_25_ * 12.92), ((1.055 * pow(c_25_, vec3(0.41666666))) - vec3(0.055)), step(vec3(0.0031308), c_25_));
        }
    }
    vec3 _e168 = c;
    float _e172 = found.line;
    c = mix(_e168, cells_16_.line.xyz, (_e172 * cells_16_.line.w));
    vec3 _e177 = c;
    vec4 _e189 = shown(vec4(_e177, ((abs((_e104 - cells_16_.style.w)) < 0.5) ? 0.0 : cells_16_.style.x)));
    _fs2p_location0 = _e189;
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Cells {
    float4x4 view_projection;
    float4 bounds;
    float4 size_;
    float4 line;
    float4 style;
    float4 around;
    float4 grass;
    float4 teams;
    float4 coast;
    float4 beach;
    float4 shallow;
    float4 earth_near;
    float4 earth_far;
    float4 foam;
};

struct Grass {
    float2 at;
    float broad;
    float small;
    float2 spots;
    float spot;
    float soft;
};

struct Found {
    float4 cell;
    float line;
};

inline __attribute__((always_inline)) bool outside(float2 uv) {
    return (min(uv.x, uv.y) < 0.0f) || (max(uv.x, uv.y) > 1.0f);
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    {
        return float4(from_srgb(c.xyz), c.w);
    }
}

struct cells_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(cells_vertex_in in_ [[stage_in]], constant Cells& cells [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{cells.view_projection * float4(at, 1.0f), (at.xz - cells.bounds.xy) / cells.bounds.zw};
}

inline __attribute__((always_inline)) float random(Cells cells, float2 p) {
    if (cells.style.y < 0.5f) {
        float3 q = fract(float3(p.x, p.y, p.x) * 0.1031f);
        q = q + dot(q, q.yzx + 33.33f);
        return fract((q.x + q.y) * q.z);
    }
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(Cells cells, float2 p) {
    float2 c = floor(p);
    float2 d = p - c;
    float2 f = d * d * (3.0f - 2.0f * d);
    return mix(mix(random(cells, c), random(cells, c + float2(1.0f, 0.0f)), f.x), mix(random(cells, c + float2(0.0f, 1.0f)), random(cells, c + 1.0f), f.x), f.y);
}

inline __attribute__((always_inline)) Grass grass_at(Cells cells, float2 world) {
    float2 p = world / max(cells.grass.x, 0.1f);
    float broad = noise(cells, p + 17.2f);
    float small = noise(cells, p * 2.3f + float2(7.1f, 31.6f));
    float2 spots = p * 3.6f + float2(small, broad) * 0.65f;
    float spot = noise(cells, spots + float2(43.7f, 9.2f));
    return Grass{p, broad, small, spots, spot, max(0.025f, abs(dfdx(spot)) + abs(dfdy(spot)))};
}

inline __attribute__((always_inline)) float4 cell_at(Cells cells, texture2d<float> ids, float2 at) {
    if (((min(at.x, at.y) < 0.0f) || (at.x >= cells.size_.x)) || (at.y >= cells.size_.y)) {
        return cells.around;
    }
    return ids.read(uint2(int2(int2(at))));
}

inline __attribute__((always_inline)) float id_of(float4 cell) {
    return floor(cell.w * 255.0f + 0.5f);
}

inline __attribute__((always_inline)) float same(float4 a, float4 b) {
    return select(0.0f, 1.0f, abs(id_of(a) - id_of(b)) < 0.5f);
}

inline __attribute__((always_inline)) Found found_near(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 corner = floor(at - 0.5f);
    float2 f = at - 0.5f - corner;
    float4 near[4];
    for (int i_1 = 0; i_1 < 4; i_1++) { near[i_1] = float4(0.0f); }
    near[0] = cell_at(cells, ids, corner);
    near[1] = cell_at(cells, ids, corner + float2(1.0f, 0.0f));
    near[2] = cell_at(cells, ids, corner + float2(0.0f, 1.0f));
    near[3] = cell_at(cells, ids, corner + float2(1.0f, 1.0f));
    float4 weights = float4((1.0f - f.x) * (1.0f - f.y), f.x * (1.0f - f.y), (1.0f - f.x) * f.y, f.x * f.y);
    float4 along_x = float4(f.y - 1.0f, 1.0f - f.y, -f.y, f.y);
    float4 along_y = float4(f.x - 1.0f, -f.x, 1.0f - f.x, f.x);
    Found best = Found{near[0], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float4 cell = near[i];
        float4 own = float4(same(near[0], cell), same(near[1], cell), same(near[2], cell), same(near[3], cell));
        float share = dot(weights, own);
        float steep = length(float2(dot(along_x, own), dot(along_y, own)));
        if (share > most) {
            most = share;
            best.cell = cell;
        }
        float far = 4.0f;
        if (steep > 0.0001f) {
            far = abs(share - 0.5f) / steep;
        }
        best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
    }
    return best;
}

inline __attribute__((always_inline)) float slope(float x, float h) {
    float t = clamp((x + h) / (2.0f * h), 0.0f, 1.0f);
    return 6.0f * t * (1.0f - t) / (2.0f * h);
}

inline __attribute__((always_inline)) Found found_wide(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 middle = floor(at);
    float h = cells.size_.z;
    float part_x[5];
    for (int i_3 = 0; i_3 < 5; i_3++) { part_x[i_3] = float(0.0f); }
    float part_y[5];
    for (int i_4 = 0; i_4 < 5; i_4++) { part_y[i_4] = float(0.0f); }
    float slope_x[5];
    for (int i_5 = 0; i_5 < 5; i_5++) { slope_x[i_5] = float(0.0f); }
    float slope_y[5];
    for (int i_6 = 0; i_6 < 5; i_6++) { slope_y[i_6] = float(0.0f); }
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float2 from = middle + float(i - 2) - at;
        part_x[i] = smoothstep(-h, h, from.x + 1.0f) - smoothstep(-h, h, from.x);
        part_y[i] = smoothstep(-h, h, from.y + 1.0f) - smoothstep(-h, h, from.y);
        slope_x[i] = slope(from.x, h) - slope(from.x + 1.0f, h);
        slope_y[i] = slope(from.y, h) - slope(from.y + 1.0f, h);
    }
    float4 near[25];
    for (int i_8 = 0; i_8 < 25; i_8++) { near[i_8] = float4(0.0f); }
    float3 parts[25];
    for (int i_9 = 0; i_9 < 25; i_9++) { parts[i_9] = float3(0.0f); }
    float3 all_ = float3(0.0f);
    for (int y = 0, y_end10 = 5; y < y_end10; y++) {
        for (int x = 0, x_end11 = 5; x < x_end11; x++) {
            int i = y * 5 + x;
            near[i] = cell_at(cells, ids, middle + float2(float(x - 2), float(y - 2)));
            parts[i] = float3(part_x[x] * part_y[y], slope_x[x] * part_y[y], part_x[x] * slope_y[y]);
            all_ = all_ + parts[i];
        }
    }
    float inverse = 1.0f / max(all_.x, 1e-5f);
    int2 corner = int2(int2(floor(at - 0.5f) - middle));
    int first = (corner.y + 2) * 5 + corner.x + 2;
    Found best = Found{near[12], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end12 = 4; i < i_end12; i++) {
        float4 cell = near[first + (i % 2) + i / 2 * 5];
        bool seen = false;
        for (int before = 0, before_end13 = i; before < before_end13; before++) {
            if (same(near[first + (before % 2) + before / 2 * 5], cell) > 0.5f) {
                seen = true;
            }
        }
        if (!seen) {
            float3 own = float3(0.0f);
            for (int n = 0, n_end14 = 25; n < n_end14; n++) {
                own = own + parts[n] * same(near[n], cell);
            }
            float share = own.x * inverse;
            float steep = length((own.yz - share * all_.yz) * inverse);
            float far = select(0.0f, 4.0f, share > 0.5f);
            if (steep > 0.0001f) {
                far = abs(share - 0.5f) / steep;
            }
            if (share > most) {
                most = share;
                best.cell = cell;
            }
            best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
        }
    }
    return best;
}

inline __attribute__((always_inline)) float3 to_light(float3 c) {
    return mix(c / 12.92f, powr((c + 0.055f) / 1.055f, float3(2.4f)), step(float3(0.04045f), c));
}

inline __attribute__((always_inline)) float3 meadow(Cells cells, float3 c, float2 world, float id, Grass grass) {
    if ((id >= cells.teams.z - 0.5f) && (id <= cells.teams.w + 0.5f)) {
        return c * (0.96f + 0.08f * noise(cells, world / max(cells.grass.x * 1.6f, 0.1f)));
    }
    float2 p = grass.at;
    if (cells.foam.w > 0.5f) {
        float ripple = sin(p.x * select(12.0f, 8.0f, cells.foam.w < 1.5f) + p.y * 3.0f + grass.broad * 6.0f) * 0.5f + 0.5f;
        return clamp(c * (0.94f + grass.broad * 0.09f + grass.small * 0.035f + (ripple - 0.5f) * 0.035f), float3(0.0f), float3(1.0f));
    }
    float patches = smoothstep(0.35f, 0.66f, grass.broad * 0.72f + grass.small * 0.28f);
    float spot = smoothstep(0.54f - grass.soft, 0.59f + grass.soft, grass.spot);
    float pale = smoothstep(0.69f - grass.soft, 0.74f + grass.soft, noise(cells, grass.spots * 0.83f + 63.4f));
    float3 green = mix(c, float3(0.46f, 0.61f, 0.19f), patches * 0.62f);
    green = mix(green, float3(0.68f, 0.65f, 0.33f), spot * 0.22f);
    green = mix(green, float3(0.94f, 0.87f, 0.55f), pale * 0.26f);
    float3 dyed = mix(c * (1.08f - patches * 0.22f - spot * 0.15f + pale * 0.12f), float3(0.72f, 0.88f, 1.0f), pale * 0.06f);
    bool nobody = (id < cells.teams.x - 0.5f) || (id > cells.teams.y + 0.5f);
    return clamp(select(dyed, green, nobody) * (1.0f + (grass.small - 0.5f) * cells.grass.y * 0.2f), float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float to_coast(texture2d<float> coast, sampler coast_sampler, float2 uv) {
    return (coast.sample(coast_sampler, uv, level(0.0f)).x - 0.5f) * 64.0f;
}

inline __attribute__((always_inline)) float3 ground(Cells cells, texture2d<float> coast, sampler coast_sampler, float2 uv, float2 world, float3 paint, float id, float pixel, Grass grass) {
    bool land = abs(id - cells.coast.x) > 0.5f;
    float3 c = paint;
    if (land && (cells.grass.z > 0.5f)) {
        c = meadow(cells, c, world, id, grass);
    }
    if (cells.coast.y < 0.5f) {
        return c;
    }
    float here = to_coast(coast, coast_sampler, uv);
    float far = abs(here);
    float unit = max(1.0f, pixel * 1.3f);
    float soft = max(0.3f, pixel * 0.65f);
    if (land) {
        return mix(c, cells.beach.xyz, (1.0f - smoothstep(unit, unit + soft, far)) * 0.8f);
    }
    float lower = to_coast(coast, coast_sampler, uv + float2(0.0f, cells.coast.w * 3.8f * unit) / cells.size_.xy);
    float foot = min(here, lower);
    c = mix(c, cells.shallow.xyz, (1.0f - smoothstep(unit, 8.0f * unit, foot)) * 0.65f);
    c = c * (1.0f - (1.0f - smoothstep(0.0f, 2.2f * unit + soft, foot)) * 0.23f);
    float3 side = mix(cells.earth_near.xyz, cells.earth_far.xyz, clamp(far / max(far - lower, 0.1f), 0.0f, 1.0f));
    c = mix(c, side, 1.0f - smoothstep(-soft, soft, lower));
    float wave = (2.7f + sin(world.x * 0.17f + world.y * 0.11f + cells.coast.z * 0.65f) * 0.35f) * unit;
    float foam = 1.0f - smoothstep(0.12f * unit, 0.27f * unit + soft * 0.65f, abs(foot - wave));
    float broken = 0.6f + 0.4f * noise(cells, world / max(cells.grass.x * 0.16f, 0.1f) + cells.coast.z * 0.025f);
    return mix(c, cells.foam.xyz, foam * broken * 0.94f);
}

inline __attribute__((always_inline)) float3 to_display(float3 light) {
    float3 c = max(light, float3(0.0f));
    return mix(c * 12.92f, 1.055f * powr(c, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), c));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Cells& cells [[buffer(1)]], texture2d<float> ids [[texture(0)]], texture2d<float> coast [[texture(1)]], sampler coast_sampler [[sampler(1)]]) {
    float2 at = corner.uv * cells.size_.xy;
    float2 dx = dfdx(at);
    float2 dy = dfdy(at);
    float pixel = max(max(length(float2(dx.x, dy.x)), length(float2(dx.y, dy.y))), 0.0001f);
    float2 world = cells.bounds.xy + corner.uv * cells.bounds.zw;
    if (cells.grass.w > 0.0f) {
        world.y = cells.grass.w - world.y;
    }
    Grass grass = Grass{float2(0.0f), 0.0f, 0.0f, float2(0.0f), 0.0f, 1.0f};
    if (cells.grass.z > 0.5f) {
        grass = grass_at(cells, world);
    }
    Found found = Found{float4(0.0f), 0.0f};
    if (cells.style.y < 0.5f) {
        found = found_near(cells, ids, at, pixel);
    } else {
)"
R"(        found = found_wide(cells, ids, at, pixel);
    }
    float id = id_of(found.cell);
    float3 c = found.cell.xyz;
    if ((cells.grass.z > 0.5f) || (cells.coast.y > 0.5f)) {
        if (cells.style.z > 0.5f) {
            c = to_light(c);
        }
        c = ground(cells, coast, coast_sampler, corner.uv, world, c, id, pixel, grass);
        if (cells.style.z > 0.5f) {
            c = to_display(c);
        }
    }
    c = mix(c, cells.line.xyz, found.line * cells.line.w);
    return shown(float4(c, select(cells.style.x, 0.0f, abs(id - cells.style.w) < 0.5f)));
}
#else
struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
};

struct Cells {
    float4x4 view_projection;
    float4 bounds;
    float4 size_;
    float4 line;
    float4 style;
    float4 around;
    float4 grass;
    float4 teams;
    float4 coast;
    float4 beach;
    float4 shallow;
    float4 earth_near;
    float4 earth_far;
    float4 foam;
};

struct Grass {
    float2 at;
    float broad;
    float small;
    float2 spots;
    float spot;
    float soft;
};

struct Found {
    float4 cell;
    float line;
};

inline __attribute__((always_inline)) bool outside(float2 uv) {
    return (min(uv.x, uv.y) < 0.0f) || (max(uv.x, uv.y) > 1.0f);
}

inline __attribute__((always_inline)) float4 shown(float4 c) {
    return c;
}

struct cells_vertex_in {
    float3 at [[attribute(0)]];
};

vertex Corner vs_main(cells_vertex_in in_ [[stage_in]], constant Cells& cells [[buffer(1)]]) {
    float3 at = in_.at;
    return Corner{cells.view_projection * float4(at, 1.0f), (at.xz - cells.bounds.xy) / cells.bounds.zw};
}

inline __attribute__((always_inline)) float random(Cells cells, float2 p) {
    if (cells.style.y < 0.5f) {
        float3 q = fract(float3(p.x, p.y, p.x) * 0.1031f);
        q = q + dot(q, q.yzx + 33.33f);
        return fract((q.x + q.y) * q.z);
    }
    return fract(sin(dot(p, float2(127.1f, 311.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(Cells cells, float2 p) {
    float2 c = floor(p);
    float2 d = p - c;
    float2 f = d * d * (3.0f - 2.0f * d);
    return mix(mix(random(cells, c), random(cells, c + float2(1.0f, 0.0f)), f.x), mix(random(cells, c + float2(0.0f, 1.0f)), random(cells, c + 1.0f), f.x), f.y);
}

inline __attribute__((always_inline)) Grass grass_at(Cells cells, float2 world) {
    float2 p = world / max(cells.grass.x, 0.1f);
    float broad = noise(cells, p + 17.2f);
    float small = noise(cells, p * 2.3f + float2(7.1f, 31.6f));
    float2 spots = p * 3.6f + float2(small, broad) * 0.65f;
    float spot = noise(cells, spots + float2(43.7f, 9.2f));
    return Grass{p, broad, small, spots, spot, max(0.025f, abs(dfdx(spot)) + abs(dfdy(spot)))};
}

inline __attribute__((always_inline)) float4 cell_at(Cells cells, texture2d<float> ids, float2 at) {
    if (((min(at.x, at.y) < 0.0f) || (at.x >= cells.size_.x)) || (at.y >= cells.size_.y)) {
        return cells.around;
    }
    return ids.read(uint2(int2(int2(at))));
}

inline __attribute__((always_inline)) float id_of(float4 cell) {
    return floor(cell.w * 255.0f + 0.5f);
}

inline __attribute__((always_inline)) float same(float4 a, float4 b) {
    return select(0.0f, 1.0f, abs(id_of(a) - id_of(b)) < 0.5f);
}

inline __attribute__((always_inline)) Found found_near(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 corner = floor(at - 0.5f);
    float2 f = at - 0.5f - corner;
    float4 near[4];
    for (int i_1 = 0; i_1 < 4; i_1++) { near[i_1] = float4(0.0f); }
    near[0] = cell_at(cells, ids, corner);
    near[1] = cell_at(cells, ids, corner + float2(1.0f, 0.0f));
    near[2] = cell_at(cells, ids, corner + float2(0.0f, 1.0f));
    near[3] = cell_at(cells, ids, corner + float2(1.0f, 1.0f));
    float4 weights = float4((1.0f - f.x) * (1.0f - f.y), f.x * (1.0f - f.y), (1.0f - f.x) * f.y, f.x * f.y);
    float4 along_x = float4(f.y - 1.0f, 1.0f - f.y, -f.y, f.y);
    float4 along_y = float4(f.x - 1.0f, -f.x, 1.0f - f.x, f.x);
    Found best = Found{near[0], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end2 = 4; i < i_end2; i++) {
        float4 cell = near[i];
        float4 own = float4(same(near[0], cell), same(near[1], cell), same(near[2], cell), same(near[3], cell));
        float share = dot(weights, own);
        float steep = length(float2(dot(along_x, own), dot(along_y, own)));
        if (share > most) {
            most = share;
            best.cell = cell;
        }
        float far = 4.0f;
        if (steep > 0.0001f) {
            far = abs(share - 0.5f) / steep;
        }
        best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
    }
    return best;
}

inline __attribute__((always_inline)) float slope(float x, float h) {
    float t = clamp((x + h) / (2.0f * h), 0.0f, 1.0f);
    return 6.0f * t * (1.0f - t) / (2.0f * h);
}

inline __attribute__((always_inline)) Found found_wide(Cells cells, texture2d<float> ids, float2 at, float pixel) {
    float2 middle = floor(at);
    float h = cells.size_.z;
    float part_x[5];
    for (int i_3 = 0; i_3 < 5; i_3++) { part_x[i_3] = float(0.0f); }
    float part_y[5];
    for (int i_4 = 0; i_4 < 5; i_4++) { part_y[i_4] = float(0.0f); }
    float slope_x[5];
    for (int i_5 = 0; i_5 < 5; i_5++) { slope_x[i_5] = float(0.0f); }
    float slope_y[5];
    for (int i_6 = 0; i_6 < 5; i_6++) { slope_y[i_6] = float(0.0f); }
    for (int i = 0, i_end7 = 5; i < i_end7; i++) {
        float2 from = middle + float(i - 2) - at;
        part_x[i] = smoothstep(-h, h, from.x + 1.0f) - smoothstep(-h, h, from.x);
        part_y[i] = smoothstep(-h, h, from.y + 1.0f) - smoothstep(-h, h, from.y);
        slope_x[i] = slope(from.x, h) - slope(from.x + 1.0f, h);
        slope_y[i] = slope(from.y, h) - slope(from.y + 1.0f, h);
    }
    float4 near[25];
    for (int i_8 = 0; i_8 < 25; i_8++) { near[i_8] = float4(0.0f); }
    float3 parts[25];
    for (int i_9 = 0; i_9 < 25; i_9++) { parts[i_9] = float3(0.0f); }
    float3 all_ = float3(0.0f);
    for (int y = 0, y_end10 = 5; y < y_end10; y++) {
        for (int x = 0, x_end11 = 5; x < x_end11; x++) {
            int i = y * 5 + x;
            near[i] = cell_at(cells, ids, middle + float2(float(x - 2), float(y - 2)));
            parts[i] = float3(part_x[x] * part_y[y], slope_x[x] * part_y[y], part_x[x] * slope_y[y]);
            all_ = all_ + parts[i];
        }
    }
    float inverse = 1.0f / max(all_.x, 1e-5f);
    int2 corner = int2(int2(floor(at - 0.5f) - middle));
    int first = (corner.y + 2) * 5 + corner.x + 2;
    Found best = Found{near[12], 0.0f};
    float most = -1.0f;
    for (int i = 0, i_end12 = 4; i < i_end12; i++) {
        float4 cell = near[first + (i % 2) + i / 2 * 5];
        bool seen = false;
        for (int before = 0, before_end13 = i; before < before_end13; before++) {
            if (same(near[first + (before % 2) + before / 2 * 5], cell) > 0.5f) {
                seen = true;
            }
        }
        if (!seen) {
            float3 own = float3(0.0f);
            for (int n = 0, n_end14 = 25; n < n_end14; n++) {
                own = own + parts[n] * same(near[n], cell);
            }
            float share = own.x * inverse;
            float steep = length((own.yz - share * all_.yz) * inverse);
            float far = select(0.0f, 4.0f, share > 0.5f);
            if (steep > 0.0001f) {
                far = abs(share - 0.5f) / steep;
            }
            if (share > most) {
                most = share;
                best.cell = cell;
            }
            best.line = max(best.line, 1.0f - smoothstep(cells.size_.w - pixel, cells.size_.w + pixel, far));
        }
    }
    return best;
}

inline __attribute__((always_inline)) float3 to_light(float3 c) {
    return mix(c / 12.92f, powr((c + 0.055f) / 1.055f, float3(2.4f)), step(float3(0.04045f), c));
}

inline __attribute__((always_inline)) float3 meadow(Cells cells, float3 c, float2 world, float id, Grass grass) {
    if ((id >= cells.teams.z - 0.5f) && (id <= cells.teams.w + 0.5f)) {
        return c * (0.96f + 0.08f * noise(cells, world / max(cells.grass.x * 1.6f, 0.1f)));
    }
    float2 p = grass.at;
    if (cells.foam.w > 0.5f) {
        float ripple = sin(p.x * select(12.0f, 8.0f, cells.foam.w < 1.5f) + p.y * 3.0f + grass.broad * 6.0f) * 0.5f + 0.5f;
        return clamp(c * (0.94f + grass.broad * 0.09f + grass.small * 0.035f + (ripple - 0.5f) * 0.035f), float3(0.0f), float3(1.0f));
    }
    float patches = smoothstep(0.35f, 0.66f, grass.broad * 0.72f + grass.small * 0.28f);
    float spot = smoothstep(0.54f - grass.soft, 0.59f + grass.soft, grass.spot);
    float pale = smoothstep(0.69f - grass.soft, 0.74f + grass.soft, noise(cells, grass.spots * 0.83f + 63.4f));
    float3 green = mix(c, float3(0.46f, 0.61f, 0.19f), patches * 0.62f);
    green = mix(green, float3(0.68f, 0.65f, 0.33f), spot * 0.22f);
    green = mix(green, float3(0.94f, 0.87f, 0.55f), pale * 0.26f);
    float3 dyed = mix(c * (1.08f - patches * 0.22f - spot * 0.15f + pale * 0.12f), float3(0.72f, 0.88f, 1.0f), pale * 0.06f);
    bool nobody = (id < cells.teams.x - 0.5f) || (id > cells.teams.y + 0.5f);
    return clamp(select(dyed, green, nobody) * (1.0f + (grass.small - 0.5f) * cells.grass.y * 0.2f), float3(0.0f), float3(1.0f));
}

inline __attribute__((always_inline)) float to_coast(texture2d<float> coast, sampler coast_sampler, float2 uv) {
    return (coast.sample(coast_sampler, uv, level(0.0f)).x - 0.5f) * 64.0f;
}

inline __attribute__((always_inline)) float3 ground(Cells cells, texture2d<float> coast, sampler coast_sampler, float2 uv, float2 world, float3 paint, float id, float pixel, Grass grass) {
    bool land = abs(id - cells.coast.x) > 0.5f;
    float3 c = paint;
    if (land && (cells.grass.z > 0.5f)) {
        c = meadow(cells, c, world, id, grass);
    }
    if (cells.coast.y < 0.5f) {
        return c;
    }
    float here = to_coast(coast, coast_sampler, uv);
    float far = abs(here);
    float unit = max(1.0f, pixel * 1.3f);
    float soft = max(0.3f, pixel * 0.65f);
    if (land) {
        return mix(c, cells.beach.xyz, (1.0f - smoothstep(unit, unit + soft, far)) * 0.8f);
    }
    float lower = to_coast(coast, coast_sampler, uv + float2(0.0f, cells.coast.w * 3.8f * unit) / cells.size_.xy);
    float foot = min(here, lower);
    c = mix(c, cells.shallow.xyz, (1.0f - smoothstep(unit, 8.0f * unit, foot)) * 0.65f);
    c = c * (1.0f - (1.0f - smoothstep(0.0f, 2.2f * unit + soft, foot)) * 0.23f);
    float3 side = mix(cells.earth_near.xyz, cells.earth_far.xyz, clamp(far / max(far - lower, 0.1f), 0.0f, 1.0f));
    c = mix(c, side, 1.0f - smoothstep(-soft, soft, lower));
    float wave = (2.7f + sin(world.x * 0.17f + world.y * 0.11f + cells.coast.z * 0.65f) * 0.35f) * unit;
    float foam = 1.0f - smoothstep(0.12f * unit, 0.27f * unit + soft * 0.65f, abs(foot - wave));
    float broken = 0.6f + 0.4f * noise(cells, world / max(cells.grass.x * 0.16f, 0.1f) + cells.coast.z * 0.025f);
    return mix(c, cells.foam.xyz, foam * broken * 0.94f);
}

inline __attribute__((always_inline)) float3 to_display(float3 light) {
    float3 c = max(light, float3(0.0f));
    return mix(c * 12.92f, 1.055f * powr(c, float3(1.0f / 2.4f)) - 0.055f, step(float3(0.0031308f), c));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Cells& cells [[buffer(1)]], texture2d<float> ids [[texture(0)]], texture2d<float> coast [[texture(1)]], sampler coast_sampler [[sampler(1)]]) {
    float2 at = corner.uv * cells.size_.xy;
    float2 dx = dfdx(at);
    float2 dy = dfdy(at);
    float pixel = max(max(length(float2(dx.x, dy.x)), length(float2(dx.y, dy.y))), 0.0001f);
    float2 world = cells.bounds.xy + corner.uv * cells.bounds.zw;
    if (cells.grass.w > 0.0f) {
        world.y = cells.grass.w - world.y;
    }
    Grass grass = Grass{float2(0.0f), 0.0f, 0.0f, float2(0.0f), 0.0f, 1.0f};
    if (cells.grass.z > 0.5f) {
)"
R"(        grass = grass_at(cells, world);
    }
    Found found = Found{float4(0.0f), 0.0f};
    if (cells.style.y < 0.5f) {
        found = found_near(cells, ids, at, pixel);
    } else {
        found = found_wide(cells, ids, at, pixel);
    }
    float id = id_of(found.cell);
    float3 c = found.cell.xyz;
    if ((cells.grass.z > 0.5f) || (cells.coast.y > 0.5f)) {
        if (cells.style.z > 0.5f) {
            c = to_light(c);
        }
        c = ground(cells, coast, coast_sampler, corner.uv, world, c, id, pixel, grass);
        if (cells.style.z > 0.5f) {
            c = to_display(c);
        }
    }
    c = mix(c, cells.line.xyz, found.line * cells.line.w);
    return shown(float4(c, select(cells.style.x, 0.0f, abs(id - cells.style.w) < 0.5f)));
}
#endif
)");

} // namespace cells

} // namespace nemi::render::game_paint
