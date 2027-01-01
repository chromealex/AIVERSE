// Made by tools/fledge/shaders.py from sky_light.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::sky_light {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Sky {
    int side;
    uint pitch;
    uint2 empty;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float smith(float facing, float a2) {
    if (facing <= 0.0f) {
        return 0.0f;
    }
    return 2.0f * facing / (facing + sqrt(a2 + (1.0f - a2) * facing * facing));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 face(float rough, float u, float v) {
    float a2 = rough * rough * rough * rough;
    float z = sqrt((1.0f - u) / (1.0f + (a2 - 1.0f) * u));
    float s = sqrt(max(0.0f, 1.0f - z * z));
    return float3(s * cos(2.0f * 3.1415927f * v), s * sin(2.0f * 3.1415927f * v), z);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float van_der_corput(uint i) {
    return float(reverse_bits(i)) * 2.3283064e-10f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float2 factors(float facing, float rough) {
    float3 eye = float3(sqrt(max(0.0f, 1.0f - facing * facing)), 0.0f, facing);
    float a2 = rough * rough * rough * rough;
    float seen = smith(facing, a2);
    float2 sum = float2(0.0f);
    for (int i = 0, i_end1 = 512; i < i_end1; i++) {
        float3 h = face(rough, (float(i) + 0.5f) / 512.0f, van_der_corput(uint(i)));
        float along = dot(eye, h);
        float lit = 2.0f * along * h.z - facing;
        if (((along <= 0.0f) || (lit <= 0.0f)) || (h.z <= 0.0f)) {
            continue;
        }
        float light = seen * smith(lit, a2) * along / (h.z * facing);
        float edge = 1.0f - clamp(along, 0.0f, 1.0f);
        float fresnel = edge * edge * edge * edge * edge;
        sum = sum + float2((1.0f - fresnel) * light, fresnel * light);
    }
    return clamp(sum / 512.0f, float2(0.0f), float2(1.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 way_at(float u, float v) {
    float around = (u - 0.5f) * 2.0f * 3.1415927f;
    float down = v * 3.1415927f;
    return float3(cos(around) * sin(down), cos(down), sin(around) * sin(down));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 light_at(texture2d<float> sky, int side, int at_x, int at_y) {
    int x = ((at_x % side) + side) % side;
    int y = clamp(at_y, 0, side / 2 - 1);
    return 0.5f * (clamp(sky.read(uint2(int2(x, 2 * y))).xyz, float3(0.0f), float3(65504.0f)) + clamp(sky.read(uint2(int2(x, 2 * y + 1))).xyz, float3(0.0f), float3(65504.0f)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 light_from(texture2d<float> sky, int side, float3 way) {
    float u = atan2(way.z, way.x) / (2.0f * 3.1415927f) + 0.5f;
    float v = acos(clamp(way.y, -1.0f, 1.0f)) / 3.1415927f;
    float fx = u * float(side) - 0.5f;
    float fy = v * float(side / 2) - 0.5f;
    int x = int(floor(fx));
    int y = int(floor(fy));
    float a = fx - float(x);
    return mix(mix(light_at(sky, side, x, y), light_at(sky, side, x + 1, y), a), mix(light_at(sky, side, x, y + 1), light_at(sky, side, x + 1, y + 1), a), fy - float(y));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float3 blurred(texture2d<float> sky, int side, int band, int x, int y) {
    float3 n = way_at((float(x) + 0.5f) / 128.0f, (float(y) + 0.5f) / 64.0f);
    if (band == 0) {
        return light_from(sky, side, n);
    }
    float3 t = normalize(cross(select(float3(1.0f, 0.0f, 0.0f), float3(0.0f, 1.0f, 0.0f), abs(n.y) < 0.99f), n));
    float3 b = cross(n, t);
    float3 sum = float3(0.0f);
    float weights = float(0.0f);
    int count = select(256, 128, band == 4);
    for (int i = 0, i_end2 = count; i < i_end2; i++) {
        float u = (float(i) + 0.5f) / float(count);
        float v = van_der_corput(uint(i));
        float3 l = float3(sqrt(u) * cos(2.0f * 3.1415927f * v), sqrt(u) * sin(2.0f * 3.1415927f * v), sqrt(1.0f - u));
        float weight = float(1.0f);
        if (band < 4) {
            float3 h = face(float(band) / 3.0f, u, v);
            l = 2.0f * h.z * h - float3(0.0f, 0.0f, 1.0f);
            weight = max(0.0f, l.z);
        }
        if (weight <= 0.0f) {
            continue;
        }
        sum = sum + light_from(sky, side, normalize(t * l.x + b * l.y + n * l.z)) * weight;
        weights += weight;
    }
    return clamp(sum / max(weights, 1e-6f), float3(0.0f), float3(65504.0f));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint half_bits(float x) {
    uint bits = as_type<uint>(min(x, 65504.0f));
    if (bits < uint(947912704)) {
        return uint(round(x * 16777216.0f));
    }
    uint scaled = bits - uint(939524096);
    uint low = scaled & uint(8191);
    uint kept = scaled >> 13;
    return kept + select(uint(0), uint(1), (low > uint(4096)) || ((low == uint(4096)) && ((kept & 1u) == uint(1))));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device uint* out [[buffer(0)]], texture2d<float> sky [[texture(0)]], constant Sky& params [[buffer(8)]]) {
    if (id.x >= uint(130 * 460)) {
        return;
    }
    int x = int(id.x % 130u);
    int y = int(id.x / 130u);
    float3 light = float3(0.0f);
    if (y >= 330) {
        light = float3(factors((float(clamp(x - 1, 0, 127)) + 0.5f) / 128.0f, (float(clamp(y - 331, 0, 127)) + 0.5f) / 128.0f), 0.0f);
    } else {
        light = blurred(sky, params.side, y / 66, (x + 127) % 128, clamp((y % 66) - 1, 0, 63));
    }
    uint at = (uint(y) * params.pitch) + uint(x * 2);
    out[at] = half_bits(light.x) | (half_bits(light.y) << 16);
    out[at + 1u] = half_bits(light.z) | (uint(15360) << 16);
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Sky {
    int side;
    uint pitch;
    uvec2 empty;
};
layout(std430, binding = 12) buffer Block0 { uint b_out[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(binding = 4) uniform highp sampler2D t_sky;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 16) uniform Block8 { Sky b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(float smith(float facing, float a2_) {
    if ((facing <= 0.0)) {
        return 0.0;
    }
    return ((2.0 * facing) / (facing + sqrt((a2_ + (((1.0 - a2_) * facing) * facing)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 face(float rough, float u, float v) {
    float a2_1 = (((rough * rough) * rough) * rough);
    float z = sqrt(((1.0 - u) / (1.0 + ((a2_1 - 1.0) * u))));
    float s = sqrt(max(0.0, (1.0 - (z * z))));
    return vec3((s * cos((6.2831855 * v))), (s * sin((6.2831855 * v))), z);
}

)"),
NEMI_COMPUTE_GLSL(R"(float van_der_corput(uint i) {
    return (float(bitfieldReverse(i)) * 2.3283064e-10);
}

)"),
NEMI_COMPUTE_GLSL(R"(vec2 factors(float facing_1, float rough_1) {
    vec2 sum = vec2(0.0);
    int i_1 = 0;
    vec3 eye = vec3(sqrt(max(0.0, (1.0 - (facing_1 * facing_1)))), 0.0, facing_1);
    float a2_2 = (((rough_1 * rough_1) * rough_1) * rough_1);
    float _e13 = smith(facing_1, a2_2);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e70 = i_1;
            i_1 = (_e70 + 1);
        }
        loop_init = false;
        int _e20 = i_1;
        if ((_e20 < 512)) {
        } else {
            break;
        }
        {
            int _e22 = i_1;
            int _e28 = i_1;
            float _e30 = van_der_corput(uint(_e28));
            vec3 _e31 = face(rough_1, ((float(_e22) + 0.5) / 512.0), _e30);
            float along = dot(eye, _e31);
            float lit = (((2.0 * along) * _e31.z) - facing_1);
            if ((((along <= 0.0) || (lit <= 0.0)) || (_e31.z <= 0.0))) {
                continue;
            }
            float _e47 = smith(lit, a2_2);
            float light_1 = (((_e13 * _e47) * along) / (_e31.z * facing_1));
            float edge = (1.0 - clamp(along, 0.0, 1.0));
            float fresnel = ((((edge * edge) * edge) * edge) * edge);
            vec2 _e62 = sum;
            sum = (_e62 + vec2(((1.0 - fresnel) * light_1), (fresnel * light_1)));
        }
    }
    vec2 _e72 = sum;
    return clamp((_e72 / vec2(512.0)), vec2(0.0), vec2(1.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 light_at(highp sampler2D sky, int side, int at_x, int at_y) {
    int _e5 = ((at_x - side * (at_x / side)) + side);
    int x_2 = (_e5 - side * (_e5 / side));
    int y_1 = min(max(at_y, 0), ((side / 2) - 1));
    vec4 _e17 = texelFetch(sky, ivec2(x_2, (2 * y_1)), 0);
    vec4 _e30 = texelFetch(sky, ivec2(x_2, ((2 * y_1) + 1)), 0);
    return (0.5 * (clamp(_e17.xyz, vec3(0.0), vec3(65504.0)) + clamp(_e30.xyz, vec3(0.0), vec3(65504.0))));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 light_from(highp sampler2D sky_1, int side_1, vec3 way) {
    float u_1 = ((atan(way.z, way.x) / 6.2831855) + 0.5);
    float v_1 = (acos(clamp(way.y, -1.0, 1.0)) / 3.1415927);
    float fx = ((u_1 * float(side_1)) - 0.5);
    float fy = ((v_1 * float((side_1 / 2))) - 0.5);
    int x_3 = int(floor(fx));
    int y_2 = int(floor(fy));
    float a = (fx - float(x_3));
    vec3 _e33 = light_at(sky_1, side_1, x_3, y_2);
    vec3 _e36 = light_at(sky_1, side_1, (x_3 + 1), y_2);
    vec3 _e40 = light_at(sky_1, side_1, x_3, (y_2 + 1));
    vec3 _e45 = light_at(sky_1, side_1, (x_3 + 1), (y_2 + 1));
    return mix(mix(_e33, _e36, a), mix(_e40, _e45, a), (fy - float(y_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(vec3 blurred(highp sampler2D sky_2, int side_2, int band, int x, int y) {
    vec3 sum_1 = vec3(0.0);
    float weights = 0.0;
    int i_2 = 0;
    vec3 l = vec3(0.0);
    float weight = 0.0;
    float u_2_ = ((float(x) + 0.5) / 128.0);
    float v_3_ = ((float(y) + 0.5) / 64.0);
    float around_4_ = (((u_2_ - 0.5) * 2.0) * 3.1415927);
    float down_5_ = (v_3_ * 3.1415927);
    vec3 n = vec3((cos(around_4_) * sin(down_5_)), cos(down_5_), (sin(around_4_) * sin(down_5_)));
    if ((band == 0)) {
        vec3 _e33 = light_from(sky_2, side_2, n);
        return _e33;
    }
    vec3 t = normalize(cross(((abs(n.y) < 0.99) ? vec3(0.0, 1.0, 0.0) : vec3(1.0, 0.0, 0.0)), n));
    vec3 b = cross(n, t);
    int i_end6_ = ((band == 4) ? 128 : 256);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e133 = i_2;
            i_2 = (_e133 + 1);
        }
        loop_init_1 = false;
        int _e62 = i_2;
        if ((_e62 < i_end6_)) {
        } else {
            break;
        }
        {
            int _e64 = i_2;
            float u_2 = ((float(_e64) + 0.5) / float(i_end6_));
            int _e70 = i_2;
            float _e72 = van_der_corput(uint(_e70));
            l = vec3((sqrt(u_2) * cos((6.2831855 * _e72))), (sqrt(u_2) * sin((6.2831855 * _e72))), sqrt((1.0 - u_2)));
            weight = 1.0;
            if ((band < 4)) {
                vec3 _e95 = face((float(band) / 3.0), u_2, _e72);
                l = (((2.0 * _e95.z) * _e95) - vec3(0.0, 0.0, 1.0));
                float _e106 = l.z;
                weight = max(0.0, _e106);
            }
            float _e109 = weight;
            if ((_e109 <= 0.0)) {
                continue;
            }
            vec3 _e112 = sum_1;
            float _e114 = l.x;
            float _e117 = l.y;
            float _e121 = l.z;
            vec3 _e125 = light_from(sky_2, side_2, normalize((((t * _e114) + (b * _e117)) + (n * _e121))));
            float _e126 = weight;
            sum_1 = (_e112 + (_e125 * _e126));
            float _e129 = weights;
            float _e130 = weight;
            weights = (_e129 + _e130);
        }
    }
    vec3 _e135 = sum_1;
    float _e136 = weights;
    return clamp((_e135 / vec3(max(_e136, 1e-6))), vec3(0.0), vec3(65504.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(uint half_bits(float x_1) {
    uint bits = floatBitsToUint(min(x_1, 65504.0));
    if ((bits < 947912704u)) {
        return uint(roundEven((x_1 * 16777216.0)));
    }
    uint scaled = (bits - 939524096u);
    uint low = (scaled & 8191u);
    uint kept = (scaled >> 13u);
    return (kept + (((low > 4096u) || ((low == 4096u) && ((kept & 1u) == 1u))) ? 1u : 0u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    vec3 light = vec3(0.0);
    Sky params = b_params;
    if ((id.x >= 59800u)) {
        return;
    }
    uint _e6 = id.x;
    int x_4 = int((_e6 - 130u * (_e6 / 130u)));
    int y_3 = int((id.x / 130u));
    if ((y_3 >= 330)) {
        vec2 _e39 = factors(((float(min(max((x_4 - 1), 0), 127)) + 0.5) / 128.0), ((float(min(max((y_3 - 331), 0), 127)) + 0.5) / 128.0));
        light = vec3(_e39, 0.0);
    } else {
        int _e47 = (x_4 + 127);
        vec3 _e57 = blurred(t_sky, params.side, (y_3 / 66), (_e47 - 128 * (_e47 / 128)), min(max(((y_3 - 66 * (y_3 / 66)) - 1), 0), 63));
        light = _e57;
    }
    uint at = ((uint(y_3) * params.pitch) + uint((x_4 * 2)));
    float _e68 = light.x;
    uint _e69 = half_bits(_e68);
    float _e71 = light.y;
    uint _e72 = half_bits(_e71);
    b_out[at] = (_e69 | (_e72 << 16u));
    float _e81 = light.z;
    uint _e82 = half_bits(_e81);
    b_out[(at + 1u)] = (_e82 | 1006632960u);
    return;
}

)")};

inline Kernel allBands() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}), 1, 64, 1, 0, 1};
}

} // namespace nemi::compute::sky_light
