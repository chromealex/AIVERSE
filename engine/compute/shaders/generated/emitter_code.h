// Made by tools/fledge/shaders.py from emitter_code.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::emitter_code {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Live {
    float4 place;
    float4 velocity;
    float4 tint;
    float4 size_;
    float4 own_a;
    float4 own_b;
    uint wrong;
};

)"),
NEMI_MSL_SOURCE(R"(struct Eight {
    float4 a;
    float4 b;
};

)"),
NEMI_MSL_SOURCE(R"(struct Result {
    float v;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(struct Spark {
    float4 place;
    float4 velocity;
    float4 tint;
    float4 size_;
};

)"),
NEMI_MSL_SOURCE(R"(struct Given {
    Eight numbers;
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(struct Alone {
    uint4 info;
    float4 time;
    Eight given;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float part_of_life(float age, float life) {
    return clamp(age / max(life, 0.01f), 0.0f, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float chance(float4 size_, uint stream) {
    uint seed = uint(size_.y) | (uint(size_.z) << 16);
    uint x = (seed ^ (uint(size_.w) * 2654435769u)) ^ (stream * 2246822507u);
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return float((x ^ (x >> 16)) >> 8) * (1.0f / 16777216.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float read(int field, Live spark, Eight given, float seconds) {
    if (field == 0) {
        return spark.place.w;
    }
    if (field == 1) {
        return part_of_life(spark.place.w, spark.velocity.w);
    }
    if (field == 2) {
        return seconds;
    }
    if (field == 32) {
        return chance(spark.size_, 1u);
    }
    if ((field >= 4) && (field < 7)) {
        return spark.place[field - 4];
    }
    if ((field >= 7) && (field < 10)) {
        return spark.velocity[field - 7];
    }
    if (field == 10) {
        return spark.size_.x;
    }
    if ((field >= 12) && (field < 16)) {
        return spark.tint[field - 12];
    }
    if ((field >= 16) && (field < 20)) {
        return spark.own_a[field - 16];
    }
    if ((field >= 20) && (field < 24)) {
        return spark.own_b[field - 20];
    }
    if ((field >= 24) && (field < 28)) {
        return given.a[field - 24];
    }
    if ((field >= 28) && (field < 32)) {
        return given.b[field - 28];
    }
    return 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool sane(float v) {
    return ((as_type<uint>(v) & 2147483647u) <= 2139095039u) && (abs(v) <= 10000000.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Live written(int field, Live spark, float v) {
    Live next = spark;
    if ((field >= 4) && (field < 7)) {
        next.place[field - 4] = v;
    }
    if ((field >= 7) && (field < 10)) {
        next.velocity[field - 7] = v;
    }
    if (field == 10) {
        next.size_.x = max(0.0f, v);
    }
    if ((field >= 12) && (field < 16)) {
        next.tint[field - 12] = clamp(v, 0.0f, 1.0f);
    }
    if ((field >= 16) && (field < 20)) {
        next.own_a[field - 16] = v;
    }
    if ((field >= 20) && (field < 24)) {
        next.own_b[field - 20] = v;
    }
    return next;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Live live(Spark spark, Eight own) {
    return Live{spark.place, spark.velocity, spark.tint, spark.size_, own.a, own.b, 0u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Result result_buf0(const device uint4* code, uint first, uint count, Live spark, Eight given, float seconds) {
    Result bad = Result{0.0f, false};
    if (((count == 0u) || (count > 48u)) || ((first + count) > code[0].z)) {
        return bad;
    }
    float stack[48];
    for (int i_1 = 0; i_1 < 48; i_1++) { stack[i_1] = float(0.0f); }
    int top = 0;
    for (int i = 0, i_end2 = int(count); i < i_end2; i++) {
        uint4 step_ = code[129 + int(first) + i];
        uint what = step_.x;
        float v = 0.0f;
        if (what <= 1u) {
            v = as_type<float>(step_.z);
            if (what == 1u) {
                v = read(int(step_.y), spark, given, seconds);
            }
        } else if (what == 23u) {
            if (top < 5) {
                return bad;
            }
            top -= 5;
            v = stack[top];
            float t = stack[top + 1];
            float from = stack[top + 2];
            float to = stack[top + 3];
            if (to <= from) {
                return bad;
            }
            if (t >= to) {
                v = stack[top + 4];
            } else if (t > from) {
                float part = (t - from) / (to - from);
                v = v * (1.0f - part) + stack[top + 4] * part;
            }
        } else {
            int needs = 2;
            if (((what == 11u) || (what == 12u)) || (what == 16u)) {
                needs = 1;
            }
            if ((what == 17u) || (what == 18u)) {
                needs = 3;
            }
            if (top < needs) {
                return bad;
            }
            top -= needs;
            float a = stack[top];
            float b = 0.0f;
            float c = 0.0f;
            if (needs > 1) {
                b = stack[top + 1];
            }
            if (needs > 2) {
                c = stack[top + 2];
            }
            if (what == 2u) {
                v = a + b;
            } else if (what == 3u) {
                v = a - b;
            } else if (what == 4u) {
                v = a * b;
            } else if (what == 6u) {
                v = min(a, b);
            } else if (what == 7u) {
                v = max(a, b);
            } else if (what == 11u) {
                v = abs(a);
            } else if (what == 12u) {
                v = -a;
            } else if (what == 16u) {
                v = clamp(a, 0.0f, 1.0f);
            } else if (what == 17u) {
                if (b > c) {
                    return bad;
                }
                v = clamp(a, b, c);
            } else if (what == 18u) {
                v = a + (b - a) * clamp(c, 0.0f, 1.0f);
            } else {
                return bad;
            }
        }
        if (!sane(v)) {
            return bad;
        }
        stack[top] = v;
        top += 1;
    }
    return Result{stack[0], top == 1};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Live run_buf1(const device uint4* code, uint stage, Live from, Eight given, float seconds) {
    Live spark = from;
    uint4 head = code[0];
    if (((head.x != 1u) || (head.y > 64u)) || (head.z > 512u)) {
        spark.wrong = spark.wrong + 1u;
        return spark;
    }
    for (int i = 0, i_end3 = int(head.y); i < i_end3; i++) {
        uint4 s = code[1 + 2 * i];
        if (s.x != stage) {
            continue;
        }
        Result found = result_buf0(code, s.w, code[2 + 2 * i].x, spark, given, seconds);
        int field = int(s.z);
        float before = read(field, spark, given, seconds);
        float v = found.v;
        if (s.y == 1u) {
            v = before + v;
        }
        if (s.y == 2u) {
            v = before + v * seconds;
        }
        if (s.y == 3u) {
            v = before * v;
        }
        if ((found.good && (s.y <= 3u)) && sane(v)) {
            spark = written(field, spark, v);
        } else {
            spark.wrong = spark.wrong + 1u;
        }
    }
    return spark;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device Spark* sparks [[buffer(0)]], const device uint4* code [[buffer(1)]], device atomic_uint* errors [[buffer(2)]], const device Given* each [[buffer(3)]], constant Alone& alone [[buffer(8)]]) {
    uint i = id.x;
    if (i >= alone.info.x) {
        return;
    }
    Spark spark = sparks[i];
    if (spark.place.w < 0.0f) {
        return;
    }
    Eight given = alone.given;
    if (alone.info.z != 0u) {
        Given own = each[i];
        if (((own.info.y == 0u) || (own.info.z == 0u)) || ((alone.info.y == 0u) && (own.info.w != 1u))) {
            return;
        }
        given = own.numbers;
    }
    Live next = run_buf1(code, alone.info.y, live(spark, Eight{float4(0.0f), float4(0.0f)}), given, alone.time.x);
    if (next.wrong != 0u) {
        atomic_fetch_add_explicit(&errors[0], 1u, memory_order_relaxed);
        return;
    }
    sparks[i] = Spark{next.place, next.velocity, next.tint, next.size_};
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Live {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
    vec4 own_a;
    vec4 own_b;
    uint wrong;
};
struct Eight {
    vec4 a;
    vec4 b;
};
struct Result {
    float v;
    bool good;
};
struct Spark {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
struct Given {
    Eight numbers;
    uvec4 info;
};
struct Alone {
    uvec4 info;
    vec4 time;
    Eight given;
};
layout(std430, binding = 0) buffer Block0 { Spark b_sparks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_code[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_errors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { Given b_each[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Alone b_alone; };

)"),
NEMI_COMPUTE_GLSL(R"(float chance(vec4 size, uint stream) {
    uint x = 0u;
    uint seed = (uint(size.y) | (uint(size.z) << 16u));
    x = ((seed ^ (uint(size.w) * 2654435769u)) ^ (stream * 2246822507u));
    uint _e18 = x;
    uint _e19 = x;
    x = ((_e18 ^ (_e19 >> 16u)) * 2146121005u);
    uint _e25 = x;
    uint _e26 = x;
    x = ((_e25 ^ (_e26 >> 15u)) * 2221713035u);
    uint _e32 = x;
    uint _e33 = x;
    return (float(((_e32 ^ (_e33 >> 16u)) >> 8u)) * 5.9604645e-8);
}

)"),
NEMI_COMPUTE_GLSL(R"(float read(int field, Live spark, Eight given_1, float seconds) {
    if ((field == 0)) {
        return spark.place.w;
    }
    if ((field == 1)) {
        float age_1_ = spark.place.w;
        float life_2_ = spark.velocity.w;
        return clamp((age_1_ / max(life_2_, 0.01)), 0.0, 1.0);
    }
    if ((field == 2)) {
        return seconds;
    }
    if ((field == 32)) {
        float _e26 = chance(spark.size, 1u);
        return _e26;
    }
    if (((field >= 4) && (field < 7))) {
        return spark.place[(field - 4)];
    }
    if (((field >= 7) && (field < 10))) {
        return spark.velocity[(field - 7)];
    }
    if ((field == 10)) {
        return spark.size.x;
    }
    if (((field >= 12) && (field < 16))) {
        return spark.tint[(field - 12)];
    }
    if (((field >= 16) && (field < 20))) {
        return spark.own_a[(field - 16)];
    }
    if (((field >= 20) && (field < 24))) {
        return spark.own_b[(field - 20)];
    }
    if (((field >= 24) && (field < 28))) {
        return given_1.a[(field - 24)];
    }
    if (((field >= 28) && (field < 32))) {
        return given_1.b[(field - 28)];
    }
    return 0.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool sane(float v) {
    return (((floatBitsToUint(v) & 2147483647u) <= 2139095039u) && (abs(v) <= 10000000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(Live written(int field_1, Live spark_1, float v_1) {
    Live next = Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    next = spark_1;
    if (((field_1 >= 4) && (field_1 < 7))) {
        next.place[(field_1 - 4)] = v_1;
    }
    if (((field_1 >= 7) && (field_1 < 10))) {
        next.velocity[(field_1 - 7)] = v_1;
    }
    if ((field_1 == 10)) {
        next.size.x = max(0.0, v_1);
    }
    if (((field_1 >= 12) && (field_1 < 16))) {
        next.tint[(field_1 - 12)] = clamp(v_1, 0.0, 1.0);
    }
    if (((field_1 >= 16) && (field_1 < 20))) {
        next.own_a[(field_1 - 16)] = v_1;
    }
    if (((field_1 >= 20) && (field_1 < 24))) {
        next.own_b[(field_1 - 20)] = v_1;
    }
    Live _e58 = next;
    return _e58;
}

)"),
NEMI_COMPUTE_GLSL(R"(Live live(Spark spark_2, Eight own) {
    return Live(spark_2.place, spark_2.velocity, spark_2.tint, spark_2.size, own.a, own.b, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(Result result_buf0_(uint first, uint count, Live spark_3, Eight given_2, float seconds_1) {
    bool local = false;
    float stack[48] = float[48](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    int top = 0;
    int i = 0;
    float v_2 = 0.0;
    int needs = 0;
    float b = 0.0;
    float c = 0.0;
    Result bad = Result(0.0, false);
    if (!(((count == 0u) || (count > 48u)))) {
        uint _e20 = b_code[0].z;
        local = ((first + count) > _e20);
    } else {
        local = true;
    }
    bool _e23 = local;
    if (_e23) {
        return bad;
    }
    int i_end4_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e254 = i;
            i = (_e254 + 1);
        }
        loop_init = false;
        int _e79 = i;
        if ((_e79 < i_end4_)) {
        } else {
            break;
        }
        {
            int _e85 = i;
            uvec4 step_ = b_code[((129 + int(first)) + _e85)];
            uint what = step_.x;
            v_2 = 0.0;
            if ((what <= 1u)) {
                v_2 = uintBitsToFloat(step_.z);
                if ((what == 1u)) {
                    float _e100 = read(int(step_.y), spark_3, given_2, seconds_1);
                    v_2 = _e100;
                }
            } else {
                if ((what == 23u)) {
                    int _e103 = top;
                    if ((_e103 < 5)) {
                        return bad;
                    }
                    int _e106 = top;
                    top = (_e106 - 5);
                    int _e109 = top;
                    float _e111 = stack[_e109];
                    v_2 = _e111;
                    int _e112 = top;
                    float t = stack[(_e112 + 1)];
                    int _e117 = top;
                    float from_1 = stack[(_e117 + 2)];
                    int _e122 = top;
                    float to = stack[(_e122 + 3)];
                    if ((to <= from_1)) {
                        return bad;
                    }
                    if ((t >= to)) {
                        int _e129 = top;
                        float _e133 = stack[(_e129 + 4)];
                        v_2 = _e133;
                    } else {
                        if ((t > from_1)) {
                            float part = ((t - from_1) / (to - from_1));
                            float _e138 = v_2;
                            int _e142 = top;
                            float _e146 = stack[(_e142 + 4)];
                            v_2 = ((_e138 * (1.0 - part)) + (_e146 * part));
                        }
                    }
                } else {
                    needs = 2;
                    if ((((what == 11u) || (what == 12u)) || (what == 16u))) {
                        needs = 1;
                    }
                    if (((what == 17u) || (what == 18u))) {
                        needs = 3;
                    }
                    int _e166 = top;
                    int _e167 = needs;
                    if ((_e166 < _e167)) {
                        return bad;
                    }
                    int _e169 = top;
                    int _e170 = needs;
                    top = (_e169 - _e170);
                    int _e172 = top;
                    float a = stack[_e172];
                    b = 0.0;
                    c = 0.0;
                    int _e179 = needs;
                    if ((_e179 > 1)) {
                        int _e182 = top;
                        float _e186 = stack[(_e182 + 1)];
                        b = _e186;
                    }
                    int _e187 = needs;
                    if ((_e187 > 2)) {
                        int _e190 = top;
                        float _e194 = stack[(_e190 + 2)];
                        c = _e194;
                    }
                    if ((what == 2u)) {
                        float _e197 = b;
                        v_2 = (a + _e197);
                    } else {
                        if ((what == 3u)) {
                            float _e201 = b;
                            v_2 = (a - _e201);
                        } else {
                            if ((what == 4u)) {
                                float _e205 = b;
                                v_2 = (a * _e205);
                            } else {
                                if ((what == 6u)) {
                                    float _e209 = b;
                                    v_2 = min(a, _e209);
                                } else {
                                    if ((what == 7u)) {
                                        float _e213 = b;
                                        v_2 = max(a, _e213);
                                    } else {
                                        if ((what == 11u)) {
                                            v_2 = abs(a);
                                        } else {
                                            if ((what == 12u)) {
                                                v_2 = -(a);
                                            } else {
                                                if ((what == 16u)) {
                                                    v_2 = clamp(a, 0.0, 1.0);
                                                } else {
                                                    if ((what == 17u)) {
                                                        float _e228 = b;
                                                        float _e229 = c;
                                                        if ((_e228 > _e229)) {
                                                            return bad;
                                                        }
                                                        float _e231 = b;
                                                        float _e232 = c;
                                                        v_2 = clamp(a, _e231, _e232);
                                                    } else {
                                                        if ((what == 18u)) {
                                                            float _e236 = b;
                                                            float _e238 = c;
                                                            v_2 = (a + ((_e236 - a) * clamp(_e238, 0.0, 1.0)));
                                                        } else {
                                                            return bad;
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            float _e244 = v_2;
            bool _e245 = sane(_e244);
            if (!(_e245)) {
                return bad;
            }
            int _e247 = top;
            float _e249 = v_2;
            stack[_e247] = _e249;
            int _e250 = top;
            top = (_e250 + 1);
        }
    }
    float _e257 = stack[0];
    int _e258 = top;
    return Result(_e257, (_e258 == 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(Live run_buf1_(uint stage, Live from, Eight given_3, float seconds_2) {
    Live spark_4 = Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    int i_1 = 0;
    float v_3 = 0.0;
    bool local_1 = false;
    spark_4 = from;
    uvec4 head = b_code[0];
    if ((((head.x != 1u) || (head.y > 64u)) || (head.z > 512u))) {
        uint _e21 = spark_4.wrong;
        spark_4.wrong = (_e21 + 1u);
        Live _e24 = spark_4;
        return _e24;
    }
    int i_end5_ = int(head.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e95 = i_1;
            i_1 = (_e95 + 1);
        }
        loop_init_1 = false;
        int _e29 = i_1;
        if ((_e29 < i_end5_)) {
        } else {
            break;
        }
        {
            int _e32 = i_1;
            uvec4 s = b_code[(1 + (2 * _e32))];
            if ((s.x != stage)) {
                continue;
            }
            int _e43 = i_1;
            uint _e50 = b_code[(2 + (2 * _e43))].x;
            Live _e51 = spark_4;
            Result _e52 = result_buf0_(s.w, _e50, _e51, given_3, seconds_2);
            int field_2 = int(s.z);
            Live _e55 = spark_4;
            float _e56 = read(field_2, _e55, given_3, seconds_2);
            v_3 = _e52.v;
            if ((s.y == 1u)) {
                float _e62 = v_3;
                v_3 = (_e56 + _e62);
            }
            if ((s.y == 2u)) {
                float _e67 = v_3;
                v_3 = (_e56 + (_e67 * seconds_2));
            }
            if ((s.y == 3u)) {
                float _e73 = v_3;
                v_3 = (_e56 * _e73);
            }
            if ((_e52.good && (s.y <= 3u))) {
                float _e82 = v_3;
                bool _e83 = sane(_e82);
                local_1 = _e83;
            } else {
                local_1 = false;
            }
            bool _e85 = local_1;
            if (_e85) {
                Live _e86 = spark_4;
                float _e87 = v_3;
                Live _e88 = written(field_2, _e86, _e87);
                spark_4 = _e88;
            } else {
                uint _e91 = spark_4.wrong;
                spark_4.wrong = (_e91 + 1u);
            }
        }
    }
    Live _e97 = spark_4;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    Eight given = Eight(vec4(0.0), vec4(0.0));
    Alone alone = b_alone;
    uint i_2 = id.x;
    if ((i_2 >= alone.info.x)) {
        return;
    }
    Spark spark_5 = b_sparks[i_2];
    if ((spark_5.place.w < 0.0)) {
        return;
    }
    given = alone.given;
    if ((alone.info.z != 0u)) {
        Given own_1 = b_each[i_2];
        if ((((own_1.info.y == 0u) || (own_1.info.z == 0u)) || ((alone.info.y == 0u) && (own_1.info.w != 1u)))) {
            return;
        }
        given = own_1.numbers;
    }
    Live _e50 = live(spark_5, Eight(vec4(0.0), vec4(0.0)));
    Eight _e51 = given;
    Live _e54 = run_buf1_(alone.info.y, _e50, _e51, alone.time.x);
    if ((_e54.wrong != 0u)) {
        uint _e61 = atomicAdd(b_errors[0], 1u);
        return;
    }
    b_sparks[i_2] = Spark(_e54.place, _e54.velocity, _e54.tint, _e54.size);
    return;
}

)")};

inline Kernel runAlone() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}), 4};
}

} // namespace nemi::compute::emitter_code
