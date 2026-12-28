// Made by tools/fledge/shaders.py from weather_volumes.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::weather_volumes {

namespace volumes {

inline constexpr const char* kVertex = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
layout(location = 0) in vec2 _p2vs_location0;
smooth out vec2 _vs2fs_location0;

void main() {
    vec2 at = _p2vs_location0;
    Corner _tmp_return = Corner(vec4(at, 0.0, 1.0), ((at * 0.5) + vec2(0.5)));
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.screen;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Corner {
    vec4 position;
    vec2 screen;
};
struct Ray {
    vec3 light;
    float through;
    float first;
};
struct Weather {
    vec4 x_way;
    vec4 y_way;
    vec4 z_way;
    vec4 eye;
    vec4 screen;
    vec4 sun;
    vec4 sun_colour;
    vec4 sky_colour;
    vec4 options;
    vec4 veil;
    vec4 middle;
    vec4 shape;
    vec4 turn;
    vec4 feet[4];
    vec4 kinds[4];
    vec4 leans[4];
    vec4 dusts[4];
    vec4 front_place;
    vec4 front_way;
    vec4 front_roll;
    vec4 front_colour;
};
layout(std140) uniform U0 { Weather u0; };

uniform highp sampler2D tex0;

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
layout(location = 0) out vec4 _fs2p_location0;

vec2 cylinder_hit(vec3 o, vec3 d, float radius, float low, float high, float reach_1) {
    float from_1 = 0.0;
    float to_1 = 0.0;
    vec2 miss = vec2(1.0, -1.0);
    float a_3 = dot(d.xz, d.xz);
    float b_2 = dot(o.xz, d.xz);
    float c_1 = (dot(o.xz, o.xz) - (radius * radius));
    to_1 = reach_1;
    if ((a_3 < 1e-9)) {
        if ((c_1 > 0.0)) {
            return miss;
        }
    } else {
        float q_2 = ((b_2 * b_2) - (a_3 * c_1));
        if ((q_2 <= 0.0)) {
            return miss;
        }
        float _e32 = from_1;
        from_1 = max(_e32, ((-(b_2) - sqrt(q_2)) / a_3));
        float _e38 = to_1;
        to_1 = min(_e38, ((-(b_2) + sqrt(q_2)) / a_3));
    }
    if ((abs(d.y) < 1e-6)) {
        if (((o.y < low) || (o.y > high))) {
            return miss;
        }
    } else {
        float u_1 = ((low - o.y) / d.y);
        float v = ((high - o.y) / d.y);
        float _e61 = from_1;
        from_1 = max(_e61, min(u_1, v));
        float _e64 = to_1;
        to_1 = min(_e64, max(u_1, v));
    }
    float _e67 = from_1;
    float _e68 = to_1;
    return vec2(_e67, _e68);
}

float thrown(float g, float along) {
    return ((1.0 - (g * g)) / pow(max(((1.0 + (g * g)) - ((2.0 * g) * along)), 0.001), 1.5));
}

float random(vec3 cell) {
    uint h_1 = 0u;
    uint x_1 = (uint(int(cell.x)) & 255u);
    uint y = (uint(int(cell.y)) & 255u);
    uint z = (uint(int(cell.z)) & 255u);
    h_1 = (((x_1 * 1597334677u) + (y * 3812015801u)) + (z * 2798796415u));
    uint _e25 = h_1;
    uint _e26 = h_1;
    h_1 = ((_e25 ^ (_e26 >> 16u)) * 2246822519u);
    uint _e32 = h_1;
    uint _e33 = h_1;
    h_1 = (_e32 ^ (_e33 >> 13u));
    uint _e37 = h_1;
    return (float((_e37 & 65535u)) / 65535.0);
}

float noise(vec3 p_1) {
    vec3 i_3 = floor(p_1);
    vec3 d_1 = (p_1 - i_3);
    vec3 f_1 = ((d_1 * d_1) * (vec3(3.0) - (2.0 * d_1)));
    float _e10 = random(i_3);
    float _e16 = random((i_3 + vec3(1.0, 0.0, 0.0)));
    float _e24 = random((i_3 + vec3(0.0, 1.0, 0.0)));
    float _e30 = random((i_3 + vec3(1.0, 1.0, 0.0)));
    float low_1 = mix(mix(_e10, _e16, f_1.x), mix(_e24, _e30, f_1.x), f_1.y);
    float _e40 = random((i_3 + vec3(0.0, 0.0, 1.0)));
    float _e46 = random((i_3 + vec3(1.0, 0.0, 1.0)));
    float _e54 = random((i_3 + vec3(0.0, 1.0, 1.0)));
    float _e58 = random((i_3 + vec3(1.0)));
    float high_1 = mix(mix(_e40, _e46, f_1.x), mix(_e54, _e58, f_1.x), f_1.y);
    return mix(low_1, high_1, f_1.z);
}

float hurricane_matter(vec3 p_2, vec4 shape, vec4 turn, bool fine) {
    float n = 0.0;
    float r = length(p_2.xz);
    float x_2 = (r / shape.x);
    if ((((r >= shape.y) || (p_2.y < 0.0)) || (x_2 < 0.55))) {
        return 0.0;
    }
    float out_ = (r / shape.y);
    float top = (shape.z * mix(1.0, 0.42, smoothstep((1.6 / max((shape.y / shape.x), 2.0)), 1.0, out_)));
    if ((p_2.y > (top * 1.1))) {
        return 0.0;
    }
    float spin = (turn.x * turn.y);
    vec2 d_2 = (vec2(((cos(-(spin)) * p_2.x) - (sin(-(spin)) * p_2.z)), ((sin(-(spin)) * p_2.x) + (cos(-(spin)) * p_2.z))) / vec2(shape.x));
    vec3 e_1 = (vec3(d_2.x, ((p_2.y / shape.x) * 1.2), d_2.y) * 2.2);
    vec3 q_3 = (vec3((((0.36 * e_1.x) + (0.48 * e_1.y)) - (0.8 * e_1.z)), ((-0.8 * e_1.x) + (0.6 * e_1.y)), (((0.48 * e_1.x) + (0.64 * e_1.y)) + (0.6 * e_1.z))) + vec3(128.0));
    float _e107 = noise(q_3);
    n = (0.54 * _e107);
    if (fine) {
        float _e111 = n;
        float _e134 = noise((vec3(((q_3.x * 0.8) + (q_3.z * 0.6)), (q_3.y + (q_3.x * 0.3)), ((q_3.z * 0.8) - (q_3.x * 0.6))) * 2.3));
        n = (_e111 + (0.29 * _e134));
        float _e138 = n;
        float _e161 = noise((vec3(((q_3.x * 0.28) - (q_3.z * 0.96)), (q_3.y - (q_3.z * 0.35)), ((q_3.z * 0.28) + (q_3.x * 0.96))) * 5.3));
        n = (_e138 + (0.17 * _e161));
    } else {
        float _e165 = n;
        n = (_e165 + 0.23);
    }
    float arms = (0.5 + (0.5 * cos(((2.0 * (atan(p_2.z, p_2.x) - spin)) + ((turn.y * 3.1) * log(max(x_2, 0.6)))))));
    float _e187 = n;
    float wall = (smoothstep(0.86, 1.06, (x_2 + ((_e187 - 0.5) * 0.22))) * (1.0 - smoothstep(1.9, 3.0, x_2)));
    float _e204 = n;
    float bands = ((smoothstep(0.5, 0.88, ((arms * 0.75) + ((_e204 - 0.35) * 1.1))) * (1.0 - smoothstep(0.55, 1.0, out_))) * smoothstep(1.2, 2.2, x_2));
    float cover = max(wall, bands);
    float h_2 = (p_2.y / top);
    float _e232 = n;
    float _e237 = n;
    float _e246 = n;
    return ((((((shape.w * cover) * smoothstep(0.0, 0.06, h_2)) * (1.0 - smoothstep((0.62 + (0.38 * _e232)), (0.8 + (0.38 * _e237)), h_2))) * smoothstep(0.22, 0.55, (_e246 + (cover * 0.25)))) * 14.0) / shape.z);
}

Ray met(Ray ray_1, float at_1, float matter, float step_size_3, vec3 light_1) {
    float taken = (1.0 - exp((-(matter) * step_size_3)));
    return Ray((ray_1.light + ((ray_1.through * taken) * light_1)), (ray_1.through * (1.0 - taken)), min(ray_1.first, at_1));
}

float funnel_radius(float s, float ceiling, float radius_1) {
    return ((radius_1 * ((0.5 + (0.42 * exp((-(s) * 11.0)))) + (1.15 * s))) + ((ceiling * 0.44) * pow(s, 4.2)));
}

vec2 funnel_axis(float s_1, float ceiling_1, vec4 kind, vec4 lean) {
    vec2 slow = (((vec2(sin(((s_1 * 5.2) - lean.z)), cos((((s_1 * 4.1) - lean.z) + 1.0))) * 1.5) * s_1) * (1.0 - (s_1 * 0.6)));
    vec2 fast = ((vec2(sin(((s_1 * 13.0) + (lean.z * 2.0))), cos(((s_1 * 11.0) + (lean.z * 2.0)))) * 0.22) * s_1);
    return (((lean.xy * ceiling_1) * pow(s_1, 1.5)) + (kind.x * (slow + fast)));
}

vec2 funnel_matter(vec3 p_3, float ceiling_2, vec4 kind_1, vec4 lean_1, bool fine_1) {
    float a_2 = 0.5;
    float b_1 = 0.0;
    float cloud = 0.0;
    float dust = 0.0;
    float s_3 = clamp((p_3.y / ceiling_2), 0.0, 1.0);
    vec2 _e11 = funnel_axis(s_3, ceiling_2, kind_1, lean_1);
    vec2 r_1 = (p_3.xz - _e11);
    float q_4 = length(r_1);
    float _e15 = funnel_radius(s_3, ceiling_2, kind_1.x);
    float c_2 = cos(kind_1.w);
    float n_1 = sin(kind_1.w);
    vec3 w = ((vec3(((r_1.x * c_2) - (r_1.y * n_1)), (p_3.y * 0.42), ((r_1.x * n_1) + (r_1.y * c_2))) / vec3((kind_1.x * 1.1))) + vec3(128.0, (128.0 - lean_1.w), 128.0));
    if ((q_4 < ((_e15 * 2.6) + (kind_1.x * 5.0)))) {
        float _e57 = noise(w);
        float _e67 = noise(((w * 2.3) + vec3(17.0, 31.0, 7.0)));
        a_2 = ((0.66 * _e57) + (0.34 * _e67));
        if (fine_1) {
            float _e78 = noise(((w * 5.1) + vec3(43.0, 11.0, 29.0)));
            b_1 = (_e78 - 0.5);
        }
    }
    float hangs = (1.0 - (kind_1.y * 1.12));
    float missing = (1.0 - smoothstep((hangs - 0.1), (hangs + 0.02), s_3));
    float rough = mix(0.72, 0.8, smoothstep(0.5, 1.0, s_3));
    float _e100 = a_2;
    float _e107 = b_1;
    float edge = (((q_4 / _e15) + (((_e100 - 0.5) * rough) * 1.6)) + (_e107 * 0.55));
    cloud = (((((1.0 - smoothstep(0.78, 1.08, edge)) * (1.0 - missing)) * mix(2.75, 1.1, smoothstep(0.6, 1.0, s_3))) / kind_1.x) * (1.0 - smoothstep(0.97, 1.03, (p_3.y / ceiling_2))));
    if ((s_3 > 0.62)) {
        float _e142 = a_2;
        float lid = (1.0 - smoothstep(0.55, 1.1, ((q_4 / (ceiling_2 * 0.95)) + ((_e142 - 0.5) * 0.9))));
        float _e155 = a_2;
        float low_2 = (ceiling_2 * (1.0 - ((0.16 * lid) * (0.5 + _e155))));
        float _e162 = cloud;
        cloud = max(_e162, (((0.012 * lid) * smoothstep((low_2 - (ceiling_2 * 0.05)), (low_2 + (ceiling_2 * 0.04)), p_3.y)) * min((kind_1.y * 2.0), 1.0)));
    }
    float g_1 = (p_3.y / (kind_1.x * mix(3.2, 2.2, kind_1.z)));
    if ((g_1 < 1.6)) {
        float bowl = ((kind_1.x * mix(1.35, 1.1, kind_1.z)) * (1.0 + (1.5 * sqrt(max(g_1, 0.0)))));
        float _e208 = a_2;
        float _e214 = b_1;
        float z_1 = (((q_4 / bowl) + ((_e208 - 0.5) * 1.5)) + (_e214 * 0.5));
        float _e228 = a_2;
        dust = (((((((1.0 - smoothstep(0.72, 1.18, z_1)) * exp((-(g_1) * 1.9))) * (0.5 + _e228)) * mix(1.65, 1.43, kind_1.z)) / kind_1.x) * smoothstep(0.55, 0.95, kind_1.y)) * (1.0 - smoothstep(1.1, 1.6, g_1)));
    }
    float _e250 = cloud;
    float _e251 = dust;
    return vec2(_e250, _e251);
}

vec3 flash(float strength) {
    return (vec3(0.72, 0.82, 1.0) * strength);
}

vec3 front_place(vec3 p_4, vec4 at_2, vec4 way) {
    vec3 d_3 = (p_4 - at_2.xyz);
    return vec3(((d_3.x * way.y) - (d_3.z * way.x)), ((d_3.x * way.x) + (d_3.z * way.y)), d_3.y);
}

float front_inside(vec2 q, vec4 way_1, float lobes) {
    float inner = 0.0;
    float deep = (way_1.z * 0.5);
    float u_2 = (q.x / way_1.z);
    float v_1 = (q.y / deep);
    float k = length(vec2(u_2, v_1));
    float slope = length(vec2((u_2 * 0.5), v_1));
    inner = deep;
    if ((slope > 0.001)) {
        inner = (((deep * k) * (1.0 - k)) / slope);
    }
    float s_1_ = (((atan(u_2, v_1) * way_1.z) * 0.75) / lobes);
    float _e31 = inner;
    return (_e31 + (((((((9000.0 * sin(((s_1_ / 67000.0) + 0.4))) + (5000.0 * sin(((s_1_ / 23000.0) + 2.6)))) + (2600.0 * sin(((s_1_ / 38000.0) + 1.1)))) + (2300.0 * abs(sin(((s_1_ / 11000.0) + (0.6 * sin((s_1_ / 27000.0)))))))) + (800.0 * abs(sin(((s_1_ / 2700.0) + (0.9 * sin((s_1_ / 7100.0)))))))) * lobes) * smoothstep(-0.5, 0.3, v_1)));
}

float leans_back(float s_2) {
    return ((0.16 * s_2) + ((((0.95 * s_2) * s_2) * s_2) * s_2));
}

float slope_at(vec3 cell_1, vec3 from_2) {
    float _e2 = random(cell_1);
    return dot(((vec3(_e2, fract((_e2 * 61.7)), fract((_e2 * 3719.3))) * 2.0) - vec3(1.0)), from_2);
}

float billow(vec3 p_5) {
    vec3 i_4 = floor(p_5);
    vec3 f_2 = (p_5 - i_4);
    vec3 w_1 = (((f_2 * f_2) * f_2) * ((f_2 * ((f_2 * 6.0) - vec3(15.0))) + vec3(10.0)));
    vec2 o_1 = vec2(0.0, 1.0);
    float _e18 = slope_at(i_4, f_2);
    float _e23 = slope_at((i_4 + o_1.yxx), (f_2 - o_1.yxx));
    float _e30 = slope_at((i_4 + o_1.xyx), (f_2 - o_1.xyx));
    float _e35 = slope_at((i_4 + o_1.yyx), (f_2 - o_1.yyx));
    float a_4 = mix(mix(_e18, _e23, w_1.x), mix(_e30, _e35, w_1.x), w_1.y);
    float _e44 = slope_at((i_4 + o_1.xxy), (f_2 - o_1.xxy));
    float _e49 = slope_at((i_4 + o_1.yxy), (f_2 - o_1.yxy));
    float _e56 = slope_at((i_4 + o_1.xyy), (f_2 - o_1.xyy));
    float _e63 = slope_at((i_4 + vec3(1.0)), (f_2 - vec3(1.0)));
    float b_3 = mix(mix(_e44, _e49, w_1.x), mix(_e56, _e63, w_1.x), w_1.y);
    return min((abs(mix(a_4, b_3, w_1.z)) * 2.0), 1.0);
}

float front_matter(vec3 q_1, float pixel, vec4 at_3, vec4 way_2, vec4 roll, bool fine_2) {
    float inner_1 = 0.0;
    float far = 1.0;
    float x = 0.0;
    float height = at_3.w;
    float full = way_2.w;
    float rough_1 = (0.55 * height);
    float lobes_5_ = roll.w;
    float _e12 = front_inside(q_1.xy, way_2, lobes_5_);
    float _e19 = leans_back((max(q_1.z, 0.0) / at_3.w));
    vec2 body = vec2(min(((_e12 - (way_2.w * _e19)) * 0.86), ((at_3.w * (1.0 - (0.28 * smoothstep(1.0, 7.0, (_e12 / at_3.w))))) - q_1.z)), _e12);
    if (((body.x < -(rough_1)) || (q_1.z < (-0.1 * full)))) {
        return 0.0;
    }
    inner_1 = body.x;
    float y_1 = (q_1.y / (way_2.z * 0.5));
    if ((y_1 < 0.75)) {
        float across = ((0.94 * q_1.x) + (0.34 * q_1.y));
        float along_1 = ((0.94 * q_1.y) - (0.34 * q_1.x));
        float _e86 = noise((vec3((across / (way_2.z * 0.16)), (along_1 / (way_2.z * 0.5)), 7.0) + vec3(128.0)));
)"
R"(        float _e102 = noise((vec3((across / (way_2.z * 0.05)), (along_1 / (way_2.z * 0.17)), 19.0) + vec3(128.0)));
        float k_1 = (((0.65 * _e86) + (0.35 * _e102)) - 0.45);
        float rear = (1.0 - smoothstep(-0.1, 0.75, y_1));
        float _e113 = inner_1;
        inner_1 = min(_e113, ((body.y - ((rear * way_2.z) * (0.12 + (0.7 * k_1)))) * 0.5));
        float _e126 = inner_1;
        if ((_e126 < -(rough_1))) {
            return 0.0;
        }
        far = smoothstep(-0.95, 0.45, ((y_1 + ((k_1 * 2.4) * rear)) + (0.25 * (1.0 - rear))));
    }
    vec3 r_2 = vec3(((0.8 * q_1.x) + (0.6 * q_1.y)), ((0.8 * q_1.y) - (0.6 * q_1.x)), q_1.z);
    float _e171 = noise(((r_2 / vec3((full * 2.6))) + vec3(128.0, 128.0, (128.0 - (roll.x * 0.24)))));
    float _e187 = billow((((r_2 / vec3((full * 0.62))) + vec3(128.0, 131.0, (128.0 - roll.x))) + vec3(0.0, 0.0, _e171)));
    x = (((_e171 - 0.5) * 1.05) + ((_e187 - 0.36) * 0.62));
    if ((pixel < (full * 0.1))) {
        float _e201 = x;
        float _e218 = billow((((r_2.yxz / vec3((full * 0.2))) + vec3(141.0, 128.0, (128.0 - roll.y))) + vec3((_e187 * 0.5))));
        x = (_e201 + ((_e218 - 0.36) * 0.3));
    }
    if ((fine_2 && (pixel < (full * 0.03)))) {
        float _e228 = x;
        float _e240 = billow(((r_2 / vec3((full * 0.06))) + vec3(128.0, 149.0, (128.0 - roll.z))));
        x = (_e228 + ((_e240 - 0.36) * 0.12));
    }
    float s_4 = clamp((q_1.z / height), 0.0, 1.0);
    float _e251 = inner_1;
    float _e252 = x;
    float d_4 = (_e251 + (((_e252 * rough_1) * (0.35 + (0.65 * smoothstep(0.0, 0.45, s_4)))) * (1.0 - (0.55 * smoothstep(0.95, 1.35, (q_1.z / height))))));
    if ((d_4 <= 0.0)) {
        return 0.0;
    }
    float _e290 = far;
    float _e291 = far;
    float _e293 = far;
    return ((((smoothstep(0.0, ((mix(0.045, 0.17, s_4) * full) + (pixel * 2.0)), d_4) * mix(52.0, 17.0, s_4)) / full) * mix(0.006, 1.0, ((_e290 * _e291) * _e293))) * (0.55 + (0.9 * _e171)));
}

void main() {
    Corner corner = Corner(gl_FragCoord, _vs2fs_location0);
    float reach = 200000.0;
    Ray ray = Ray(vec3(0.0), 0.0, 0.0);
    float step_size = 0.0;
    float t = 0.0;
    int i = 0;
    float all_ = 0.0;
    int j = 0;
    int f = 0;
    float t_1 = 0.0;
    bool begun = false;
    int i_1 = 0;
    vec3 p = vec3(0.0);
    float skin = 0.0;
    float step_size_1 = 0.0;
    float t_2 = 0.0;
    bool begun_1 = false;
    int i_2 = 0;
    float a = 0.0;
    float step_size_2 = 0.0;
    float all_1 = 0.0;
    float h = 0.0;
    float u = 0.0;
    int j_1 = 0;
    vec3 light = vec3(0.0);
    vec3 c = vec3(0.0);
    vec2 p_8_ = corner.screen;
    vec4 screen_7_ = u0.screen;
    vec2 uv = vec2(p_8_.x, ((screen_7_.z > 0.5) ? (1.0 - p_8_.y) : p_8_.y));
    vec4 behind = textureLod(tex0, vec2(uv), 0.0);
    vec4 _e22 = textureLod(tex1, vec2(uv), 0.0);
    float depth = _e22.x;
    vec4 _e26 = u0.eye;
    vec3 origin = _e26.xyz;
    vec4 _e30 = u0.x_way;
    vec4 _e40 = u0.y_way;
    vec4 _e51 = u0.z_way;
    vec3 whole = (((_e30.xyz * ((p_8_.x * 2.0) - 1.0)) + (_e40.xyz * ((p_8_.y * 2.0) - 1.0))) + _e51.xyz);
    float stretch = length(whole);
    vec3 way_3 = (whole / vec3(stretch));
    if ((depth < 0.9999999)) {
        float _e64 = u0.z_way.w;
        float _e68 = u0.screen.w;
        float _e75 = u0.screen.w;
        float _e80 = u0.eye.w;
        reach = min(((_e64 / ((((depth * _e68) + 1.0) - _e75) - _e80)) * stretch), 200000.0);
    }
    vec4 _e88 = u0.sun;
    vec3 sun = _e88.xyz;
    vec4 _e92 = u0.sun_colour;
    vec3 sunlight = _e92.xyz;
    vec4 _e96 = u0.sky_colour;
    vec3 sky = _e96.xyz;
    float daylight = u0.options.y;
    float along_2 = dot(way_3, sun);
    vec4 _e105 = u0.screen;
    float shift = fract((52.98292 * fract(dot(floor((p_8_ / _e105.xy)), vec2(0.06711056, 0.00583715)))));
    float _e119 = reach;
    ray = Ray(vec3(0.0), 1.0, _e119);
    float _e126 = u0.shape.w;
    if ((_e126 > 0.0)) {
        vec4 shape_1 = u0.shape;
        vec4 _e134 = u0.middle;
        vec3 o_2 = (origin - _e134.xyz);
        float _e142 = reach;
        vec2 _e143 = cylinder_hit(o_2, way_3, shape_1.y, 0.0, (shape_1.z * 1.1), _e142);
        if ((_e143.y > _e143.x)) {
            float _e148 = thrown(0.45, along_2);
            float forward = mix(0.55, _e148, 0.45);
            float _e158 = u0.options.x;
            step_size = min(((_e143.y - _e143.x) / _e158), (shape_1.x * 1.5));
            float _e166 = step_size;
            t = (_e143.x + (_e166 * shift));
            float _e172 = ray.first;
            ray.first = min(_e172, _e143.x);
            bool loop_init = true;
            while(true) {
                if (!loop_init) {
                    int _e276 = i;
                    i = (_e276 + 1);
                }
                loop_init = false;
                int _e178 = i;
                if ((_e178 < 96)) {
                } else {
                    break;
                }
                {
                    float _e180 = t;
                    float _e184 = ray.through;
                    if (((_e180 >= _e143.y) || (_e184 < 0.01))) {
                        break;
                    }
                    float _e188 = t;
                    vec3 p_6 = (o_2 + (way_3 * _e188));
                    vec4 _e193 = u0.turn;
                    float _e194 = step_size;
                    float _e197 = hurricane_matter(p_6, shape_1, _e193, (_e194 < shape_1.x));
                    if ((_e197 > 0.0)) {
                        all_ = 0.0;
                        j = 1;
                        bool loop_init_1 = true;
                        while(true) {
                            if (!loop_init_1) {
                                int _e233 = j;
                                j = (_e233 + 1);
                            }
                            loop_init_1 = false;
                            int _e205 = j;
                            if ((_e205 < 4)) {
                            } else {
                                break;
                            }
                            {
                                int _e207 = j;
                                float far_1 = float(_e207);
                                float _e209 = all_;
                                vec4 _e219 = u0.turn;
                                float _e221 = hurricane_matter((p_6 + (sun * (((shape_1.z * 0.16) * far_1) * far_1))), shape_1, _e219, false);
                                all_ = (_e209 + (((_e221 * shape_1.z) * 0.16) * ((2.0 * far_1) - 1.0)));
                            }
                        }
                        float _e238 = all_;
                        float _e241 = all_;
                        vec3 light_2 = ((((sunlight * forward) * 0.62) * (exp(-(_e238)) + (0.18 * exp((-(_e241) * 0.18))))) + (sky * (0.25 + (0.45 * clamp((p_6.y / shape_1.z), 0.0, 1.0)))));
                        Ray _e262 = ray;
                        float _e264 = ray.first;
                        float _e265 = step_size;
                        Ray _e266 = met(_e262, _e264, _e197, _e265, light_2);
                        ray = _e266;
                        float _e267 = t;
                        float _e268 = step_size;
                        t = (_e267 + _e268);
                    } else {
                        float _e270 = t;
                        float _e271 = step_size;
                        t = (_e270 + (_e271 * 1.6));
                    }
                }
            }
        }
    }
    vec3 side = normalize((vec3(sun.x, 0.35, sun.z) + vec3(0.001)));
    vec3 open = ((sunlight * (0.07 + (0.3 * daylight))) + (sky * 0.56));
    float towards = max(dot(way_3, side), 0.0);
    float glow = (0.75 + ((0.65 * towards) * towards));
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e615 = f;
            f = (_e615 + 1);
        }
        loop_init_2 = false;
        int _e305 = f;
        if ((_e305 < 4)) {
        } else {
            break;
        }
        {
            int _e309 = f;
            vec4 kind_2 = u0.kinds[_e309];
            if ((kind_2.x <= 0.0)) {
                continue;
            }
            int _e317 = f;
            vec4 lean_2 = u0.leans[_e317];
            int _e322 = f;
            float ceiling_3 = u0.feet[_e322].w;
            int _e328 = f;
            vec4 _e330 = u0.feet[_e328];
            vec3 o_3 = (origin - _e330.xyz);
            vec2 middle = ((lean_2.xy * ceiling_3) * 0.4);
            float _e351 = reach;
            vec2 _e352 = cylinder_hit((o_3 - vec3(middle.x, 0.0, middle.y)), way_3, ((ceiling_3 * 0.95) + (kind_2.x * 8.0)), -2.0, (ceiling_3 * 1.03), _e351);
            if ((_e352.y <= _e352.x)) {
                continue;
            }
            t_1 = _e352.x;
            begun = false;
            i_1 = 0;
            bool loop_init_3 = true;
            while(true) {
                if (!loop_init_3) {
                    int _e612 = i_1;
                    i_1 = (_e612 + 1);
                }
                loop_init_3 = false;
                int _e363 = i_1;
                if ((_e363 < 96)) {
                } else {
                    break;
                }
                {
                    int _e365 = i_1;
                    float _e370 = u0.options.x;
                    float _e372 = t_1;
                    float _e377 = ray.through;
                    if ((((float(_e365) >= _e370) || (_e372 >= _e352.y)) || (_e377 < 0.02))) {
                        break;
                    }
                    float _e381 = t_1;
                    p = (o_3 + (way_3 * _e381));
                    float _e386 = p.y;
                    float up = clamp((_e386 / ceiling_3), 0.0, 1.0);
                    float _e392 = funnel_radius(up, ceiling_3, kind_2.x);
                    vec3 _e393 = p;
                    vec2 _e395 = funnel_axis(up, ceiling_3, kind_2, lean_2);
                    float off = length((_e393.xz - _e395));
                    float _e404 = p.y;
                    skin = max((_e392 * 1.75), ((_e404 < (kind_2.x * 7.0)) ? (kind_2.x * 5.2) : 0.0));
                    float _e414 = p.y;
                    if ((_e414 > (ceiling_3 * 0.6))) {
                        float _e418 = skin;
                        skin = max(_e418, (ceiling_3 * 1.05));
                    }
                    float unit = (kind_2.x * 0.1);
                    float _e425 = skin;
                    if (((off - _e425) > unit)) {
                        float _e428 = t_1;
                        float _e429 = skin;
                        t_1 = (_e428 + max(((off - _e429) * 0.75), unit));
                        continue;
                    }
                    step_size_1 = clamp(max((_e392 * 0.13), (max((off - (_e392 * 1.45)), 0.0) * 0.4)), (unit * 0.6), max((unit * 0.6), (ceiling_3 * 0.09)));
                    bool _e454 = begun;
                    if (!(_e454)) {
                        float _e456 = t_1;
                        float _e457 = step_size_1;
                        t_1 = (_e456 + (_e457 * (shift - 0.5)));
                        begun = true;
                        float _e463 = t_1;
                        p = (o_3 + (way_3 * _e463));
                    }
                    vec3 _e466 = p;
                    vec2 _e468 = funnel_matter(_e466, ceiling_3, kind_2, lean_2, true);
                    float k_2 = (_e468.x + _e468.y);
                    if ((k_2 > 1e-6)) {
                        vec3 _e474 = p;
                        vec2 _e483 = funnel_matter((_e474 + (side * max((_e392 * 0.55), (unit * 2.0)))), ceiling_3, kind_2, lean_2, false);
                        vec3 _e484 = p;
                        vec2 _e495 = funnel_matter((_e484 + vec3(0.0, max((_e392 * 0.7), (unit * 4.0)), 0.0)), ceiling_3, kind_2, lean_2, false);
                        float shade = exp(((-((_e483.x + _e483.y)) * max((_e392 * 0.75), (unit * 3.0))) * 1.1));
)"
R"(                        float roof = exp(((-((_e495.x + _e495.y)) * max((_e392 * 0.7), (unit * 4.0))) * 0.6));
                        float under = (1.0 - (0.72 * smoothstep(0.45, 1.0, up)));
                        int _e531 = f;
                        vec4 dust_1 = u0.dusts[_e531];
                        vec3 tone = mix(mix(vec3(0.47, 0.49, 0.52), vec3(0.66, 0.69, 0.72), kind_2.z), (dust_1.xyz * 0.85), (_e468.y / k_2));
                        vec3 _e550 = p;
                        float _e565 = noise((((_e550 / vec3(kind_2.x)) * 2.0) + vec3(128.0, (128.0 - (lean_2.w * 2.0)), 128.0)));
                        float flames = (0.4 + (0.6 * _e565));
                        float _e599 = u0.options.z;
                        vec3 _e600 = flash(_e599);
                        vec3 light_3 = (((((open * ((((shade * 1.05) * glow) + (roof * 0.34)) + 0.17)) * under) * tone) + ((((vec3(1.0, 0.36, 0.07) * dust_1.w) * 3.0) * exp((-(up) * 5.0))) * flames)) + (_e600 * 0.25));
                        Ray _e604 = ray;
                        float _e605 = t_1;
                        float _e606 = step_size_1;
                        Ray _e607 = met(_e604, _e605, k_2, _e606, light_3);
                        ray = _e607;
                    }
                    float _e608 = t_1;
                    float _e609 = step_size_1;
                    t_1 = (_e608 + _e609);
                }
            }
        }
    }
    float _e620 = u0.front_place.w;
    if ((_e620 > 0.0)) {
        vec4 front = u0.front_way;
        float full_1 = front.w;
        float height_1 = u0.front_place.w;
        vec4 _e633 = u0.front_colour;
        vec3 c_3 = _e633.xyz;
        vec4 _e637 = u0.front_place;
        float _e647 = reach;
        vec2 _e648 = cylinder_hit((origin - _e637.xyz), way_3, (front.z * 1.35), (-0.1 * full_1), (height_1 * 1.6), _e647);
        if ((_e648.y > _e648.x)) {
            t_2 = _e648.x;
            float _e657 = thrown(0.35, along_2);
            float many = mix(1.0, _e657, 0.5);
            bool loop_init_4 = true;
            while(true) {
                if (!loop_init_4) {
                    int _e986 = i_2;
                    i_2 = (_e986 + 1);
                }
                loop_init_4 = false;
                int _e664 = i_2;
                if ((_e664 < 150)) {
                } else {
                    break;
                }
                {
                    float _e666 = t_2;
                    float _e670 = ray.through;
                    bool _e674 = begun_1;
                    int _e675 = i_2;
                    float _e680 = u0.options.x;
                    if ((((_e666 >= _e648.y) || (_e670 < 0.012)) || (_e674 && (float(_e675) > (_e680 + 60.0))))) {
                        break;
                    }
                    float _e686 = t_2;
                    vec3 p_7 = (origin + (way_3 * _e686));
                    vec4 _e691 = u0.front_place;
                    vec3 _e692 = front_place(p_7, _e691, front);
                    float _e693 = t_2;
                    float _e697 = u0.screen.y;
                    float pixel_1 = ((_e693 * _e697) * 1.2);
                    float s_5 = clamp((_e692.z / height_1), 0.0, 1.0);
                    float lean_3 = (0.16 + (((3.8 * s_5) * s_5) * s_5));
                    float _e716 = u0.front_roll.w;
                    float _e717 = front_inside(_e692.xy, front, _e716);
                    float _e718 = leans_back(s_5);
                    a = (((full_1 * _e718) - _e717) * 0.86);
                    if ((_e692.z < height_1)) {
                        float _e726 = a;
                        a = (_e726 / sqrt((1.0 + ((((lean_3 * lean_3) * full_1) * full_1) / (height_1 * height_1)))));
                    }
                    float _e736 = a;
                    float gap = (max(_e736, (_e692.z - height_1)) - (0.56 * height_1));
                    if ((gap > (height_1 * 0.04))) {
                        float _e746 = t_2;
                        t_2 = (_e746 + max((gap * 0.85), (full_1 * 0.03)));
                        continue;
                    }
                    float _e755 = t_2;
                    bool _e766 = begun_1;
                    step_size_2 = max(max(min((full_1 * 0.03), (2.0 + (_e755 * 0.25))), (pixel_1 * 0.7)), (_e766 ? (full_1 * 0.02) : 0.0));
                    if ((_e717 > (3.0 * height_1))) {
                        float _e774 = step_size_2;
                        step_size_2 = max(_e774, (height_1 * 0.35));
                    }
                    bool _e778 = begun_1;
                    if (!(_e778)) {
                        float _e780 = t_2;
                        float _e781 = step_size_2;
                        t_2 = (_e780 + (_e781 * (shift - 0.5)));
                        begun_1 = true;
                    }
                    vec4 _e789 = u0.front_place;
                    vec4 _e792 = u0.front_roll;
                    float _e794 = front_matter(_e692, pixel_1, _e789, front, _e792, true);
                    float _e798 = u0.front_colour.w;
                    float _e803 = u0.options.w;
                    float k_3 = ((_e794 * _e798) * (1.0 - (0.85 * _e803)));
                    if ((k_3 > 1e-7)) {
                        all_1 = 0.0;
                        h = (full_1 * 0.05);
                        u = 0.0;
                        j_1 = 0;
                        bool loop_init_5 = true;
                        while(true) {
                            if (!loop_init_5) {
                                int _e857 = j_1;
                                j_1 = (_e857 + 1);
                            }
                            loop_init_5 = false;
                            int _e821 = j_1;
                            if ((_e821 < 3)) {
                            } else {
                                break;
                            }
                            {
                                float _e823 = all_1;
                                float _e824 = u;
                                float _e825 = h;
                                vec4 _e833 = u0.front_place;
                                vec3 _e834 = front_place((p_7 + (sun * (_e824 + (_e825 * 0.6)))), _e833, front);
                                float _e835 = h;
                                vec4 _e841 = u0.front_place;
                                vec4 _e844 = u0.front_roll;
                                float _e846 = front_matter(_e834, max(pixel_1, (_e835 * 0.5)), _e841, front, _e844, false);
                                float _e847 = h;
                                all_1 = (_e823 + (_e846 * _e847));
                                float _e850 = u;
                                float _e851 = h;
                                u = (_e850 + _e851);
                                float _e853 = h;
                                h = (_e853 * 2.7);
                            }
                        }
                        float _e859 = all_1;
                        float _e863 = u0.front_colour.w;
                        all_1 = (_e859 * _e863);
                        float _e865 = leans_back(s_5);
                        float body_1 = max((min((_e717 - (full_1 * _e865)), (height_1 - _e692.z)) + (0.2 * height_1)), 0.0);
                        float free = ((0.16 + (0.84 * smoothstep(0.0, 1.0, s_5))) * mix(0.35, 1.0, exp((-(body_1) / (0.55 * full_1)))));
                        float _e899 = all_1;
                        vec3 tone_1 = mix(vec3(1.0), (c_3 / vec3(max(c_3.x, 0.01))), (0.45 + (0.35 * (1.0 - exp((-(_e899) * 0.4))))));
                        float _e913 = all_1;
                        float _e916 = all_1;
                        float _e924 = all_1;
                        vec3 direct = ((sunlight * ((0.4 * many) * ((exp(-(_e913)) + (0.45 * exp((-(_e916) * 0.25)))) + (0.1 * exp((-(_e924) * 0.05)))))) * smoothstep(-0.05, 0.05, sun.y));
                        float _e955 = u0.options.z;
                        vec3 _e956 = flash(_e955);
                        light = (((((direct + ((sky * 0.62) * free)) * c_3) * tone_1) * mix(0.5, 1.0, smoothstep(-0.05, 0.6, s_5))) + ((_e956 * 0.06) * c_3));
                        vec3 _e962 = light;
                        float _e975 = u0.options.w;
                        light = mix(_e962, ((c_3 * 0.65) * ((sky * 0.75) + ((sunlight * 0.3) * daylight))), _e975);
                        Ray _e977 = ray;
                        float _e978 = t_2;
                        float _e979 = step_size_2;
                        vec3 _e980 = light;
                        Ray _e981 = met(_e977, _e978, k_3, _e979, _e980);
                        ray = _e981;
                    }
                    float _e982 = t_2;
                    float _e983 = step_size_2;
                    t_2 = (_e982 + _e983);
                }
            }
        }
    }
    float _e990 = ray.through;
    vec3 _e993 = ray.light;
    c = ((behind.xyz * _e990) + _e993);
    float _e999 = u0.veil.w;
    if ((_e999 > 0.0)) {
        float _e1002 = reach;
        float _e1004 = ray.first;
        float _e1005 = reach;
        float _e1008 = ray.through;
        float away = ((_e1008 < 0.5) ? min(_e1004, _e1005) : _e1002);
        float _e1015 = u0.veil.w;
        float seen = exp((-(_e1015) * min(away, 60000.0)));
        vec3 _e1021 = c;
        vec4 _e1025 = u0.veil;
        float _e1037 = u0.options.z;
        vec3 _e1038 = flash(_e1037);
        c = ((_e1021 * seen) + (((_e1025.xyz * ((sky * 0.75) + ((sunlight * 0.3) * daylight))) + (_e1038 * 0.12)) * (1.0 - seen)));
    }
    vec3 _e1046 = c;
    _fs2p_location0 = vec4(_e1046, behind.w);
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Corner {
    float4 position [[position]];
    float2 screen [[user(locn0)]];
};

struct Ray {
    float3 light;
    float through;
    float first;
};

struct Weather {
    float4 x_way;
    float4 y_way;
    float4 z_way;
    float4 eye;
    float4 screen;
    float4 sun;
    float4 sun_colour;
    float4 sky_colour;
    float4 options;
    float4 veil;
    float4 middle;
    float4 shape;
    float4 turn;
    float4 feet[4];
    float4 kinds[4];
    float4 leans[4];
    float4 dusts[4];
    float4 front_place;
    float4 front_way;
    float4 front_roll;
    float4 front_colour;
};

struct volume_vertex_in {
    float2 at [[attribute(0)]];
};

vertex Corner vs_main(volume_vertex_in in_ [[stage_in]]) {
    float2 at = in_.at;
    return Corner{float4(at, 0.0f, 1.0f), at * 0.5f + 0.5f};
}

inline __attribute__((always_inline)) float2 picture_uv(float4 screen, float2 p) {
    return float2(p.x, select(p.y, 1.0f - p.y, screen.z > 0.5f));
}

inline __attribute__((always_inline)) float2 cylinder_hit(float3 o, float3 d, float radius, float low, float high, float reach) {
    float2 miss = float2(1.0f, -1.0f);
    float a = dot(d.xz, d.xz);
    float b = dot(o.xz, d.xz);
    float c = dot(o.xz, o.xz) - radius * radius;
    float from = 0.0f;
    float to = reach;
    if (a < 1e-9f) {
        if (c > 0.0f) {
            return miss;
        }
    } else {
        float q = b * b - a * c;
        if (q <= 0.0f) {
            return miss;
        }
        from = max(from, ((-b) - sqrt(q)) / a);
        to = min(to, ((-b) + sqrt(q)) / a);
    }
    if (abs(d.y) < 1e-6f) {
        if ((o.y < low) || (o.y > high)) {
            return miss;
        }
    } else {
        float u = (low - o.y) / d.y;
        float v = (high - o.y) / d.y;
        from = max(from, min(u, v));
        to = min(to, max(u, v));
    }
    return float2(from, to);
}

inline __attribute__((always_inline)) float thrown(float g, float along) {
    return (1.0f - g * g) / powr(max(1.0f + g * g - 2.0f * g * along, 0.001f), 1.5f);
}

inline __attribute__((always_inline)) float random(float3 cell) {
    uint x = uint(int(cell.x)) & 255u;
    uint y = uint(int(cell.y)) & 255u;
    uint z = uint(int(cell.z)) & 255u;
    uint h = ((x * 1597334677u) + (y * 3812015801u)) + (z * 2798796415u);
    h = (h ^ (h >> 16)) * 2246822519u;
    h = h ^ (h >> 13);
    return float(h & 65535u) / 65535.0f;
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 d = p - i;
    float3 f = d * d * (3.0f - 2.0f * d);
    float low = mix(mix(random(i), random(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 0.0f)), random(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y);
    float high = mix(mix(random(i + float3(0.0f, 0.0f, 1.0f)), random(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 1.0f)), random(i + float3(1.0f)), f.x), f.y);
    return mix(low, high, f.z);
}

inline __attribute__((always_inline)) float hurricane_matter(float3 p, float4 shape, float4 turn, bool fine) {
    float r = length(p.xz);
    float x = r / shape.x;
    if (((r >= shape.y) || (p.y < 0.0f)) || (x < 0.55f)) {
        return 0.0f;
    }
    float out = r / shape.y;
    float top = shape.z * mix(1.0f, 0.42f, smoothstep(1.6f / max(shape.y / shape.x, 2.0f), 1.0f, out));
    if (p.y > top * 1.1f) {
        return 0.0f;
    }
    float spin = turn.x * turn.y;
    float2 d = float2(cos(-spin) * p.x - sin(-spin) * p.z, sin(-spin) * p.x + cos(-spin) * p.z) / shape.x;
    float3 e = float3(d.x, p.y / shape.x * 1.2f, d.y) * 2.2f;
    float3 q = float3(0.36f * e.x + 0.48f * e.y - 0.8f * e.z, (-0.8f) * e.x + 0.6f * e.y, 0.48f * e.x + 0.64f * e.y + 0.6f * e.z) + float3(128.0f);
    float n = 0.54f * noise(q);
    if (fine) {
        n += 0.29f * noise(float3(q.x * 0.8f + q.z * 0.6f, q.y + q.x * 0.3f, q.z * 0.8f - q.x * 0.6f) * 2.3f);
        n += 0.17f * noise(float3(q.x * 0.28f - q.z * 0.96f, q.y - q.z * 0.35f, q.z * 0.28f + q.x * 0.96f) * 5.3f);
    } else {
        n += 0.23f;
    }
    float arms = 0.5f + 0.5f * cos(2.0f * (atan2(p.z, p.x) - spin) + turn.y * 3.1f * log(max(x, 0.6f)));
    float wall = smoothstep(0.86f, 1.06f, x + (n - 0.5f) * 0.22f) * (1.0f - smoothstep(1.9f, 3.0f, x));
    float bands = smoothstep(0.5f, 0.88f, arms * 0.75f + (n - 0.35f) * 1.1f) * (1.0f - smoothstep(0.55f, 1.0f, out)) * smoothstep(1.2f, 2.2f, x);
    float cover = max(wall, bands);
    float h = p.y / top;
    return shape.w * cover * smoothstep(0.0f, 0.06f, h) * (1.0f - smoothstep(0.62f + 0.38f * n, 0.8f + 0.38f * n, h)) * smoothstep(0.22f, 0.55f, n + cover * 0.25f) * 14.0f / shape.z;
}

inline __attribute__((always_inline)) Ray met(Ray ray, float at, float matter, float step_size, float3 light) {
    float taken = 1.0f - exp((-matter) * step_size);
    return Ray{ray.light + ray.through * taken * light, ray.through * (1.0f - taken), min(ray.first, at)};
}

inline __attribute__((always_inline)) float funnel_radius(float s, float ceiling, float radius) {
    return radius * (0.5f + 0.42f * exp((-s) * 11.0f) + 1.15f * s) + ceiling * 0.44f * powr(s, 4.2f);
}

inline __attribute__((always_inline)) float2 funnel_axis(float s, float ceiling, float4 kind, float4 lean) {
    float2 slow = float2(sin(s * 5.2f - lean.z), cos(s * 4.1f - lean.z + 1.0f)) * 1.5f * s * (1.0f - s * 0.6f);
    float2 fast_ = float2(sin(s * 13.0f + lean.z * 2.0f), cos(s * 11.0f + lean.z * 2.0f)) * 0.22f * s;
    return lean.xy * ceiling * powr(s, 1.5f) + kind.x * (slow + fast_);
}

inline __attribute__((always_inline)) float2 funnel_matter(float3 p, float ceiling, float4 kind, float4 lean, bool fine) {
    float s = clamp(p.y / ceiling, 0.0f, 1.0f);
    float2 r = p.xz - funnel_axis(s, ceiling, kind, lean);
    float q = length(r);
    float radius = funnel_radius(s, ceiling, kind.x);
    float c = cos(kind.w);
    float n = sin(kind.w);
    float3 w = float3(r.x * c - r.y * n, p.y * 0.42f, r.x * n + r.y * c) / (kind.x * 1.1f) + float3(128.0f, 128.0f - lean.w, 128.0f);
    float a = 0.5f;
    float b = 0.0f;
    if (q < radius * 2.6f + kind.x * 5.0f) {
        a = 0.66f * noise(w) + 0.34f * noise(w * 2.3f + float3(17.0f, 31.0f, 7.0f));
        if (fine) {
            b = noise(w * 5.1f + float3(43.0f, 11.0f, 29.0f)) - 0.5f;
        }
    }
    float hangs = 1.0f - kind.y * 1.12f;
    float missing = 1.0f - smoothstep(hangs - 0.1f, hangs + 0.02f, s);
    float rough = mix(0.72f, 0.8f, smoothstep(0.5f, 1.0f, s));
    float edge = q / radius + (a - 0.5f) * rough * 1.6f + b * 0.55f;
    float cloud = (1.0f - smoothstep(0.78f, 1.08f, edge)) * (1.0f - missing) * mix(2.75f, 1.1f, smoothstep(0.6f, 1.0f, s)) / kind.x * (1.0f - smoothstep(0.97f, 1.03f, p.y / ceiling));
    if (s > 0.62f) {
        float lid = 1.0f - smoothstep(0.55f, 1.1f, q / (ceiling * 0.95f) + (a - 0.5f) * 0.9f);
        float low = ceiling * (1.0f - 0.16f * lid * (0.5f + a));
        cloud = max(cloud, 0.012f * lid * smoothstep(low - ceiling * 0.05f, low + ceiling * 0.04f, p.y) * min(kind.y * 2.0f, 1.0f));
    }
    float g = p.y / (kind.x * mix(3.2f, 2.2f, kind.z));
    float dust = 0.0f;
    if (g < 1.6f) {
        float bowl = kind.x * mix(1.35f, 1.1f, kind.z) * (1.0f + 1.5f * sqrt(max(g, 0.0f)));
        float z = q / bowl + (a - 0.5f) * 1.5f + b * 0.5f;
        dust = (1.0f - smoothstep(0.72f, 1.18f, z)) * exp((-g) * 1.9f) * (0.5f + a) * mix(1.65f, 1.43f, kind.z) / kind.x * smoothstep(0.55f, 0.95f, kind.y) * (1.0f - smoothstep(1.1f, 1.6f, g));
    }
    return float2(cloud, dust);
}

inline __attribute__((always_inline)) float3 flash(float strength) {
    return float3(0.72f, 0.82f, 1.0f) * strength;
}

inline __attribute__((always_inline)) float3 front_place(float3 p, float4 at, float4 way) {
    float3 d = p - at.xyz;
    return float3(d.x * way.y - d.z * way.x, d.x * way.x + d.z * way.y, d.y);
}

inline __attribute__((always_inline)) float front_rim(float s) {
    return 9000.0f * sin(s / 67000.0f + 0.4f) + 5000.0f * sin(s / 23000.0f + 2.6f) + 2600.0f * sin(s / 38000.0f + 1.1f) + 2300.0f * abs(sin(s / 11000.0f + 0.6f * sin(s / 27000.0f))) + 800.0f * abs(sin(s / 2700.0f + 0.9f * sin(s / 7100.0f)));
}

inline __attribute__((always_inline)) float front_inside(float2 q, float4 way, float lobes) {
    float deep = way.z * 0.5f;
    float u = q.x / way.z;
    float v = q.y / deep;
    float k = length(float2(u, v));
    float slope = length(float2(u * 0.5f, v));
    float inner = deep;
    if (slope > 0.001f) {
        inner = deep * k * (1.0f - k) / slope;
    }
    return inner + front_rim(atan2(u, v) * way.z * 0.75f / lobes) * lobes * smoothstep(-0.5f, 0.3f, v);
}

inline __attribute__((always_inline)) float leans_back(float s) {
    return 0.16f * s + 0.95f * s * s * s * s;
}

inline __attribute__((always_inline)) float2 front_body(float3 q, float4 at, float4 way, float lobes) {
    float inner = front_inside(q.xy, way, lobes);
    return float2(min((inner - way.w * leans_back(max(q.z, 0.0f) / at.w)) * 0.86f, at.w * (1.0f - 0.28f * smoothstep(1.0f, 7.0f, inner / at.w)) - q.z), inner);
}

inline __attribute__((always_inline)) float slope_at(float3 cell, float3 from) {
    float h = random(cell);
    return dot(float3(h, fract(h * 61.7f), fract(h * 3719.3f)) * 2.0f - 1.0f, from);
}

inline __attribute__((always_inline)) float billow(float3 p) {
    float3 i = floor(p);
    float3 f = p - i;
    float3 w = f * f * f * (f * (f * 6.0f - 15.0f) + 10.0f);
    float2 o = float2(0.0f, 1.0f);
    float a = mix(mix(slope_at(i, f), slope_at(i + o.yxx, f - o.yxx), w.x), mix(slope_at(i + o.xyx, f - o.xyx), slope_at(i + o.yyx, f - o.yyx), w.x), w.y);
    float b = mix(mix(slope_at(i + o.xxy, f - o.xxy), slope_at(i + o.yxy, f - o.yxy), w.x), mix(slope_at(i + o.xyy, f - o.xyy), slope_at(i + 1.0f, f - 1.0f), w.x), w.y);
    return min(abs(mix(a, b, w.z)) * 2.0f, 1.0f);
}

inline __attribute__((always_inline)) float front_matter(float3 q, float pixel, float4 at, float4 way, float4 roll, bool fine) {
    float height = at.w;
    float full = way.w;
    float rough = 0.55f * height;
    float2 body = front_body(q, at, way, roll.w);
    if ((body.x < (-rough)) || (q.z < (-0.1f) * full)) {
        return 0.0f;
    }
    float inner = body.x;
    float y = q.y / (way.z * 0.5f);
    float far = 1.0f;
    if (y < 0.75f) {
        float across = 0.94f * q.x + 0.34f * q.y;
        float along = 0.94f * q.y - 0.34f * q.x;
        float k = 0.65f * noise(float3(across / (way.z * 0.16f), along / (way.z * 0.5f), 7.0f) + 128.0f) + 0.35f * noise(float3(across / (way.z * 0.05f), along / (way.z * 0.17f), 19.0f) + 128.0f) - 0.45f;
        float rear = 1.0f - smoothstep(-0.1f, 0.75f, y);
        inner = min(inner, (body.y - rear * way.z * (0.12f + 0.7f * k)) * 0.5f);
        if (inner < (-rough)) {
            return 0.0f;
        }
        far = smoothstep(-0.95f, 0.45f, y + k * 2.4f * rear + 0.25f * (1.0f - rear));
    }
    float3 r = float3(0.8f * q.x + 0.6f * q.y, 0.8f * q.y - 0.6f * q.x, q.z);
    float big = noise(r / (full * 2.6f) + float3(128.0f, 128.0f, 128.0f - roll.x * 0.24f));
    float large = billow(r / (full * 0.62f) + float3(128.0f, 131.0f, 128.0f - roll.x) + float3(0.0f, 0.0f, big));
    float x = (big - 0.5f) * 1.05f + (large - 0.36f) * 0.62f;
    if (pixel < full * 0.1f) {
        x += (billow(r.yxz / (full * 0.2f) + float3(141.0f, 128.0f, 128.0f - roll.y) + float3(large * 0.5f)) - 0.36f) * 0.3f;
    }
    if (fine && (pixel < full * 0.03f)) {
        x += (billow(r / (full * 0.06f) + float3(128.0f, 149.0f, 128.0f - roll.z)) - 0.36f) * 0.12f;
    }
    float s = clamp(q.z / height, 0.0f, 1.0f);
    float d = inner + x * rough * (0.35f + 0.65f * smoothstep(0.0f, 0.45f, s)) * (1.0f - 0.55f * smoothstep(0.95f, 1.35f, q.z / height));
    if (d <= 0.0f) {
        return 0.0f;
    }
    return smoothstep(0.0f, mix(0.045f, 0.17f, s) * full + pixel * 2.0f, d) * mix(52.0f, 17.0f, s) / full * mix(0.006f, 1.0f, far * far * far) * (0.55f + 0.9f * big);
}

)"
R"(fragment float4 fs_main(Corner corner [[stage_in]], constant Weather& weather [[buffer(1)]], texture2d<float> picture [[texture(0)]], sampler picture_sampler [[sampler(0)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]]) {
    float2 s = corner.screen;
    float2 uv = picture_uv(weather.screen, s);
    float4 behind = picture.sample(picture_sampler, uv, level(0.0f));
    float depth = depths.sample(depths_sampler, uv, level(0.0f)).x;
    float3 origin = weather.eye.xyz;
    float3 whole = weather.x_way.xyz * (s.x * 2.0f - 1.0f) + weather.y_way.xyz * (s.y * 2.0f - 1.0f) + weather.z_way.xyz;
    float stretch = length(whole);
    float3 way = whole / stretch;
    float reach = 200000.0f;
    if (depth < 0.9999999f) {
        reach = min(weather.z_way.w / (depth * weather.screen.w + 1.0f - weather.screen.w - weather.eye.w) * stretch, 200000.0f);
    }
    float3 sun = weather.sun.xyz;
    float3 sunlight = weather.sun_colour.xyz;
    float3 sky = weather.sky_colour.xyz;
    float daylight = weather.options.y;
    float along = dot(way, sun);
    float shift = fract(52.98292f * fract(dot(floor(s / weather.screen.xy), float2(0.06711056f, 0.00583715f))));
    Ray ray = Ray{float3(0.0f), 1.0f, reach};
    if (weather.shape.w > 0.0f) {
        float4 shape = weather.shape;
        float3 o = origin - weather.middle.xyz;
        float2 hit = cylinder_hit(o, way, shape.y, 0.0f, shape.z * 1.1f, reach);
        if (hit.y > hit.x) {
            float forward = mix(0.55f, thrown(0.45f, along), 0.45f);
            float step_size = min((hit.y - hit.x) / weather.options.x, shape.x * 1.5f);
            float t = hit.x + step_size * shift;
            ray.first = min(ray.first, hit.x);
            for (int i = 0, i_end1 = 96; i < i_end1; i++) {
                if ((t >= hit.y) || (ray.through < 0.01f)) {
                    break;
                }
                float3 p = o + way * t;
                float k = hurricane_matter(p, shape, weather.turn, step_size < shape.x);
                if (k > 0.0f) {
                    float all_ = 0.0f;
                    for (int j = 1, j_end2 = 4; j < j_end2; j++) {
                        float far = float(j);
                        all_ += hurricane_matter(p + sun * (shape.z * 0.16f * far * far), shape, weather.turn, false) * shape.z * 0.16f * (2.0f * far - 1.0f);
                    }
                    float3 light = sunlight * forward * 0.62f * (exp(-all_) + 0.18f * exp((-all_) * 0.18f)) + sky * (0.25f + 0.45f * clamp(p.y / shape.z, 0.0f, 1.0f));
                    ray = met(ray, ray.first, k, step_size, light);
                    t += step_size;
                } else {
                    t += step_size * 1.6f;
                }
            }
        }
    }
    float3 side = normalize(float3(sun.x, 0.35f, sun.z) + 0.001f);
    float3 open = sunlight * (0.07f + 0.3f * daylight) + sky * 0.56f;
    float towards = max(dot(way, side), 0.0f);
    float glow = 0.75f + 0.65f * towards * towards;
    for (int f = 0, f_end3 = 4; f < f_end3; f++) {
        float4 kind = weather.kinds[f];
        if (kind.x <= 0.0f) {
            continue;
        }
        float4 lean = weather.leans[f];
        float ceiling = weather.feet[f].w;
        float3 o = origin - weather.feet[f].xyz;
        float2 middle = lean.xy * ceiling * 0.4f;
        float2 hit = cylinder_hit(o - float3(middle.x, 0.0f, middle.y), way, ceiling * 0.95f + kind.x * 8.0f, -2.0f, ceiling * 1.03f, reach);
        if (hit.y <= hit.x) {
            continue;
        }
        float t = hit.x;
        bool begun = false;
        for (int i = 0, i_end4 = 96; i < i_end4; i++) {
            if (((float(i) >= weather.options.x) || (t >= hit.y)) || (ray.through < 0.02f)) {
                break;
            }
            float3 p = o + way * t;
            float up = clamp(p.y / ceiling, 0.0f, 1.0f);
            float radius = funnel_radius(up, ceiling, kind.x);
            float off = length(p.xz - funnel_axis(up, ceiling, kind, lean));
            float skin = max(radius * 1.75f, select(0.0f, kind.x * 5.2f, p.y < kind.x * 7.0f));
            if (p.y > ceiling * 0.6f) {
                skin = max(skin, ceiling * 1.05f);
            }
            float unit = kind.x * 0.1f;
            if (off - skin > unit) {
                t += max((off - skin) * 0.75f, unit);
                continue;
            }
            float step_size = clamp(max(radius * 0.13f, max(off - radius * 1.45f, 0.0f) * 0.4f), unit * 0.6f, max(unit * 0.6f, ceiling * 0.09f));
            if (!begun) {
                t += step_size * (shift - 0.5f);
                begun = true;
                p = o + way * t;
            }
            float2 m = funnel_matter(p, ceiling, kind, lean, true);
            float k = m.x + m.y;
            if (k > 1e-6f) {
                float2 to_sun = funnel_matter(p + side * max(radius * 0.55f, unit * 2.0f), ceiling, kind, lean, false);
                float2 above = funnel_matter(p + float3(0.0f, max(radius * 0.7f, unit * 4.0f), 0.0f), ceiling, kind, lean, false);
                float shade = exp((-(to_sun.x + to_sun.y)) * max(radius * 0.75f, unit * 3.0f) * 1.1f);
                float roof = exp((-(above.x + above.y)) * max(radius * 0.7f, unit * 4.0f) * 0.6f);
                float under = 1.0f - 0.72f * smoothstep(0.45f, 1.0f, up);
                float4 dust = weather.dusts[f];
                float3 tone = mix(mix(float3(0.47f, 0.49f, 0.52f), float3(0.66f, 0.69f, 0.72f), kind.z), dust.xyz * 0.85f, m.y / k);
                float flames = 0.4f + 0.6f * noise(p / kind.x * 2.0f + float3(128.0f, 128.0f - lean.w * 2.0f, 128.0f));
                float3 light = open * (shade * 1.05f * glow + roof * 0.34f + 0.17f) * under * tone + float3(1.0f, 0.36f, 0.07f) * dust.w * 3.0f * exp((-up) * 5.0f) * flames + flash(weather.options.z) * 0.25f;
                ray = met(ray, t, k, step_size, light);
            }
            t += step_size;
        }
    }
    if (weather.front_place.w > 0.0f) {
        float4 front = weather.front_way;
        float full = front.w;
        float height = weather.front_place.w;
        float3 c = weather.front_colour.xyz;
        float2 hit = cylinder_hit(origin - weather.front_place.xyz, way, front.z * 1.35f, (-0.1f) * full, height * 1.6f, reach);
        if (hit.y > hit.x) {
            float t = hit.x;
            bool begun = false;
            float many = mix(1.0f, thrown(0.35f, along), 0.5f);
            for (int i = 0, i_end5 = 150; i < i_end5; i++) {
                if (((t >= hit.y) || (ray.through < 0.012f)) || (begun && (float(i) > weather.options.x + 60.0f))) {
                    break;
                }
                float3 p = origin + way * t;
                float3 q = front_place(p, weather.front_place, front);
                float pixel = t * weather.screen.y * 1.2f;
                float s = clamp(q.z / height, 0.0f, 1.0f);
                float lean = 0.16f + 3.8f * s * s * s;
                float inner = front_inside(q.xy, front, weather.front_roll.w);
                float a = (full * leans_back(s) - inner) * 0.86f;
                if (q.z < height) {
                    a = a / sqrt(1.0f + lean * lean * full * full / (height * height));
                }
                float gap = max(a, q.z - height) - 0.56f * height;
                if (gap > height * 0.04f) {
                    t += max(gap * 0.85f, full * 0.03f);
                    continue;
                }
                float step_size = max(max(min(full * 0.03f, 2.0f + t * 0.25f), pixel * 0.7f), select(0.0f, full * 0.02f, begun));
                if (inner > 3.0f * height) {
                    step_size = max(step_size, height * 0.35f);
                }
                if (!begun) {
                    t += step_size * (shift - 0.5f);
                    begun = true;
                }
                float k = front_matter(q, pixel, weather.front_place, front, weather.front_roll, true) * weather.front_colour.w * (1.0f - 0.85f * weather.options.w);
                if (k > 1e-7f) {
                    float all_ = 0.0f;
                    float h = full * 0.05f;
                    float u = 0.0f;
                    for (int j = 0, j_end6 = 3; j < j_end6; j++) {
                        all_ += front_matter(front_place(p + sun * (u + h * 0.6f), weather.front_place, front), max(pixel, h * 0.5f), weather.front_place, front, weather.front_roll, false) * h;
                        u += h;
                        h = h * 2.7f;
                    }
                    all_ = all_ * weather.front_colour.w;
                    float body = max(min(inner - full * leans_back(s), height - q.z) + 0.2f * height, 0.0f);
                    float free = (0.16f + 0.84f * smoothstep(0.0f, 1.0f, s)) * mix(0.35f, 1.0f, exp((-body) / (0.55f * full)));
                    float3 tone = mix(float3(1.0f), c / max(c.x, 0.01f), 0.45f + 0.35f * (1.0f - exp((-all_) * 0.4f)));
                    float3 direct = sunlight * (0.4f * many * (exp(-all_) + 0.45f * exp((-all_) * 0.25f) + 0.1f * exp((-all_) * 0.05f))) * smoothstep(-0.05f, 0.05f, sun.y);
                    float3 light = (direct + sky * 0.62f * free) * c * tone * mix(0.5f, 1.0f, smoothstep(-0.05f, 0.6f, s)) + flash(weather.options.z) * 0.06f * c;
                    light = mix(light, c * 0.65f * (sky * 0.75f + sunlight * 0.3f * daylight), weather.options.w);
                    ray = met(ray, t, k, step_size, light);
                }
                t += step_size;
            }
        }
    }
    float3 c = behind.xyz * ray.through + ray.light;
    if (weather.veil.w > 0.0f) {
        float away = select(reach, min(ray.first, reach), ray.through < 0.5f);
        float seen = exp((-weather.veil.w) * min(away, 60000.0f));
        c = c * seen + (weather.veil.xyz * (sky * 0.75f + sunlight * 0.3f * daylight) + flash(weather.options.z) * 0.12f) * (1.0f - seen);
    }
    return float4(c, behind.w);
}

)");

} // namespace volumes

namespace lines {

inline constexpr const char* kVertex = R"(
struct Lines {
    mat4x4 view_projection;
    vec4 screen;
    vec4 lens;
};
struct End {
    vec4 position;
    vec2 across;
    vec4 tint;
};
layout(std140) uniform U0 { Lines u0; };

layout(location = 0) in vec3 _p2vs_location0;
layout(location = 1) in vec3 _p2vs_location1;
layout(location = 2) in vec4 _p2vs_location2;
layout(location = 3) in vec4 _p2vs_location3;
smooth out vec2 _vs2fs_location0;
smooth out vec4 _vs2fs_location1;

void main() {
    vec3 a_1 = _p2vs_location0;
    vec3 b = _p2vs_location1;
    vec4 style = _p2vs_location2;
    vec4 tint = _p2vs_location3;
    vec4 from = vec4(0.0);
    vec4 to = vec4(0.0);
    vec4 position = vec4(2.0, 2.0, 2.0, 1.0);
    float bright = 0.0;
    vec2 e = vec2(0.0, 1.0);
    Lines lines = u0;
    from = (lines.view_projection * vec4(a_1, 1.0));
    to = (lines.view_projection * vec4(b, 1.0));
    float _e26 = from.w;
    float _e29 = to.w;
    if (((_e26 > 0.05) || (_e29 > 0.05))) {
        float _e33 = from.w;
        if ((_e33 < 0.05)) {
            vec4 _e35 = from;
            vec4 _e36 = to;
            float _e38 = from.w;
            float _e41 = to.w;
            float _e43 = from.w;
            from = mix(_e35, _e36, ((0.05 - _e38) / (_e41 - _e43)));
        }
        float _e48 = to.w;
        if ((_e48 < 0.05)) {
            vec4 _e50 = to;
            vec4 _e51 = from;
            float _e53 = to.w;
            float _e56 = from.w;
            float _e58 = to.w;
            to = mix(_e50, _e51, ((0.05 - _e53) / (_e56 - _e58)));
        }
        vec2 half_ = (vec2(0.5) / lines.screen.xy);
        vec4 _e67 = to;
        float _e70 = to.w;
        vec4 _e73 = from;
        float _e76 = from.w;
        vec2 along_2 = (((_e67.xy / vec2(_e70)) - (_e73.xy / vec2(_e76))) * half_);
        if ((length(along_2) > 0.0001)) {
            e = (along_2 / vec2(length(along_2)));
        }
        vec4 _e91 = from;
        vec4 _e92 = to;
        position = ((style.y > 0.5) ? _e92 : _e91);
        float least = mix(0.7, 3.2, tint.w);
        float _e106 = position.w;
        float width = ((style.z * lines.lens.x) / _e106);
        float _e109 = e.y;
        float _e112 = e.x;
        vec2 _e118 = e;
        float _e130 = position.w;
        vec2 moved = (((((vec2(-(_e109), _e112) * style.x) * max(width, least)) + ((_e118 * ((style.y * 2.0) - 1.0)) * 0.7)) / half_) * _e130);
        vec4 _e132 = position;
        vec4 _e135 = position;
        position = vec4((_e132.xy + moved), _e135.zw);
        bright = (style.w * mix(sqrt(min((width / least), 1.0)), 1.0, tint.w));
    }
    vec4 _e147 = position;
    float _e149 = bright;
    End _tmp_return = End(_e147, vec2(style.x, _e149), tint);
    gl_Position = _tmp_return.position;
    _vs2fs_location0 = _tmp_return.across;
    _vs2fs_location1 = _tmp_return.tint;
    return;
}
)";

inline constexpr const char* kFragment = R"(
struct Lines {
    mat4x4 view_projection;
    vec4 screen;
    vec4 lens;
};
struct End {
    vec4 position;
    vec2 across;
    vec4 tint;
};
layout(std140) uniform U0 { Lines u0; };

uniform highp sampler2D tex1;

smooth in vec2 _vs2fs_location0;
smooth in vec4 _vs2fs_location1;
layout(location = 0) out vec4 _fs2p_location0;

void main() {
    End end = End(gl_FragCoord, _vs2fs_location0, _vs2fs_location1);
    vec4 _e9 = u0.screen;
    vec4 _e13 = textureLod(tex1, vec2((end.position.xy * _e9.xy)), 0.0);
    if ((end.position.z > _e13.x)) {
        {
            discard;
            _fs2p_location0 = vec4(0.0);
            return;
        }
    }
    float x_3 = abs(end.across.x);
    float light_2 = ((1.0 - smoothstep(0.12, 0.34, x_3)) + ((exp(((-(x_3) * x_3) * 7.0)) * 0.1) * (1.0 - x_3)));
    float cover_1 = (mix((1.0 - (x_3 * x_3)), light_2, end.tint.w) * end.across.y);
    _fs2p_location0 = vec4((end.tint.xyz * cover_1), (cover_1 * (1.0 - end.tint.w)));
    return;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
struct Ray {
    float3 light;
    float through;
    float first;
};

struct Lines {
    float4x4 view_projection;
    float4 screen;
    float4 lens;
};

struct End {
    float4 position [[position]];
    float2 across [[user(locn0)]];
    float4 tint [[user(locn1)]];
};

inline __attribute__((always_inline)) float2 picture_uv(float4 screen, float2 p) {
    return float2(p.x, select(p.y, 1.0f - p.y, screen.z > 0.5f));
}

inline __attribute__((always_inline)) float2 cylinder_hit(float3 o, float3 d, float radius, float low, float high, float reach) {
    float2 miss = float2(1.0f, -1.0f);
    float a = dot(d.xz, d.xz);
    float b = dot(o.xz, d.xz);
    float c = dot(o.xz, o.xz) - radius * radius;
    float from = 0.0f;
    float to = reach;
    if (a < 1e-9f) {
        if (c > 0.0f) {
            return miss;
        }
    } else {
        float q = b * b - a * c;
        if (q <= 0.0f) {
            return miss;
        }
        from = max(from, ((-b) - sqrt(q)) / a);
        to = min(to, ((-b) + sqrt(q)) / a);
    }
    if (abs(d.y) < 1e-6f) {
        if ((o.y < low) || (o.y > high)) {
            return miss;
        }
    } else {
        float u = (low - o.y) / d.y;
        float v = (high - o.y) / d.y;
        from = max(from, min(u, v));
        to = min(to, max(u, v));
    }
    return float2(from, to);
}

inline __attribute__((always_inline)) float thrown(float g, float along) {
    return (1.0f - g * g) / powr(max(1.0f + g * g - 2.0f * g * along, 0.001f), 1.5f);
}

inline __attribute__((always_inline)) float random(float3 cell) {
    uint x = uint(int(cell.x)) & 255u;
    uint y = uint(int(cell.y)) & 255u;
    uint z = uint(int(cell.z)) & 255u;
    uint h = ((x * 1597334677u) + (y * 3812015801u)) + (z * 2798796415u);
    h = (h ^ (h >> 16)) * 2246822519u;
    h = h ^ (h >> 13);
    return float(h & 65535u) / 65535.0f;
}

inline __attribute__((always_inline)) float noise(float3 p) {
    float3 i = floor(p);
    float3 d = p - i;
    float3 f = d * d * (3.0f - 2.0f * d);
    float low = mix(mix(random(i), random(i + float3(1.0f, 0.0f, 0.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 0.0f)), random(i + float3(1.0f, 1.0f, 0.0f)), f.x), f.y);
    float high = mix(mix(random(i + float3(0.0f, 0.0f, 1.0f)), random(i + float3(1.0f, 0.0f, 1.0f)), f.x), mix(random(i + float3(0.0f, 1.0f, 1.0f)), random(i + float3(1.0f)), f.x), f.y);
    return mix(low, high, f.z);
}

inline __attribute__((always_inline)) float hurricane_matter(float3 p, float4 shape, float4 turn, bool fine) {
    float r = length(p.xz);
    float x = r / shape.x;
    if (((r >= shape.y) || (p.y < 0.0f)) || (x < 0.55f)) {
        return 0.0f;
    }
    float out = r / shape.y;
    float top = shape.z * mix(1.0f, 0.42f, smoothstep(1.6f / max(shape.y / shape.x, 2.0f), 1.0f, out));
    if (p.y > top * 1.1f) {
        return 0.0f;
    }
    float spin = turn.x * turn.y;
    float2 d = float2(cos(-spin) * p.x - sin(-spin) * p.z, sin(-spin) * p.x + cos(-spin) * p.z) / shape.x;
    float3 e = float3(d.x, p.y / shape.x * 1.2f, d.y) * 2.2f;
    float3 q = float3(0.36f * e.x + 0.48f * e.y - 0.8f * e.z, (-0.8f) * e.x + 0.6f * e.y, 0.48f * e.x + 0.64f * e.y + 0.6f * e.z) + float3(128.0f);
    float n = 0.54f * noise(q);
    if (fine) {
        n += 0.29f * noise(float3(q.x * 0.8f + q.z * 0.6f, q.y + q.x * 0.3f, q.z * 0.8f - q.x * 0.6f) * 2.3f);
        n += 0.17f * noise(float3(q.x * 0.28f - q.z * 0.96f, q.y - q.z * 0.35f, q.z * 0.28f + q.x * 0.96f) * 5.3f);
    } else {
        n += 0.23f;
    }
    float arms = 0.5f + 0.5f * cos(2.0f * (atan2(p.z, p.x) - spin) + turn.y * 3.1f * log(max(x, 0.6f)));
    float wall = smoothstep(0.86f, 1.06f, x + (n - 0.5f) * 0.22f) * (1.0f - smoothstep(1.9f, 3.0f, x));
    float bands = smoothstep(0.5f, 0.88f, arms * 0.75f + (n - 0.35f) * 1.1f) * (1.0f - smoothstep(0.55f, 1.0f, out)) * smoothstep(1.2f, 2.2f, x);
    float cover = max(wall, bands);
    float h = p.y / top;
    return shape.w * cover * smoothstep(0.0f, 0.06f, h) * (1.0f - smoothstep(0.62f + 0.38f * n, 0.8f + 0.38f * n, h)) * smoothstep(0.22f, 0.55f, n + cover * 0.25f) * 14.0f / shape.z;
}

inline __attribute__((always_inline)) Ray met(Ray ray, float at, float matter, float step_size, float3 light) {
    float taken = 1.0f - exp((-matter) * step_size);
    return Ray{ray.light + ray.through * taken * light, ray.through * (1.0f - taken), min(ray.first, at)};
}

inline __attribute__((always_inline)) float funnel_radius(float s, float ceiling, float radius) {
    return radius * (0.5f + 0.42f * exp((-s) * 11.0f) + 1.15f * s) + ceiling * 0.44f * powr(s, 4.2f);
}

inline __attribute__((always_inline)) float2 funnel_axis(float s, float ceiling, float4 kind, float4 lean) {
    float2 slow = float2(sin(s * 5.2f - lean.z), cos(s * 4.1f - lean.z + 1.0f)) * 1.5f * s * (1.0f - s * 0.6f);
    float2 fast_ = float2(sin(s * 13.0f + lean.z * 2.0f), cos(s * 11.0f + lean.z * 2.0f)) * 0.22f * s;
    return lean.xy * ceiling * powr(s, 1.5f) + kind.x * (slow + fast_);
}

inline __attribute__((always_inline)) float2 funnel_matter(float3 p, float ceiling, float4 kind, float4 lean, bool fine) {
    float s = clamp(p.y / ceiling, 0.0f, 1.0f);
    float2 r = p.xz - funnel_axis(s, ceiling, kind, lean);
    float q = length(r);
    float radius = funnel_radius(s, ceiling, kind.x);
    float c = cos(kind.w);
    float n = sin(kind.w);
    float3 w = float3(r.x * c - r.y * n, p.y * 0.42f, r.x * n + r.y * c) / (kind.x * 1.1f) + float3(128.0f, 128.0f - lean.w, 128.0f);
    float a = 0.5f;
    float b = 0.0f;
    if (q < radius * 2.6f + kind.x * 5.0f) {
        a = 0.66f * noise(w) + 0.34f * noise(w * 2.3f + float3(17.0f, 31.0f, 7.0f));
        if (fine) {
            b = noise(w * 5.1f + float3(43.0f, 11.0f, 29.0f)) - 0.5f;
        }
    }
    float hangs = 1.0f - kind.y * 1.12f;
    float missing = 1.0f - smoothstep(hangs - 0.1f, hangs + 0.02f, s);
    float rough = mix(0.72f, 0.8f, smoothstep(0.5f, 1.0f, s));
    float edge = q / radius + (a - 0.5f) * rough * 1.6f + b * 0.55f;
    float cloud = (1.0f - smoothstep(0.78f, 1.08f, edge)) * (1.0f - missing) * mix(2.75f, 1.1f, smoothstep(0.6f, 1.0f, s)) / kind.x * (1.0f - smoothstep(0.97f, 1.03f, p.y / ceiling));
    if (s > 0.62f) {
        float lid = 1.0f - smoothstep(0.55f, 1.1f, q / (ceiling * 0.95f) + (a - 0.5f) * 0.9f);
        float low = ceiling * (1.0f - 0.16f * lid * (0.5f + a));
        cloud = max(cloud, 0.012f * lid * smoothstep(low - ceiling * 0.05f, low + ceiling * 0.04f, p.y) * min(kind.y * 2.0f, 1.0f));
    }
    float g = p.y / (kind.x * mix(3.2f, 2.2f, kind.z));
    float dust = 0.0f;
    if (g < 1.6f) {
        float bowl = kind.x * mix(1.35f, 1.1f, kind.z) * (1.0f + 1.5f * sqrt(max(g, 0.0f)));
        float z = q / bowl + (a - 0.5f) * 1.5f + b * 0.5f;
        dust = (1.0f - smoothstep(0.72f, 1.18f, z)) * exp((-g) * 1.9f) * (0.5f + a) * mix(1.65f, 1.43f, kind.z) / kind.x * smoothstep(0.55f, 0.95f, kind.y) * (1.0f - smoothstep(1.1f, 1.6f, g));
    }
    return float2(cloud, dust);
}

inline __attribute__((always_inline)) float3 flash(float strength) {
    return float3(0.72f, 0.82f, 1.0f) * strength;
}

inline __attribute__((always_inline)) float3 front_place(float3 p, float4 at, float4 way) {
    float3 d = p - at.xyz;
    return float3(d.x * way.y - d.z * way.x, d.x * way.x + d.z * way.y, d.y);
}

inline __attribute__((always_inline)) float front_rim(float s) {
    return 9000.0f * sin(s / 67000.0f + 0.4f) + 5000.0f * sin(s / 23000.0f + 2.6f) + 2600.0f * sin(s / 38000.0f + 1.1f) + 2300.0f * abs(sin(s / 11000.0f + 0.6f * sin(s / 27000.0f))) + 800.0f * abs(sin(s / 2700.0f + 0.9f * sin(s / 7100.0f)));
}

inline __attribute__((always_inline)) float front_inside(float2 q, float4 way, float lobes) {
    float deep = way.z * 0.5f;
    float u = q.x / way.z;
    float v = q.y / deep;
    float k = length(float2(u, v));
    float slope = length(float2(u * 0.5f, v));
    float inner = deep;
    if (slope > 0.001f) {
        inner = deep * k * (1.0f - k) / slope;
    }
    return inner + front_rim(atan2(u, v) * way.z * 0.75f / lobes) * lobes * smoothstep(-0.5f, 0.3f, v);
}

inline __attribute__((always_inline)) float leans_back(float s) {
    return 0.16f * s + 0.95f * s * s * s * s;
}

inline __attribute__((always_inline)) float2 front_body(float3 q, float4 at, float4 way, float lobes) {
    float inner = front_inside(q.xy, way, lobes);
    return float2(min((inner - way.w * leans_back(max(q.z, 0.0f) / at.w)) * 0.86f, at.w * (1.0f - 0.28f * smoothstep(1.0f, 7.0f, inner / at.w)) - q.z), inner);
}

inline __attribute__((always_inline)) float slope_at(float3 cell, float3 from) {
    float h = random(cell);
    return dot(float3(h, fract(h * 61.7f), fract(h * 3719.3f)) * 2.0f - 1.0f, from);
}

inline __attribute__((always_inline)) float billow(float3 p) {
    float3 i = floor(p);
    float3 f = p - i;
    float3 w = f * f * f * (f * (f * 6.0f - 15.0f) + 10.0f);
    float2 o = float2(0.0f, 1.0f);
    float a = mix(mix(slope_at(i, f), slope_at(i + o.yxx, f - o.yxx), w.x), mix(slope_at(i + o.xyx, f - o.xyx), slope_at(i + o.yyx, f - o.yyx), w.x), w.y);
    float b = mix(mix(slope_at(i + o.xxy, f - o.xxy), slope_at(i + o.yxy, f - o.yxy), w.x), mix(slope_at(i + o.xyy, f - o.xyy), slope_at(i + 1.0f, f - 1.0f), w.x), w.y);
    return min(abs(mix(a, b, w.z)) * 2.0f, 1.0f);
}

inline __attribute__((always_inline)) float front_matter(float3 q, float pixel, float4 at, float4 way, float4 roll, bool fine) {
    float height = at.w;
    float full = way.w;
    float rough = 0.55f * height;
    float2 body = front_body(q, at, way, roll.w);
    if ((body.x < (-rough)) || (q.z < (-0.1f) * full)) {
        return 0.0f;
    }
    float inner = body.x;
    float y = q.y / (way.z * 0.5f);
    float far = 1.0f;
    if (y < 0.75f) {
        float across = 0.94f * q.x + 0.34f * q.y;
        float along = 0.94f * q.y - 0.34f * q.x;
        float k = 0.65f * noise(float3(across / (way.z * 0.16f), along / (way.z * 0.5f), 7.0f) + 128.0f) + 0.35f * noise(float3(across / (way.z * 0.05f), along / (way.z * 0.17f), 19.0f) + 128.0f) - 0.45f;
        float rear = 1.0f - smoothstep(-0.1f, 0.75f, y);
        inner = min(inner, (body.y - rear * way.z * (0.12f + 0.7f * k)) * 0.5f);
        if (inner < (-rough)) {
            return 0.0f;
        }
        far = smoothstep(-0.95f, 0.45f, y + k * 2.4f * rear + 0.25f * (1.0f - rear));
    }
    float3 r = float3(0.8f * q.x + 0.6f * q.y, 0.8f * q.y - 0.6f * q.x, q.z);
    float big = noise(r / (full * 2.6f) + float3(128.0f, 128.0f, 128.0f - roll.x * 0.24f));
    float large = billow(r / (full * 0.62f) + float3(128.0f, 131.0f, 128.0f - roll.x) + float3(0.0f, 0.0f, big));
    float x = (big - 0.5f) * 1.05f + (large - 0.36f) * 0.62f;
    if (pixel < full * 0.1f) {
        x += (billow(r.yxz / (full * 0.2f) + float3(141.0f, 128.0f, 128.0f - roll.y) + float3(large * 0.5f)) - 0.36f) * 0.3f;
    }
    if (fine && (pixel < full * 0.03f)) {
        x += (billow(r / (full * 0.06f) + float3(128.0f, 149.0f, 128.0f - roll.z)) - 0.36f) * 0.12f;
    }
    float s = clamp(q.z / height, 0.0f, 1.0f);
    float d = inner + x * rough * (0.35f + 0.65f * smoothstep(0.0f, 0.45f, s)) * (1.0f - 0.55f * smoothstep(0.95f, 1.35f, q.z / height));
    if (d <= 0.0f) {
        return 0.0f;
    }
    return smoothstep(0.0f, mix(0.045f, 0.17f, s) * full + pixel * 2.0f, d) * mix(52.0f, 17.0f, s) / full * mix(0.006f, 1.0f, far * far * far) * (0.55f + 0.9f * big);
}

struct line_vertex_in {
    float3 a [[attribute(0)]];
    float3 b [[attribute(1)]];
    float4 style [[attribute(2)]];
    float4 tint [[attribute(3)]];
};

vertex End vs_main(line_vertex_in in_ [[stage_in]], constant Lines& lines [[buffer(1)]]) {
    float3 a = in_.a;
    float3 b = in_.b;
    float4 style = in_.style;
    float4 tint = in_.tint;
    float near_side = 0.05f;
    float4 from = lines.view_projection * float4(a, 1.0f);
    float4 to = lines.view_projection * float4(b, 1.0f);
    float4 position = float4(2.0f, 2.0f, 2.0f, 1.0f);
)"
R"(    float bright = 0.0f;
    if ((from.w > near_side) || (to.w > near_side)) {
        if (from.w < near_side) {
            from = mix(from, to, (near_side - from.w) / (to.w - from.w));
        }
        if (to.w < near_side) {
            to = mix(to, from, (near_side - to.w) / (from.w - to.w));
        }
        float2 half_ = 0.5f / lines.screen.xy;
        float2 along = (to.xy / to.w - from.xy / from.w) * half_;
        float2 e = float2(0.0f, 1.0f);
        if (length(along) > 0.0001f) {
            e = along / length(along);
        }
        position = select(from, to, style.y > 0.5f);
        float least = mix(0.7f, 3.2f, tint.w);
        float width = style.z * lines.lens.x / position.w;
        float2 moved = (float2(-e.y, e.x) * style.x * max(width, least) + e * (style.y * 2.0f - 1.0f) * 0.7f) / half_ * position.w;
        position = float4(position.xy + moved, position.zw);
        bright = style.w * mix(sqrt(min(width / least, 1.0f)), 1.0f, tint.w);
    }
    return End{position, float2(style.x, bright), tint};
}

fragment float4 fs_main(End end [[stage_in]], constant Lines& lines [[buffer(1)]], texture2d<float> depths [[texture(1)]], sampler depths_sampler [[sampler(1)]]) {
    if (end.position.z > depths.sample(depths_sampler, end.position.xy * lines.screen.xy, level(0.0f)).x) {
        {
            discard_fragment();
            return float4(0.0f);
        }
    }
    float x = abs(end.across.x);
    float light = 1.0f - smoothstep(0.12f, 0.34f, x) + exp((-x) * x * 7.0f) * 0.1f * (1.0f - x);
    float cover = mix(1.0f - x * x, light, end.tint.w) * end.across.y;
    return float4(end.tint.xyz * cover, cover * (1.0f - end.tint.w));
}
)");

} // namespace lines

} // namespace nemi::render::weather_volumes
