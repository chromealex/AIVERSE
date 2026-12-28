// Made by tools/fledge/shaders.py from particle_volumes.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::particle_volumes {

inline constexpr const char* kVertex = R"(
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 axes;
    vec4 noise;
    vec4 light;
    vec4 light_colour;
    vec4 shadow;
    mat4x4 back;
    vec4 depth;
    vec4 detail;
    vec4 bricks;
    vec4 tint;
};
struct Corner {
    vec4 position;
    vec3 world;
    uvec4 ball;
    uvec4 colour;
    uint age;
};
layout(std140) uniform U0 { View u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec2 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
smooth out vec3 _vs2fs_location0;
flat out uvec4 _vs2fs_location1;
flat out uvec4 _vs2fs_location2;
flat out uint _vs2fs_location3;

float reach_of(vec3 axes, int shape) {
    if ((shape == 2)) {
        return length(axes);
    }
    float widest = max(axes.x, max(axes.y, axes.z));
    if ((shape == 3)) {
        return (widest + axes.y);
    }
    return widest;
}

uvec4 bits(vec4 v) {
    return uvec4(floatBitsToUint(v.x), floatBitsToUint(v.y), floatBitsToUint(v.z), floatBitsToUint(v.w));
}

void main() {
    vec3 center = _p2vs_location0;
    vec2 size = _p2vs_location1;
    vec4 tint = _p2vs_location2;
    uint index_in = uint(gl_VertexID);
    Corner out_ = Corner(vec4(0.0), vec3(0.0), uvec4(0u), uvec4(0u), 0u);
    int index = int(index_in);
    View view_3 = u0;
    float base = max(size.x, 0.0001);
    float _e15 = reach_of(view_3.axes.xyz, int(view_3.look.w));
    float r = (base * _e15);
    vec3 delta = (center - view_3.camera.xyz);
    float d = length(delta);
    vec4 c = vec4(tint.xyz, (tint.w * view_3.tint.w));
    int n = (index & 3);
    vec2 q_2 = vec2((((n == 1) || (n == 2)) ? 1.0 : -1.0), ((n > 1) ? 1.0 : -1.0));
    uvec4 _e49 = bits(vec4(center, base));
    uvec4 _e50 = bits(c);
    out_ = Corner(vec4(2.0, 2.0, 2.0, 1.0), center, _e49, _e50, floatBitsToUint(size.y));
    mat4x4 m_1 = view_3.projection;
    if (((view_3.shadow.w > 0.5) && (c.w > 0.0))) {
        vec4 row_1 = vec4(m_1[0].w, m_1[1].w, m_1[2].w, m_1[3].w);
        vec4 near = (vec4(m_1[0].z, m_1[1].z, m_1[2].z, m_1[3].z) + ((view_3.depth.z > 1.5) ? row_1 : vec4(0.0)));
        if ((((d <= (r * 1.01)) || (length(row_1.xyz) < 1e-6)) || (dot(near, vec4(center, 1.0)) <= (r * length(near.xyz))))) {
            out_.position = vec4(q_2, 0.0, 1.0);
            Corner _e110 = out_;
            gl_Position = _e110.position;
            _vs2fs_location0 = _e110.world;
            _vs2fs_location1 = _e110.ball;
            _vs2fs_location2 = _e110.colour;
            _vs2fs_location3 = _e110.age;
            return;
        }
    }
    if (((d <= (r * 1.01)) || (c.w <= 0.0))) {
        Corner _e118 = out_;
        gl_Position = _e118.position;
        _vs2fs_location0 = _e118.world;
        _vs2fs_location1 = _e118.ball;
        _vs2fs_location2 = _e118.colour;
        _vs2fs_location3 = _e118.age;
        return;
    }
    vec3 way_1 = (delta / vec3(d));
    vec3 right = normalize(cross(((abs(way_1.y) < 0.95) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0)), way_1));
    vec3 up = cross(way_1, right);
    out_.world = (center + (((r * d) / sqrt(((d * d) - (r * r)))) * ((right * q_2.x) + (up * q_2.y))));
    vec3 _e153 = out_.world;
    out_.position = (m_1 * vec4(_e153, 1.0));
    Corner _e157 = out_;
    gl_Position = _e157.position;
    _vs2fs_location0 = _e157.world;
    _vs2fs_location1 = _e157.ball;
    _vs2fs_location2 = _e157.colour;
    _vs2fs_location3 = _e157.age;
    return;
}
)";

inline constexpr const char* kFragment = R"(
#if NEMI_HDR
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 axes;
    vec4 noise;
    vec4 light;
    vec4 light_colour;
    vec4 shadow;
    mat4x4 back;
    vec4 depth;
    vec4 detail;
    vec4 bricks;
    vec4 tint;
};
struct Corner {
    vec4 position;
    vec3 world;
    uvec4 ball;
    uvec4 colour;
    uint age;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler3D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec3 _vs2fs_location0;
flat in uvec4 _vs2fs_location1;
flat in uvec4 _vs2fs_location2;
flat in uint _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float reach_of(vec3 axes, int shape) {
    if ((shape == 2)) {
        return length(axes);
    }
    float widest = max(axes.x, max(axes.y, axes.z));
    if ((shape == 3)) {
        return (widest + axes.y);
    }
    return widest;
}

vec4 of_bits(uvec4 v_1) {
    return vec4(uintBitsToFloat(v_1.x), uintBitsToFloat(v_1.y), uintBitsToFloat(v_1.z), uintBitsToFloat(v_1.w));
}

float detail_of(vec3 center_1, float radius, View view) {
    if ((view.detail.x < 0.5)) {
        return 1.0;
    }
    mat4x4 m = view.projection;
    vec4 clip = (m * vec4(center_1, 1.0));
    vec3 w = vec3(m[0].w, m[1].w, m[2].w);
    float least = (clip.w - (radius * length(w)));
    if ((least <= max(1e-5, (clip.w * 1e-5)))) {
        return 1.0;
    }
    vec2 ndc = (clip.xy / vec2(clip.w));
    vec3 x = vec3(m[0].x, m[1].x, m[2].x);
    vec3 y = vec3(m[0].y, m[1].y, m[2].y);
    return smoothstep(view.detail.z, view.detail.w, ((radius * max((length((x - (ndc.x * w))) * view.depth.x), (length((y - (ndc.y * w))) * view.depth.y))) / least));
}

float shape_density(vec3 p, int shape_1) {
    vec3 q = vec3(0.0);
    q = p;
    if ((shape_1 == 2)) {
        vec3 _e5 = q;
        q = abs(_e5);
        float _e8 = q.x;
        float _e10 = q.y;
        float _e12 = q.z;
        return max(0.0, (1.0 - max(_e8, max(_e10, _e12))));
    }
    if ((shape_1 == 3)) {
        float _e23 = q.y;
        float _e25 = q.y;
        q.y = (_e23 - clamp(_e25, -1.0, 1.0));
    }
    vec3 _e30 = q;
    vec3 _e31 = q;
    return max(0.0, (1.0 - dot(_e30, _e31)));
}

float random(vec3 p_1) {
    return fract((sin(dot(p_1, vec3(127.1, 311.7, 74.7))) * 43758.547));
}

float stored(vec3 texel, float frame, View view_1, highp sampler3D density, highp sampler2D bricks) {
    float side = view_1.axes.w;
    if ((view_1.bricks.x < 0.5)) {
        vec4 _e24 = textureLod(density, vec3(vec3((texel.xy / vec2(side)), ((texel.z + (frame * side)) / (side * view_1.camera.w)))), 0.0);
        return _e24.x;
    }
    uint row = uint(view_1.bricks.x);
    vec3 p_3 = (texel - vec3(0.5));
    uvec3 brick = min(uvec3(uvec3((p_3 / vec3(4.0)))), uvec3((row - 1u)));
    vec4 raw = texelFetch(bricks, ivec2(ivec2(uvec2(((brick.y * row) + brick.x), ((uint(frame) * row) + brick.z)))), 0);
    uvec3 b = uvec3(uvec3(floor(((raw.xyz * 255.0) + vec3(0.5)))));
    uint number = ((b.x + (b.y << 8u)) + (b.z << 16u));
    if ((number == 0u)) {
        return 0.0;
    }
    uint id = (number - 1u);
    uint across = uint(view_1.bricks.y);
    uint down = uint(view_1.bricks.z);
    uint _e84 = (id / across);
    vec3 at = ((((vec3(vec3(uvec3((id - across * (id / across)), (_e84 - down * (_e84 / down)), (id / (across * down))))) * 6.0) + p_3) - (vec3(vec3(brick)) * 4.0)) + vec3(1.5));
    vec4 _e108 = textureLod(density, vec3((at / (view_1.bricks.yzw * 6.0))), 0.0);
    return _e108.x;
}

float density_at(vec3 q_1, vec4 ball, float thick, float age, View view_2, highp sampler3D density_1, highp sampler2D bricks_1) {
    float value = 0.0;
    vec3 p_2 = vec3(0.0);
    float sum = 0.0;
    float weight = 0.5;
    float total = 0.0;
    int i_1 = 0;
    int shape_2 = int(view_2.look.w);
    float _e11 = shape_density(q_1, shape_2);
    value = _e11;
    float _e13 = value;
    if (((_e13 > 0.0) && (view_2.noise.y > 0.0))) {
        p_2 = ((q_1 * view_2.noise.x) + (fract((ball.xyz * 0.071)) * 19.0));
        int i_end1_ = int(view_2.noise.z);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e131 = i_1;
                i_1 = (_e131 + 1);
            }
            loop_init = false;
            int _e43 = i_1;
            if ((_e43 < i_end1_)) {
            } else {
                break;
            }
            {
                vec3 p_2_ = p_2;
                vec3 a_3_ = floor(p_2_);
                vec3 g_4_ = (p_2_ - a_3_);
                vec3 f_5_ = ((g_4_ * g_4_) * (vec3(3.0) - (2.0 * g_4_)));
                float _e55 = sum;
                float _e56 = random(a_3_);
                float _e62 = random((a_3_ + vec3(1.0, 0.0, 0.0)));
                float _e70 = random((a_3_ + vec3(0.0, 1.0, 0.0)));
                float _e76 = random((a_3_ + vec3(1.0, 1.0, 0.0)));
                float _e86 = random((a_3_ + vec3(0.0, 0.0, 1.0)));
                float _e92 = random((a_3_ + vec3(1.0, 0.0, 1.0)));
                float _e100 = random((a_3_ + vec3(0.0, 1.0, 1.0)));
                float _e106 = random((a_3_ + vec3(1.0, 1.0, 1.0)));
                float _e113 = weight;
                sum = (_e55 + (mix(mix(mix(_e56, _e62, f_5_.x), mix(_e70, _e76, f_5_.x), f_5_.y), mix(mix(_e86, _e92, f_5_.x), mix(_e100, _e106, f_5_.x), f_5_.y), f_5_.z) * _e113));
                float _e116 = total;
                float _e117 = weight;
                total = (_e116 + _e117);
                vec3 _e119 = p_2;
                p_2 = ((_e119 * 2.03) + vec3(13.7, 5.1, 9.2));
                float _e127 = weight;
                weight = (_e127 * 0.5);
            }
        }
        float _e133 = value;
        float _e134 = sum;
        float _e135 = total;
        value = (_e133 * mix(1.0, (_e134 / max(_e135, 0.0001)), view_2.noise.y));
    }
    float _e144 = value;
    value = (_e144 * (view_2.look.x * thick));
    if ((view_2.axes.w > 0.5)) {
        vec3 place = clamp((((q_1 / vec3(1.0, ((shape_2 == 3) ? 2.0 : 1.0), 1.0)) * 0.5) + vec3(0.5)), vec3(0.0), vec3(1.0));
        vec3 texel_1 = ((place * (view_2.axes.w - 1.0)) + vec3(0.5));
        float f = (clamp(age, 0.0, 1.0) * (view_2.camera.w - 1.0));
        float a = floor(f);
        float _e189 = value;
        float _e190 = stored(texel_1, a, view_2, density_1, bricks_1);
        float _e198 = stored(texel_1, min((a + 1.0), (view_2.camera.w - 1.0)), view_2, density_1, bricks_1);
        value = (_e189 * mix(_e190, _e198, (f - a)));
    }
    float _e202 = value;
    return _e202;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    vec3 way = vec3(0.0);
    vec3 from = vec3(0.0);
    float reach = 100000000.0;
    float clear = 1.0;
    vec3 rgb = vec3(0.0);
    vec3 own = vec3(0.0);
    int i = 0;
    float before = 0.0;
    int j = 0;
    View view_3 = u0;
    vec4 _e4 = of_bits(corner.ball);
    vec4 _e6 = of_bits(corner.colour);
    float age_1 = uintBitsToFloat(corner.age);
    way = normalize((corner.world - view_3.camera.xyz));
    from = (view_3.camera.xyz - _e4.xyz);
    if ((view_3.shadow.w > 0.5)) {
        ivec2 pixel = ivec2(ivec2(corner.position.xy));
        if (((pixel.x >= int(view_3.depth.x)) || (pixel.y >= int(view_3.depth.y)))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec4 _e46 = texelFetch(tex1, pixel, 0);
        float depth = _e46.x;
        if (!(((depth >= 0.0) && (depth <= 1.0)))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec2 screen = ((vec2(vec2(pixel)) + vec2(0.5)) / view_3.depth.xy);
        vec2 ndc_1 = ((vec2(screen.x, ((view_3.depth.w > 0.5) ? (1.0 - screen.y) : screen.y)) * 2.0) - vec2(1.0));
        vec4 near = (view_3.back * vec4(ndc_1, (1.0 - view_3.depth.z), 1.0));
        vec4 end = (view_3.back * vec4(ndc_1, (((min(depth, 0.99999) * view_3.depth.z) + 1.0) - view_3.depth.z), 1.0));
        if (((abs(near.w) < 1e-8) || (abs(end.w) < 1e-8))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec3 eye = (near.xyz / vec3(near.w));
        vec3 delta = ((end.xyz / vec3(end.w)) - eye);
        reach = length(delta);
        float _e125 = reach;
        if (!((_e125 > 1e-6))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        float _e132 = reach;
        way = (delta / vec3(_e132));
        from = (eye - _e4.xyz);
    }
    vec3 axes_1 = (_e4.w * view_3.axes.xyz);
    float _e147 = reach_of(view_3.axes.xyz, int(view_3.look.w));
    float r = (_e4.w * _e147);
    vec3 _e149 = from;
    vec3 _e150 = way;
    float b_1 = dot(_e149, _e150);
    vec3 _e153 = from;
    vec3 _e154 = from;
    float inside = (((b_1 * b_1) - dot(_e153, _e154)) + (r * r));
    if (((inside <= 0.0) || (_e6.w <= 0.0))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float t0_ = max(0.0, (-(b_1) - sqrt(inside)));
    float _e173 = reach;
    float t1_ = min(_e173, (-(b_1) + sqrt(inside)));
    if ((t1_ <= t0_)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e183 = detail_of(_e4.xyz, r, view_3);
    int i_end10_ = int(clamp(floor((mix(view_3.detail.y, view_3.look.z, _e183) + 0.5)), 4.0, 32.0));
    float ds = ((t1_ - t0_) / float(i_end10_));
    own = _e6.xyz;
    {
        vec3 display_6_ = own;
        vec3 c_7_ = max(display_6_, vec3(0.0));
        vec3 low_8_ = (c_7_ / vec3(12.92));
        vec3 high_9_ = pow(((c_7_ + vec3(0.055)) / vec3(1.055)), vec3(2.4));
        own = vec3(((c_7_.x <= 0.04045) ? low_8_.x : high_9_.x), ((c_7_.y <= 0.04045) ? low_8_.y : high_9_.y), ((c_7_.z <= 0.04045) ? low_8_.z : high_9_.z));
    }
    vec3 _e241 = own;
    own = (_e241 * view_3.tint.xyz);
    vec3 light = view_3.light.xyz;
    int j_end11_ = int(floor(((view_3.shadow.x * _e183) + 0.5)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e381 = i;
            i = (_e381 + 1);
        }
        loop_init_1 = false;
        int _e256 = i;
        if ((_e256 < i_end10_)) {
        } else {
            break;
        }
        {
            vec3 _e258 = from;
            vec3 _e259 = way;
            int _e260 = i;
            vec3 at_1 = (_e258 + (_e259 * (t0_ + ((float(_e260) + 0.5) * ds))));
            float _e273 = density_at((at_1 / axes_1), _e4, _e6.w, age_1, view_3, tex0, tex2);
            if ((_e273 <= 0.0)) {
                continue;
            }
            float alpha = (1.0 - exp((-(_e273) * ds)));
            float lb = dot(at_1, light);
            float out_1 = max(0.0, (-(lb) + sqrt(max(0.0, (((lb * lb) - dot(at_1, at_1)) + (r * r))))));
            before = 0.0;
            if (((j_end11_ > 0) && (out_1 > 0.0))) {
                float dl = (out_1 / float(j_end11_));
                j = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e324 = j;
                        j = (_e324 + 1);
                    }
                    loop_init_2 = false;
                    int _e305 = j;
                    if ((_e305 < j_end11_)) {
                    } else {
                        break;
                    }
                    {
                        float _e307 = before;
                        int _e308 = j;
                        float _e320 = density_at(((at_1 + (light * ((float(_e308) + 0.5) * dl))) / axes_1), _e4, _e6.w, age_1, view_3, tex0, tex2);
)"
R"(                        before = (_e307 + (_e320 * dl));
                    }
                }
            }
            vec3 _e326 = way;
            float c_12_ = dot(_e326, light);
            float g_13_ = view_3.shadow.z;
            float d_14_ = max(0.01, ((1.0 + (g_13_ * g_13_)) - ((2.0 * g_13_) * c_12_)));
            float _e346 = before;
            vec3 lit = (vec3(view_3.light_colour.w) + (view_3.light_colour.xyz * ((view_3.light.w * exp((-(_e346) * view_3.shadow.y))) * ((1.0 - (g_13_ * g_13_)) / (d_14_ * sqrt(d_14_))))));
            vec3 _e362 = rgb;
            float _e363 = clear;
            vec3 _e365 = own;
            rgb = (_e362 + (((_e363 * alpha) * _e365) * (lit + vec3(view_3.look.y))));
            float _e373 = clear;
            clear = (_e373 * (1.0 - alpha));
            float _e377 = clear;
            if ((_e377 < 0.001)) {
                break;
            }
        }
    }
    float fog = (1.0 - exp((-(length((_e4.xyz - view_3.camera.xyz))) * view_3.fog.w)));
    vec3 _e395 = rgb;
    float _e398 = clear;
    float _e403 = clear;
    _fs2p_location0 = vec4(mix(_e395, (view_3.fog.xyz * (1.0 - _e398)), fog), (1.0 - _e403));
    return;
}
#else
struct View {
    mat4x4 projection;
    vec4 fog;
    vec4 camera;
    vec4 look;
    vec4 axes;
    vec4 noise;
    vec4 light;
    vec4 light_colour;
    vec4 shadow;
    mat4x4 back;
    vec4 depth;
    vec4 detail;
    vec4 bricks;
    vec4 tint;
};
struct Corner {
    vec4 position;
    vec3 world;
    uvec4 ball;
    uvec4 colour;
    uint age;
};
layout(std140) uniform U0 { View u0; };

uniform highp sampler3D tex0;

uniform highp sampler2D tex1;

uniform highp sampler2D tex2;

smooth in vec3 _vs2fs_location0;
flat in uvec4 _vs2fs_location1;
flat in uvec4 _vs2fs_location2;
flat in uint _vs2fs_location3;
layout(location = 0) out vec4 _fs2p_location0;

float reach_of(vec3 axes, int shape) {
    if ((shape == 2)) {
        return length(axes);
    }
    float widest = max(axes.x, max(axes.y, axes.z));
    if ((shape == 3)) {
        return (widest + axes.y);
    }
    return widest;
}

vec4 of_bits(uvec4 v_1) {
    return vec4(uintBitsToFloat(v_1.x), uintBitsToFloat(v_1.y), uintBitsToFloat(v_1.z), uintBitsToFloat(v_1.w));
}

float detail_of(vec3 center_1, float radius, View view) {
    if ((view.detail.x < 0.5)) {
        return 1.0;
    }
    mat4x4 m = view.projection;
    vec4 clip = (m * vec4(center_1, 1.0));
    vec3 w = vec3(m[0].w, m[1].w, m[2].w);
    float least = (clip.w - (radius * length(w)));
    if ((least <= max(1e-5, (clip.w * 1e-5)))) {
        return 1.0;
    }
    vec2 ndc = (clip.xy / vec2(clip.w));
    vec3 x = vec3(m[0].x, m[1].x, m[2].x);
    vec3 y = vec3(m[0].y, m[1].y, m[2].y);
    return smoothstep(view.detail.z, view.detail.w, ((radius * max((length((x - (ndc.x * w))) * view.depth.x), (length((y - (ndc.y * w))) * view.depth.y))) / least));
}

float shape_density(vec3 p, int shape_1) {
    vec3 q = vec3(0.0);
    q = p;
    if ((shape_1 == 2)) {
        vec3 _e5 = q;
        q = abs(_e5);
        float _e8 = q.x;
        float _e10 = q.y;
        float _e12 = q.z;
        return max(0.0, (1.0 - max(_e8, max(_e10, _e12))));
    }
    if ((shape_1 == 3)) {
        float _e23 = q.y;
        float _e25 = q.y;
        q.y = (_e23 - clamp(_e25, -1.0, 1.0));
    }
    vec3 _e30 = q;
    vec3 _e31 = q;
    return max(0.0, (1.0 - dot(_e30, _e31)));
}

float random(vec3 p_1) {
    return fract((sin(dot(p_1, vec3(127.1, 311.7, 74.7))) * 43758.547));
}

float stored(vec3 texel, float frame, View view_1, highp sampler3D density, highp sampler2D bricks) {
    float side = view_1.axes.w;
    if ((view_1.bricks.x < 0.5)) {
        vec4 _e24 = textureLod(density, vec3(vec3((texel.xy / vec2(side)), ((texel.z + (frame * side)) / (side * view_1.camera.w)))), 0.0);
        return _e24.x;
    }
    uint row = uint(view_1.bricks.x);
    vec3 p_3 = (texel - vec3(0.5));
    uvec3 brick = min(uvec3(uvec3((p_3 / vec3(4.0)))), uvec3((row - 1u)));
    vec4 raw = texelFetch(bricks, ivec2(ivec2(uvec2(((brick.y * row) + brick.x), ((uint(frame) * row) + brick.z)))), 0);
    uvec3 b = uvec3(uvec3(floor(((raw.xyz * 255.0) + vec3(0.5)))));
    uint number = ((b.x + (b.y << 8u)) + (b.z << 16u));
    if ((number == 0u)) {
        return 0.0;
    }
    uint id = (number - 1u);
    uint across = uint(view_1.bricks.y);
    uint down = uint(view_1.bricks.z);
    uint _e84 = (id / across);
    vec3 at = ((((vec3(vec3(uvec3((id - across * (id / across)), (_e84 - down * (_e84 / down)), (id / (across * down))))) * 6.0) + p_3) - (vec3(vec3(brick)) * 4.0)) + vec3(1.5));
    vec4 _e108 = textureLod(density, vec3((at / (view_1.bricks.yzw * 6.0))), 0.0);
    return _e108.x;
}

float density_at(vec3 q_1, vec4 ball, float thick, float age, View view_2, highp sampler3D density_1, highp sampler2D bricks_1) {
    float value = 0.0;
    vec3 p_2 = vec3(0.0);
    float sum = 0.0;
    float weight = 0.5;
    float total = 0.0;
    int i_1 = 0;
    int shape_2 = int(view_2.look.w);
    float _e11 = shape_density(q_1, shape_2);
    value = _e11;
    float _e13 = value;
    if (((_e13 > 0.0) && (view_2.noise.y > 0.0))) {
        p_2 = ((q_1 * view_2.noise.x) + (fract((ball.xyz * 0.071)) * 19.0));
        int i_end1_ = int(view_2.noise.z);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e131 = i_1;
                i_1 = (_e131 + 1);
            }
            loop_init = false;
            int _e43 = i_1;
            if ((_e43 < i_end1_)) {
            } else {
                break;
            }
            {
                vec3 p_2_ = p_2;
                vec3 a_3_ = floor(p_2_);
                vec3 g_4_ = (p_2_ - a_3_);
                vec3 f_5_ = ((g_4_ * g_4_) * (vec3(3.0) - (2.0 * g_4_)));
                float _e55 = sum;
                float _e56 = random(a_3_);
                float _e62 = random((a_3_ + vec3(1.0, 0.0, 0.0)));
                float _e70 = random((a_3_ + vec3(0.0, 1.0, 0.0)));
                float _e76 = random((a_3_ + vec3(1.0, 1.0, 0.0)));
                float _e86 = random((a_3_ + vec3(0.0, 0.0, 1.0)));
                float _e92 = random((a_3_ + vec3(1.0, 0.0, 1.0)));
                float _e100 = random((a_3_ + vec3(0.0, 1.0, 1.0)));
                float _e106 = random((a_3_ + vec3(1.0, 1.0, 1.0)));
                float _e113 = weight;
                sum = (_e55 + (mix(mix(mix(_e56, _e62, f_5_.x), mix(_e70, _e76, f_5_.x), f_5_.y), mix(mix(_e86, _e92, f_5_.x), mix(_e100, _e106, f_5_.x), f_5_.y), f_5_.z) * _e113));
                float _e116 = total;
                float _e117 = weight;
                total = (_e116 + _e117);
                vec3 _e119 = p_2;
                p_2 = ((_e119 * 2.03) + vec3(13.7, 5.1, 9.2));
                float _e127 = weight;
                weight = (_e127 * 0.5);
            }
        }
        float _e133 = value;
        float _e134 = sum;
        float _e135 = total;
        value = (_e133 * mix(1.0, (_e134 / max(_e135, 0.0001)), view_2.noise.y));
    }
    float _e144 = value;
    value = (_e144 * (view_2.look.x * thick));
    if ((view_2.axes.w > 0.5)) {
        vec3 place = clamp((((q_1 / vec3(1.0, ((shape_2 == 3) ? 2.0 : 1.0), 1.0)) * 0.5) + vec3(0.5)), vec3(0.0), vec3(1.0));
        vec3 texel_1 = ((place * (view_2.axes.w - 1.0)) + vec3(0.5));
        float f = (clamp(age, 0.0, 1.0) * (view_2.camera.w - 1.0));
        float a = floor(f);
        float _e189 = value;
        float _e190 = stored(texel_1, a, view_2, density_1, bricks_1);
        float _e198 = stored(texel_1, min((a + 1.0), (view_2.camera.w - 1.0)), view_2, density_1, bricks_1);
        value = (_e189 * mix(_e190, _e198, (f - a)));
    }
    float _e202 = value;
    return _e202;
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0, _vs2fs_location1, _vs2fs_location2, _vs2fs_location3);
    vec3 way = vec3(0.0);
    vec3 from = vec3(0.0);
    float reach = 100000000.0;
    float clear = 1.0;
    vec3 rgb = vec3(0.0);
    vec3 own = vec3(0.0);
    int i = 0;
    float before = 0.0;
    int j = 0;
    View view_3 = u0;
    vec4 _e4 = of_bits(corner.ball);
    vec4 _e6 = of_bits(corner.colour);
    float age_1 = uintBitsToFloat(corner.age);
    way = normalize((corner.world - view_3.camera.xyz));
    from = (view_3.camera.xyz - _e4.xyz);
    if ((view_3.shadow.w > 0.5)) {
        ivec2 pixel = ivec2(ivec2(corner.position.xy));
        if (((pixel.x >= int(view_3.depth.x)) || (pixel.y >= int(view_3.depth.y)))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec4 _e46 = texelFetch(tex1, pixel, 0);
        float depth = _e46.x;
        if (!(((depth >= 0.0) && (depth <= 1.0)))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec2 screen = ((vec2(vec2(pixel)) + vec2(0.5)) / view_3.depth.xy);
        vec2 ndc_1 = ((vec2(screen.x, ((view_3.depth.w > 0.5) ? (1.0 - screen.y) : screen.y)) * 2.0) - vec2(1.0));
        vec4 near = (view_3.back * vec4(ndc_1, (1.0 - view_3.depth.z), 1.0));
        vec4 end = (view_3.back * vec4(ndc_1, (((min(depth, 0.99999) * view_3.depth.z) + 1.0) - view_3.depth.z), 1.0));
        if (((abs(near.w) < 1e-8) || (abs(end.w) < 1e-8))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        vec3 eye = (near.xyz / vec3(near.w));
        vec3 delta = ((end.xyz / vec3(end.w)) - eye);
        reach = length(delta);
        float _e125 = reach;
        if (!((_e125 > 1e-6))) {
            if (true) {
                discard;
                _fs2p_location0 = vec4(0.0);
                return;
            }
        }
        float _e132 = reach;
        way = (delta / vec3(_e132));
        from = (eye - _e4.xyz);
    }
    vec3 axes_1 = (_e4.w * view_3.axes.xyz);
    float _e147 = reach_of(view_3.axes.xyz, int(view_3.look.w));
    float r = (_e4.w * _e147);
    vec3 _e149 = from;
    vec3 _e150 = way;
    float b_1 = dot(_e149, _e150);
    vec3 _e153 = from;
    vec3 _e154 = from;
    float inside = (((b_1 * b_1) - dot(_e153, _e154)) + (r * r));
    if (((inside <= 0.0) || (_e6.w <= 0.0))) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float t0_ = max(0.0, (-(b_1) - sqrt(inside)));
    float _e173 = reach;
    float t1_ = min(_e173, (-(b_1) + sqrt(inside)));
    if ((t1_ <= t0_)) {
        if (true) {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float _e183 = detail_of(_e4.xyz, r, view_3);
    int i_end6_ = int(clamp(floor((mix(view_3.detail.y, view_3.look.z, _e183) + 0.5)), 4.0, 32.0));
    float ds = ((t1_ - t0_) / float(i_end6_));
    own = _e6.xyz;
    vec3 _e207 = own;
    own = (_e207 * view_3.tint.xyz);
    vec3 light = view_3.light.xyz;
    int j_end7_ = int(floor(((view_3.shadow.x * _e183) + 0.5)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e347 = i;
            i = (_e347 + 1);
        }
        loop_init_1 = false;
        int _e222 = i;
        if ((_e222 < i_end6_)) {
        } else {
            break;
        }
        {
            vec3 _e224 = from;
            vec3 _e225 = way;
            int _e226 = i;
            vec3 at_1 = (_e224 + (_e225 * (t0_ + ((float(_e226) + 0.5) * ds))));
            float _e239 = density_at((at_1 / axes_1), _e4, _e6.w, age_1, view_3, tex0, tex2);
            if ((_e239 <= 0.0)) {
                continue;
            }
            float alpha = (1.0 - exp((-(_e239) * ds)));
            float lb = dot(at_1, light);
            float out_1 = max(0.0, (-(lb) + sqrt(max(0.0, (((lb * lb) - dot(at_1, at_1)) + (r * r))))));
            before = 0.0;
)"
R"(            if (((j_end7_ > 0) && (out_1 > 0.0))) {
                float dl = (out_1 / float(j_end7_));
                j = 0;
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e290 = j;
                        j = (_e290 + 1);
                    }
                    loop_init_2 = false;
                    int _e271 = j;
                    if ((_e271 < j_end7_)) {
                    } else {
                        break;
                    }
                    {
                        float _e273 = before;
                        int _e274 = j;
                        float _e286 = density_at(((at_1 + (light * ((float(_e274) + 0.5) * dl))) / axes_1), _e4, _e6.w, age_1, view_3, tex0, tex2);
                        before = (_e273 + (_e286 * dl));
                    }
                }
            }
            vec3 _e292 = way;
            float c_8_ = dot(_e292, light);
            float g_9_ = view_3.shadow.z;
            float d_10_ = max(0.01, ((1.0 + (g_9_ * g_9_)) - ((2.0 * g_9_) * c_8_)));
            float _e312 = before;
            vec3 lit = (vec3(view_3.light_colour.w) + (view_3.light_colour.xyz * ((view_3.light.w * exp((-(_e312) * view_3.shadow.y))) * ((1.0 - (g_9_ * g_9_)) / (d_10_ * sqrt(d_10_))))));
            vec3 _e328 = rgb;
            float _e329 = clear;
            vec3 _e331 = own;
            rgb = (_e328 + (((_e329 * alpha) * _e331) * (lit + vec3(view_3.look.y))));
            float _e339 = clear;
            clear = (_e339 * (1.0 - alpha));
            float _e343 = clear;
            if ((_e343 < 0.001)) {
                break;
            }
        }
    }
    float fog = (1.0 - exp((-(length((_e4.xyz - view_3.camera.xyz))) * view_3.fog.w)));
    vec3 _e361 = rgb;
    float _e364 = clear;
    float _e369 = clear;
    _fs2p_location0 = vec4(mix(_e361, (view_3.fog.xyz * (1.0 - _e364)), fog), (1.0 - _e369));
    return;
}
#endif
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
#if NEMI_HDR
struct View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
    float4 axes;
    float4 noise;
    float4 light;
    float4 light_colour;
    float4 shadow;
    float4x4 back;
    float4 depth;
    float4 detail;
    float4 bricks;
    float4 tint;
};

struct Corner {
    float4 position [[position]];
    float3 world [[user(locn0)]];
    uint4 ball [[user(locn1)]] [[flat]];
    uint4 colour [[user(locn2)]] [[flat]];
    uint age [[user(locn3)]] [[flat]];
};

inline __attribute__((always_inline)) float reach_of(float3 axes, int shape) {
    if (shape == 2) {
        return length(axes);
    }
    float widest = max(axes.x, max(axes.y, axes.z));
    if (shape == 3) {
        return widest + axes.y;
    }
    return widest;
}

inline __attribute__((always_inline)) uint4 bits(float4 v) {
    return uint4(as_type<uint>(v.x), as_type<uint>(v.y), as_type<uint>(v.z), as_type<uint>(v.w));
}

struct vs_main_in {
    float3 center [[attribute(0)]];
    float2 size_ [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint index_in [[vertex_id]], constant View& view [[buffer(1)]]) {
    float3 center = in_.center;
    float2 size_ = in_.size_;
    float4 tint = in_.tint;
    int index = int(index_in);
    float base = max(size_.x, 0.0001f);
    float r = base * reach_of(view.axes.xyz, int(view.look.w));
    float3 delta = center - view.camera.xyz;
    float d = length(delta);
    float4 c = float4(tint.xyz, tint.w * view.tint.w);
    int n = index & 3;
    float2 q = float2(select(-1.0f, 1.0f, (n == 1) || (n == 2)), select(-1.0f, 1.0f, n > 1));
    Corner out = Corner{float4(2.0f, 2.0f, 2.0f, 1.0f), center, bits(float4(center, base)), bits(c), as_type<uint>(size_.y)};
    float4x4 m = view.projection;
    if ((view.shadow.w > 0.5f) && (c.w > 0.0f)) {
        float4 row = float4(m[0].w, m[1].w, m[2].w, m[3].w);
        float4 near = float4(m[0].z, m[1].z, m[2].z, m[3].z) + select(float4(0.0f), row, view.depth.z > 1.5f);
        if (((d <= r * 1.01f) || (length(row.xyz) < 1e-6f)) || (dot(near, float4(center, 1.0f)) <= r * length(near.xyz))) {
            out.position = float4(q, 0.0f, 1.0f);
            return out;
        }
    }
    if ((d <= r * 1.01f) || (c.w <= 0.0f)) {
        return out;
    }
    float3 way = delta / d;
    float3 right = normalize(cross(select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(way.y) < 0.95f), way));
    float3 up = cross(way, right);
    out.world = center + r * d / sqrt(d * d - r * r) * (right * q.x + up * q.y);
    out.position = m * float4(out.world, 1.0f);
    return out;
}

inline __attribute__((always_inline)) float4 of_bits(uint4 v) {
    return float4(as_type<float>(v.x), as_type<float>(v.y), as_type<float>(v.z), as_type<float>(v.w));
}

inline __attribute__((always_inline)) float detail_of(float3 center, float radius, View view) {
    if (view.detail.x < 0.5f) {
        return 1.0f;
    }
    float4x4 m = view.projection;
    float4 clip = m * float4(center, 1.0f);
    float3 w = float3(m[0].w, m[1].w, m[2].w);
    float least = clip.w - radius * length(w);
    if (least <= max(1e-5f, clip.w * 1e-5f)) {
        return 1.0f;
    }
    float2 ndc = clip.xy / clip.w;
    float3 x = float3(m[0].x, m[1].x, m[2].x);
    float3 y = float3(m[0].y, m[1].y, m[2].y);
    return smoothstep(view.detail.z, view.detail.w, radius * max(length(x - ndc.x * w) * view.depth.x, length(y - ndc.y * w) * view.depth.y) / least);
}

inline __attribute__((always_inline)) float3 from_srgb(float3 display) {
    float3 c = max(display, float3(0.0f));
    float3 low = c / 12.92f;
    float3 high = powr((c + 0.055f) / 1.055f, float3(2.4f));
    return float3(select(high.x, low.x, c.x <= 0.04045f), select(high.y, low.y, c.y <= 0.04045f), select(high.z, low.z, c.z <= 0.04045f));
}

inline __attribute__((always_inline)) float shape_density(float3 p, int shape) {
    float3 q = p;
    if (shape == 2) {
        q = abs(q);
        return max(0.0f, 1.0f - max(q.x, max(q.y, q.z)));
    }
    if (shape == 3) {
        q.y = q.y - clamp(q.y, -1.0f, 1.0f);
    }
    return max(0.0f, 1.0f - dot(q, q));
}

inline __attribute__((always_inline)) float random(float3 p) {
    return fract(sin(dot(p, float3(127.1f, 311.7f, 74.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 a = floor(p);
    float3 g = p - a;
    float3 f = g * g * (3.0f - 2.0f * g);
    return mix(mix(mix(random(a), random(a + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(a + float3(0.0f, 1.0f, 0.0f)), random(a + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(random(a + float3(0.0f, 0.0f, 1.0f)), random(a + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(a + float3(0.0f, 1.0f, 1.0f)), random(a + float3(1.0f, 1.0f, 1.0f)), f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float stored(float3 texel, float frame, View view, texture3d<float> density, sampler density_sampler, texture2d<float> bricks) {
    float side = view.axes.w;
    if (view.bricks.x < 0.5f) {
        return density.sample(density_sampler, float3(texel.xy / side, (texel.z + frame * side) / (side * view.camera.w)), level(0.0f)).x;
    }
    uint row = uint(view.bricks.x);
    float3 p = texel - 0.5f;
    uint3 brick = min(uint3(uint3(p / 4.0f)), uint3(row - 1u));
    float4 raw = bricks.read(uint2(int2(int2(uint2((brick.y * row) + brick.x, (uint(frame) * row) + brick.z)))));
    uint3 b = uint3(uint3(floor(raw.xyz * 255.0f + 0.5f)));
    uint number = (b.x + (b.y << 8)) + (b.z << 16);
    if (number == 0u) {
        return 0.0f;
    }
    uint id = number - 1u;
    uint across = uint(view.bricks.y);
    uint down = uint(view.bricks.z);
    float3 at = float3(float3(uint3(id % across, (id / across) % down, id / (across * down)))) * 6.0f + p - float3(float3(brick)) * 4.0f + 1.5f;
    return density.sample(density_sampler, at / (view.bricks.yzw * 6.0f), level(0.0f)).x;
}

inline __attribute__((always_inline)) float density_at(float3 q, float4 ball, float thick, float age, View view, texture3d<float> density, sampler density_sampler, texture2d<float> bricks) {
    int shape = int(view.look.w);
    float value = shape_density(q, shape);
    if ((value > 0.0f) && (view.noise.y > 0.0f)) {
        float3 p = q * view.noise.x + fract(ball.xyz * 0.071f) * 19.0f;
        float sum = 0.0f;
        float weight = 0.5f;
        float total = 0.0f;
        for (int i = 0, i_end1 = int(view.noise.z); i < i_end1; i++) {
            sum += noise(p) * weight;
            total += weight;
            p = p * 2.03f + float3(13.7f, 5.1f, 9.2f);
            weight *= 0.5f;
        }
        value *= mix(1.0f, sum / max(total, 0.0001f), view.noise.y);
    }
    value *= view.look.x * thick;
    if (view.axes.w > 0.5f) {
        float3 place = clamp(q / float3(1.0f, select(1.0f, 2.0f, shape == 3), 1.0f) * 0.5f + 0.5f, float3(0.0f), float3(1.0f));
        float3 texel = place * (view.axes.w - 1.0f) + 0.5f;
        float f = clamp(age, 0.0f, 1.0f) * (view.camera.w - 1.0f);
        float a = floor(f);
        value *= mix(stored(texel, a, view, density, density_sampler, bricks), stored(texel, min(a + 1.0f, view.camera.w - 1.0f), view, density, density_sampler, bricks), f - a);
    }
    return value;
}

inline __attribute__((always_inline)) float phase(float c, float g) {
    float d = max(0.01f, 1.0f + g * g - 2.0f * g * c);
    return (1.0f - g * g) / (d * sqrt(d));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture3d<float> density [[texture(0)]], sampler density_sampler [[sampler(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> bricks [[texture(2)]]) {
    float4 ball = of_bits(corner.ball);
    float4 tint = of_bits(corner.colour);
    float age = as_type<float>(corner.age);
    float3 way = normalize(corner.world - view.camera.xyz);
    float3 from = view.camera.xyz - ball.xyz;
    float reach = 100000000.0f;
    if (view.shadow.w > 0.5f) {
        int2 pixel = int2(int2(corner.position.xy));
        if ((pixel.x >= int(view.depth.x)) || (pixel.y >= int(view.depth.y))) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float depth = scene.read(uint2(pixel)).x;
        if (!((depth >= 0.0f) && (depth <= 1.0f))) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float2 screen = (float2(float2(pixel)) + 0.5f) / view.depth.xy;
        float2 ndc = float2(screen.x, select(screen.y, 1.0f - screen.y, view.depth.w > 0.5f)) * 2.0f - 1.0f;
        float4 near = view.back * float4(ndc, 1.0f - view.depth.z, 1.0f);
        float4 end = view.back * float4(ndc, min(depth, 0.99999f) * view.depth.z + 1.0f - view.depth.z, 1.0f);
        if ((abs(near.w) < 1e-8f) || (abs(end.w) < 1e-8f)) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float3 eye = near.xyz / near.w;
        float3 delta = end.xyz / end.w - eye;
        reach = length(delta);
        if (!(reach > 1e-6f)) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        way = delta / reach;
        from = eye - ball.xyz;
    }
    float3 axes = ball.w * view.axes.xyz;
    float r = ball.w * reach_of(view.axes.xyz, int(view.look.w));
    float b = dot(from, way);
    float inside = b * b - dot(from, from) + r * r;
    if ((inside <= 0.0f) || (tint.w <= 0.0f)) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float t0 = max(0.0f, (-b) - sqrt(inside));
    float t1 = min(reach, (-b) + sqrt(inside));
    if (t1 <= t0) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float detail = detail_of(ball.xyz, r, view);
    int steps = int(clamp(floor(mix(view.detail.y, view.look.z, detail) + 0.5f), 4.0f, 32.0f));
    float ds = (t1 - t0) / float(steps);
    float clear = 1.0f;
    float3 rgb = float3(0.0f);
    float3 own = tint.xyz;
    {
        own = from_srgb(own);
    }
    own = own * view.tint.xyz;
    float3 light = view.light.xyz;
    int shadow_steps = int(floor(view.shadow.x * detail + 0.5f));
    for (int i = 0, i_end2 = steps; i < i_end2; i++) {
        float3 at = from + way * (t0 + (float(i) + 0.5f) * ds);
        float here = density_at(at / axes, ball, tint.w, age, view, density, density_sampler, bricks);
        if (here <= 0.0f) {
            continue;
        }
        float alpha = 1.0f - exp((-here) * ds);
        float lb = dot(at, light);
        float out = max(0.0f, (-lb) + sqrt(max(0.0f, lb * lb - dot(at, at) + r * r)));
        float before = 0.0f;
        if ((shadow_steps > 0) && (out > 0.0f)) {
            float dl = out / float(shadow_steps);
            for (int j = 0, j_end3 = shadow_steps; j < j_end3; j++) {
                before += density_at((at + light * ((float(j) + 0.5f) * dl)) / axes, ball, tint.w, age, view, density, density_sampler, bricks) * dl;
            }
        }
        float3 lit = float3(view.light_colour.w) + view.light_colour.xyz * (view.light.w * exp((-before) * view.shadow.y) * phase(dot(way, light), view.shadow.z));
        rgb = rgb + clear * alpha * own * (lit + view.look.y);
        clear *= 1.0f - alpha;
        if (clear < 0.001f) {
            break;
        }
    }
    float fog = 1.0f - exp((-length(ball.xyz - view.camera.xyz)) * view.fog.w);
    return float4(mix(rgb, view.fog.xyz * (1.0f - clear), fog), 1.0f - clear);
}
#else
struct View {
    float4x4 projection;
    float4 fog;
    float4 camera;
    float4 look;
    float4 axes;
    float4 noise;
    float4 light;
    float4 light_colour;
    float4 shadow;
    float4x4 back;
    float4 depth;
    float4 detail;
    float4 bricks;
    float4 tint;
};

struct Corner {
)"
R"(    float4 position [[position]];
    float3 world [[user(locn0)]];
    uint4 ball [[user(locn1)]] [[flat]];
    uint4 colour [[user(locn2)]] [[flat]];
    uint age [[user(locn3)]] [[flat]];
};

inline __attribute__((always_inline)) float reach_of(float3 axes, int shape) {
    if (shape == 2) {
        return length(axes);
    }
    float widest = max(axes.x, max(axes.y, axes.z));
    if (shape == 3) {
        return widest + axes.y;
    }
    return widest;
}

inline __attribute__((always_inline)) uint4 bits(float4 v) {
    return uint4(as_type<uint>(v.x), as_type<uint>(v.y), as_type<uint>(v.z), as_type<uint>(v.w));
}

struct vs_main_in {
    float3 center [[attribute(0)]];
    float2 size_ [[attribute(1)]];
    float4 tint [[attribute(2)]];
};

vertex Corner vs_main(vs_main_in in_ [[stage_in]], uint index_in [[vertex_id]], constant View& view [[buffer(1)]]) {
    float3 center = in_.center;
    float2 size_ = in_.size_;
    float4 tint = in_.tint;
    int index = int(index_in);
    float base = max(size_.x, 0.0001f);
    float r = base * reach_of(view.axes.xyz, int(view.look.w));
    float3 delta = center - view.camera.xyz;
    float d = length(delta);
    float4 c = float4(tint.xyz, tint.w * view.tint.w);
    int n = index & 3;
    float2 q = float2(select(-1.0f, 1.0f, (n == 1) || (n == 2)), select(-1.0f, 1.0f, n > 1));
    Corner out = Corner{float4(2.0f, 2.0f, 2.0f, 1.0f), center, bits(float4(center, base)), bits(c), as_type<uint>(size_.y)};
    float4x4 m = view.projection;
    if ((view.shadow.w > 0.5f) && (c.w > 0.0f)) {
        float4 row = float4(m[0].w, m[1].w, m[2].w, m[3].w);
        float4 near = float4(m[0].z, m[1].z, m[2].z, m[3].z) + select(float4(0.0f), row, view.depth.z > 1.5f);
        if (((d <= r * 1.01f) || (length(row.xyz) < 1e-6f)) || (dot(near, float4(center, 1.0f)) <= r * length(near.xyz))) {
            out.position = float4(q, 0.0f, 1.0f);
            return out;
        }
    }
    if ((d <= r * 1.01f) || (c.w <= 0.0f)) {
        return out;
    }
    float3 way = delta / d;
    float3 right = normalize(cross(select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(way.y) < 0.95f), way));
    float3 up = cross(way, right);
    out.world = center + r * d / sqrt(d * d - r * r) * (right * q.x + up * q.y);
    out.position = m * float4(out.world, 1.0f);
    return out;
}

inline __attribute__((always_inline)) float4 of_bits(uint4 v) {
    return float4(as_type<float>(v.x), as_type<float>(v.y), as_type<float>(v.z), as_type<float>(v.w));
}

inline __attribute__((always_inline)) float detail_of(float3 center, float radius, View view) {
    if (view.detail.x < 0.5f) {
        return 1.0f;
    }
    float4x4 m = view.projection;
    float4 clip = m * float4(center, 1.0f);
    float3 w = float3(m[0].w, m[1].w, m[2].w);
    float least = clip.w - radius * length(w);
    if (least <= max(1e-5f, clip.w * 1e-5f)) {
        return 1.0f;
    }
    float2 ndc = clip.xy / clip.w;
    float3 x = float3(m[0].x, m[1].x, m[2].x);
    float3 y = float3(m[0].y, m[1].y, m[2].y);
    return smoothstep(view.detail.z, view.detail.w, radius * max(length(x - ndc.x * w) * view.depth.x, length(y - ndc.y * w) * view.depth.y) / least);
}

inline __attribute__((always_inline)) float shape_density(float3 p, int shape) {
    float3 q = p;
    if (shape == 2) {
        q = abs(q);
        return max(0.0f, 1.0f - max(q.x, max(q.y, q.z)));
    }
    if (shape == 3) {
        q.y = q.y - clamp(q.y, -1.0f, 1.0f);
    }
    return max(0.0f, 1.0f - dot(q, q));
}

inline __attribute__((always_inline)) float random(float3 p) {
    return fract(sin(dot(p, float3(127.1f, 311.7f, 74.7f))) * 43758.547f);
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 a = floor(p);
    float3 g = p - a;
    float3 f = g * g * (3.0f - 2.0f * g);
    return mix(mix(mix(random(a), random(a + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(a + float3(0.0f, 1.0f, 0.0f)), random(a + float3(1.0f, 1.0f, 0.0f)), f.x), f.y), mix(mix(random(a + float3(0.0f, 0.0f, 1.0f)), random(a + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(a + float3(0.0f, 1.0f, 1.0f)), random(a + float3(1.0f, 1.0f, 1.0f)), f.x), f.y), f.z);
}

inline __attribute__((always_inline)) float stored(float3 texel, float frame, View view, texture3d<float> density, sampler density_sampler, texture2d<float> bricks) {
    float side = view.axes.w;
    if (view.bricks.x < 0.5f) {
        return density.sample(density_sampler, float3(texel.xy / side, (texel.z + frame * side) / (side * view.camera.w)), level(0.0f)).x;
    }
    uint row = uint(view.bricks.x);
    float3 p = texel - 0.5f;
    uint3 brick = min(uint3(uint3(p / 4.0f)), uint3(row - 1u));
    float4 raw = bricks.read(uint2(int2(int2(uint2((brick.y * row) + brick.x, (uint(frame) * row) + brick.z)))));
    uint3 b = uint3(uint3(floor(raw.xyz * 255.0f + 0.5f)));
    uint number = (b.x + (b.y << 8)) + (b.z << 16);
    if (number == 0u) {
        return 0.0f;
    }
    uint id = number - 1u;
    uint across = uint(view.bricks.y);
    uint down = uint(view.bricks.z);
    float3 at = float3(float3(uint3(id % across, (id / across) % down, id / (across * down)))) * 6.0f + p - float3(float3(brick)) * 4.0f + 1.5f;
    return density.sample(density_sampler, at / (view.bricks.yzw * 6.0f), level(0.0f)).x;
}

inline __attribute__((always_inline)) float density_at(float3 q, float4 ball, float thick, float age, View view, texture3d<float> density, sampler density_sampler, texture2d<float> bricks) {
    int shape = int(view.look.w);
    float value = shape_density(q, shape);
    if ((value > 0.0f) && (view.noise.y > 0.0f)) {
        float3 p = q * view.noise.x + fract(ball.xyz * 0.071f) * 19.0f;
        float sum = 0.0f;
        float weight = 0.5f;
        float total = 0.0f;
        for (int i = 0, i_end1 = int(view.noise.z); i < i_end1; i++) {
            sum += noise(p) * weight;
            total += weight;
            p = p * 2.03f + float3(13.7f, 5.1f, 9.2f);
            weight *= 0.5f;
        }
        value *= mix(1.0f, sum / max(total, 0.0001f), view.noise.y);
    }
    value *= view.look.x * thick;
    if (view.axes.w > 0.5f) {
        float3 place = clamp(q / float3(1.0f, select(1.0f, 2.0f, shape == 3), 1.0f) * 0.5f + 0.5f, float3(0.0f), float3(1.0f));
        float3 texel = place * (view.axes.w - 1.0f) + 0.5f;
        float f = clamp(age, 0.0f, 1.0f) * (view.camera.w - 1.0f);
        float a = floor(f);
        value *= mix(stored(texel, a, view, density, density_sampler, bricks), stored(texel, min(a + 1.0f, view.camera.w - 1.0f), view, density, density_sampler, bricks), f - a);
    }
    return value;
}

inline __attribute__((always_inline)) float phase(float c, float g) {
    float d = max(0.01f, 1.0f + g * g - 2.0f * g * c);
    return (1.0f - g * g) / (d * sqrt(d));
}

fragment float4 fs_main(Corner corner [[stage_in]], constant View& view [[buffer(1)]], texture3d<float> density [[texture(0)]], sampler density_sampler [[sampler(0)]], texture2d<float> scene [[texture(1)]], texture2d<float> bricks [[texture(2)]]) {
    float4 ball = of_bits(corner.ball);
    float4 tint = of_bits(corner.colour);
    float age = as_type<float>(corner.age);
    float3 way = normalize(corner.world - view.camera.xyz);
    float3 from = view.camera.xyz - ball.xyz;
    float reach = 100000000.0f;
    if (view.shadow.w > 0.5f) {
        int2 pixel = int2(int2(corner.position.xy));
        if ((pixel.x >= int(view.depth.x)) || (pixel.y >= int(view.depth.y))) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float depth = scene.read(uint2(pixel)).x;
        if (!((depth >= 0.0f) && (depth <= 1.0f))) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float2 screen = (float2(float2(pixel)) + 0.5f) / view.depth.xy;
        float2 ndc = float2(screen.x, select(screen.y, 1.0f - screen.y, view.depth.w > 0.5f)) * 2.0f - 1.0f;
        float4 near = view.back * float4(ndc, 1.0f - view.depth.z, 1.0f);
        float4 end = view.back * float4(ndc, min(depth, 0.99999f) * view.depth.z + 1.0f - view.depth.z, 1.0f);
        if ((abs(near.w) < 1e-8f) || (abs(end.w) < 1e-8f)) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        float3 eye = near.xyz / near.w;
        float3 delta = end.xyz / end.w - eye;
        reach = length(delta);
        if (!(reach > 1e-6f)) {
            if (true) {
                discard_fragment();
                return float4(0.0f);
            }
        }
        way = delta / reach;
        from = eye - ball.xyz;
    }
    float3 axes = ball.w * view.axes.xyz;
    float r = ball.w * reach_of(view.axes.xyz, int(view.look.w));
    float b = dot(from, way);
    float inside = b * b - dot(from, from) + r * r;
    if ((inside <= 0.0f) || (tint.w <= 0.0f)) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float t0 = max(0.0f, (-b) - sqrt(inside));
    float t1 = min(reach, (-b) + sqrt(inside));
    if (t1 <= t0) {
        if (true) {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float detail = detail_of(ball.xyz, r, view);
    int steps = int(clamp(floor(mix(view.detail.y, view.look.z, detail) + 0.5f), 4.0f, 32.0f));
    float ds = (t1 - t0) / float(steps);
    float clear = 1.0f;
    float3 rgb = float3(0.0f);
    float3 own = tint.xyz;
    own = own * view.tint.xyz;
    float3 light = view.light.xyz;
    int shadow_steps = int(floor(view.shadow.x * detail + 0.5f));
    for (int i = 0, i_end2 = steps; i < i_end2; i++) {
        float3 at = from + way * (t0 + (float(i) + 0.5f) * ds);
        float here = density_at(at / axes, ball, tint.w, age, view, density, density_sampler, bricks);
        if (here <= 0.0f) {
            continue;
        }
        float alpha = 1.0f - exp((-here) * ds);
        float lb = dot(at, light);
        float out = max(0.0f, (-lb) + sqrt(max(0.0f, lb * lb - dot(at, at) + r * r)));
        float before = 0.0f;
        if ((shadow_steps > 0) && (out > 0.0f)) {
            float dl = out / float(shadow_steps);
            for (int j = 0, j_end3 = shadow_steps; j < j_end3; j++) {
                before += density_at((at + light * ((float(j) + 0.5f) * dl)) / axes, ball, tint.w, age, view, density, density_sampler, bricks) * dl;
            }
        }
        float3 lit = float3(view.light_colour.w) + view.light_colour.xyz * (view.light.w * exp((-before) * view.shadow.y) * phase(dot(way, light), view.shadow.z));
        rgb = rgb + clear * alpha * own * (lit + view.look.y);
        clear *= 1.0f - alpha;
        if (clear < 0.001f) {
            break;
        }
    }
    float fog = 1.0f - exp((-length(ball.xyz - view.camera.xyz)) * view.fog.w);
    return float4(mix(rgb, view.fog.xyz * (1.0f - clear), fog), 1.0f - clear);
}
#endif
)");

} // namespace nemi::render::particle_volumes
