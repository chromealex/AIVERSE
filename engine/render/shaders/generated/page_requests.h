// Made by tools/fledge/shaders.py from page_requests.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::page_requests {

namespace solid {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    vec4 _e30 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e30;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace solid

namespace fading {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    {
        vec2 pixel_6_ = ((corner.position.xy * request.pixel.xy) + request.pixel.zw);
        int x_7_ = int(floor(pixel_6_.x));
        int y_8_ = int(floor(pixel_6_.y));
        float share = ((float(((((((x_7_ ^ y_8_) & 1) * 8) + ((y_8_ & 1) * 4)) + ((x_7_ ^ y_8_) & 2)) + ((y_8_ >> 1u) & 1))) + 0.5) / 16.0);
        if (((request.cover.w > 0.5) ? (share < request.cover.z) : (share >= request.cover.z))) {
            {
                discard;
            }
        }
    }
    vec4 _e81 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e81;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    {
        float share = pattern(corner.position.xy * request.pixel.xy + request.pixel.zw);
        if (select(share >= request.cover.z, share < request.cover.z, request.cover.w > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace fading

namespace holes {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float alpha = 0.0;
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    {
        vec3 uv_3 = vec3(corner.alpha_uv, 1.0);
        vec4 texel = texture(tex0, vec2(vec2(dot(request.alpha0_.xyz, uv_3), dot(request.alpha1_.xyz, uv_3))));
        alpha = texel.w;
        float _e32 = alpha;
        if (((_e32 * request.cover.x) < request.cover.y)) {
            {
                discard;
            }
        }
    }
    vec4 _e55 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e55;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]], texture2d<float> base [[texture(0)]], sampler base_sampler [[sampler(0)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    {
        float3 uv = float3(corner.alpha_uv, 1.0f);
        float4 texel = base.sample(base_sampler, float2(dot(request.alpha0.xyz, uv), dot(request.alpha1.xyz, uv)));
        float alpha = texel.w;
        if (alpha * request.cover.x < request.cover.y) {
            {
                discard_fragment();
            }
        }
    }
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace holes

namespace holes_fading {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float alpha = 0.0;
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    {
        vec3 uv_3 = vec3(corner.alpha_uv, 1.0);
        vec4 texel = texture(tex0, vec2(vec2(dot(request.alpha0_.xyz, uv_3), dot(request.alpha1_.xyz, uv_3))));
        alpha = texel.w;
        float _e32 = alpha;
        if (((_e32 * request.cover.x) < request.cover.y)) {
            {
                discard;
            }
        }
    }
    {
        vec2 pixel_6_ = ((corner.position.xy * request.pixel.xy) + request.pixel.zw);
        int x_7_ = int(floor(pixel_6_.x));
        int y_8_ = int(floor(pixel_6_.y));
        float share = ((float(((((((x_7_ ^ y_8_) & 1) * 8) + ((y_8_ & 1) * 4)) + ((x_7_ ^ y_8_) & 2)) + ((y_8_ >> 1u) & 1))) + 0.5) / 16.0);
        if (((request.cover.w > 0.5) ? (share < request.cover.z) : (share >= request.cover.z))) {
            {
                discard;
            }
        }
    }
    vec4 _e106 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e106;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]], texture2d<float> base [[texture(0)]], sampler base_sampler [[sampler(0)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    {
        float3 uv = float3(corner.alpha_uv, 1.0f);
        float4 texel = base.sample(base_sampler, float2(dot(request.alpha0.xyz, uv), dot(request.alpha1.xyz, uv)));
        float alpha = texel.w;
        if (alpha * request.cover.x < request.cover.y) {
            {
                discard_fragment();
            }
        }
    }
    {
        float share = pattern(corner.position.xy * request.pixel.xy + request.pixel.zw);
        if (select(share >= request.cover.z, share < request.cover.z, request.cover.w > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace holes_fading

namespace red_holes {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float alpha = 0.0;
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    {
        vec3 uv_3 = vec3(corner.alpha_uv, 1.0);
        vec4 texel = texture(tex0, vec2(vec2(dot(request.alpha0_.xyz, uv_3), dot(request.alpha1_.xyz, uv_3))));
        alpha = texel.w;
        {
            alpha = texel.x;
        }
        float _e32 = alpha;
        if (((_e32 * request.cover.x) < request.cover.y)) {
            {
                discard;
            }
        }
    }
    vec4 _e55 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e55;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]], texture2d<float> base [[texture(0)]], sampler base_sampler [[sampler(0)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    {
        float3 uv = float3(corner.alpha_uv, 1.0f);
        float4 texel = base.sample(base_sampler, float2(dot(request.alpha0.xyz, uv), dot(request.alpha1.xyz, uv)));
        float alpha = texel.w;
        {
            alpha = texel.x;
        }
        if (alpha * request.cover.x < request.cover.y) {
            {
                discard_fragment();
            }
        }
    }
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace red_holes

namespace red_holes_fading {

inline constexpr const char* kVertex = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 2) in vec2 _p2vs_location2;
smooth out vec2 _vs2fs_location0;
smooth out vec2 _vs2fs_location1;

void main() {
    vec3 at = _p2vs_location0;
    vec2 uv = _p2vs_location2;
    Request request = u0;
    Corner _tmp_return = Corner((request.to_clip * vec4(at, 1.0)), ((uv * request.uv.xy) + request.uv.zw), uv);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.uv;
    _vs2fs_location1 = _tmp_return.alpha_uv;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Request {
    mat4x4 to_clip;
    vec4 tiles;
    vec4 texels;
    vec4 uv;
    vec4 alpha0_;
    vec4 alpha1_;
    vec4 cover;
    vec4 pixel;
    vec4 modes;
};
struct Corner {
    vec4 position;
    vec2 uv;
    vec2 alpha_uv;
};
layout(std140) uniform U0 { Request u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
smooth in vec2 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

bool is_number(float x) {
    return (abs(x) <= 3.4e38);
}

int level_of(vec2 uv_1, vec2 x_step, vec2 y_step, vec2 texels, int levels, float bias) {
    bool local = false;
    bool local_1 = false;
    bool local_2 = false;
    bool local_3 = false;
    bool _e7 = is_number(uv_1.x);
    if (!(!(_e7))) {
        bool _e13 = is_number(uv_1.y);
        local = !(_e13);
    } else {
        local = true;
    }
    bool _e16 = local;
    if (!(_e16)) {
        bool _e21 = is_number(texels.x);
        local_1 = !(_e21);
    } else {
        local_1 = true;
    }
    bool _e24 = local_1;
    if (!(_e24)) {
        bool _e29 = is_number(texels.y);
        local_2 = !(_e29);
    } else {
        local_2 = true;
    }
    bool _e32 = local_2;
    if (!(_e32)) {
        bool _e36 = is_number(bias);
        local_3 = !(_e36);
    } else {
        local_3 = true;
    }
    bool _e39 = local_3;
    if (_e39) {
        return -1;
    }
    if (((((texels.x <= 0.0) || (texels.y <= 0.0)) || (levels < 1)) || (levels > 30))) {
        return -1;
    }
    vec2 a = (x_step * texels);
    vec2 b = (y_step * texels);
    float area = max(dot(a, a), dot(b, b));
    bool _e60 = is_number(area);
    if (!(_e60)) {
        return -1;
    }
    return int(floor(clamp(((0.5 * log2(max(area, 1.0))) + bias), 0.0, float((levels - 1)))));
}

float wrapped(float x_1, int mode) {
    if ((mode == 1)) {
        return fract(x_1);
    }
    if ((mode == 2)) {
        return (1.0 - abs(((fract((x_1 * 0.5)) * 2.0) - 1.0)));
    }
    return x_1;
}

float byte(uint bits, uint i) {
    return (float(int(((bits >> uint((i * 8u))) & 255u))) / 255.0);
}

vec4 page(vec2 uv_2, int level, int layer, ivec2 tiles, ivec2 modes) {
    bool local_4 = false;
    vec4 none = vec4(0.0);
    bool _e8 = is_number(uv_2.x);
    if (!(!(_e8))) {
        bool _e14 = is_number(uv_2.y);
        local_4 = !(_e14);
    } else {
        local_4 = true;
    }
    bool _e17 = local_4;
    if (_e17) {
        return none;
    }
    if (((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2))) {
        return none;
    }
    if (((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048))) {
        return none;
    }
    if (((((level < 0) || (level >= 31)) || (layer < 0)) || (layer >= 16))) {
        return none;
    }
    float _e61 = wrapped(uv_2.x, modes.x);
    float _e64 = wrapped(uv_2.y, modes.y);
    vec2 at_1 = clamp(vec2(_e61, _e64), vec2(0.0), vec2(1.0));
    int size = (1 << uint(level));
    int across = (((tiles.x + size) - 1) / size);
    int down = (((tiles.y + size) - 1) / size);
    int x_1_ = min(int(floor((at_1.x * float(across)))), (across - 1));
    int y_2_ = min(int(floor((at_1.y * float(down)))), (down - 1));
    uint bits_5_ = ((((2147483648u | uint(x_1_)) | (uint(y_2_) << 11u)) | (uint(level) << 22u)) | (uint(layer) << 27u));
    float _e116 = byte(bits_5_, 0u);
    float _e118 = byte(bits_5_, 1u);
    float _e120 = byte(bits_5_, 2u);
    float _e122 = byte(bits_5_, 3u);
    return vec4(_e116, _e118, _e120, _e122);
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    float alpha = 0.0;
    Request request = u0;
    vec2 _e5 = dFdx(corner.uv);
    vec2 _e7 = dFdy(corner.uv);
    int _e15 = level_of(corner.uv, _e5, _e7, request.texels.xy, int(request.texels.z), request.texels.w);
    {
        vec3 uv_3 = vec3(corner.alpha_uv, 1.0);
        vec4 texel = texture(tex0, vec2(vec2(dot(request.alpha0_.xyz, uv_3), dot(request.alpha1_.xyz, uv_3))));
        alpha = texel.w;
        {
            alpha = texel.x;
        }
        float _e32 = alpha;
        if (((_e32 * request.cover.x) < request.cover.y)) {
            {
                discard;
            }
        }
    }
    {
        vec2 pixel_6_ = ((corner.position.xy * request.pixel.xy) + request.pixel.zw);
        int x_7_ = int(floor(pixel_6_.x));
        int y_8_ = int(floor(pixel_6_.y));
        float share = ((float(((((((x_7_ ^ y_8_) & 1) * 8) + ((y_8_ & 1) * 4)) + ((x_7_ ^ y_8_) & 2)) + ((y_8_ >> 1u) & 1))) + 0.5) / 16.0);
        if (((request.cover.w > 0.5) ? (share < request.cover.z) : (share >= request.cover.z))) {
            {
                discard;
            }
        }
    }
    vec4 _e106 = page(corner.uv, _e15, int(request.tiles.z), ivec2(ivec2(request.tiles.xy)), ivec2(ivec2(request.modes.xy)));
    _fs2p_location0 = _e106;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Request {
    float4x4 to_clip;
    float4 tiles;
    float4 texels;
    float4 uv;
    float4 alpha0;
    float4 alpha1;
    float4 cover;
    float4 pixel;
    float4 modes;
};

struct Corner {
    float4 position [[position]];
    float2 uv [[user(locn0)]];
    float2 alpha_uv [[user(locn1)]];
};

struct request_vertex_in {
    float3 at [[attribute(0)]];
    float2 uv [[attribute(2)]];
};

vertex Corner vs_main(request_vertex_in in_ [[stage_in]], constant Request& request [[buffer(1)]]) {
    float3 at = in_.at;
    float2 uv = in_.uv;
    return Corner{request.to_clip * float4(at, 1.0f), uv * request.uv.xy + request.uv.zw, uv};
}

inline __attribute__((always_inline)) bool is_number(float x) {
    return abs(x) <= 3.4e38f;
}

inline __attribute__((always_inline)) int level_of(float2 uv, float2 x_step, float2 y_step, float2 texels, int levels, float bias_) {
    if (((((!is_number(uv.x)) || (!is_number(uv.y))) || (!is_number(texels.x))) || (!is_number(texels.y))) || (!is_number(bias_))) {
        return -1;
    }
    if ((((texels.x <= 0.0f) || (texels.y <= 0.0f)) || (levels < 1)) || (levels > 30)) {
        return -1;
    }
    float2 a = x_step * texels;
    float2 b = y_step * texels;
    float area = max(dot(a, a), dot(b, b));
    if (!is_number(area)) {
        return -1;
    }
    return int(floor(clamp(0.5f * log2(max(area, 1.0f)) + bias_, 0.0f, float(levels - 1))));
}

inline __attribute__((always_inline)) float pattern(float2 pixel) {
    int x = int(floor(pixel.x));
    int y = int(floor(pixel.y));
    return (float(((x ^ y) & 1) * 8 + (y & 1) * 4 + ((x ^ y) & 2) + ((y >> 1) & 1)) + 0.5f) / 16.0f;
}

inline __attribute__((always_inline)) float wrapped(float x, int mode) {
    if (mode == 1) {
        return fract(x);
    }
    if (mode == 2) {
        return 1.0f - abs(fract(x * 0.5f) * 2.0f - 1.0f);
    }
    return x;
}

inline __attribute__((always_inline)) float byte(uint bits, uint i) {
    return float(int((bits >> (i * uint(8))) & uint(255))) / 255.0f;
}

inline __attribute__((always_inline)) float4 encoded(int x, int y, int level_, int layer) {
    uint bits = (((uint(2147483648u) | uint(x)) | (uint(y) << uint(11))) | (uint(level_) << uint(22))) | (uint(layer) << uint(27));
    return float4(byte(bits, uint(0)), byte(bits, uint(1)), byte(bits, uint(2)), byte(bits, uint(3)));
}

inline __attribute__((always_inline)) float4 page(float2 uv, int level_, int layer, int2 tiles, int2 modes) {
    float4 none = float4(0.0f);
    if ((!is_number(uv.x)) || (!is_number(uv.y))) {
        return none;
    }
    if ((((modes.x < 0) || (modes.x > 2)) || (modes.y < 0)) || (modes.y > 2)) {
        return none;
    }
    if ((((tiles.x <= 0) || (tiles.y <= 0)) || (tiles.x > 2048)) || (tiles.y > 2048)) {
        return none;
    }
    if ((((level_ < 0) || (level_ >= 31)) || (layer < 0)) || (layer >= 16)) {
        return none;
    }
    float2 at = clamp(float2(wrapped(uv.x, modes.x), wrapped(uv.y, modes.y)), float2(0.0f), float2(1.0f));
    int size_ = 1 << level_;
    int across = (tiles.x + size_ - 1) / size_;
    int down = (tiles.y + size_ - 1) / size_;
    return encoded(min(int(floor(at.x * float(across))), across - 1), min(int(floor(at.y * float(down))), down - 1), level_, layer);
}

fragment float4 fs_main(Corner corner [[stage_in]], constant Request& request [[buffer(1)]], texture2d<float> base [[texture(0)]], sampler base_sampler [[sampler(0)]]) {
    int level_ = level_of(corner.uv, dfdx(corner.uv), dfdy(corner.uv), request.texels.xy, int(request.texels.z), request.texels.w);
    {
        float3 uv = float3(corner.alpha_uv, 1.0f);
        float4 texel = base.sample(base_sampler, float2(dot(request.alpha0.xyz, uv), dot(request.alpha1.xyz, uv)));
        float alpha = texel.w;
        {
            alpha = texel.x;
        }
        if (alpha * request.cover.x < request.cover.y) {
            {
                discard_fragment();
            }
        }
    }
    {
        float share = pattern(corner.position.xy * request.pixel.xy + request.pixel.zw);
        if (select(share >= request.cover.z, share < request.cover.z, request.cover.w > 0.5f)) {
            {
                discard_fragment();
            }
        }
    }
    return page(corner.uv, level_, int(request.tiles.z), int2(int2(request.tiles.xy)), int2(int2(request.modes.xy)));
}
)");

} // namespace red_holes_fading

} // namespace nemi::render::page_requests
