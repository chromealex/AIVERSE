// Made by tools/fledge/shaders.py from liqua_draw.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::liqua_draw {

namespace mesh {

inline constexpr const char* kVertex = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct MeshCorner {
    vec4 position;
    float depth;
};
layout(std140) uniform U0 { Fluid u0; };

layout(location = 0) in vec3 _p2vs_location0;
smooth out float _vs2fs_location0;

void main() {
    vec3 position = _p2vs_location0;
    mat4x4 _e3 = u0.view;
    vec4 p_4 = (_e3 * vec4(position, 1.0));
    mat4x4 _e9 = u0.projection;
    float _e16 = u0.origin.x;
    MeshCorner _tmp_return = MeshCorner((_e9 * p_4), (-(p_4.z) - _e16));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct MeshCorner {
    vec4 position;
    float depth;
};
smooth in float _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    MeshCorner corner = MeshCorner(gl_FragCoord, _vs2fs_location0);
    _fs2p_location0 = vec4(corner.depth, 20.0, 0.0, 1.0);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Fluid {
    float4x4 view;
    float4x4 projection;
    float4 config;
    float4 camera;
    float4 light;
    float4 step_;
    float4 origin;
    float4 materials[16];
    float4 boxes[16];
};

struct MeshCorner {
    float4 position [[position]];
    float depth [[user(locn0)]];
};

struct mesh_vertex_in {
    float3 position [[attribute(0)]];
};

vertex MeshCorner vs_main(mesh_vertex_in in_ [[stage_in]], constant Fluid& fluid [[buffer(1)]]) {
    float3 position = in_.position;
    float4 p = fluid.view * float4(position, 1.0f);
    return MeshCorner{fluid.projection * p, (-p.z) - fluid.origin.x};
}

fragment float4 fs_main(MeshCorner corner [[stage_in]]) {
    return float4(corner.depth, 20.0f, 0.0f, 1.0f);
}

inline __attribute__((always_inline)) float3 turned_back(float4x4 view, float3 v) {
    return float3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

inline __attribute__((always_inline)) float3 inverse_of(float3 v) {
    return sign(v + float3(1e-12f)) / (abs(v) + float3(1e-9f));
}

inline __attribute__((always_inline)) float3 through_box(float3 before, float3 low, float3 high, float3 eye, float3 inverse, float back) {
    float3 a = (low - eye) * inverse;
    float3 b = (high - eye) * inverse;
    float3 near = min(a, b);
    float3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0f);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return select(before, float3(enter, leave, 1.0f), (enter <= leave) && (enter < before.x));
}

inline __attribute__((always_inline)) float clip_depth(float4 position, float zero_to_one) {
    float z = position.z / position.w;
    return select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
}

inline __attribute__((always_inline)) float belongs(float4 s, float4 nearest, float limit) {
    return select(0.0f, 1.0f, (s.x > 0.0f) && (abs(s.x - nearest.x) < limit));
}

inline __attribute__((always_inline)) float4 surface_at(texture2d<float> surface, float2 q, float limit) {
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float2 t = q - float2(0.5f);
    int2 b = int2(int2(floor(t)));
    float2 f = t - float2(float2(b));
    float4 s00 = surface.read(uint2(clamp(b, int2(0), last)));
    float4 s10 = surface.read(uint2(clamp(b + int2(1, 0), int2(0), last)));
    float4 s01 = surface.read(uint2(clamp(b + int2(0, 1), int2(0), last)));
    float4 s11 = surface.read(uint2(clamp(b + int2(1, 1), int2(0), last)));
    float4 nearest = select(select(s11, s10, f.y < 0.5f), select(s01, s00, f.y < 0.5f), f.x < 0.5f);
    float cover = mix(mix(s00.w, s10.w, f.x), mix(s01.w, s11.w, f.x), f.y);
    if ((nearest.x <= 0.0f) || (cover < 0.5f)) {
        return float4(0.0f);
    }
    float w00 = (1.0f - f.x) * (1.0f - f.y) * belongs(s00, nearest, limit);
    float w10 = f.x * (1.0f - f.y) * belongs(s10, nearest, limit);
    float w01 = (1.0f - f.x) * f.y * belongs(s01, nearest, limit);
    float w11 = f.x * f.y * belongs(s11, nearest, limit);
    float4 v = (s00 * w00 + s10 * w10 + s01 * w01 + s11 * w11) / max(w00 + w10 + w01 + w11, 1e-6f);
    return float4(v.xy, nearest.z, cover);
}

inline __attribute__((always_inline)) float3 seen_at(float2 ndc, float depth, float4 fluid_camera, float origin) {
    float d = depth + origin;
    return float3(ndc.x * fluid_camera.x * d, ndc.y * fluid_camera.y * d, -d);
}

inline __attribute__((always_inline)) float3 random(float3 at) {
    float3 p = fract(at * float3(0.1031f, 0.103f, 0.0973f));
    p = p + dot(p, p.yxz + 33.33f);
    return fract((p.xxy + p.yxx) * p.zyx);
}

inline __attribute__((always_inline)) float cells(float3 p) {
    float3 i = floor(p);
    float3 f = fract(p);
    float first = float(8.0f);
    float second = float(8.0f);
    for (int k = 0, k_end5 = 27; k < k_end5; k++) {
        float3 g = float3(float((k % 3) - 1), float(((k / 3) % 3) - 1), float(k / 9 - 1));
        float3 r = g + random(i + g) - f;
        float d = dot(r, r);
        if (d < first) {
            second = first;
            first = d;
        } else if (d < second) {
            second = d;
        }
    }
    return sqrt(second) - sqrt(first);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 u = fract(p);
    float3 f = u * u * (3.0f - 2.0f * u);
    float a = random(i).x;
    float b = random(i + float3(1.0f, 0.0f, 0.0f)).x;
    float c = random(i + float3(0.0f, 1.0f, 0.0f)).x;
    float d = random(i + float3(1.0f, 1.0f, 0.0f)).x;
    float e = random(i + float3(0.0f, 0.0f, 1.0f)).x;
    float g = random(i + float3(1.0f, 0.0f, 1.0f)).x;
    float h = random(i + float3(0.0f, 1.0f, 1.0f)).x;
    float k = random(i + float3(1.0f, 1.0f, 1.0f)).x;
    return mix(mix(mix(a, b, f.x), mix(c, d, f.x), f.y), mix(mix(e, g, f.x), mix(h, k, f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float clouds(float3 p) {
    return noise(p) * 0.55f + noise(p * 2.03f + 3.1f) * 0.3f + noise(p * 4.1f + 7.7f) * 0.15f;
}

inline __attribute__((always_inline)) float3 lava(float t) {
    return mix(mix(float3(0.45f, 0.03f, 0.0f), float3(1.0f, 0.3f, 0.03f), smoothstep(0.0f, 0.55f, t)), float3(1.0f, 0.75f, 0.32f), smoothstep(0.55f, 1.0f, t));
}
)");

} // namespace mesh

namespace depth {

inline constexpr const char* kVertex = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct SplatCorner {
    vec4 position;
    vec2 offset;
    vec3 center;
    vec2 heat;
};
layout(std140) uniform U0 { Fluid u0; };

uniform highp sampler2D tex0;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec2 _vs2fs_location2;

void main() {
    vec2 corner_1 = _p2vs_location0;
    uint splat_in = uint(gl_InstanceID);
    int splat = int(splat_in);
    float _e6 = u0.config.w;
    int row = int(_e6);
    vec4 p_4 = texelFetch(tex0, ivec2((splat - row * (splat / row)), (splat / row)), 0);
    float material = floor((p_4.w / 8192.0));
    mat4x4 _e20 = u0.view;
    vec3 center = (_e20 * vec4(p_4.xyz, 1.0)).xyz;
    mat4x4 _e28 = u0.projection;
    float _e32 = u0.config.x;
    vec4 position_2 = (_e28 * vec4((center + vec3((corner_1 * _e32), 0.0)), 1.0));
    SplatCorner _tmp_return = SplatCorner(position_2, corner_1, center, vec2(((p_4.w - (material * 8192.0)) - 1000.0), material));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.offset;
    _vs2fs_location1 = _tmp_return.center;
    _vs2fs_location2 = _tmp_return.heat;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct SplatCorner {
    vec4 position;
    vec2 offset;
    vec3 center;
    vec2 heat;
};
struct Surface {
    vec4 colour;
    float depth;
};
layout(std140) uniform U0 { Fluid u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec2 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

vec3 turned_back(mat4x4 view, vec3 v) {
    return vec3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

vec3 inverse_of(vec3 v_1) {
    return (sign((v_1 + vec3(1e-12))) / (abs(v_1) + vec3(1e-9)));
}

vec3 through_box(vec3 before, vec3 low, vec3 high, vec3 eye, vec3 inverse_, float back) {
    vec3 a = ((low - eye) * inverse_);
    vec3 b = ((high - eye) * inverse_);
    vec3 near = min(a, b);
    vec3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return (((enter <= leave) && (enter < before.x)) ? vec3(enter, leave, 1.0) : before);
}

float clip_depth(vec4 position_1, float zero_to_one) {
    float z = (position_1.z / position_1.w);
    return ((zero_to_one > 0.5) ? z : ((z * 0.5) + 0.5));
}

void main() {
    SplatCorner corner_2 = SplatCorner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec3 part = vec3(0.0);
    int i = 0;
    float square = dot(corner_2.offset, corner_2.offset);
    if ((square > 1.0)) {
        if (true) {
            discard;
            Surface _tmp_return = Surface(vec4(0.0), 0.0);
            _fs2p_location0 = _tmp_return.colour;
            gl_FragDepth = _tmp_return.depth;
            return;
        }
    }
    float _e19 = u0.config.x;
    float half_ = (sqrt(max((1.0 - square), 0.0)) * _e19);
    float _e26 = u0.config.x;
    vec3 front = (corner_2.center + vec3((corner_2.offset * _e26), half_));
    float back_1 = ((corner_2.center.z - half_) / front.z);
    part = vec3(1.0, back_1, 1.0);
    float _e42 = u0.origin.z;
    int boxes = int((_e42 + 0.5));
    if ((boxes > 0)) {
        part = vec3(1e30, 0.0, 0.0);
        mat4x4 _e54 = u0.view;
        vec4 _e58 = u0.view[3];
        vec3 _e60 = turned_back(_e54, _e58.xyz);
        vec3 eye_1 = -(_e60);
        mat4x4 _e64 = u0.view;
        vec3 _e65 = turned_back(_e64, front);
        vec3 _e66 = inverse_of(_e65);
        int i_end1_ = min(boxes, 8);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e94 = i;
                i = (_e94 + 1);
            }
            loop_init_1 = false;
            int _e71 = i;
            if ((_e71 < i_end1_)) {
            } else {
                break;
            }
            {
                vec3 _e73 = part;
                int _e76 = i;
                vec4 _e80 = u0.boxes[(_e76 * 2)];
                int _e84 = i;
                vec4 _e90 = u0.boxes[((_e84 * 2) + 1)];
                vec3 _e92 = through_box(_e73, _e80.xyz, _e90.xyz, eye_1, _e66, back_1);
                part = _e92;
            }
        }
    }
    float _e97 = part.z;
    if ((_e97 == 0.0)) {
        if (true) {
            discard;
            Surface _tmp_return = Surface(vec4(0.0), 0.0);
            _fs2p_location0 = _tmp_return.colour;
            gl_FragDepth = _tmp_return.depth;
            return;
        }
    }
    float _e106 = part.x;
    vec3 place = (front * _e106);
    mat4x4 _e110 = u0.projection;
    float _e117 = u0.config.y;
    float _e118 = clip_depth((_e110 * vec4(place, 1.0)), _e117);
    float _e124 = u0.origin.x;
    Surface _tmp_return = Surface(vec4((-(place.z) - _e124), corner_2.heat, 1.0), _e118);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Fluid {
    float4x4 view;
    float4x4 projection;
    float4 config;
    float4 camera;
    float4 light;
    float4 step_;
    float4 origin;
    float4 materials[16];
    float4 boxes[16];
};

struct SplatCorner {
    float4 position [[position]];
    float2 offset [[user(locn0)]];
    float3 center [[user(locn1)]];
    float2 heat [[user(locn2)]];
};

struct Surface {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

struct splat_vertex_in {
    float2 corner [[attribute(0)]];
};

vertex SplatCorner vs_main(splat_vertex_in in_ [[stage_in]], uint splat_in [[instance_id]], constant Fluid& fluid [[buffer(1)]], texture2d<float> splats [[texture(0)]]) {
    float2 corner = in_.corner;
    int splat = int(splat_in);
    int row = int(fluid.config.w);
    float4 p = splats.read(uint2(int2(splat % row, splat / row)));
    float material = floor(p.w / 8192.0f);
    float3 center = (fluid.view * float4(p.xyz, 1.0f)).xyz;
    float4 position = fluid.projection * float4(center + float3(corner * fluid.config.x, 0.0f), 1.0f);
    return SplatCorner{position, corner, center, float2(p.w - material * 8192.0f - 1000.0f, material)};
}

inline __attribute__((always_inline)) float3 turned_back(float4x4 view, float3 v) {
    return float3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

inline __attribute__((always_inline)) float3 inverse_of(float3 v) {
    return sign(v + float3(1e-12f)) / (abs(v) + float3(1e-9f));
}

inline __attribute__((always_inline)) float3 through_box(float3 before, float3 low, float3 high, float3 eye, float3 inverse, float back) {
    float3 a = (low - eye) * inverse;
    float3 b = (high - eye) * inverse;
    float3 near = min(a, b);
    float3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0f);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return select(before, float3(enter, leave, 1.0f), (enter <= leave) && (enter < before.x));
}

inline __attribute__((always_inline)) float clip_depth(float4 position, float zero_to_one) {
    float z = position.z / position.w;
    return select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
}

fragment Surface fs_main(SplatCorner corner [[stage_in]], constant Fluid& fluid [[buffer(1)]]) {
    float square = dot(corner.offset, corner.offset);
    if (square > 1.0f) {
        if (true) {
            discard_fragment();
            return Surface{float4(0.0f), 0.0f};
        }
    }
    float half_ = sqrt(max(1.0f - square, 0.0f)) * fluid.config.x;
    float3 front = corner.center + float3(corner.offset * fluid.config.x, half_);
    float back = (corner.center.z - half_) / front.z;
    float3 part = float3(1.0f, back, 1.0f);
    int boxes = int(fluid.origin.z + 0.5f);
    if (boxes > 0) {
        part = float3(1e30f, 0.0f, 0.0f);
        float3 eye = -turned_back(fluid.view, fluid.view[3].xyz);
        float3 inverse = inverse_of(turned_back(fluid.view, front));
        for (int i = 0, i_end1 = min(boxes, 8); i < i_end1; i++) {
            part = through_box(part, fluid.boxes[i * 2].xyz, fluid.boxes[i * 2 + 1].xyz, eye, inverse, back);
        }
    }
    if (part.z == 0.0f) {
        if (true) {
            discard_fragment();
            return Surface{float4(0.0f), 0.0f};
        }
    }
    float3 place = front * part.x;
    float depth = clip_depth(fluid.projection * float4(place, 1.0f), fluid.config.y);
    return Surface{float4((-place.z) - fluid.origin.x, corner.heat, 1.0f), depth};
}

inline __attribute__((always_inline)) float belongs(float4 s, float4 nearest, float limit) {
    return select(0.0f, 1.0f, (s.x > 0.0f) && (abs(s.x - nearest.x) < limit));
}

inline __attribute__((always_inline)) float4 surface_at(texture2d<float> surface, float2 q, float limit) {
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float2 t = q - float2(0.5f);
    int2 b = int2(int2(floor(t)));
    float2 f = t - float2(float2(b));
    float4 s00 = surface.read(uint2(clamp(b, int2(0), last)));
    float4 s10 = surface.read(uint2(clamp(b + int2(1, 0), int2(0), last)));
    float4 s01 = surface.read(uint2(clamp(b + int2(0, 1), int2(0), last)));
    float4 s11 = surface.read(uint2(clamp(b + int2(1, 1), int2(0), last)));
    float4 nearest = select(select(s11, s10, f.y < 0.5f), select(s01, s00, f.y < 0.5f), f.x < 0.5f);
    float cover = mix(mix(s00.w, s10.w, f.x), mix(s01.w, s11.w, f.x), f.y);
    if ((nearest.x <= 0.0f) || (cover < 0.5f)) {
        return float4(0.0f);
    }
    float w00 = (1.0f - f.x) * (1.0f - f.y) * belongs(s00, nearest, limit);
    float w10 = f.x * (1.0f - f.y) * belongs(s10, nearest, limit);
    float w01 = (1.0f - f.x) * f.y * belongs(s01, nearest, limit);
    float w11 = f.x * f.y * belongs(s11, nearest, limit);
    float4 v = (s00 * w00 + s10 * w10 + s01 * w01 + s11 * w11) / max(w00 + w10 + w01 + w11, 1e-6f);
    return float4(v.xy, nearest.z, cover);
}

inline __attribute__((always_inline)) float3 seen_at(float2 ndc, float depth, float4 fluid_camera, float origin) {
    float d = depth + origin;
    return float3(ndc.x * fluid_camera.x * d, ndc.y * fluid_camera.y * d, -d);
}

inline __attribute__((always_inline)) float3 random(float3 at) {
    float3 p = fract(at * float3(0.1031f, 0.103f, 0.0973f));
    p = p + dot(p, p.yxz + 33.33f);
    return fract((p.xxy + p.yxx) * p.zyx);
}

inline __attribute__((always_inline)) float cells(float3 p) {
    float3 i = floor(p);
    float3 f = fract(p);
    float first = float(8.0f);
    float second = float(8.0f);
    for (int k = 0, k_end5 = 27; k < k_end5; k++) {
        float3 g = float3(float((k % 3) - 1), float(((k / 3) % 3) - 1), float(k / 9 - 1));
        float3 r = g + random(i + g) - f;
        float d = dot(r, r);
        if (d < first) {
            second = first;
            first = d;
        } else if (d < second) {
            second = d;
        }
    }
    return sqrt(second) - sqrt(first);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 u = fract(p);
    float3 f = u * u * (3.0f - 2.0f * u);
    float a = random(i).x;
    float b = random(i + float3(1.0f, 0.0f, 0.0f)).x;
    float c = random(i + float3(0.0f, 1.0f, 0.0f)).x;
    float d = random(i + float3(1.0f, 1.0f, 0.0f)).x;
    float e = random(i + float3(0.0f, 0.0f, 1.0f)).x;
    float g = random(i + float3(1.0f, 0.0f, 1.0f)).x;
    float h = random(i + float3(0.0f, 1.0f, 1.0f)).x;
    float k = random(i + float3(1.0f, 1.0f, 1.0f)).x;
    return mix(mix(mix(a, b, f.x), mix(c, d, f.x), f.y), mix(mix(e, g, f.x), mix(h, k, f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float clouds(float3 p) {
    return noise(p) * 0.55f + noise(p * 2.03f + 3.1f) * 0.3f + noise(p * 4.1f + 7.7f) * 0.15f;
}

inline __attribute__((always_inline)) float3 lava(float t) {
    return mix(mix(float3(0.45f, 0.03f, 0.0f), float3(1.0f, 0.3f, 0.03f), smoothstep(0.0f, 0.55f, t)), float3(1.0f, 0.75f, 0.32f), smoothstep(0.55f, 1.0f, t));
}
)");

} // namespace depth

namespace thickness {

inline constexpr const char* kVertex = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct SplatCorner {
    vec4 position;
    vec2 offset;
    vec3 center;
    vec2 heat;
};
layout(std140) uniform U0 { Fluid u0; };

uniform highp sampler2D tex0;

layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;
smooth out vec3 _vs2fs_location1;
smooth out vec2 _vs2fs_location2;

void main() {
    vec2 corner_1 = _p2vs_location0;
    uint splat_in = uint(gl_InstanceID);
    int splat = int(splat_in);
    float _e6 = u0.config.w;
    int row = int(_e6);
    vec4 p_4 = texelFetch(tex0, ivec2((splat - row * (splat / row)), (splat / row)), 0);
    float material = floor((p_4.w / 8192.0));
    mat4x4 _e20 = u0.view;
    vec3 center = (_e20 * vec4(p_4.xyz, 1.0)).xyz;
    mat4x4 _e28 = u0.projection;
    float _e32 = u0.config.x;
    vec4 position_2 = (_e28 * vec4((center + vec3((corner_1 * _e32), 0.0)), 1.0));
    SplatCorner _tmp_return = SplatCorner(position_2, corner_1, center, vec2(((p_4.w - (material * 8192.0)) - 1000.0), material));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.offset;
    _vs2fs_location1 = _tmp_return.center;
    _vs2fs_location2 = _tmp_return.heat;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct SplatCorner {
    vec4 position;
    vec2 offset;
    vec3 center;
    vec2 heat;
};
layout(std140) uniform U0 { Fluid u0; };

smooth in vec2 _vs2fs_location0;
smooth in vec3 _vs2fs_location1;
smooth in vec2 _vs2fs_location2;
layout(location = 0) out vec4 _fs2p_location0;

vec3 turned_back(mat4x4 view, vec3 v) {
    return vec3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

vec3 inverse_of(vec3 v_1) {
    return (sign((v_1 + vec3(1e-12))) / (abs(v_1) + vec3(1e-9)));
}

vec3 through_box(vec3 before, vec3 low, vec3 high, vec3 eye, vec3 inverse_, float back) {
    vec3 a = ((low - eye) * inverse_);
    vec3 b = ((high - eye) * inverse_);
    vec3 near = min(a, b);
    vec3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return (((enter <= leave) && (enter < before.x)) ? vec3(enter, leave, 1.0) : before);
}

void main() {
    SplatCorner corner_3 = SplatCorner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2);
    vec3 part_1 = vec3(0.0);
    int i_1 = 0;
    float square = dot(corner_3.offset, corner_3.offset);
    if ((square > 1.0)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e17 = u0.config.x;
    float half_ = (sqrt(max((1.0 - square), 0.0)) * _e17);
    float _e24 = u0.config.x;
    vec3 front = (corner_3.center + vec3((corner_3.offset * _e24), half_));
    float back_1 = ((corner_3.center.z - half_) / front.z);
    part_1 = vec3(1.0, back_1, 1.0);
    float _e40 = u0.origin.z;
    int boxes = int((_e40 + 0.5));
    if ((boxes > 0)) {
        part_1 = vec3(1e30, 0.0, 0.0);
        mat4x4 _e52 = u0.view;
        vec4 _e56 = u0.view[3];
        vec3 _e58 = turned_back(_e52, _e56.xyz);
        vec3 eye_1 = -(_e58);
        mat4x4 _e62 = u0.view;
        vec3 _e63 = turned_back(_e62, front);
        vec3 _e64 = inverse_of(_e63);
        int i_end2_ = min(boxes, 8);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e92 = i_1;
                i_1 = (_e92 + 1);
            }
            loop_init_1 = false;
            int _e69 = i_1;
            if ((_e69 < i_end2_)) {
            } else {
                break;
            }
            {
                vec3 _e71 = part_1;
                int _e74 = i_1;
                vec4 _e78 = u0.boxes[(_e74 * 2)];
                int _e82 = i_1;
                vec4 _e88 = u0.boxes[((_e82 * 2) + 1)];
                vec3 _e90 = through_box(_e71, _e78.xyz, _e88.xyz, eye_1, _e64, back_1);
                part_1 = _e90;
            }
        }
    }
    float _e95 = part_1.z;
    if ((_e95 == 0.0)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e102 = part_1.y;
    float _e104 = part_1.x;
    float _e112 = u0.config.z;
    float long_ = (((_e102 - _e104) * -(front.z)) * _e112);
    vec4 _e124 = u0.materials[(int((corner_3.heat.y + 0.5)) * 2)];
    _fs2p_location0 = vec4((_e124.xyz * long_), long_);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Fluid {
    float4x4 view;
    float4x4 projection;
    float4 config;
    float4 camera;
    float4 light;
    float4 step_;
    float4 origin;
    float4 materials[16];
    float4 boxes[16];
};

struct SplatCorner {
    float4 position [[position]];
    float2 offset [[user(locn0)]];
    float3 center [[user(locn1)]];
    float2 heat [[user(locn2)]];
};

struct splat_vertex_in {
    float2 corner [[attribute(0)]];
};

vertex SplatCorner vs_main(splat_vertex_in in_ [[stage_in]], uint splat_in [[instance_id]], constant Fluid& fluid [[buffer(1)]], texture2d<float> splats [[texture(0)]]) {
    float2 corner = in_.corner;
    int splat = int(splat_in);
    int row = int(fluid.config.w);
    float4 p = splats.read(uint2(int2(splat % row, splat / row)));
    float material = floor(p.w / 8192.0f);
    float3 center = (fluid.view * float4(p.xyz, 1.0f)).xyz;
    float4 position = fluid.projection * float4(center + float3(corner * fluid.config.x, 0.0f), 1.0f);
    return SplatCorner{position, corner, center, float2(p.w - material * 8192.0f - 1000.0f, material)};
}

inline __attribute__((always_inline)) float3 turned_back(float4x4 view, float3 v) {
    return float3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

inline __attribute__((always_inline)) float3 inverse_of(float3 v) {
    return sign(v + float3(1e-12f)) / (abs(v) + float3(1e-9f));
}

inline __attribute__((always_inline)) float3 through_box(float3 before, float3 low, float3 high, float3 eye, float3 inverse, float back) {
    float3 a = (low - eye) * inverse;
    float3 b = (high - eye) * inverse;
    float3 near = min(a, b);
    float3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0f);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return select(before, float3(enter, leave, 1.0f), (enter <= leave) && (enter < before.x));
}

inline __attribute__((always_inline)) float clip_depth(float4 position, float zero_to_one) {
    float z = position.z / position.w;
    return select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
}

fragment float4 fs_main(SplatCorner corner [[stage_in]], constant Fluid& fluid [[buffer(1)]]) {
    float square = dot(corner.offset, corner.offset);
    if (square > 1.0f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float half_ = sqrt(max(1.0f - square, 0.0f)) * fluid.config.x;
    float3 front = corner.center + float3(corner.offset * fluid.config.x, half_);
    float back = (corner.center.z - half_) / front.z;
    float3 part = float3(1.0f, back, 1.0f);
    int boxes = int(fluid.origin.z + 0.5f);
    if (boxes > 0) {
        part = float3(1e30f, 0.0f, 0.0f);
        float3 eye = -turned_back(fluid.view, fluid.view[3].xyz);
        float3 inverse = inverse_of(turned_back(fluid.view, front));
        for (int i = 0, i_end2 = min(boxes, 8); i < i_end2; i++) {
            part = through_box(part, fluid.boxes[i * 2].xyz, fluid.boxes[i * 2 + 1].xyz, eye, inverse, back);
        }
    }
    if (part.z == 0.0f) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float long_ = (part.y - part.x) * (-front.z) * fluid.config.z;
    return float4(fluid.materials[int(corner.heat.y + 0.5f) * 2].xyz * long_, long_);
}

inline __attribute__((always_inline)) float belongs(float4 s, float4 nearest, float limit) {
    return select(0.0f, 1.0f, (s.x > 0.0f) && (abs(s.x - nearest.x) < limit));
}

inline __attribute__((always_inline)) float4 surface_at(texture2d<float> surface, float2 q, float limit) {
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float2 t = q - float2(0.5f);
    int2 b = int2(int2(floor(t)));
    float2 f = t - float2(float2(b));
    float4 s00 = surface.read(uint2(clamp(b, int2(0), last)));
    float4 s10 = surface.read(uint2(clamp(b + int2(1, 0), int2(0), last)));
    float4 s01 = surface.read(uint2(clamp(b + int2(0, 1), int2(0), last)));
    float4 s11 = surface.read(uint2(clamp(b + int2(1, 1), int2(0), last)));
    float4 nearest = select(select(s11, s10, f.y < 0.5f), select(s01, s00, f.y < 0.5f), f.x < 0.5f);
    float cover = mix(mix(s00.w, s10.w, f.x), mix(s01.w, s11.w, f.x), f.y);
    if ((nearest.x <= 0.0f) || (cover < 0.5f)) {
        return float4(0.0f);
    }
    float w00 = (1.0f - f.x) * (1.0f - f.y) * belongs(s00, nearest, limit);
    float w10 = f.x * (1.0f - f.y) * belongs(s10, nearest, limit);
    float w01 = (1.0f - f.x) * f.y * belongs(s01, nearest, limit);
    float w11 = f.x * f.y * belongs(s11, nearest, limit);
    float4 v = (s00 * w00 + s10 * w10 + s01 * w01 + s11 * w11) / max(w00 + w10 + w01 + w11, 1e-6f);
    return float4(v.xy, nearest.z, cover);
}

inline __attribute__((always_inline)) float3 seen_at(float2 ndc, float depth, float4 fluid_camera, float origin) {
    float d = depth + origin;
    return float3(ndc.x * fluid_camera.x * d, ndc.y * fluid_camera.y * d, -d);
}

inline __attribute__((always_inline)) float3 random(float3 at) {
    float3 p = fract(at * float3(0.1031f, 0.103f, 0.0973f));
    p = p + dot(p, p.yxz + 33.33f);
    return fract((p.xxy + p.yxx) * p.zyx);
}

inline __attribute__((always_inline)) float cells(float3 p) {
    float3 i = floor(p);
    float3 f = fract(p);
    float first = float(8.0f);
    float second = float(8.0f);
    for (int k = 0, k_end5 = 27; k < k_end5; k++) {
        float3 g = float3(float((k % 3) - 1), float(((k / 3) % 3) - 1), float(k / 9 - 1));
        float3 r = g + random(i + g) - f;
        float d = dot(r, r);
        if (d < first) {
            second = first;
            first = d;
        } else if (d < second) {
            second = d;
        }
    }
    return sqrt(second) - sqrt(first);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 u = fract(p);
    float3 f = u * u * (3.0f - 2.0f * u);
    float a = random(i).x;
    float b = random(i + float3(1.0f, 0.0f, 0.0f)).x;
    float c = random(i + float3(0.0f, 1.0f, 0.0f)).x;
    float d = random(i + float3(1.0f, 1.0f, 0.0f)).x;
    float e = random(i + float3(0.0f, 0.0f, 1.0f)).x;
    float g = random(i + float3(1.0f, 0.0f, 1.0f)).x;
    float h = random(i + float3(0.0f, 1.0f, 1.0f)).x;
    float k = random(i + float3(1.0f, 1.0f, 1.0f)).x;
    return mix(mix(mix(a, b, f.x), mix(c, d, f.x), f.y), mix(mix(e, g, f.x), mix(h, k, f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float clouds(float3 p) {
    return noise(p) * 0.55f + noise(p * 2.03f + 3.1f) * 0.3f + noise(p * 4.1f + 7.7f) * 0.15f;
}

inline __attribute__((always_inline)) float3 lava(float t) {
    return mix(mix(float3(0.45f, 0.03f, 0.0f), float3(1.0f, 0.3f, 0.03f), smoothstep(0.0f, 0.55f, t)), float3(1.0f, 0.75f, 0.32f), smoothstep(0.55f, 1.0f, t));
}
)");

} // namespace thickness

namespace smooth_depth {

inline constexpr const char* kVertex = R"(
struct ScreenCorner {
    vec4 position;
    vec2 ndc;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 corner_4 = _p2vs_location0;
    ScreenCorner _tmp_return = ScreenCorner(vec4(corner_4, 0.0, 1.0), corner_4);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.ndc;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct ScreenCorner {
    vec4 position;
    vec2 ndc;
};
layout(std140) uniform U0 { Fluid u0; };

uniform highp sampler2D tex0;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    ScreenCorner corner_5 = ScreenCorner(gl_FragCoord, _vs2fs_location0);
    float sum = 0.0;
    float weight = 0.0;
    float heat = 0.0;
    float cover = 0.0;
    float cover_weight = 1.0;
    float nearest = 1000000000.0;
    vec2 found = vec2(0.0);
    int i_2 = 1;
    int side = 0;
    ivec2 p_4 = ivec2(ivec2(corner_5.position.xy));
    ivec2 last_1 = (ivec2(uvec2(textureSize(tex0, 0).xy)) - ivec2(1));
    vec4 c_1 = texelFetch(tex0, p_4, 0);
    bool valid = (c_1.x > 0.0);
    float d_3 = c_1.x;
    float _e21 = u0.config.x;
    float _e27 = u0.origin.x;
    float _e32 = u0.camera.x;
    float _e38 = u0.camera.z;
    float _e45 = u0.origin.y;
    float wide = ((((_e21 / (((valid ? d_3 : 0.0) + _e27) * _e32)) * _e38) * 0.5) / max(_e45, 1.0));
    int radius = int(clamp((wide * 2.5), 1.0, 24.0));
    float sigma = max((float(radius) * 0.5), 0.5);
    float _e63 = u0.config.x;
    float step_ = (_e63 * 1.5);
    float cover_sigma = max((wide * 0.35), 0.5);
    int cover_radius = int(min(ceil((cover_sigma * 2.5)), 24.0));
    vec4 _e78 = u0.step_;
    ivec2 way = ivec2(ivec2(_e78.xy));
    sum = (valid ? d_3 : 0.0);
    weight = (valid ? 1.0 : 0.0);
    heat = (valid ? c_1.y : 0.0);
    cover = c_1.w;
    found = c_1.yz;
    int i_end3_ = (max(radius, cover_radius) + 1);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e198 = i_2;
            i_2 = (_e198 + 1);
        }
        loop_init_1 = false;
        int _e106 = i_2;
        if ((_e106 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e108 = i_2;
            int _e109 = i_2;
            float far_1 = float((_e108 * _e109));
            float w = exp((-(far_1) / ((2.0 * sigma) * sigma)));
            float cover_w = exp((-(far_1) / ((2.0 * cover_sigma) * cover_sigma)));
            side = 0;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e195 = side;
                    side = (_e195 + 1);
                }
                loop_init_2 = false;
                int _e127 = side;
                if ((_e127 < 2)) {
                } else {
                    break;
                }
                {
                    int _e130 = i_2;
                    int _e131 = side;
                    vec4 n = texelFetch(tex0, min(max((p_4 + (way * (_e130 * ((_e131 * 2) - 1)))), ivec2(0)), last_1), 0);
                    int _e144 = i_2;
                    if ((_e144 <= cover_radius)) {
                        float _e146 = cover;
                        cover = (_e146 + (n.w * cover_w));
                        float _e150 = cover_weight;
                        cover_weight = (_e150 + cover_w);
                    }
                    int _e152 = i_2;
                    if (((_e152 > radius) || (n.x <= 0.0))) {
                        continue;
                    }
                    if (valid) {
                        if ((n.x < (d_3 - step_))) {
                            continue;
                        }
                        float _e161 = sum;
                        sum = (_e161 + (min(n.x, (d_3 + step_)) * w));
                        float _e167 = heat;
                        heat = (_e167 + (((abs((n.z - c_1.z)) < 0.5) ? n.y : c_1.y) * w));
                        float _e179 = weight;
                        weight = (_e179 + w);
                    } else {
                        float _e181 = sum;
                        sum = (_e181 + (n.x * w));
                        float _e185 = weight;
                        weight = (_e185 + w);
                        int _e187 = i_2;
                        float _e189 = nearest;
                        if ((float(_e187) < _e189)) {
                            int _e191 = i_2;
                            nearest = float(_e191);
                            found = n.yz;
                        }
                    }
                }
            }
        }
    }
    float _e200 = cover;
    float _e201 = cover_weight;
    cover = (_e200 / _e201);
    float _e203 = weight;
    if ((_e203 <= 0.0)) {
        float _e206 = cover;
        _fs2p_location0 = vec4(0.0, 0.0, 0.0, _e206);
        return;
    }
    float _e211 = sum;
    float _e212 = weight;
    float _e215 = found.x;
    float _e216 = heat;
    float _e217 = weight;
    float _e221 = found.y;
    float _e222 = cover;
    _fs2p_location0 = vec4((_e211 / _e212), (valid ? (_e216 / _e217) : _e215), _e221, _e222);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Fluid {
    float4x4 view;
    float4x4 projection;
    float4 config;
    float4 camera;
    float4 light;
    float4 step_;
    float4 origin;
    float4 materials[16];
    float4 boxes[16];
};

struct ScreenCorner {
    float4 position [[position]];
    float2 ndc [[user(locn0)]];
};

inline __attribute__((always_inline)) float3 turned_back(float4x4 view, float3 v) {
    return float3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

inline __attribute__((always_inline)) float3 inverse_of(float3 v) {
    return sign(v + float3(1e-12f)) / (abs(v) + float3(1e-9f));
}

inline __attribute__((always_inline)) float3 through_box(float3 before, float3 low, float3 high, float3 eye, float3 inverse, float back) {
    float3 a = (low - eye) * inverse;
    float3 b = (high - eye) * inverse;
    float3 near = min(a, b);
    float3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0f);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return select(before, float3(enter, leave, 1.0f), (enter <= leave) && (enter < before.x));
}

inline __attribute__((always_inline)) float clip_depth(float4 position, float zero_to_one) {
    float z = position.z / position.w;
    return select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
}

struct screen_vertex_in {
    float2 corner [[attribute(0)]];
};

vertex ScreenCorner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 corner = in_.corner;
    return ScreenCorner{float4(corner, 0.0f, 1.0f), corner};
}

fragment float4 fs_main(ScreenCorner corner [[stage_in]], constant Fluid& fluid [[buffer(1)]], texture2d<float> surface [[texture(0)]]) {
    int2 p = int2(int2(corner.position.xy));
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float4 c = surface.read(uint2(p));
    bool valid = c.x > 0.0f;
    float d = c.x;
    float wide = fluid.config.x / ((select(0.0f, d, valid) + fluid.origin.x) * fluid.camera.x) * fluid.camera.z * 0.5f / max(fluid.origin.y, 1.0f);
    int radius = int(clamp(wide * 2.5f, 1.0f, 24.0f));
    float sigma = max(float(radius) * 0.5f, 0.5f);
    float step_ = fluid.config.x * 1.5f;
    float cover_sigma = max(wide * 0.35f, 0.5f);
    int cover_radius = int(min(ceil(cover_sigma * 2.5f), 24.0f));
    int2 way = int2(int2(fluid.step_.xy));
    float sum = select(0.0f, d, valid);
    float weight = select(0.0f, 1.0f, valid);
    float heat = select(0.0f, c.y, valid);
    float cover = c.w;
    float cover_weight = float(1.0f);
    float nearest = float(1000000000.0f);
    float2 found = c.yz;
    for (int i = 1, i_end3 = (max(radius, cover_radius) + 1); i < i_end3; i++) {
        float far = float(i * i);
        float w = exp((-far) / (2.0f * sigma * sigma));
        float cover_w = exp((-far) / (2.0f * cover_sigma * cover_sigma));
        for (int side = 0, side_end4 = 2; side < side_end4; side++) {
            float4 n = surface.read(uint2(clamp(p + way * (i * (side * 2 - 1)), int2(0), last)));
            if (i <= cover_radius) {
                cover += n.w * cover_w;
                cover_weight += cover_w;
            }
            if ((i > radius) || (n.x <= 0.0f)) {
                continue;
            }
            if (valid) {
                if (n.x < d - step_) {
                    continue;
                }
                sum += min(n.x, d + step_) * w;
                heat += select(c.y, n.y, abs(n.z - c.z) < 0.5f) * w;
                weight += w;
            } else {
                sum += n.x * w;
                weight += w;
                if (float(i) < nearest) {
                    nearest = float(i);
                    found = n.yz;
                }
            }
        }
    }
    cover = cover / cover_weight;
    if (weight <= 0.0f) {
        return float4(0.0f, 0.0f, 0.0f, cover);
    }
    return float4(sum / weight, select(found.x, heat / weight, valid), found.y, cover);
}

inline __attribute__((always_inline)) float belongs(float4 s, float4 nearest, float limit) {
    return select(0.0f, 1.0f, (s.x > 0.0f) && (abs(s.x - nearest.x) < limit));
}

inline __attribute__((always_inline)) float4 surface_at(texture2d<float> surface, float2 q, float limit) {
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float2 t = q - float2(0.5f);
    int2 b = int2(int2(floor(t)));
    float2 f = t - float2(float2(b));
    float4 s00 = surface.read(uint2(clamp(b, int2(0), last)));
    float4 s10 = surface.read(uint2(clamp(b + int2(1, 0), int2(0), last)));
    float4 s01 = surface.read(uint2(clamp(b + int2(0, 1), int2(0), last)));
    float4 s11 = surface.read(uint2(clamp(b + int2(1, 1), int2(0), last)));
    float4 nearest = select(select(s11, s10, f.y < 0.5f), select(s01, s00, f.y < 0.5f), f.x < 0.5f);
    float cover = mix(mix(s00.w, s10.w, f.x), mix(s01.w, s11.w, f.x), f.y);
    if ((nearest.x <= 0.0f) || (cover < 0.5f)) {
        return float4(0.0f);
    }
    float w00 = (1.0f - f.x) * (1.0f - f.y) * belongs(s00, nearest, limit);
    float w10 = f.x * (1.0f - f.y) * belongs(s10, nearest, limit);
    float w01 = (1.0f - f.x) * f.y * belongs(s01, nearest, limit);
    float w11 = f.x * f.y * belongs(s11, nearest, limit);
    float4 v = (s00 * w00 + s10 * w10 + s01 * w01 + s11 * w11) / max(w00 + w10 + w01 + w11, 1e-6f);
    return float4(v.xy, nearest.z, cover);
}

inline __attribute__((always_inline)) float3 seen_at(float2 ndc, float depth, float4 fluid_camera, float origin) {
    float d = depth + origin;
    return float3(ndc.x * fluid_camera.x * d, ndc.y * fluid_camera.y * d, -d);
}

inline __attribute__((always_inline)) float3 random(float3 at) {
    float3 p = fract(at * float3(0.1031f, 0.103f, 0.0973f));
    p = p + dot(p, p.yxz + 33.33f);
    return fract((p.xxy + p.yxx) * p.zyx);
}

inline __attribute__((always_inline)) float cells(float3 p) {
    float3 i = floor(p);
    float3 f = fract(p);
    float first = float(8.0f);
    float second = float(8.0f);
    for (int k = 0, k_end5 = 27; k < k_end5; k++) {
        float3 g = float3(float((k % 3) - 1), float(((k / 3) % 3) - 1), float(k / 9 - 1));
        float3 r = g + random(i + g) - f;
        float d = dot(r, r);
        if (d < first) {
            second = first;
            first = d;
        } else if (d < second) {
            second = d;
        }
    }
    return sqrt(second) - sqrt(first);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 u = fract(p);
    float3 f = u * u * (3.0f - 2.0f * u);
    float a = random(i).x;
    float b = random(i + float3(1.0f, 0.0f, 0.0f)).x;
    float c = random(i + float3(0.0f, 1.0f, 0.0f)).x;
    float d = random(i + float3(1.0f, 1.0f, 0.0f)).x;
    float e = random(i + float3(0.0f, 0.0f, 1.0f)).x;
    float g = random(i + float3(1.0f, 0.0f, 1.0f)).x;
    float h = random(i + float3(0.0f, 1.0f, 1.0f)).x;
    float k = random(i + float3(1.0f, 1.0f, 1.0f)).x;
    return mix(mix(mix(a, b, f.x), mix(c, d, f.x), f.y), mix(mix(e, g, f.x), mix(h, k, f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float clouds(float3 p) {
    return noise(p) * 0.55f + noise(p * 2.03f + 3.1f) * 0.3f + noise(p * 4.1f + 7.7f) * 0.15f;
}

inline __attribute__((always_inline)) float3 lava(float t) {
    return mix(mix(float3(0.45f, 0.03f, 0.0f), float3(1.0f, 0.3f, 0.03f), smoothstep(0.0f, 0.55f, t)), float3(1.0f, 0.75f, 0.32f), smoothstep(0.55f, 1.0f, t));
}
)");

} // namespace smooth_depth

namespace composite {

inline constexpr const char* kVertex = R"(
struct ScreenCorner {
    vec4 position;
    vec2 ndc;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 corner_4 = _p2vs_location0;
    ScreenCorner _tmp_return = ScreenCorner(vec4(corner_4, 0.0, 1.0), corner_4);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.ndc;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Fluid {
    mat4x4 view;
    mat4x4 projection;
    vec4 config;
    vec4 camera;
    vec4 light;
    vec4 step_;
    vec4 origin;
    vec4 materials[16];
    vec4 boxes[16];
};
struct Surface {
    vec4 colour;
    float depth;
};
struct ScreenCorner {
    vec4 position;
    vec2 ndc;
};
layout(std140) uniform U0 { Fluid u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec3 turned_back(mat4x4 view, vec3 v) {
    return vec3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

float clip_depth(vec4 position_1, float zero_to_one) {
    float z = (position_1.z / position_1.w);
    return ((zero_to_one > 0.5) ? z : ((z * 0.5) + 0.5));
}

float belongs(vec4 s, vec4 nearest_1, float limit) {
    return (((s.x > 0.0) && (abs((s.x - nearest_1.x)) < limit)) ? 1.0 : 0.0);
}

vec4 surface_at(highp sampler2D surface, vec2 q, float limit_1) {
    ivec2 last = (ivec2(uvec2(textureSize(surface, 0).xy)) - ivec2(1));
    vec2 t_1 = (q - vec2(0.5));
    ivec2 b_1 = ivec2(ivec2(floor(t_1)));
    vec2 f = (t_1 - vec2(vec2(b_1)));
    vec4 s00_ = texelFetch(surface, min(max(b_1, ivec2(0)), last), 0);
    vec4 s10_ = texelFetch(surface, min(max((b_1 + ivec2(1, 0)), ivec2(0)), last), 0);
    vec4 s01_ = texelFetch(surface, min(max((b_1 + ivec2(0, 1)), ivec2(0)), last), 0);
    vec4 s11_ = texelFetch(surface, min(max((b_1 + ivec2(1, 1)), ivec2(0)), last), 0);
    vec4 nearest_2 = ((f.x < 0.5) ? ((f.y < 0.5) ? s00_ : s01_) : ((f.y < 0.5) ? s10_ : s11_));
    float cover_1 = mix(mix(s00_.w, s10_.w, f.x), mix(s01_.w, s11_.w, f.x), f.y);
    if (((nearest_2.x <= 0.0) || (cover_1 < 0.5))) {
        return vec4(0.0);
    }
    float _e86 = belongs(s00_, nearest_2, limit_1);
    float w00_ = (((1.0 - f.x) * (1.0 - f.y)) * _e86);
    float _e93 = belongs(s10_, nearest_2, limit_1);
    float w10_ = ((f.x * (1.0 - f.y)) * _e93);
    float _e100 = belongs(s01_, nearest_2, limit_1);
    float w01_ = (((1.0 - f.x) * f.y) * _e100);
    float _e105 = belongs(s11_, nearest_2, limit_1);
    float w11_ = ((f.x * f.y) * _e105);
    vec4 v_2 = (((((s00_ * w00_) + (s10_ * w10_)) + (s01_ * w01_)) + (s11_ * w11_)) / vec4(max((((w00_ + w10_) + w01_) + w11_), 1e-6)));
    return vec4(v_2.xy, nearest_2.z, cover_1);
}

vec3 seen_at(vec2 ndc, float depth, vec4 fluid_camera, float origin) {
    float d = (depth + origin);
    return vec3(((ndc.x * fluid_camera.x) * d), ((ndc.y * fluid_camera.y) * d), -(d));
}

vec3 random(vec3 at) {
    vec3 p = vec3(0.0);
    p = fract((at * vec3(0.1031, 0.103, 0.0973)));
    vec3 _e8 = p;
    vec3 _e9 = p;
    vec3 _e10 = p;
    p = (_e8 + vec3(dot(_e9, (_e10.yxz + vec3(33.33)))));
    vec3 _e18 = p;
    vec3 _e20 = p;
    vec3 _e23 = p;
    return fract(((_e18.xxy + _e20.yxx) * _e23.zyx));
}

float cells(vec3 p_1) {
    float first = 8.0;
    float second = 8.0;
    int k_1 = 0;
    vec3 i_4 = floor(p_1);
    vec3 f_1 = fract(p_1);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e44 = k_1;
            k_1 = (_e44 + 1);
        }
        loop_init = false;
        int _e10 = k_1;
        if ((_e10 < 27)) {
        } else {
            break;
        }
        {
            int _e12 = k_1;
            int _e18 = k_1;
            int _e20 = (_e18 / 3);
            int _e26 = k_1;
            vec3 g = vec3(float(((_e12 - 3 * (_e12 / 3)) - 1)), float(((_e20 - 3 * (_e20 / 3)) - 1)), float(((_e26 / 9) - 1)));
            vec3 _e34 = random((i_4 + g));
            vec3 r = ((g + _e34) - f_1);
            float d_1 = dot(r, r);
            float _e38 = first;
            if ((d_1 < _e38)) {
                float _e40 = first;
                second = _e40;
                first = d_1;
            } else {
                float _e41 = second;
                if ((d_1 < _e41)) {
                    second = d_1;
                }
            }
        }
    }
    float _e46 = second;
    float _e48 = first;
    return (sqrt(_e46) - sqrt(_e48));
}

float noise(vec3 p_2) {
    vec3 i_5 = floor(p_2);
    vec3 u = fract(p_2);
    vec3 f_2 = ((u * u) * (vec3(3.0) - (2.0 * u)));
    vec3 _e10 = random(i_5);
    float a_1 = _e10.x;
    vec3 _e17 = random((i_5 + vec3(1.0, 0.0, 0.0)));
    float b_2 = _e17.x;
    vec3 _e24 = random((i_5 + vec3(0.0, 1.0, 0.0)));
    float c = _e24.x;
    vec3 _e31 = random((i_5 + vec3(1.0, 1.0, 0.0)));
    float d_2 = _e31.x;
    vec3 _e38 = random((i_5 + vec3(0.0, 0.0, 1.0)));
    float e = _e38.x;
    vec3 _e45 = random((i_5 + vec3(1.0, 0.0, 1.0)));
    float g_1 = _e45.x;
    vec3 _e52 = random((i_5 + vec3(0.0, 1.0, 1.0)));
    float h = _e52.x;
    vec3 _e59 = random((i_5 + vec3(1.0, 1.0, 1.0)));
    float k_2 = _e59.x;
    return mix(mix(mix(a_1, b_2, f_2.x), mix(c, d_2, f_2.x), f_2.y), mix(mix(e, g_1, f_2.x), mix(h, k_2, f_2.x), f_2.y), f_2.z);
}

float clouds(vec3 p_3) {
    float _e1 = noise(p_3);
    float _e9 = noise(((p_3 * 2.03) + vec3(3.1)));
    float _e18 = noise(((p_3 * 4.1) + vec3(7.7)));
    return (((_e1 * 0.55) + (_e9 * 0.3)) + (_e18 * 0.15));
}

void main() {
    ScreenCorner corner_6 = ScreenCorner(gl_FragCoord, _vs2fs_location0);
    vec3 normal = vec3(0.0);
    vec4 t = vec4(0.0);
    int k = 0;
    float edge = 0.0;
    vec3 behind = vec3(0.0);
    float alpha = 0.0;
    vec3 body = vec3(0.0);
    float crack = 0.0;
    float glow = 0.0;
    vec3 colour = vec3(0.0);
    float keep = 1.0;
    int i_3 = 0;
    float _e4 = u0.origin.y;
    float scale = max(_e4, 1.0);
    float _e10 = u0.config.x;
    float limit_2 = (_e10 * 2.0);
    vec2 ndc_1 = corner_6.ndc;
    vec2 q_1 = (corner_6.position.xy / vec2(scale));
    vec2 _e18 = dFdx(ndc_1);
    vec2 raw_x = (_e18 * scale);
    vec2 _e20 = dFdy(ndc_1);
    vec2 raw_y = (_e20 * scale);
    ivec2 last_1 = (ivec2(uvec2(textureSize(tex0, 0).xy)) - ivec2(1));
    vec4 _e29 = surface_at(tex0, q_1, limit_2);
    if ((_e29.w == 0.0)) {
        if (true) {
            discard;
            Surface _tmp_return = Surface(vec4(0.0), 0.0);
            _fs2p_location0 = _tmp_return.colour;
            gl_FragDepth = _tmp_return.depth;
            return;
        }
    }
    vec4 _e41 = u0.camera;
    float _e45 = u0.origin.x;
    vec3 _e46 = seen_at(ndc_1, _e29.x, _e41, _e45);
    float _e50 = u0.config.x;
    float _e55 = u0.origin.x;
    float _e60 = u0.camera.x;
    float _e66 = u0.camera.z;
    float wide = ((((_e50 / ((_e29.x + _e55) * _e60)) * _e66) * 0.5) / scale);
    float reach = clamp((wide * 0.5), 1.0, 6.0);
    vec4 _e80 = surface_at(tex0, (q_1 + vec2(reach, 0.0)), limit_2);
    vec4 _e85 = surface_at(tex0, (q_1 - vec2(reach, 0.0)), limit_2);
    vec4 _e90 = surface_at(tex0, (q_1 + vec2(0.0, reach)), limit_2);
    vec4 _e95 = surface_at(tex0, (q_1 - vec2(0.0, reach)), limit_2);
    vec2 dx = (raw_x * reach);
    vec2 dy = (raw_y * reach);
    vec4 _e104 = u0.camera;
    float _e108 = u0.origin.x;
    vec3 _e109 = seen_at((ndc_1 + dx), _e80.x, _e104, _e108);
    vec3 to_right = ((_e80.w > 0.0) ? (_e109 - _e46) : vec3(0.0));
    vec4 _e121 = u0.camera;
    float _e125 = u0.origin.x;
    vec3 _e126 = seen_at((ndc_1 - dx), _e85.x, _e121, _e125);
    vec3 to_left = ((_e85.w > 0.0) ? (_e46 - _e126) : vec3(0.0));
    vec4 _e138 = u0.camera;
    float _e142 = u0.origin.x;
    vec3 _e143 = seen_at((ndc_1 + dy), _e90.x, _e138, _e142);
    vec3 to_up = ((_e90.w > 0.0) ? (_e143 - _e46) : vec3(0.0));
    vec4 _e155 = u0.camera;
    float _e159 = u0.origin.x;
    vec3 _e160 = seen_at((ndc_1 - dy), _e95.x, _e155, _e159);
    vec3 to_down = ((_e95.w > 0.0) ? (_e46 - _e160) : vec3(0.0));
    vec3 across = (((_e80.w == 0.0) || ((_e85.w > 0.0) && (abs(to_left.z) < abs(to_right.z)))) ? to_left : to_right);
    vec3 along = (((_e90.w == 0.0) || ((_e95.w > 0.0) && (abs(to_down.z) < abs(to_up.z)))) ? to_down : to_up);
    vec3 view_1 = normalize(-(_e46));
    normal = cross(across, along);
    vec3 _e198 = normal;
    vec3 _e199 = normal;
    if ((dot(_e198, _e199) > 1e-20)) {
        vec3 _e203 = normal;
        normal = normalize(_e203);
    } else {
        normal = view_1;
    }
    vec3 _e205 = normal;
    if ((dot(_e205, view_1) < 0.0)) {
        vec3 _e209 = normal;
        normal = -(_e209);
    }
    int material = int((_e29.z + 0.5));
    vec4 look = u0.materials[(material * 2)];
    vec4 heat_1 = u0.materials[((material * 2) + 1)];
    vec4 _e236 = texelFetch(tex1, min(max(ivec2(ivec2(q_1)), ivec2(0)), last_1), 0);
    t = _e236;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e278 = k;
            k = (_e278 + 1);
        }
        loop_init_1 = false;
        int _e241 = k;
        if ((_e241 < 12)) {
        } else {
            break;
        }
        {
            int _e243 = k;
            bool inner = (_e243 < 6);
            int _e246 = k;
            float angle = ((float(_e246) * 1.0471976) + (inner ? 0.0 : 0.5235988));
            float far_1 = max((wide * (inner ? 0.75 : 1.5)), (inner ? 1.0 : 2.0));
            vec4 _e262 = t;
            vec4 _e275 = texelFetch(tex1, min(max(ivec2(ivec2((q_1 + (vec2(cos(angle), sin(angle)) * far_1)))), ivec2(0)), last_1), 0);
            t = (_e262 + _e275);
        }
    }
    vec4 _e280 = t;
    t = (_e280 / vec4(13.0));
    float thick = t.w;
    vec4 _e287 = t;
    vec3 tint = ((thick > 0.0) ? (_e287.xyz / vec3(max(thick, 1e-30))) : look.xyz);
    edge = smoothstep(0.5, 0.62, _e29.w);
    vec4 _e303 = u0.light;
    vec3 sun = normalize(_e303.xyz);
    vec3 middle = normalize((sun + view_1));
    vec3 _e308 = normal;
    float lit = max(dot(_e308, sun), 0.0);
    vec3 _e312 = normal;
    float facing = max(dot(_e312, view_1), 0.0);
    vec3 _e316 = normal;
    float shine = max(dot(_e316, middle), 0.0);
    float spec = ((pow(shine, 512.0) * 3.0) + (pow(shine, 48.0) * 0.25));
    float fresnel = (0.02 + (0.98 * pow((1.0 - facing), 5.0)));
    vec3 _e338 = normal;
    float high_1 = clamp(((reflect(-(view_1), _e338).y * 0.5) + 0.5), 0.0, 1.0);
    vec3 sky = mix(vec3(0.42, 0.46, 0.5), mix(vec3(0.62, 0.74, 0.88), vec3(0.36, 0.55, 0.86), high_1), smoothstep(0.35, 0.7, high_1));
    vec3 through = exp(((-((vec3(1.0) - tint)) * heat_1.w) * thick));
    float _e378 = u0.light.w;
    vec3 deep = ((tint * 0.42) * (_e378 + (0.6 * lit)));
    float _e386 = u0.light.w;
    behind = mix(deep, (tint * (_e386 + (0.4 * lit))), 0.35);
    alpha = max(look.w, (1.0 - exp(((-(thick) * heat_1.w) * 0.5))));
    float _e408 = u0.step_.z;
    if ((_e408 > 0.5)) {
        vec3 _e415 = normal;
        float _e420 = u0.step_.w;
        ivec2 bent = min(max((ivec2(ivec2(corner_6.position.xy)) + ivec2(ivec2(((_e415.xy * _e420) * min((thick * 4.0), 1.0))))), ivec2(0)), (ivec2(uvec2(textureSize(tex2, 0).xy)) - ivec2(1)));
        vec4 _e441 = texelFetch(tex2, bent, 0);
        behind = ((_e441.xyz * through) + (deep * (vec3(1.0) - through)));
        alpha = 1.0;
    }
    float hot = ((heat_1.y > heat_1.z) ? clamp(((_e29.y - heat_1.z) / (heat_1.y - heat_1.z)), 0.0, 1.0) : 0.0);
    mat4x4 _e467 = u0.view;
    vec4 _e471 = u0.view[3];
    vec3 _e474 = turned_back(_e467, (_e46 - _e471.xyz));
    float _e479 = u0.light.w;
    body = (look.xyz * (_e479 + lit));
    if ((look.w > 0.5)) {
        float _e494 = clouds((_e474 * 2.3));
        float _e500 = clouds(((_e474 * 2.3) + vec3(5.2)));
        float _e506 = clouds(((_e474 * 2.3) + vec3(9.7)));
        float _e511 = cells(((_e474 * 1.8) + (0.35 * vec3(_e494, _e500, _e506))));
        if ((heat_1.x > 0.001)) {
            float _e517 = clouds((_e474 * 1.7));
            float melt = smoothstep(0.62, 0.9, (hot + (0.18 * (_e517 - 0.5))));
            crack = ((((1.0 - smoothstep(0.0, (0.015 + (0.09 * hot)), _e511)) * smoothstep(0.3, 0.55, (_e517 + (0.25 * hot)))) * hot) * (1.0 - melt));
            vec3 _e545 = body;
            float _e548 = crack;
)"
R"(            body = (_e545 * ((1.0 - melt) * (1.0 - (0.6 * _e548))));
            float _e561 = crack;
            glow = ((((melt * (0.8 + (0.5 * _e517))) * hot) + (_e561 * 1.3)) + (((hot * hot) * hot) * 0.06));
        } else {
            vec3 _e570 = body;
            body = (_e570 * ((0.9 + (0.14 * smoothstep(0.05, 0.6, _e511))) + (0.05 * sin(dot(_e474, vec3(9.1, 7.3, 8.7))))));
        }
    }
    vec3 _e588 = behind;
    vec3 _e589 = body;
    colour = mix(_e588, _e589, look.w);
    vec3 _e593 = colour;
    colour = (mix(_e593, sky, (fresnel * (1.0 - (look.w * 0.8)))) + vec3((spec * ((1.0 - look.w) + ((look.w * (1.0 - hot)) * 0.35)))));
    float _e614 = crack;
    float t_7_ = (hot * (0.7 + (0.3 * _e614)));
    vec3 _e620 = colour;
    float _e643 = glow;
    colour = (_e620 + ((mix(mix(vec3(0.45, 0.03, 0.0), vec3(1.0, 0.3, 0.03), smoothstep(0.0, 0.55, t_7_)), vec3(1.0, 0.75, 0.32), smoothstep(0.55, 1.0, t_7_)) * heat_1.x) * _e643));
    float _e649 = u0.origin.w;
    int circles = int((_e649 + 0.5));
    if ((circles > 0)) {
        int i_end8_ = min(circles, 2);
        bool loop_init_2 = true;
        while(true) {
            if (!loop_init_2) {
                int _e690 = i_3;
                i_3 = (_e690 + 1);
            }
            loop_init_2 = false;
            int _e661 = i_3;
            if ((_e661 < i_end8_)) {
            } else {
                break;
            }
            {
                int _e665 = i_3;
                vec4 circle = u0.boxes[(14 + _e665)];
                float far_2 = length((_e474.xz - circle.xy));
                if ((far_2 < (circle.z + circle.w))) {
                    float _e678 = keep;
                    keep = min(_e678, (0.4 * (1.0 - smoothstep((circle.z - circle.w), circle.z, far_2))));
                }
            }
        }
        float _e692 = edge;
        float _e693 = keep;
        edge = (_e692 * _e693);
        float _e695 = edge;
        if ((_e695 <= 0.0)) {
            if (true) {
                discard;
                Surface _tmp_return = Surface(vec4(0.0), 0.0);
                _fs2p_location0 = _tmp_return.colour;
                gl_FragDepth = _tmp_return.depth;
                return;
            }
        }
    }
    mat4x4 _e705 = u0.projection;
    float _e712 = u0.config.y;
    float _e713 = clip_depth((_e705 * vec4(_e46, 1.0)), _e712);
    vec3 _e714 = colour;
    float _e715 = alpha;
    float _e722 = edge;
    Surface _tmp_return = Surface(vec4(_e714, (clamp((_e715 + (fresnel * 0.5)), 0.0, 1.0) * _e722)), _e713);
    _fs2p_location0 = _tmp_return.colour;
    gl_FragDepth = _tmp_return.depth;
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Fluid {
    float4x4 view;
    float4x4 projection;
    float4 config;
    float4 camera;
    float4 light;
    float4 step_;
    float4 origin;
    float4 materials[16];
    float4 boxes[16];
};

struct Surface {
    float4 colour [[color(0)]];
    float depth [[depth(any)]];
};

struct ScreenCorner {
    float4 position [[position]];
    float2 ndc [[user(locn0)]];
};

inline __attribute__((always_inline)) float3 turned_back(float4x4 view, float3 v) {
    return float3(dot(view[0].xyz, v), dot(view[1].xyz, v), dot(view[2].xyz, v));
}

inline __attribute__((always_inline)) float3 inverse_of(float3 v) {
    return sign(v + float3(1e-12f)) / (abs(v) + float3(1e-9f));
}

inline __attribute__((always_inline)) float3 through_box(float3 before, float3 low, float3 high, float3 eye, float3 inverse, float back) {
    float3 a = (low - eye) * inverse;
    float3 b = (high - eye) * inverse;
    float3 near = min(a, b);
    float3 far = max(a, b);
    float enter = max(max(max(near.x, near.y), near.z), 1.0f);
    float leave = min(min(min(far.x, far.y), far.z), back);
    return select(before, float3(enter, leave, 1.0f), (enter <= leave) && (enter < before.x));
}

inline __attribute__((always_inline)) float clip_depth(float4 position, float zero_to_one) {
    float z = position.z / position.w;
    return select(z * 0.5f + 0.5f, z, zero_to_one > 0.5f);
}

struct screen_vertex_in {
    float2 corner [[attribute(0)]];
};

vertex ScreenCorner vs_main(screen_vertex_in in_ [[stage_in]]) {
    float2 corner = in_.corner;
    return ScreenCorner{float4(corner, 0.0f, 1.0f), corner};
}

inline __attribute__((always_inline)) float belongs(float4 s, float4 nearest, float limit) {
    return select(0.0f, 1.0f, (s.x > 0.0f) && (abs(s.x - nearest.x) < limit));
}

inline __attribute__((always_inline)) float4 surface_at(texture2d<float> surface, float2 q, float limit) {
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float2 t = q - float2(0.5f);
    int2 b = int2(int2(floor(t)));
    float2 f = t - float2(float2(b));
    float4 s00 = surface.read(uint2(clamp(b, int2(0), last)));
    float4 s10 = surface.read(uint2(clamp(b + int2(1, 0), int2(0), last)));
    float4 s01 = surface.read(uint2(clamp(b + int2(0, 1), int2(0), last)));
    float4 s11 = surface.read(uint2(clamp(b + int2(1, 1), int2(0), last)));
    float4 nearest = select(select(s11, s10, f.y < 0.5f), select(s01, s00, f.y < 0.5f), f.x < 0.5f);
    float cover = mix(mix(s00.w, s10.w, f.x), mix(s01.w, s11.w, f.x), f.y);
    if ((nearest.x <= 0.0f) || (cover < 0.5f)) {
        return float4(0.0f);
    }
    float w00 = (1.0f - f.x) * (1.0f - f.y) * belongs(s00, nearest, limit);
    float w10 = f.x * (1.0f - f.y) * belongs(s10, nearest, limit);
    float w01 = (1.0f - f.x) * f.y * belongs(s01, nearest, limit);
    float w11 = f.x * f.y * belongs(s11, nearest, limit);
    float4 v = (s00 * w00 + s10 * w10 + s01 * w01 + s11 * w11) / max(w00 + w10 + w01 + w11, 1e-6f);
    return float4(v.xy, nearest.z, cover);
}

inline __attribute__((always_inline)) float3 seen_at(float2 ndc, float depth, float4 fluid_camera, float origin) {
    float d = depth + origin;
    return float3(ndc.x * fluid_camera.x * d, ndc.y * fluid_camera.y * d, -d);
}

inline __attribute__((always_inline)) float3 random(float3 at) {
    float3 p = fract(at * float3(0.1031f, 0.103f, 0.0973f));
    p = p + dot(p, p.yxz + 33.33f);
    return fract((p.xxy + p.yxx) * p.zyx);
}

inline __attribute__((always_inline)) float cells(float3 p) {
    float3 i = floor(p);
    float3 f = fract(p);
    float first = float(8.0f);
    float second = float(8.0f);
    for (int k = 0, k_end5 = 27; k < k_end5; k++) {
        float3 g = float3(float((k % 3) - 1), float(((k / 3) % 3) - 1), float(k / 9 - 1));
        float3 r = g + random(i + g) - f;
        float d = dot(r, r);
        if (d < first) {
            second = first;
            first = d;
        } else if (d < second) {
            second = d;
        }
    }
    return sqrt(second) - sqrt(first);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 u = fract(p);
    float3 f = u * u * (3.0f - 2.0f * u);
    float a = random(i).x;
    float b = random(i + float3(1.0f, 0.0f, 0.0f)).x;
    float c = random(i + float3(0.0f, 1.0f, 0.0f)).x;
    float d = random(i + float3(1.0f, 1.0f, 0.0f)).x;
    float e = random(i + float3(0.0f, 0.0f, 1.0f)).x;
    float g = random(i + float3(1.0f, 0.0f, 1.0f)).x;
    float h = random(i + float3(0.0f, 1.0f, 1.0f)).x;
    float k = random(i + float3(1.0f, 1.0f, 1.0f)).x;
    return mix(mix(mix(a, b, f.x), mix(c, d, f.x), f.y), mix(mix(e, g, f.x), mix(h, k, f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float clouds(float3 p) {
    return noise(p) * 0.55f + noise(p * 2.03f + 3.1f) * 0.3f + noise(p * 4.1f + 7.7f) * 0.15f;
}

inline __attribute__((always_inline)) float3 lava(float t) {
    return mix(mix(float3(0.45f, 0.03f, 0.0f), float3(1.0f, 0.3f, 0.03f), smoothstep(0.0f, 0.55f, t)), float3(1.0f, 0.75f, 0.32f), smoothstep(0.55f, 1.0f, t));
}

fragment Surface fs_main(ScreenCorner corner [[stage_in]], constant Fluid& fluid [[buffer(1)]], texture2d<float> surface [[texture(0)]], texture2d<float> thickness [[texture(1)]], texture2d<float> scene [[texture(2)]]) {
    float scale = max(fluid.origin.y, 1.0f);
    float limit = fluid.config.x * 2.0f;
    float2 ndc = corner.ndc;
    float2 q = corner.position.xy / scale;
    float2 raw_x = dfdx(ndc) * scale;
    float2 raw_y = dfdy(ndc) * scale;
    int2 last = int2(int(surface.get_width()), int(surface.get_height())) - int2(1);
    float4 c = surface_at(surface, q, limit);
    if (c.w == 0.0f) {
        if (true) {
            discard_fragment();
            return Surface{float4(0.0f), 0.0f};
        }
    }
    float3 p = seen_at(ndc, c.x, fluid.camera, fluid.origin.x);
    float wide = fluid.config.x / ((c.x + fluid.origin.x) * fluid.camera.x) * fluid.camera.z * 0.5f / scale;
    float reach = clamp(wide * 0.5f, 1.0f, 6.0f);
    float4 right = surface_at(surface, q + float2(reach, 0.0f), limit);
    float4 left = surface_at(surface, q - float2(reach, 0.0f), limit);
    float4 up = surface_at(surface, q + float2(0.0f, reach), limit);
    float4 down = surface_at(surface, q - float2(0.0f, reach), limit);
    float2 dx = raw_x * reach;
    float2 dy = raw_y * reach;
    float3 to_right = select(float3(0.0f), seen_at(ndc + dx, right.x, fluid.camera, fluid.origin.x) - p, right.w > 0.0f);
    float3 to_left = select(float3(0.0f), p - seen_at(ndc - dx, left.x, fluid.camera, fluid.origin.x), left.w > 0.0f);
    float3 to_up = select(float3(0.0f), seen_at(ndc + dy, up.x, fluid.camera, fluid.origin.x) - p, up.w > 0.0f);
    float3 to_down = select(float3(0.0f), p - seen_at(ndc - dy, down.x, fluid.camera, fluid.origin.x), down.w > 0.0f);
    float3 across = select(to_right, to_left, (right.w == 0.0f) || ((left.w > 0.0f) && (abs(to_left.z) < abs(to_right.z))));
    float3 along = select(to_up, to_down, (up.w == 0.0f) || ((down.w > 0.0f) && (abs(to_down.z) < abs(to_up.z))));
    float3 view = normalize(-p);
    float3 normal = cross(across, along);
    if (dot(normal, normal) > 1e-20f) {
        normal = normalize(normal);
    } else {
        normal = view;
    }
    if (dot(normal, view) < 0.0f) {
        normal = -normal;
    }
    int material = int(c.z + 0.5f);
    float4 look = fluid.materials[material * 2];
    float4 heat = fluid.materials[material * 2 + 1];
    float4 t = thickness.read(uint2(clamp(int2(int2(q)), int2(0), last)));
    for (int k = 0, k_end6 = 12; k < k_end6; k++) {
        bool inner = k < 6;
        float angle = float(k) * 1.0471976f + select(0.5235988f, 0.0f, inner);
        float far = max(wide * select(1.5f, 0.75f, inner), select(2.0f, 1.0f, inner));
        t = t + thickness.read(uint2(clamp(int2(int2(q + float2(cos(angle), sin(angle)) * far)), int2(0), last)));
    }
    t = t / 13.0f;
    float thick = t.w;
    float3 tint = select(look.xyz, t.xyz / max(thick, 1e-30f), thick > 0.0f);
    float edge = smoothstep(0.5f, 0.62f, c.w);
    float3 sun = normalize(fluid.light.xyz);
    float3 middle = normalize(sun + view);
    float lit = max(dot(normal, sun), 0.0f);
    float facing = max(dot(normal, view), 0.0f);
    float shine = max(dot(normal, middle), 0.0f);
    float spec = powr(shine, 512.0f) * 3.0f + powr(shine, 48.0f) * 0.25f;
    float fresnel = 0.02f + 0.98f * powr(1.0f - facing, 5.0f);
    float high = clamp(reflect(-view, normal).y * 0.5f + 0.5f, 0.0f, 1.0f);
    float3 sky = mix(float3(0.42f, 0.46f, 0.5f), mix(float3(0.62f, 0.74f, 0.88f), float3(0.36f, 0.55f, 0.86f), high), smoothstep(0.35f, 0.7f, high));
    float3 through = exp((-(float3(1.0f) - tint)) * heat.w * thick);
    float3 deep = tint * 0.42f * (fluid.light.w + 0.6f * lit);
    float3 behind = mix(deep, tint * (fluid.light.w + 0.4f * lit), 0.35f);
    float alpha = max(look.w, 1.0f - exp((-thick) * heat.w * 0.5f));
    if (fluid.step_.z > 0.5f) {
        int2 bent = clamp(int2(int2(corner.position.xy)) + int2(int2(normal.xy * fluid.step_.w * min(thick * 4.0f, 1.0f))), int2(0), int2(int(scene.get_width()), int(scene.get_height())) - int2(1));
        behind = scene.read(uint2(bent)).xyz * through + deep * (float3(1.0f) - through);
        alpha = 1.0f;
    }
    float hot = select(0.0f, clamp((c.y - heat.z) / (heat.y - heat.z), 0.0f, 1.0f), heat.y > heat.z);
    float3 world = turned_back(fluid.view, p - fluid.view[3].xyz);
    float3 body = look.xyz * (fluid.light.w + lit);
    float crack = float(0.0f);
    float glow = float(0.0f);
    if (look.w > 0.5f) {
        float e = cells(world * 1.8f + 0.35f * float3(clouds(world * 2.3f), clouds(world * 2.3f + 5.2f), clouds(world * 2.3f + 9.7f)));
        if (heat.x > 0.001f) {
            float cloud = clouds(world * 1.7f);
            float melt = smoothstep(0.62f, 0.9f, hot + 0.18f * (cloud - 0.5f));
            crack = (1.0f - smoothstep(0.0f, 0.015f + 0.09f * hot, e)) * smoothstep(0.3f, 0.55f, cloud + 0.25f * hot) * hot * (1.0f - melt);
            body = body * ((1.0f - melt) * (1.0f - 0.6f * crack));
            glow = melt * (0.8f + 0.5f * cloud) * hot + crack * 1.3f + hot * hot * hot * 0.06f;
        } else {
            body = body * (0.9f + 0.14f * smoothstep(0.05f, 0.6f, e) + 0.05f * sin(dot(world, float3(9.1f, 7.3f, 8.7f))));
        }
    }
    float3 colour = mix(behind, body, look.w);
    colour = mix(colour, sky, fresnel * (1.0f - look.w * 0.8f)) + float3(spec * (1.0f - look.w + look.w * (1.0f - hot) * 0.35f));
    colour = colour + lava(hot * (0.7f + 0.3f * crack)) * heat.x * glow;
    int circles = int(fluid.origin.w + 0.5f);
    if (circles > 0) {
        float keep = float(1.0f);
        for (int i = 0, i_end7 = min(circles, 2); i < i_end7; i++) {
            float4 circle = fluid.boxes[14 + i];
            float far = length(world.xz - circle.xy);
            if (far < circle.z + circle.w) {
                keep = min(keep, 0.4f * (1.0f - smoothstep(circle.z - circle.w, circle.z, far)));
            }
        }
        edge *= keep;
        if (edge <= 0.0f) {
            if (true) {
                discard_fragment();
                return Surface{float4(0.0f), 0.0f};
            }
        }
    }
    float depth = clip_depth(fluid.projection * float4(p, 1.0f), fluid.config.y);
    return Surface{float4(colour, clamp(alpha + fresnel * 0.5f, 0.0f, 1.0f) * edge), depth};
}
)");

} // namespace composite

} // namespace nemi::render::liqua_draw
