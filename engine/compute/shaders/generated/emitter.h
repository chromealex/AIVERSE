// Made by tools/fledge/shaders.py from emitter.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::emitter {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct S2_Params {
    float4 step_;
    float4 right;
    float4 up;
    uint4 info;
    float4x4 view;
    float4 cull;
    float4 near;
    float4 ball;
    float4 answer;
    float4x4 depth_view;
    float4x4 depth_back;
    float4 depth;
    float4 eye;
    uint4 flags;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 1 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device atomic_uint* counts [[buffer(0)]], device uint* groups [[buffer(1)]], constant S2_Params& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    uint places = params.info.y;
    uint work = uint(0);
    if (params.info.x == 0u) {
        uint living = min(atomic_load_explicit(&counts[0], memory_order_relaxed), places);
        uint free = min(atomic_load_explicit(&counts[1], memory_order_relaxed), places);
        uint born = min(min(free, params.info.z), places - living);
        work = living + born;
        atomic_store_explicit(&counts[1], free - born, memory_order_relaxed);
        atomic_store_explicit(&counts[2], free - born, memory_order_relaxed);
        atomic_store_explicit(&counts[3], born, memory_order_relaxed);
        atomic_store_explicit(&counts[4], work, memory_order_relaxed);
        atomic_store_explicit(&counts[5], 0u, memory_order_relaxed);
    } else {
        work = min(atomic_load_explicit(&counts[5], memory_order_relaxed), places);
        atomic_store_explicit(&counts[0], work, memory_order_relaxed);
        atomic_store_explicit(&counts[6], select(work, uint(0), params.cull.x > 0.5f), memory_order_relaxed);
        atomic_store_explicit(&counts[7], 0u, memory_order_relaxed);
    }
    groups[0] = max(uint(1), (work + 63u) / 64u);
    groups[1] = 1u;
    groups[2] = 1u;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device atomic_uint* counts [[buffer(0)]], const device uint* free [[buffer(1)]], device uint* births [[buffer(2)]], device uint* owners [[buffer(3)]], device uint* living [[buffer(4)]], constant S2_Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint places = params.info.y;
    uint first = atomic_load_explicit(&counts[2], memory_order_relaxed) + i;
    uint next = atomic_load_explicit(&counts[0], memory_order_relaxed) + i;
    uint slot = uint(4294967295u);
    if (((i < atomic_load_explicit(&counts[3], memory_order_relaxed)) && (first < places)) && (next < places)) {
        slot = free[first];
    }
    if (slot < places) {
        owners[2u * slot] = births[2u * i];
        owners[(2u * slot) + 1u] = births[(2u * i) + 1u];
        living[next] = slot;
    }
    births[2u * i] = slot;
}

)"),
NEMI_MSL_SOURCE(R"(struct S1_Live {
    float4 place;
    float4 velocity;
    float4 tint;
    float4 size_;
    float4 own_a;
    float4 own_b;
    uint wrong;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Eight {
    float4 a;
    float4 b;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Result {
    float v;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(struct S1_Spark {
    float4 place;
    float4 velocity;
    float4 tint;
    float4 size_;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float read(int field, S1_Live spark, S1_Eight given, float seconds) {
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Live written(int field, S1_Live spark, float v) {
    S1_Live next = spark;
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Live live(S1_Spark spark, S1_Eight own) {
    return S1_Live{spark.place, spark.velocity, spark.tint, spark.size_, own.a, own.b, 0u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Result result_buf0(const device uint4* code, uint first, uint count, S1_Live spark, S1_Eight given, float seconds) {
    S1_Result bad = S1_Result{0.0f, false};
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
    return S1_Result{stack[0], top == 1};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Live run_buf1(const device uint4* code, uint stage, S1_Live from, S1_Eight given, float seconds) {
    S1_Live spark = from;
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
        S1_Result found = result_buf0(code, s.w, code[2 + 2 * i].x, spark, given, seconds);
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
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Spark* sparks [[buffer(0)]], const device S1_Spark* born [[buffer(1)]], const device uint* births [[buffer(2)]], const device S1_Eight* given_born [[buffer(3)]], device S1_Eight* given [[buffer(4)]], device S1_Eight* own [[buffer(5)]], const device uint4* program [[buffer(6)]], device atomic_uint* errors [[buffer(7)]], constant S2_Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.z) {
        return;
    }
    uint slot = births[i * params.info.x];
    if (slot >= params.info.y) {
        return;
    }
    S1_Eight numbers = given_born[i];
    S1_Eight zero = S1_Eight{float4(0.0f), float4(0.0f)};
    S1_Live spark = run_buf1(program, uint(0), live(born[i], zero), numbers, 0.0f);
    if (spark.wrong != 0u) {
        atomic_fetch_add_explicit(&errors[0], spark.wrong, memory_order_relaxed);
    }
    sparks[slot] = S1_Spark{spark.place, spark.velocity, spark.tint, spark.size_};
    given[slot] = numbers;
    own[slot] = S1_Eight{spark.own_a, spark.own_b};
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Hit {
    S1_Live spark;
    float3 normal;
    uint kind;
};

)"),
NEMI_MSL_SOURCE(R"(struct S2_Near {
    float3 slope;
    float distance_;
    bool good;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit none(S1_Live spark) {
    return S2_Hit{spark, float3(0.0f), 0u};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float radius_of(S1_Live spark, S2_Params params) {
    return max(0.0f, spark.size_.x) * 0.5f * params.answer.z;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit turned(S1_Live spark, float3 at, float3 normal, S2_Params params, uint kind) {
    S1_Live next = spark;
    next.place = float4(at, spark.place.w);
    float3 v = spark.velocity.xyz;
    float into = dot(v, normal);
    if (into < 0.0f) {
        next.velocity = float4((v - normal * into) * (1.0f - params.answer.y) - normal * (into * params.answer.x), spark.velocity.w);
    }
    return S2_Hit{next, normal, kind};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit hit_ball(S1_Live spark, float3 from, S2_Params params) {
    if (params.ball.w <= 0.0f) {
        return none(spark);
    }
    float radius = params.ball.w + radius_of(spark, params);
    float3 way = spark.place.xyz - from;
    float3 m = from - params.ball.xyz;
    float long_ = length(way);
    float far = length(m);
    float3 normal = float3(0.0f, 1.0f, 0.0f);
    if (far < radius) {
        if (far > 1e-6f) {
            normal = m / far;
        } else if (long_ > 1e-6f) {
            normal = (-way) / long_;
        }
    } else {
        if (long_ <= 1e-6f) {
            return none(spark);
        }
        float3 d = way / long_;
        float b = dot(m, d);
        if (b >= 0.0f) {
            return none(spark);
        }
        float c = dot(m, m) - radius * radius;
        float inside = b * b - c;
        if (inside < 0.0f) {
            return none(spark);
        }
        float travel = c / ((-b) + sqrt(inside));
        if ((travel < 0.0f) || (travel > long_)) {
            return none(spark);
        }
        float3 at = m + d * travel;
        float size_ = length(at);
        if (size_ <= 1e-6f) {
            return none(spark);
        }
        normal = at / size_;
    }
    return turned(spark, params.ball.xyz + normal * (radius + 0.001f), normal, params, 1u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float4 seen_at_buf0(const device uint* sources, int2 cell, S2_Params params) {
    float depth = as_type<float>(sources[4 + cell.y * 64 + cell.x]);
    if (!((depth >= 0.0f) && (depth < 0.99999f))) {
        return float4(0.0f);
    }
    float2 uv = (float2(float2(cell)) + float2(0.5f)) / 64.0f;
    float y = select(2.0f * uv.y - 1.0f, 1.0f - 2.0f * uv.y, params.depth.z > 0.5f);
    float4 p = params.depth_back * float4(uv.x * 2.0f - 1.0f, y, select(depth * 2.0f - 1.0f, depth, params.depth.y > 0.5f), 1.0f);
    if (abs(p.w) < 1e-6f) {
        return float4(0.0f);
    }
    return float4(p.xyz / p.w, 1.0f);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit hit_depth_buf1(S1_Live spark, float3 from, const device uint* sources, S2_Params params) {
    if (params.depth.x < 0.5f) {
        return none(spark);
    }
    float3 to = spark.place.xyz;
    float4 clip = params.depth_view * float4(to, 1.0f);
    if (clip.w <= 1e-6f) {
        return none(spark);
    }
    float2 ndc = clip.xy / clip.w;
    float2 uv = float2(ndc.x * 0.5f + 0.5f, select(0.5f + ndc.y * 0.5f, 0.5f - ndc.y * 0.5f, params.depth.z > 0.5f));
    if (!((((uv.x >= 0.0f) && (uv.y >= 0.0f)) && (uv.x < 1.0f)) && (uv.y < 1.0f))) {
        return none(spark);
    }
    int2 cell = int2(int2(uv * 64.0f));
    if ((((cell.x < 1) || (cell.y < 1)) || (cell.x >= 63)) || (cell.y >= 63)) {
        return none(spark);
    }
    float4 a = seen_at_buf0(sources, cell, params);
    float4 b = seen_at_buf0(sources, cell + int2(1, 0), params);
    float4 c = seen_at_buf0(sources, cell + int2(0, 1), params);
    if ((a.w * b.w * c.w) == 0.0f) {
        return none(spark);
    }
    float3 x = b.xyz - a.xyz;
    float3 y = c.xyz - a.xyz;
    if ((length(x) > params.depth.w) || (length(y) > params.depth.w)) {
        return none(spark);
    }
    float3 across = cross(x, y);
    float size_ = length(across);
    if (size_ < 1e-6f) {
        return none(spark);
    }
    float3 normal = across / size_;
    if (dot(normal, params.eye.xyz - a.xyz) < 0.0f) {
        normal = -normal;
    }
    float radius = radius_of(spark, params);
    float start = dot(from - a.xyz, normal) - radius;
    float end = dot(to - a.xyz, normal) - radius;
    if (((start < 0.0f) || (end >= 0.0f)) || (start - end < 1e-6f)) {
        return none(spark);
    }
    float3 contact = mix(from, to, start / (start - end));
    if (length(contact - a.xyz) > params.depth.w + radius) {
        return none(spark);
    }
    return turned(spark, contact + normal * 0.001f, normal, params, 3u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Near distance_at_buf2(const device uint* field, int at, float3 p) {
    int n = int(field[at]);
    float3 low = float3(as_type<float>(field[at + 1]), as_type<float>(field[at + 2]), as_type<float>(field[at + 3]));
    float cell = as_type<float>(field[at + 4]);
    float3 q = (p - low) / cell;
    float end = float(n - 1);
    if (!((((((q.x >= 0.0f) && (q.y >= 0.0f)) && (q.z >= 0.0f)) && (q.x <= end)) && (q.y <= end)) && (q.z <= end))) {
        return S2_Near{float3(0.0f), 0.0f, false};
    }
    int3 base = min(int3(int3(q)), int3(n - 2));
    float3 t = q - float3(float3(base));
    int i = at + 5 + (base.z * n + base.y) * n + base.x;
    int j = i + n * n;
    float a = as_type<float>(field[i]);
    float b = as_type<float>(field[i + 1]);
    float c = as_type<float>(field[i + n]);
    float d = as_type<float>(field[i + n + 1]);
    float e = as_type<float>(field[j]);
    float f = as_type<float>(field[j + 1]);
    float g = as_type<float>(field[j + n]);
    float h = as_type<float>(field[j + n + 1]);
    float3 slope = float3(mix(mix(b - a, d - c, t.y), mix(f - e, h - g, t.y), t.z), mix(mix(c - a, d - b, t.x), mix(g - e, h - f, t.x), t.z), mix(mix(e - a, f - b, t.x), mix(g - c, h - d, t.x), t.y)) / cell;
    return S2_Near{slope, mix(mix(mix(a, b, t.x), mix(c, d, t.x), t.y), mix(mix(e, f, t.x), mix(g, h, t.x), t.y), t.z), true};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit hit_field_buf3(S1_Live spark, float3 from, const device uint* sources, S2_Params params) {
    if (params.answer.w < 0.5f) {
        return none(spark);
    }
    int at = int(params.answer.w) + 3;
    float3 way = spark.place.xyz - from;
    int steps = int(clamp(ceil(length(way) / (as_type<float>(sources[at + 4]) * 0.5f)), 1.0f, 64.0f));
    float radius = radius_of(spark, params);
    S2_Near near = distance_at_buf2(sources, at, from);
    if (!near.good) {
        return none(spark);
    }
    float deep = 0.0f;
    float t = 0.0f;
    if (near.distance_ < radius) {
        deep = radius - near.distance_;
    } else {
        float low = 0.0f;
        float high = 0.0f;
        bool found = false;
        for (int i = 1, i_end1 = (steps + 1); i < i_end1; i++) {
            high = float(i) / float(steps);
            near = distance_at_buf2(sources, at, from + way * high);
            if (!near.good) {
                return none(spark);
            }
            if (near.distance_ <= radius) {
                found = true;
                break;
            }
            low = high;
        }
        if (!found) {
            return none(spark);
        }
        for (int k = 0, k_end2 = 8; k < k_end2; k++) {
            float middle = (low + high) * 0.5f;
            near = distance_at_buf2(sources, at, from + way * middle);
            if (!near.good) {
                return none(spark);
            }
            if (near.distance_ > radius) {
                low = middle;
            } else {
                high = middle;
            }
        }
        t = low;
        near = distance_at_buf2(sources, at, from + way * high);
        if (!near.good) {
            return none(spark);
        }
    }
    float size_ = length(near.slope);
    if (size_ <= 1e-5f) {
        return none(spark);
    }
    float3 normal = near.slope / size_;
    if ((deep == 0.0f) && (dot(way, normal) >= 0.0f)) {
        return none(spark);
    }
    return turned(spark, from + way * t + normal * (deep + 0.001f), normal, params, 2u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Hit hit_buf4(S1_Live spark, float3 from, const device uint* sources, S2_Params params) {
    if (params.step_.y <= 0.0f) {
        return none(spark);
    }
    S2_Hit ball = hit_ball(spark, from, params);
    if (ball.kind != 0u) {
        return ball;
    }
    S2_Hit field = hit_field_buf3(spark, from, sources, params);
    if (field.kind != 0u) {
        return field;
    }
    return hit_depth_buf1(spark, from, sources, params);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Result result_buf5(const device uint4* code, uint first, uint count, S1_Live spark, S1_Eight given, float seconds) {
    S1_Result bad = S1_Result{0.0f, false};
    if (((count == 0u) || (count > 48u)) || ((first + count) > code[0].z)) {
        return bad;
    }
    float stack[48];
    for (int i_3 = 0; i_3 < 48; i_3++) { stack[i_3] = float(0.0f); }
    int top = 0;
    for (int i = 0, i_end4 = int(count); i < i_end4; i++) {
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
    return S1_Result{stack[0], top == 1};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S1_Live run_buf6(const device uint4* code, uint stage, S1_Live from, S1_Eight given, float seconds) {
    S1_Live spark = from;
    uint4 head = code[0];
    if (((head.x != 1u) || (head.y > 64u)) || (head.z > 512u)) {
        spark.wrong = spark.wrong + 1u;
        return spark;
    }
    for (int i = 0, i_end5 = int(head.y); i < i_end5; i++) {
        uint4 s = code[1 + 2 * i];
        if (s.x != stage) {
            continue;
        }
        S1_Result found = result_buf5(code, s.w, code[2 + 2 * i].x, spark, given, seconds);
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
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float slowed_buf7(const device uint* sources, float time, float seconds) {
    int keys = int(min(sources[164], 64u));
    float from = as_type<float>(sources[165]);
    float drag = as_type<float>(sources[166]);
    for (int k = 1, k_end6 = keys; k < k_end6; k++) {
        if (time <= from) {
            break;
        }
        float to = as_type<float>(sources[165 + 2 * k]);
        float next = as_type<float>(sources[166 + 2 * k]);
        if (time <= to) {
            drag += (next - drag) * ((time - from) / max(1e-6f, to - from));
            break;
        }
        from = to;
        drag = next;
    }
    return 1.0f / (1.0f + drag * seconds);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Spark* sparks [[buffer(0)]], const device S1_Eight* given [[buffer(1)]], device S1_Eight* own [[buffer(2)]], const device uint4* program [[buffer(3)]], device atomic_uint* errors [[buffer(4)]], const device uint* sources [[buffer(5)]], const device uint* living [[buffer(6)]], device atomic_uint* counts [[buffer(7)]], constant S2_Params& params [[buffer(8)]]) {
    uint places = params.info.y;
    uint slot = id.x;
    if (params.info.x != 0u) {
        if ((id.x >= min(atomic_load_explicit(&counts[4], memory_order_relaxed), places)) || (params.up.w <= 0.5f)) {
            return;
        }
        slot = living[id.x];
    }
    if (slot >= places) {
        return;
    }
    S1_Spark old = sparks[slot];
    if (old.place.w < 0.0f) {
        return;
    }
    float seconds = params.step_.y;
    float age = old.place.w + seconds;
    float life = old.velocity.w;
    float3 v = old.velocity.xyz;
    v.y += params.step_.x * seconds;
    if ((params.flags.x & 4u) != 0u) {
        v = v * slowed_buf7(sources, part_of_life(age, life), seconds);
    } else {
        v = v * max(0.0f, 1.0f - params.step_.z * seconds);
    }
    float3 place = old.place.xyz + v * seconds;
    if (age >= life) {
        sparks[slot] = S1_Spark{float4(place, -1.0f), float4(v, life), old.tint, old.size_};
        return;
    }
    S1_Spark moved = S1_Spark{float4(place, age), float4(v, life), old.tint, old.size_};
    S1_Live spark = run_buf6(program, uint(1), live(moved, own[slot]), given[slot], seconds);
    if (spark.wrong != 0u) {
        atomic_fetch_add_explicit(&errors[0], spark.wrong, memory_order_relaxed);
    }
    S2_Hit hit_var = hit_buf4(spark, old.place.xyz, sources, params);
    if ((hit_var.kind != 0u) && (params.eye.w >= 0.5f)) {
        uint at = (atomic_fetch_add_explicit(&errors[1], 1u, memory_order_relaxed) + 1u) - 1u;
        if (at < 64u) {
            uint e = 2u + (8u * at);
            atomic_store_explicit(&errors[int(e)], as_type<uint>(hit_var.spark.place.x), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 1u)], as_type<uint>(hit_var.spark.place.y), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 2u)], as_type<uint>(hit_var.spark.place.z), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 3u)], as_type<uint>(hit_var.normal.x), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 4u)], as_type<uint>(hit_var.normal.y), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 5u)], as_type<uint>(hit_var.normal.z), memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 6u)], hit_var.kind, memory_order_relaxed);
            atomic_store_explicit(&errors[int(e + 7u)], slot, memory_order_relaxed);
        }
    }
    sparks[slot] = S1_Spark{hit_var.spark.place, hit_var.spark.velocity, spark.tint, spark.size_};
    own[slot] = S1_Eight{spark.own_a, spark.own_b};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Spark* sparks [[buffer(0)]], device atomic_uint* counts [[buffer(1)]], const device uint* living [[buffer(2)]], device uint* next [[buffer(3)]], device uint* free [[buffer(4)]], device uint* owners [[buffer(5)]], device atomic_uint* errors [[buffer(6)]], constant S2_Params& params [[buffer(8)]]) {
    uint places = params.info.y;
    if (id.x >= min(atomic_load_explicit(&counts[4], memory_order_relaxed), places)) {
        return;
    }
    uint slot = living[id.x];
    if (slot >= places) {
        atomic_fetch_add_explicit(&errors[0], 1u, memory_order_relaxed);
        return;
    }
    if (sparks[slot].place.w < 0.0f) {
        sparks[slot].place.w = -1.0f;
        owners[2u * slot] = 0u;
        owners[(2u * slot) + 1u] = 0u;
        uint at = (atomic_fetch_add_explicit(&counts[1], 1u, memory_order_relaxed) + 1u) - 1u;
        if (at < places) {
            free[at] = slot;
        } else {
            atomic_fetch_add_explicit(&errors[0], 1u, memory_order_relaxed);
        }
    } else {
        uint at = (atomic_fetch_add_explicit(&counts[5], 1u, memory_order_relaxed) + 1u) - 1u;
        if (at < places) {
            next[at] = slot;
        } else {
            atomic_fetch_add_explicit(&errors[0], 1u, memory_order_relaxed);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Spark* sparks [[buffer(0)]], const device uint* killed [[buffer(1)]], constant S2_Params& params [[buffer(8)]]) {
    if (id.x >= params.info.z) {
        return;
    }
    uint slot = killed[id.x];
    if (slot < params.info.y) {
        sparks[slot].place.w = -1.0f;
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device S1_Spark* sparks [[buffer(0)]], const device uint* living [[buffer(1)]], device atomic_uint* counts [[buffer(2)]], const device uint* owners [[buffer(3)]], constant S2_Params& params [[buffer(8)]]) {
    uint places = params.info.y;
    if (id.x >= min(atomic_load_explicit(&counts[0], memory_order_relaxed), places)) {
        return;
    }
    uint slot = living[id.x];
    if (slot >= places) {
        return;
    }
    if (((sparks[slot].place.w < 0.0f) || (owners[2u * slot] != params.info.z)) || (owners[(2u * slot) + 1u] != params.info.w)) {
        return;
    }
    sparks[slot].place.w = -2.0f;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device atomic_uint* counts [[buffer(0)]], device uint* free [[buffer(1)]], constant S2_Params& params [[buffer(8)]]) {
    uint places = params.info.y;
    uint old = params.info.z;
    if (old >= places) {
        return;
    }
    uint had = min(atomic_load_explicit(&counts[1], memory_order_relaxed), old);
    if (params.info.x == 0u) {
        if (id.x < (places - old)) {
            free[had + id.x] = (places - 1u) - id.x;
        }
    } else if (id.x == 0u) {
        atomic_store_explicit(&counts[1], (had + places) - old, memory_order_relaxed);
    }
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
NEMI_MSL_SOURCE(R"(// workgroup size 1 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device atomic_uint* counts [[buffer(0)]], device draw_indexed_args* commands [[buffer(1)]], constant S2_Params& params [[buffer(8)]]) {
    if (id.x != 0u) {
        return;
    }
    if (params.info.x == 0u) {
        atomic_store_explicit(&counts[0], 0u, memory_order_relaxed);
        return;
    }
    uint n = min(atomic_load_explicit(&counts[0], memory_order_relaxed), params.info.y);
    if (params.info.x == 2u) {
        n = min(atomic_load_explicit(&counts[6], memory_order_relaxed), n);
    }
    if (params.step_.w > 0.5f) {
        commands[0] = draw_indexed_args{6u, n, 0u, 0, 0u};
    } else {
        commands[0] = draw_indexed_args{6u * n, 1u, 0u, 0, 0u};
    }
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool finite(float v) {
    return (as_type<uint>(v) & 2147483647u) <= 2139095039u;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool all_finite(float4 v) {
    return ((finite(v.x) && finite(v.y)) && finite(v.z)) && finite(v.w);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float largest(float4 v) {
    return max(max(abs(v.x), abs(v.y)), max(abs(v.z), abs(v.w)));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int out_of_view(float3 center, float3 right, float3 up, float half_, uint slot, S2_Params params) {
    float4 c = params.view * float4(center, 1.0f);
    float4 r = params.view * float4(right, 0.0f);
    float4 v = params.view * float4(up, 0.0f);
    if (((!all_finite(c)) || (!all_finite(r))) || (!all_finite(v))) {
        return 0;
    }
    float3 high = float3(c.w) - c.xyz + abs(float3(r.w) - r.xyz) + abs(float3(v.w) - v.xyz);
    float3 low = float3(c.w) + c.xyz + abs(float3(r.w) + r.xyz) + abs(float3(v.w) + v.xyz);
    bool volume = params.cull.x > 1.5f;
    if (volume) {
        float3 w = float3(params.view[0].w, params.view[1].w, params.view[2].w);
        float radius = half_ * params.near.w;
        float3 x = float3(params.view[0].x, params.view[1].x, params.view[2].x);
        float3 y = float3(params.view[0].y, params.view[1].y, params.view[2].y);
        float3 z = float3(params.view[0].z, params.view[1].z, params.view[2].z);
        high = float3(c.w) - c.xyz + radius * float3(length(w - x), length(w - y), length(w - z));
        low = float3(c.w) + c.xyz + radius * float3(length(w + x), length(w + y), length(w + z));
    }
    float room = 1e-5f * (1.0f + largest(c) + largest(r) + largest(v));
    float least = min(min(min(high.x, high.y), high.z), min(min(low.x, low.y), low.z));
    if ((all_finite(float4(high, room)) && all_finite(float4(low, 0.0f))) && (least < (-room))) {
        return 1;
    }
    if ((volume || (params.cull.w <= params.near.w)) || (c.w <= 0.0f)) {
        return 0;
    }
    float nearest = c.w - abs(r.w) - abs(v.w);
    if (nearest <= max(1e-6f, c.w * 1e-5f)) {
        return 0;
    }
    float2 ndc = c.xy / c.w;
    float2 size_ = (abs(r.xy - ndc * r.w) + abs(v.xy - ndc * v.w)) * params.cull.yz / nearest;
    float pixels = max(size_.x, size_.y);
    float distance_ = length(center - params.near.xyz);
    if ((!finite(pixels)) || (!finite(distance_))) {
        return 0;
    }
    float keep = 1.0f - 0.75f * smoothstep(params.near.w, params.cull.w, distance_) * (1.0f - smoothstep(2.0f, 8.0f, pixels));
    uint x = slot ^ 2654435769u;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    if (float((x ^ (x >> 16)) >> 8) * (1.0f / 16777216.0f) >= keep) {
        return 2;
    }
    return 0;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint packed_color(float4 c) {
    uint4 v = uint4(uint4(clamp(c, float4(0.0f), float4(1.0f)) * 255.0f + float4(0.5f)));
    return ((v.x | (v.y << 8)) | (v.z << 16)) | (v.w << 24);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float lane(uint kind, S1_Spark spark, S1_Eight given, S1_Eight own) {
    int k = int(kind);
    if (k == 0) {
        return spark.place.w;
    }
    if (k == 1) {
        return spark.velocity.w;
    }
    if (k == 2) {
        return chance(spark.size_, 71u);
    }
    if ((k >= 4) && (k < 8)) {
        return own.a[k - 4];
    }
    if ((k >= 8) && (k < 12)) {
        return own.b[k - 8];
    }
    if ((k >= 12) && (k < 16)) {
        return given.a[k - 12];
    }
    if ((k >= 16) && (k < 20)) {
        return given.b[k - 16];
    }
    return 0.0f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void put_buf0(device uint* vertices, uint at, float4 v) {
    vertices[at] = as_type<uint>(v.x);
    vertices[at + 1u] = as_type<uint>(v.y);
    vertices[at + 2u] = as_type<uint>(v.z);
    vertices[at + 3u] = as_type<uint>(v.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device S1_Spark* sparks [[buffer(0)]], const device S1_Eight* given [[buffer(1)]], const device S1_Eight* own [[buffer(2)]], const device uint* sources [[buffer(3)]], const device uint* living [[buffer(4)]], const device uint* owners [[buffer(5)]], device atomic_uint* counts [[buffer(6)]], device uint* vertices [[buffer(7)]], constant S2_Params& params [[buffer(8)]]) {
    uint places = params.info.y;
    uint mode = params.info.x;
    uint slot = id.x;
    if ((mode == 0u) && (id.x >= params.info.w)) {
        return;
    }
    if ((mode == 2u) && (id.x >= min(atomic_load_explicit(&counts[0], memory_order_relaxed), places))) {
        return;
    }
    if (id.x >= places) {
        return;
    }
    if (mode != 1u) {
        slot = living[id.x];
    }
    if (slot >= places) {
        return;
    }
    S1_Spark spark = sparks[slot];
    bool lives = (spark.place.w >= 0.0f) && (spark.velocity.w > 0.0f);
    float over = part_of_life(spark.place.w, spark.velocity.w);
    float half_ = 0.0f;
    if (lives) {
        half_ = max(0.0f, spark.size_.x) * 0.5f;
    }
    uint curves = params.flags.x;
    int key = 4 + 5 * int(over * 31.0f + 0.5f);
    if ((curves & 1u) != 0u) {
        half_ *= as_type<float>(sources[key]);
    }
    float3 right = params.right.xyz * half_;
    float3 up = params.up.xyz * half_;
    uint n = id.x;
    if (mode == 1u) {
        if (!lives) {
            return;
        }
        n = (atomic_fetch_add_explicit(&counts[0], 1u, memory_order_relaxed) + 1u) - 1u;
    }
    if ((mode == 2u) && (params.cull.x > 0.5f)) {
        if (!lives) {
            return;
        }
        int out = out_of_view(spark.place.xyz, right, up, half_, slot, params);
        if (out == 2) {
            atomic_fetch_add_explicit(&counts[7], 1u, memory_order_relaxed);
        }
        if (out != 0) {
            return;
        }
        n = (atomic_fetch_add_explicit(&counts[6], 1u, memory_order_relaxed) + 1u) - 1u;
    }
    if (n >= places) {
        return;
    }
    float4 color = spark.tint;
    if ((curves & 2u) != 0u) {
        color = color * float4(as_type<float>(sources[key + 1]), as_type<float>(sources[key + 2]), as_type<float>(sources[key + 3]), as_type<float>(sources[key + 4]));
    } else {
        color.w = color.w * clamp(1.0f - spark.place.w / spark.velocity.w, 0.0f, 1.0f);
    }
    if (!lives) {
        color.w = 0.0f;
    }
    uint packed = packed_color(color);
    float4 source = float4(0.0f);
    if (params.flags.y != 0u) {
        uint at = params.flags.z + (2u * slot);
        source = float4(float(owners[at] & 65535u), float(owners[at] >> 16), float(owners[at + 1u] & 65535u), float(owners[at + 1u] >> 16));
    }
    float3 center = float3(0.0f);
    if (lives) {
        center = spark.place.xyz;
    }
    uint stride = params.flags.w;
    if (params.step_.w > 0.5f) {
        put_buf0(vertices, n * stride, float4(center, half_));
        vertices[(n * stride) + 4u] = as_type<uint>(select(0.0f, over, lives));
        vertices[(n * stride) + 5u] = packed;
        put_buf0(vertices, (n * stride) + 6u, source);
        return;
    }
    int start = max(int(params.answer.w) - 1, 0);
    S1_Eight mine = own[slot];
    S1_Eight from_source = given[slot];
    float4 material = float4(lane(sources[start], spark, from_source, mine), lane(sources[start + 1], spark, from_source, mine), lane(sources[start + 2], spark, from_source, mine), lane(sources[start + 3], spark, from_source, mine));
    for (int corner = 0, corner_end1 = 4; corner < corner_end1; corner++) {
        float2 side = float2(select(0.0f, 1.0f, (corner == 1) || (corner == 2)), select(0.0f, 1.0f, corner < 2));
        uint at = ((4u * n) + uint(corner)) * stride;
        float3 place = center + right * (2.0f * side.x - 1.0f) + up * (1.0f - 2.0f * side.y);
        put_buf0(vertices, at, float4(place, side.x));
        vertices[at + 4u] = as_type<uint>(side.y);
        vertices[at + 5u] = packed;
        put_buf0(vertices, at + 6u, material);
        if (stride > 10u) {
            put_buf0(vertices, at + 10u, source);
        }
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct Pack {
    uint4 info;
};

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* from [[buffer(0)]], device uint* to [[buffer(1)]], const device uint* living [[buffer(2)]], const device uint* counts [[buffer(3)]], constant Pack& pack [[buffer(8)]]) {
    uint n = counts[0];
    if (((n > pack.info.x) || (n > pack.info.y)) || (id.x >= n)) {
        return;
    }
    uint slot = living[id.x];
    if (slot >= pack.info.x) {
        return;
    }
    for (uint k = 0u, k_end1 = pack.info.z; k < k_end1; k++) {
        to[(id.x * pack.info.z) + k] = from[(slot * pack.info.z) + k];
    }
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* counts [[buffer(0)]], device uint* living [[buffer(1)]], device uint* free [[buffer(2)]], device uint* next [[buffer(3)]], constant Pack& pack [[buffer(8)]]) {
    uint n = counts[0];
    uint places = pack.info.y;
    if (((n > pack.info.x) || (n > places)) || (id.x >= places)) {
        return;
    }
    if (id.x < n) {
        living[id.x] = id.x;
    } else {
        free[id.x - n] = (places - 1u) - (id.x - n);
    }
    if (id.x == 0u) {
        next[0] = n;
        next[1] = places - n;
        next[2] = 0u;
        next[3] = 0u;
        next[4] = n;
        next[5] = n;
        next[6] = counts[6];
        next[7] = counts[7];
    }
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 1, local_size_y = 1) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
layout(std430, binding = 0) buffer Block0 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_groups[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { S2_Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint work = 0u;
    S2_Params params_8 = b_params;
    if ((id.x != 0u)) {
        return;
    }
    uint places = params_8.info.y;
    if ((params_8.info.x == 0u)) {
        uint _e16 = b_counts[0];
        uint living = min(_e16, places);
        uint _e20 = b_counts[1];
        uint free = min(_e20, places);
        uint born = min(min(free, params_8.info.z), (places - living));
        work = (living + born);
        atomicExchange(b_counts[1], (free - born));
        atomicExchange(b_counts[2], (free - born));
        atomicExchange(b_counts[3], born);
        uint _e38 = work;
        atomicExchange(b_counts[4], _e38);
        atomicExchange(b_counts[5], 0u);
    } else {
        uint _e44 = b_counts[5];
        work = min(_e44, places);
        uint _e48 = work;
        atomicExchange(b_counts[0], _e48);
        uint _e51 = work;
        atomicExchange(b_counts[6], ((params_8.cull.x > 0.5) ? 0u : _e51));
        atomicExchange(b_counts[7], 0u);
    }
    uint _e64 = work;
    b_groups[0] = max(1u, ((_e64 + 63u) / 64u));
    b_groups[1] = 1u;
    b_groups[2] = 1u;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_free[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_births[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_owners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint slot = 4294967295u;
    S2_Params params_8 = b_params;
    uint i_7 = id_1.x;
    if ((i_7 >= params_8.info.z)) {
        return;
    }
    uint places = params_8.info.y;
    uint _e11 = b_counts[2];
    uint first_3 = (_e11 + i_7);
    uint _e15 = b_counts[0];
    uint next_2 = (_e15 + i_7);
    uint _e21 = b_counts[3];
    if ((((i_7 < _e21) && (first_3 < places)) && (next_2 < places))) {
        uint _e29 = b_free[first_3];
        slot = _e29;
    }
    uint _e30 = slot;
    if ((_e30 < places)) {
        uint _e34 = slot;
        uint _e41 = b_births[(2u * i_7)];
        b_owners[(2u * _e34)] = _e41;
        uint _e44 = slot;
        uint _e55 = b_births[((2u * i_7) + 1u)];
        b_owners[((2u * _e44) + 1u)] = _e55;
        uint _e58 = slot;
        b_living[next_2] = _e58;
    }
    uint _e63 = slot;
    b_births[(2u * i_7)] = _e63;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
struct S1_Live {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
    vec4 own_a;
    vec4 own_b;
    uint wrong;
};
struct S1_Eight {
    vec4 a;
    vec4 b;
};
struct S1_Result {
    float v;
    bool good;
};
struct S1_Spark {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
layout(std430, binding = 0) buffer Block0 { S1_Spark b_sparks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Spark b_born[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_births[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { S1_Eight b_given_born[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { S1_Eight b_given[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { S1_Eight b_own[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) readonly buffer Block6 { uvec4 b_program[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) buffer Block7 { uint b_errors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float part_of_life(float age, float life) {
    return clamp((age / max(life, 0.01)), 0.0, 1.0);
}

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
NEMI_COMPUTE_GLSL(R"(float read(int field, S1_Live spark, S1_Eight given_1, float seconds) {
    if ((field == 0)) {
        return spark.place.w;
    }
    if ((field == 1)) {
        float _e14 = part_of_life(spark.place.w, spark.velocity.w);
        return _e14;
    }
    if ((field == 2)) {
        return seconds;
    }
    if ((field == 32)) {
        float _e21 = chance(spark.size, 1u);
        return _e21;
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
NEMI_COMPUTE_GLSL(R"(bool sane(float v_1) {
    return (((floatBitsToUint(v_1) & 2147483647u) <= 2139095039u) && (abs(v_1) <= 10000000.0));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Live written(int field_1, S1_Live spark_1, float v_2) {
    S1_Live next = S1_Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    next = spark_1;
    if (((field_1 >= 4) && (field_1 < 7))) {
        next.place[(field_1 - 4)] = v_2;
    }
    if (((field_1 >= 7) && (field_1 < 10))) {
        next.velocity[(field_1 - 7)] = v_2;
    }
    if ((field_1 == 10)) {
        next.size.x = max(0.0, v_2);
    }
    if (((field_1 >= 12) && (field_1 < 16))) {
        next.tint[(field_1 - 12)] = clamp(v_2, 0.0, 1.0);
    }
    if (((field_1 >= 16) && (field_1 < 20))) {
        next.own_a[(field_1 - 16)] = v_2;
    }
    if (((field_1 >= 20) && (field_1 < 24))) {
        next.own_b[(field_1 - 20)] = v_2;
    }
    S1_Live _e58 = next;
    return _e58;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Live live(S1_Spark spark_2, S1_Eight own) {
    return S1_Live(spark_2.place, spark_2.velocity, spark_2.tint, spark_2.size, own.a, own.b, 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Result result_buf0_(uint first, uint count, S1_Live spark_3, S1_Eight given_2, float seconds_1) {
    bool local_3 = false;
    float stack[48] = float[48](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    int top = 0;
    int i = 0;
    float v_3 = 0.0;
    int needs = 0;
    float b = 0.0;
    float c = 0.0;
    S1_Result bad = S1_Result(0.0, false);
    if (!(((count == 0u) || (count > 48u)))) {
        uint _e20 = b_program[0].z;
        local_3 = ((first + count) > _e20);
    } else {
        local_3 = true;
    }
    bool _e23 = local_3;
    if (_e23) {
        return bad;
    }
    int i_end2_ = int(count);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e254 = i;
            i = (_e254 + 1);
        }
        loop_init = false;
        int _e79 = i;
        if ((_e79 < i_end2_)) {
        } else {
            break;
        }
        {
            int _e85 = i;
            uvec4 step_ = b_program[((129 + int(first)) + _e85)];
            uint what = step_.x;
            v_3 = 0.0;
            if ((what <= 1u)) {
                v_3 = uintBitsToFloat(step_.z);
                if ((what == 1u)) {
                    float _e100 = read(int(step_.y), spark_3, given_2, seconds_1);
                    v_3 = _e100;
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
                    v_3 = _e111;
                    int _e112 = top;
                    float t_1 = stack[(_e112 + 1)];
                    int _e117 = top;
                    float from_8 = stack[(_e117 + 2)];
                    int _e122 = top;
                    float to = stack[(_e122 + 3)];
                    if ((to <= from_8)) {
                        return bad;
                    }
                    if ((t_1 >= to)) {
                        int _e129 = top;
                        float _e133 = stack[(_e129 + 4)];
                        v_3 = _e133;
                    } else {
                        if ((t_1 > from_8)) {
                            float part = ((t_1 - from_8) / (to - from_8));
                            float _e138 = v_3;
                            int _e142 = top;
                            float _e146 = stack[(_e142 + 4)];
                            v_3 = ((_e138 * (1.0 - part)) + (_e146 * part));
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
                        v_3 = (a + _e197);
                    } else {
                        if ((what == 3u)) {
                            float _e201 = b;
                            v_3 = (a - _e201);
                        } else {
                            if ((what == 4u)) {
                                float _e205 = b;
                                v_3 = (a * _e205);
                            } else {
                                if ((what == 6u)) {
                                    float _e209 = b;
                                    v_3 = min(a, _e209);
                                } else {
                                    if ((what == 7u)) {
                                        float _e213 = b;
                                        v_3 = max(a, _e213);
                                    } else {
                                        if ((what == 11u)) {
                                            v_3 = abs(a);
                                        } else {
                                            if ((what == 12u)) {
                                                v_3 = -(a);
                                            } else {
                                                if ((what == 16u)) {
                                                    v_3 = clamp(a, 0.0, 1.0);
                                                } else {
                                                    if ((what == 17u)) {
                                                        float _e228 = b;
                                                        float _e229 = c;
                                                        if ((_e228 > _e229)) {
                                                            return bad;
                                                        }
                                                        float _e231 = b;
                                                        float _e232 = c;
                                                        v_3 = clamp(a, _e231, _e232);
                                                    } else {
                                                        if ((what == 18u)) {
                                                            float _e236 = b;
                                                            float _e238 = c;
                                                            v_3 = (a + ((_e236 - a) * clamp(_e238, 0.0, 1.0)));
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
            float _e244 = v_3;
            bool _e245 = sane(_e244);
            if (!(_e245)) {
                return bad;
            }
            int _e247 = top;
            float _e249 = v_3;
            stack[_e247] = _e249;
            int _e250 = top;
            top = (_e250 + 1);
        }
    }
    float _e257 = stack[0];
    int _e258 = top;
    return S1_Result(_e257, (_e258 == 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Live run_buf1_(uint stage, S1_Live from, S1_Eight given_3, float seconds_2) {
    S1_Live spark_4 = S1_Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    int i_1 = 0;
    float v_4 = 0.0;
    bool local_4 = false;
    spark_4 = from;
    uvec4 head = b_program[0];
    if ((((head.x != 1u) || (head.y > 64u)) || (head.z > 512u))) {
        uint _e21 = spark_4.wrong;
        spark_4.wrong = (_e21 + 1u);
        S1_Live _e24 = spark_4;
        return _e24;
    }
    int i_end3_ = int(head.y);
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e95 = i_1;
            i_1 = (_e95 + 1);
        }
        loop_init_1 = false;
        int _e29 = i_1;
        if ((_e29 < i_end3_)) {
        } else {
            break;
        }
        {
            int _e32 = i_1;
            uvec4 s = b_program[(1 + (2 * _e32))];
            if ((s.x != stage)) {
                continue;
            }
            int _e43 = i_1;
            uint _e50 = b_program[(2 + (2 * _e43))].x;
            S1_Live _e51 = spark_4;
            S1_Result _e52 = result_buf0_(s.w, _e50, _e51, given_3, seconds_2);
            int field_2 = int(s.z);
            S1_Live _e55 = spark_4;
            float _e56 = read(field_2, _e55, given_3, seconds_2);
            v_4 = _e52.v;
            if ((s.y == 1u)) {
                float _e62 = v_4;
                v_4 = (_e56 + _e62);
            }
            if ((s.y == 2u)) {
                float _e67 = v_4;
                v_4 = (_e56 + (_e67 * seconds_2));
            }
            if ((s.y == 3u)) {
                float _e73 = v_4;
                v_4 = (_e56 * _e73);
            }
            if ((_e52.good && (s.y <= 3u))) {
                float _e82 = v_4;
                bool _e83 = sane(_e82);
                local_4 = _e83;
            } else {
                local_4 = false;
            }
            bool _e85 = local_4;
            if (_e85) {
                S1_Live _e86 = spark_4;
                float _e87 = v_4;
                S1_Live _e88 = written(field_2, _e86, _e87);
                spark_4 = _e88;
            } else {
                uint _e91 = spark_4.wrong;
                spark_4.wrong = (_e91 + 1u);
            }
        }
    }
    S1_Live _e97 = spark_4;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    S2_Params params_8 = b_params;
    uint i_7 = id_2.x;
    if ((i_7 >= params_8.info.z)) {
        return;
    }
    uint slot_4 = b_births[(i_7 * params_8.info.x)];
    if ((slot_4 >= params_8.info.y)) {
        return;
    }
    S1_Eight numbers = b_given_born[i_7];
    S1_Eight zero = S1_Eight(vec4(0.0), vec4(0.0));
    S1_Spark _e27 = b_born[i_7];
    S1_Live _e28 = live(_e27, zero);
    S1_Live _e30 = run_buf1_(0u, _e28, numbers, 0.0);
    if ((_e30.wrong != 0u)) {
        uint _e37 = atomicAdd(b_errors[0], _e30.wrong);
    }
    b_sparks[slot_4] = S1_Spark(_e30.place, _e30.velocity, _e30.tint, _e30.size);
    b_given[slot_4] = numbers;
    b_own[slot_4] = S1_Eight(_e30.own_a, _e30.own_b);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
struct S1_Live {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
    vec4 own_a;
    vec4 own_b;
    uint wrong;
};
struct S1_Eight {
    vec4 a;
    vec4 b;
};
struct S1_Result {
    float v;
    bool good;
};
struct S1_Spark {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
struct S2_Hit {
    S1_Live spark;
    vec3 normal;
    uint kind;
};
struct S2_Near {
    vec3 slope;
    float distance_;
    bool good;
};
layout(std430, binding = 0) buffer Block0 { S1_Spark b_sparks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { S1_Eight b_given[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { S1_Eight b_own[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uvec4 b_program[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_errors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_sources[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) readonly buffer Block6 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) buffer Block7 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit none(S1_Live spark_5) {
    return S2_Hit(spark_5, vec3(0.0), 0u);
}

)"),
NEMI_COMPUTE_GLSL(R"(float radius_of(S1_Live spark_6, S2_Params params) {
    return ((max(0.0, spark_6.size.x) * 0.5) * params.answer.z);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit turned(S1_Live spark_7, vec3 at, vec3 normal, S2_Params params_1, uint kind) {
    S1_Live next_1 = S1_Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    next_1 = spark_7;
    next_1.place = vec4(at, spark_7.place.w);
    vec3 v_13 = spark_7.velocity.xyz;
    float into = dot(v_13, normal);
    if ((into < 0.0)) {
        next_1.velocity = vec4((((v_13 - (normal * into)) * (1.0 - params_1.answer.y)) - (normal * (into * params_1.answer.x))), spark_7.velocity.w);
    }
    S1_Live _e31 = next_1;
    return S2_Hit(_e31, normal, kind);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit hit_ball(S1_Live spark_8, vec3 from_1, S2_Params params_2) {
    vec3 normal_1 = vec3(0.0, 1.0, 0.0);
    if ((params_2.ball.w <= 0.0)) {
        S2_Hit _e7 = none(spark_8);
        return _e7;
    }
    float _e10 = radius_of(spark_8, params_2);
    float radius = (params_2.ball.w + _e10);
    vec3 way = (spark_8.place.xyz - from_1);
    vec3 m = (from_1 - params_2.ball.xyz);
    float long_ = length(way);
    float far = length(m);
    if ((far < radius)) {
        if ((far > 1e-6)) {
            normal_1 = (m / vec3(far));
        } else {
            if ((long_ > 1e-6)) {
                normal_1 = (-(way) / vec3(long_));
            }
        }
    } else {
        if ((long_ <= 1e-6)) {
            S2_Hit _e37 = none(spark_8);
            return _e37;
        }
        vec3 d = (way / vec3(long_));
        float b_3 = dot(m, d);
        if ((b_3 >= 0.0)) {
            S2_Hit _e43 = none(spark_8);
            return _e43;
        }
        float c_3 = (dot(m, m) - (radius * radius));
        float inside = ((b_3 * b_3) - c_3);
        if ((inside < 0.0)) {
            S2_Hit _e51 = none(spark_8);
            return _e51;
        }
        float travel = (c_3 / (-(b_3) + sqrt(inside)));
        if (((travel < 0.0) || (travel > long_))) {
            S2_Hit _e60 = none(spark_8);
            return _e60;
        }
        vec3 at_3 = (m + (d * travel));
        float size_1 = length(at_3);
        if ((size_1 <= 1e-6)) {
            S2_Hit _e66 = none(spark_8);
            return _e66;
        }
        normal_1 = (at_3 / vec3(size_1));
    }
    vec3 _e71 = normal_1;
    vec3 _e76 = normal_1;
    S2_Hit _e78 = turned(spark_8, (params_2.ball.xyz + (_e71 * (radius + 0.001))), _e76, params_2, 1u);
    return _e78;
}

)"),
NEMI_COMPUTE_GLSL(R"(vec4 seen_at_buf0_(ivec2 cell, S2_Params params_3) {
    uint _e11 = b_sources[((4 + (cell.y * 64)) + cell.x)];
    float depth = uintBitsToFloat(_e11);
    if (!(((depth >= 0.0) && (depth < 0.99999)))) {
        return vec4(0.0);
    }
    vec2 uv = ((vec2(vec2(cell)) + vec2(0.5)) / vec2(64.0));
    float y = ((params_3.depth.z > 0.5) ? (1.0 - (2.0 * uv.y)) : ((2.0 * uv.y) - 1.0));
    vec4 p_1 = (params_3.depth_back * vec4(((uv.x * 2.0) - 1.0), y, ((params_3.depth.y > 0.5) ? depth : ((depth * 2.0) - 1.0)), 1.0));
    if ((abs(p_1.w) < 1e-6)) {
        return vec4(0.0);
    }
    return vec4((p_1.xyz / vec3(p_1.w)), 1.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit hit_depth_buf1_(S1_Live spark_9, vec3 from_2, S2_Params params_4) {
    vec3 normal_2 = vec3(0.0);
    if ((params_4.depth.x < 0.5)) {
        S2_Hit _e7 = none(spark_9);
        return _e7;
    }
    vec3 to = spark_9.place.xyz;
    vec4 clip = (params_4.depth_view * vec4(to, 1.0));
    if ((clip.w <= 1e-6)) {
        S2_Hit _e17 = none(spark_9);
        return _e17;
    }
    vec2 ndc = (clip.xy / vec2(clip.w));
    vec2 uv_1 = vec2(((ndc.x * 0.5) + 0.5), ((params_4.depth.z > 0.5) ? (0.5 - (ndc.y * 0.5)) : (0.5 + (ndc.y * 0.5))));
    if (!(((((uv_1.x >= 0.0) && (uv_1.y >= 0.0)) && (uv_1.x < 1.0)) && (uv_1.y < 1.0)))) {
        S2_Hit _e59 = none(spark_9);
        return _e59;
    }
    ivec2 cell_1 = ivec2(ivec2((uv_1 * 64.0)));
    if (((((cell_1.x < 1) || (cell_1.y < 1)) || (cell_1.x >= 63)) || (cell_1.y >= 63))) {
        S2_Hit _e79 = none(spark_9);
        return _e79;
    }
    vec4 _e80 = seen_at_buf0_(cell_1, params_4);
    vec4 _e85 = seen_at_buf0_((cell_1 + ivec2(1, 0)), params_4);
    vec4 _e90 = seen_at_buf0_((cell_1 + ivec2(0, 1)), params_4);
    if ((((_e80.w * _e85.w) * _e90.w) == 0.0)) {
        S2_Hit _e98 = none(spark_9);
        return _e98;
    }
    vec3 x_3 = (_e85.xyz - _e80.xyz);
    vec3 y_1 = (_e90.xyz - _e80.xyz);
    if (((length(x_3) > params_4.depth.w) || (length(y_1) > params_4.depth.w))) {
        S2_Hit _e114 = none(spark_9);
        return _e114;
    }
    vec3 across = cross(x_3, y_1);
    float size_2 = length(across);
    if ((size_2 < 1e-6)) {
        S2_Hit _e119 = none(spark_9);
        return _e119;
    }
    normal_2 = (across / vec3(size_2));
    vec3 _e123 = normal_2;
    if ((dot(_e123, (params_4.eye.xyz - _e80.xyz)) < 0.0)) {
        vec3 _e131 = normal_2;
        normal_2 = -(_e131);
    }
    float _e133 = radius_of(spark_9, params_4);
    vec3 _e136 = normal_2;
    float start = (dot((from_2 - _e80.xyz), _e136) - _e133);
    vec3 _e141 = normal_2;
    float end = (dot((to - _e80.xyz), _e141) - _e133);
    if ((((start < 0.0) || (end >= 0.0)) || ((start - end) < 1e-6))) {
        S2_Hit _e153 = none(spark_9);
        return _e153;
    }
    vec3 contact = mix(from_2, to, (start / (start - end)));
    if ((length((contact - _e80.xyz)) > (params_4.depth.w + _e133))) {
        S2_Hit _e164 = none(spark_9);
        return _e164;
    }
    vec3 _e165 = normal_2;
    vec3 _e169 = normal_2;
    S2_Hit _e171 = turned(spark_9, (contact + (_e165 * 0.001)), _e169, params_4, 3u);
    return _e171;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Near distance_at_buf2_(int at_1, vec3 p) {
    uint _e4 = b_sources[at_1];
    int n_2 = int(_e4);
    uint _e10 = b_sources[(at_1 + 1)];
    uint _e16 = b_sources[(at_1 + 2)];
    uint _e22 = b_sources[(at_1 + 3)];
    vec3 low_2 = vec3(uintBitsToFloat(_e10), uintBitsToFloat(_e16), uintBitsToFloat(_e22));
    uint _e29 = b_sources[(at_1 + 4)];
    float cell_2 = uintBitsToFloat(_e29);
    vec3 q = ((p - low_2) / vec3(cell_2));
    float end_1 = float((n_2 - 1));
    if (!(((((((q.x >= 0.0) && (q.y >= 0.0)) && (q.z >= 0.0)) && (q.x <= end_1)) && (q.y <= end_1)) && (q.z <= end_1)))) {
        return S2_Near(vec3(0.0), 0.0, false);
    }
    ivec3 base = min(ivec3(ivec3(q)), ivec3((n_2 - 2)));
    vec3 t_1 = (q - vec3(vec3(base)));
    int i_7 = (((at_1 + 5) + (((base.z * n_2) + base.y) * n_2)) + base.x);
    int j = (i_7 + (n_2 * n_2));
    uint _e86 = b_sources[i_7];
    float a = uintBitsToFloat(_e86);
    uint _e92 = b_sources[(i_7 + 1)];
    float b_4 = uintBitsToFloat(_e92);
    uint _e97 = b_sources[(i_7 + n_2)];
    float c_4 = uintBitsToFloat(_e97);
    uint _e104 = b_sources[((i_7 + n_2) + 1)];
    float d_1 = uintBitsToFloat(_e104);
    uint _e108 = b_sources[j];
    float e = uintBitsToFloat(_e108);
    uint _e114 = b_sources[(j + 1)];
    float f = uintBitsToFloat(_e114);
    uint _e119 = b_sources[(j + n_2)];
    float g = uintBitsToFloat(_e119);
    uint _e126 = b_sources[((j + n_2) + 1)];
    float h = uintBitsToFloat(_e126);
    vec3 slope = (vec3(mix(mix((b_4 - a), (d_1 - c_4), t_1.y), mix((f - e), (h - g), t_1.y), t_1.z), mix(mix((c_4 - a), (d_1 - b_4), t_1.x), mix((g - e), (h - f), t_1.x), t_1.z), mix(mix((e - a), (f - b_4), t_1.x), mix((g - c_4), (h - d_1), t_1.x), t_1.y)) / vec3(cell_2));
    return S2_Near(slope, mix(mix(mix(a, b_4, t_1.x), mix(c_4, d_1, t_1.x), t_1.y), mix(mix(e, f, t_1.x), mix(g, h, t_1.x), t_1.y), t_1.z), true);
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit hit_field_buf3_(S1_Live spark_10, vec3 from_3, S2_Params params_5) {
    S2_Near near = S2_Near(vec3(0.0), 0.0, false);
    float deep = 0.0;
    float t = 0.0;
    float low = 0.0;
    float high = 0.0;
    bool found = false;
    int i_2 = 1;
    int k_1 = 0;
    if ((params_5.answer.w < 0.5)) {
        S2_Hit _e7 = none(spark_10);
        return _e7;
    }
    int at_4 = (int(params_5.answer.w) + 3);
    vec3 way_1 = (spark_10.place.xyz - from_3);
    uint _e21 = b_sources[(at_4 + 4)];
    int steps = int(clamp(ceil((length(way_1) / (uintBitsToFloat(_e21) * 0.5))), 1.0, 64.0));
    float _e31 = radius_of(spark_10, params_5);
    S2_Near _e32 = distance_at_buf2_(at_4, from_3);
    near = _e32;
    bool _e35 = near.good;
    if (!(_e35)) {
        S2_Hit _e37 = none(spark_10);
        return _e37;
    }
    float _e43 = near.distance_;
    if ((_e43 < _e31)) {
        float _e46 = near.distance_;
        deep = (_e31 - _e46);
    } else {
        int i_end4_ = (steps + 1);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e78 = i_2;
                i_2 = (_e78 + 1);
            }
            loop_init = false;
            int _e58 = i_2;
            if ((_e58 < i_end4_)) {
            } else {
                break;
            }
            {
                int _e60 = i_2;
                high = (float(_e60) / float(steps));
                float _e64 = high;
                S2_Near _e67 = distance_at_buf2_(at_4, (from_3 + (way_1 * _e64)));
                near = _e67;
                bool _e69 = near.good;
                if (!(_e69)) {
                    S2_Hit _e71 = none(spark_10);
                    return _e71;
                }
                float _e73 = near.distance_;
                if ((_e73 <= _e31)) {
                    found = true;
                    break;
                }
                float _e76 = high;
                low = _e76;
            }
        }
        bool _e80 = found;
        if (!(_e80)) {
            S2_Hit _e82 = none(spark_10);
            return _e82;
        }
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e104 = k_1;
                k_1 = (_e104 + 1);
            }
            loop_init_1 = false;
            int _e86 = k_1;
            if ((_e86 < 8)) {
            } else {
                break;
            }
            {
                float _e88 = low;
                float _e89 = high;
                float middle = ((_e88 + _e89) * 0.5);
                S2_Near _e95 = distance_at_buf2_(at_4, (from_3 + (way_1 * middle)));
                near = _e95;
                bool _e97 = near.good;
                if (!(_e97)) {
                    S2_Hit _e99 = none(spark_10);
                    return _e99;
                }
                float _e101 = near.distance_;
                if ((_e101 > _e31)) {
                    low = middle;
                } else {
                    high = middle;
                }
            }
        }
        float _e106 = low;
        t = _e106;
        float _e107 = high;
        S2_Near _e110 = distance_at_buf2_(at_4, (from_3 + (way_1 * _e107)));
        near = _e110;
        bool _e112 = near.good;
        if (!(_e112)) {
            S2_Hit _e114 = none(spark_10);
            return _e114;
        }
    }
    vec3 _e116 = near.slope;
    float size_3 = length(_e116);
    if ((size_3 <= 1e-5)) {
        S2_Hit _e120 = none(spark_10);
        return _e120;
    }
    vec3 _e122 = near.slope;
    vec3 normal_3 = (_e122 / vec3(size_3));
    float _e125 = deep;
    if (((_e125 == 0.0) && (dot(way_1, normal_3) >= 0.0))) {
        S2_Hit _e132 = none(spark_10);
        return _e132;
    }
    float _e133 = t;
    float _e136 = deep;
    S2_Hit _e142 = turned(spark_10, ((from_3 + (way_1 * _e133)) + (normal_3 * (_e136 + 0.001))), normal_3, params_5, 2u);
    return _e142;
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Hit hit_buf4_(S1_Live spark_11, vec3 from_4, S2_Params params_6) {
    if ((params_6.step_.y <= 0.0)) {
        S2_Hit _e7 = none(spark_11);
        return _e7;
    }
    S2_Hit _e8 = hit_ball(spark_11, from_4, params_6);
    if ((_e8.kind != 0u)) {
        return _e8;
    }
    S2_Hit _e12 = hit_field_buf3_(spark_11, from_4, params_6);
    if ((_e12.kind != 0u)) {
        return _e12;
    }
    S2_Hit _e16 = hit_depth_buf1_(spark_11, from_4, params_6);
    return _e16;
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Result result_buf5_(uint first_1, uint count_1, S1_Live spark_12, S1_Eight given_4, float seconds_3) {
    bool local_5 = false;
    float stack_1[48] = float[48](0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    int top_1 = 0;
    int i_3 = 0;
    float v_5 = 0.0;
    int needs_1 = 0;
    float b_1 = 0.0;
    float c_1 = 0.0;
    S1_Result bad = S1_Result(0.0, false);
    if (!(((count_1 == 0u) || (count_1 > 48u)))) {
        uint _e20 = b_program[0].z;
        local_5 = ((first_1 + count_1) > _e20);
    } else {
        local_5 = true;
    }
    bool _e23 = local_5;
    if (_e23) {
        return bad;
    }
    int i_end7_ = int(count_1);
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e254 = i_3;
            i_3 = (_e254 + 1);
        }
        loop_init_2 = false;
        int _e79 = i_3;
        if ((_e79 < i_end7_)) {
        } else {
            break;
        }
        {
            int _e85 = i_3;
            uvec4 step_ = b_program[((129 + int(first_1)) + _e85)];
            uint what = step_.x;
            v_5 = 0.0;
            if ((what <= 1u)) {
                v_5 = uintBitsToFloat(step_.z);
                if ((what == 1u)) {
                    float _e100 = read(int(step_.y), spark_12, given_4, seconds_3);
                    v_5 = _e100;
                }
            } else {
                if ((what == 23u)) {
                    int _e103 = top_1;
                    if ((_e103 < 5)) {
                        return bad;
                    }
                    int _e106 = top_1;
                    top_1 = (_e106 - 5);
                    int _e109 = top_1;
                    float _e111 = stack_1[_e109];
                    v_5 = _e111;
                    int _e112 = top_1;
                    float t_2 = stack_1[(_e112 + 1)];
                    int _e117 = top_1;
                    float from_8 = stack_1[(_e117 + 2)];
                    int _e122 = top_1;
                    float to_1 = stack_1[(_e122 + 3)];
                    if ((to_1 <= from_8)) {
                        return bad;
                    }
                    if ((t_2 >= to_1)) {
                        int _e129 = top_1;
                        float _e133 = stack_1[(_e129 + 4)];
                        v_5 = _e133;
                    } else {
                        if ((t_2 > from_8)) {
                            float part = ((t_2 - from_8) / (to_1 - from_8));
                            float _e138 = v_5;
                            int _e142 = top_1;
                            float _e146 = stack_1[(_e142 + 4)];
                            v_5 = ((_e138 * (1.0 - part)) + (_e146 * part));
                        }
                    }
                } else {
                    needs_1 = 2;
                    if ((((what == 11u) || (what == 12u)) || (what == 16u))) {
                        needs_1 = 1;
                    }
                    if (((what == 17u) || (what == 18u))) {
                        needs_1 = 3;
                    }
                    int _e166 = top_1;
                    int _e167 = needs_1;
                    if ((_e166 < _e167)) {
                        return bad;
                    }
                    int _e169 = top_1;
                    int _e170 = needs_1;
                    top_1 = (_e169 - _e170);
                    int _e172 = top_1;
                    float a_1 = stack_1[_e172];
                    b_1 = 0.0;
                    c_1 = 0.0;
                    int _e179 = needs_1;
                    if ((_e179 > 1)) {
                        int _e182 = top_1;
                        float _e186 = stack_1[(_e182 + 1)];
                        b_1 = _e186;
                    }
                    int _e187 = needs_1;
                    if ((_e187 > 2)) {
                        int _e190 = top_1;
                        float _e194 = stack_1[(_e190 + 2)];
                        c_1 = _e194;
                    }
                    if ((what == 2u)) {
                        float _e197 = b_1;
                        v_5 = (a_1 + _e197);
                    } else {
                        if ((what == 3u)) {
                            float _e201 = b_1;
                            v_5 = (a_1 - _e201);
                        } else {
                            if ((what == 4u)) {
                                float _e205 = b_1;
                                v_5 = (a_1 * _e205);
                            } else {
                                if ((what == 6u)) {
                                    float _e209 = b_1;
                                    v_5 = min(a_1, _e209);
                                } else {
                                    if ((what == 7u)) {
                                        float _e213 = b_1;
                                        v_5 = max(a_1, _e213);
                                    } else {
                                        if ((what == 11u)) {
                                            v_5 = abs(a_1);
                                        } else {
                                            if ((what == 12u)) {
                                                v_5 = -(a_1);
                                            } else {
                                                if ((what == 16u)) {
                                                    v_5 = clamp(a_1, 0.0, 1.0);
                                                } else {
                                                    if ((what == 17u)) {
                                                        float _e228 = b_1;
                                                        float _e229 = c_1;
                                                        if ((_e228 > _e229)) {
                                                            return bad;
                                                        }
                                                        float _e231 = b_1;
                                                        float _e232 = c_1;
                                                        v_5 = clamp(a_1, _e231, _e232);
                                                    } else {
                                                        if ((what == 18u)) {
                                                            float _e236 = b_1;
                                                            float _e238 = c_1;
                                                            v_5 = (a_1 + ((_e236 - a_1) * clamp(_e238, 0.0, 1.0)));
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
            float _e244 = v_5;
            bool _e245 = sane(_e244);
            if (!(_e245)) {
                return bad;
            }
            int _e247 = top_1;
            float _e249 = v_5;
            stack_1[_e247] = _e249;
            int _e250 = top_1;
            top_1 = (_e250 + 1);
        }
    }
    float _e257 = stack_1[0];
    int _e258 = top_1;
    return S1_Result(_e257, (_e258 == 1));
}

)"),
NEMI_COMPUTE_GLSL(R"(S1_Live run_buf6_(uint stage_1, S1_Live from_5, S1_Eight given_5, float seconds_4) {
    S1_Live spark_13 = S1_Live(vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), vec4(0.0), 0u);
    int i_4 = 0;
    float v_6 = 0.0;
    bool local_6 = false;
    spark_13 = from_5;
    uvec4 head = b_program[0];
    if ((((head.x != 1u) || (head.y > 64u)) || (head.z > 512u))) {
        uint _e21 = spark_13.wrong;
        spark_13.wrong = (_e21 + 1u);
        S1_Live _e24 = spark_13;
        return _e24;
    }
    int i_end8_ = int(head.y);
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e95 = i_4;
            i_4 = (_e95 + 1);
        }
        loop_init_3 = false;
        int _e29 = i_4;
        if ((_e29 < i_end8_)) {
        } else {
            break;
        }
        {
            int _e32 = i_4;
            uvec4 s = b_program[(1 + (2 * _e32))];
            if ((s.x != stage_1)) {
                continue;
            }
            int _e43 = i_4;
            uint _e50 = b_program[(2 + (2 * _e43))].x;
            S1_Live _e51 = spark_13;
            S1_Result _e52 = result_buf5_(s.w, _e50, _e51, given_5, seconds_4);
            int field_2 = int(s.z);
            S1_Live _e55 = spark_13;
            float _e56 = read(field_2, _e55, given_5, seconds_4);
            v_6 = _e52.v;
            if ((s.y == 1u)) {
                float _e62 = v_6;
                v_6 = (_e56 + _e62);
            }
            if ((s.y == 2u)) {
                float _e67 = v_6;
                v_6 = (_e56 + (_e67 * seconds_4));
            }
            if ((s.y == 3u)) {
                float _e73 = v_6;
                v_6 = (_e56 * _e73);
            }
            if ((_e52.good && (s.y <= 3u))) {
                float _e82 = v_6;
                bool _e83 = sane(_e82);
                local_6 = _e83;
            } else {
                local_6 = false;
            }
            bool _e85 = local_6;
            if (_e85) {
                S1_Live _e86 = spark_13;
                float _e87 = v_6;
                S1_Live _e88 = written(field_2, _e86, _e87);
                spark_13 = _e88;
            } else {
                uint _e91 = spark_13.wrong;
                spark_13.wrong = (_e91 + 1u);
            }
        }
    }
    S1_Live _e97 = spark_13;
    return _e97;
}

)"),
NEMI_COMPUTE_GLSL(R"(float slowed_buf7_(float time, float seconds_5) {
    float from_6 = 0.0;
    float drag = 0.0;
    int k_2 = 1;
    uint _e4 = b_sources[164];
    int k_end9_ = int(min(_e4, 64u));
    uint _e10 = b_sources[165];
    from_6 = uintBitsToFloat(_e10);
    uint _e15 = b_sources[166];
    drag = uintBitsToFloat(_e15);
    bool loop_init_4 = true;
    while(true) {
        if (!loop_init_4) {
            int _e56 = k_2;
            k_2 = (_e56 + 1);
        }
        loop_init_4 = false;
        int _e20 = k_2;
        if ((_e20 < k_end9_)) {
        } else {
            break;
        }
        {
            float _e22 = from_6;
            if ((time <= _e22)) {
                break;
            }
            int _e25 = k_2;
            uint _e31 = b_sources[(165 + (2 * _e25))];
            float to_2 = uintBitsToFloat(_e31);
            int _e34 = k_2;
            uint _e40 = b_sources[(166 + (2 * _e34))];
            float next_2 = uintBitsToFloat(_e40);
            if ((time <= to_2)) {
                float _e43 = drag;
                float _e44 = drag;
                float _e46 = from_6;
                float _e48 = from_6;
                drag = (_e43 + ((next_2 - _e44) * ((time - _e46) / max(1e-6, (to_2 - _e48)))));
                break;
            }
            from_6 = to_2;
            drag = next_2;
        }
    }
    float _e58 = drag;
    return (1.0 / (1.0 + (_e58 * seconds_5)));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    uint slot_1 = 0u;
    vec3 v = vec3(0.0);
    S2_Params params_8 = b_params;
    uint places = params_8.info.y;
    slot_1 = id_3.x;
    if ((params_8.info.x != 0u)) {
        uint _e14 = b_counts[4];
        if (((id_3.x >= min(_e14, places)) || (params_8.up.w <= 0.5))) {
            return;
        }
        uint _e25 = b_living[id_3.x];
        slot_1 = _e25;
    }
    uint _e26 = slot_1;
    if ((_e26 >= places)) {
        return;
    }
    uint _e29 = slot_1;
    S1_Spark old = b_sparks[_e29];
    if ((old.place.w < 0.0)) {
        return;
    }
    float seconds_8 = params_8.step_.y;
    float age_1 = (old.place.w + seconds_8);
    float life_1 = old.velocity.w;
    v = old.velocity.xyz;
    float _e47 = v.y;
    v.y = (_e47 + (params_8.step_.x * seconds_8));
    if (((params_8.flags.x & 4u) != 0u)) {
        vec3 _e58 = v;
        float _e59 = part_of_life(age_1, life_1);
        float _e60 = slowed_buf7_(_e59, seconds_8);
        v = (_e58 * _e60);
    } else {
        vec3 _e62 = v;
        v = (_e62 * max(0.0, (1.0 - (params_8.step_.z * seconds_8))));
    }
    vec3 _e73 = v;
    vec3 place = (old.place.xyz + (_e73 * seconds_8));
    if ((age_1 >= life_1)) {
        uint _e78 = slot_1;
        vec3 _e82 = v;
        b_sparks[_e78] = S1_Spark(vec4(place, -1.0), vec4(_e82, life_1), old.tint, old.size);
        return;
    }
    vec3 _e88 = v;
    S1_Spark moved = S1_Spark(vec4(place, age_1), vec4(_e88, life_1), old.tint, old.size);
    uint _e95 = slot_1;
    S1_Eight _e97 = b_own[_e95];
    S1_Live _e98 = live(moved, _e97);
    uint _e100 = slot_1;
    S1_Eight _e102 = b_given[_e100];
    S1_Live _e103 = run_buf6_(1u, _e98, _e102, seconds_8);
    if ((_e103.wrong != 0u)) {
        uint _e110 = atomicAdd(b_errors[0], _e103.wrong);
    }
    S2_Hit _e113 = hit_buf4_(_e103, old.place.xyz, params_8);
    if (((_e113.kind != 0u) && (params_8.eye.w >= 0.5))) {
        uint _e125 = atomicAdd(b_errors[1], 1u);
        uint at_5 = ((_e125 + 1u) - 1u);
        if ((at_5 < 64u)) {
            uint e_1 = (2u + (8u * at_5));
            atomicExchange(b_errors[int(e_1)], floatBitsToUint(_e113.spark.place.x));
            atomicExchange(b_errors[int((e_1 + 1u))], floatBitsToUint(_e113.spark.place.y));
            atomicExchange(b_errors[int((e_1 + 2u))], floatBitsToUint(_e113.spark.place.z));
            atomicExchange(b_errors[int((e_1 + 3u))], floatBitsToUint(_e113.normal.x));
            atomicExchange(b_errors[int((e_1 + 4u))], floatBitsToUint(_e113.normal.y));
            atomicExchange(b_errors[int((e_1 + 5u))], floatBitsToUint(_e113.normal.z));
            atomicExchange(b_errors[int((e_1 + 6u))], _e113.kind);
            uint _e196 = slot_1;
            atomicExchange(b_errors[int((e_1 + 7u))], _e196);
        }
    }
    uint _e198 = slot_1;
    b_sparks[_e198] = S1_Spark(_e113.spark.place, _e113.spark.velocity, _e103.tint, _e103.size);
    uint _e208 = slot_1;
    b_own[_e208] = S1_Eight(_e103.own_a, _e103.own_b);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
struct S1_Spark {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
layout(std430, binding = 0) buffer Block0 { S1_Spark b_sparks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uint b_next[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uint b_free[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_owners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uint b_errors[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    uint places = b_params.info.y;
    uint _e8 = b_counts[4];
    if ((id_4.x >= min(_e8, places))) {
        return;
    }
    uint slot_4 = b_living[id_4.x];
    if ((slot_4 >= places)) {
        uint _e19 = atomicAdd(b_errors[0], 1u);
        return;
    }
    float _e24 = b_sparks[slot_4].place.w;
    if ((_e24 < 0.0)) {
        b_sparks[slot_4].place.w = -1.0;
        b_owners[(2u * slot_4)] = 0u;
        b_owners[((2u * slot_4) + 1u)] = 0u;
        uint _e47 = atomicAdd(b_counts[1], 1u);
        uint at_4 = ((_e47 + 1u) - 1u);
        if ((at_4 < places)) {
            b_free[at_4] = slot_4;
            return;
        } else {
            uint _e58 = atomicAdd(b_errors[0], 1u);
            return;
        }
    } else {
        uint _e62 = atomicAdd(b_counts[5], 1u);
        uint at_5 = ((_e62 + 1u) - 1u);
        if ((at_5 < places)) {
            b_next[at_5] = slot_4;
            return;
        } else {
            uint _e73 = atomicAdd(b_errors[0], 1u);
            return;
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_killed[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    S2_Params params_8 = b_params;
    if ((id_5.x >= params_8.info.z)) {
        return;
    }
    uint slot_4 = b_killed[id_5.x];
    if ((slot_4 < params_8.info.y)) {
        b_sparks[slot_4].place.w = -1.0;
        return;
    } else {
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_owners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    bool local = false;
    bool local_1 = false;
    S2_Params params_8 = b_params;
    uint places = params_8.info.y;
    uint _e8 = b_counts[0];
    if ((id_6.x >= min(_e8, places))) {
        return;
    }
    uint slot_4 = b_living[id_6.x];
    if ((slot_4 >= places)) {
        return;
    }
    float _e20 = b_sparks[slot_4].place.w;
    if (!((_e20 < 0.0))) {
        uint _e30 = b_owners[(2u * slot_4)];
        local = (_e30 != params_8.info.z);
    } else {
        local = true;
    }
    bool _e35 = local;
    if (!(_e35)) {
        uint _e45 = b_owners[((2u * slot_4) + 1u)];
        local_1 = (_e45 != params_8.info.w);
    } else {
        local_1 = true;
    }
    bool _e50 = local_1;
    if (_e50) {
        return;
    }
    b_sparks[slot_4].place.w = -2.0;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_free[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    S2_Params params_8 = b_params;
    uint places = params_8.info.y;
    uint old = params_8.info.z;
    if ((old >= places)) {
        return;
    }
    uint _e10 = b_counts[1];
    uint had = min(_e10, old);
    if ((params_8.info.x == 0u)) {
        if ((id_7.x < (places - old))) {
            b_free[(had + id_7.x)] = ((places - 1u) - id_7.x);
            return;
        } else {
            return;
        }
    } else {
        if ((id_7.x == 0u)) {
            atomicExchange(b_counts[1], ((had + places) - old));
            return;
        } else {
            return;
        }
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
struct draw_indexed_args {
    uint index_count;
    uint instance_count;
    uint first_index;
    int base_vertex;
    uint first_instance;
};
layout(std430, binding = 0) buffer Block0 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { draw_indexed_args b_commands[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    uint n = 0u;
    S2_Params params_8 = b_params;
    if ((id_8.x != 0u)) {
        return;
    }
    if ((params_8.info.x == 0u)) {
        atomicExchange(b_counts[0], 0u);
        return;
    }
    uint _e15 = b_counts[0];
    n = min(_e15, params_8.info.y);
    if ((params_8.info.x == 2u)) {
        uint _e26 = b_counts[6];
        uint _e27 = n;
        n = min(_e26, _e27);
    }
    if ((params_8.step_.w > 0.5)) {
        uint _e36 = n;
        b_commands[0] = draw_indexed_args(6u, _e36, 0u, 0, 0u);
        return;
    } else {
        uint _e44 = n;
        b_commands[0] = draw_indexed_args((6u * _e44), 1u, 0u, 0, 0u);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct S2_Params {
    vec4 step_;
    vec4 right;
    vec4 up;
    uvec4 info;
    mat4x4 view;
    vec4 cull;
    vec4 near;
    vec4 ball;
    vec4 answer;
    mat4x4 depth_view;
    mat4x4 depth_back;
    vec4 depth;
    vec4 eye;
    uvec4 flags;
};
struct S1_Eight {
    vec4 a;
    vec4 b;
};
struct S1_Spark {
    vec4 place;
    vec4 velocity;
    vec4 tint;
    vec4 size;
};
layout(std430, binding = 0) readonly buffer Block0 { S1_Spark b_sparks[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) readonly buffer Block2 { S1_Eight b_own[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_sources[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) readonly buffer Block4 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) readonly buffer Block5 { uint b_owners[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 6) buffer Block6 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 7) buffer Block7 { uint b_vertices[]; };

)"),
NEMI_COMPUTE_GLSL(R"(bool finite(float v_7) {
    return ((floatBitsToUint(v_7) & 2147483647u) <= 2139095039u);
}

)"),
NEMI_COMPUTE_GLSL(R"(bool all_finite(vec4 v_8) {
    bool local_7 = false;
    bool local_8 = false;
    bool local_9 = false;
    bool _e2 = finite(v_8.x);
    if (_e2) {
        bool _e6 = finite(v_8.y);
        local_7 = _e6;
    } else {
        local_7 = false;
    }
    bool _e8 = local_7;
    if (_e8) {
        bool _e12 = finite(v_8.z);
        local_8 = _e12;
    } else {
        local_8 = false;
    }
    bool _e14 = local_8;
    if (_e14) {
        bool _e18 = finite(v_8.w);
        local_9 = _e18;
    } else {
        local_9 = false;
    }
    bool _e20 = local_9;
    return _e20;
}

)"),
NEMI_COMPUTE_GLSL(R"(float largest(vec4 v_9) {
    return max(max(abs(v_9.x), abs(v_9.y)), max(abs(v_9.z), abs(v_9.w)));
}

)"),
NEMI_COMPUTE_GLSL(R"(int out_of_view(vec3 center_1, vec3 right, vec3 up, float half_1, uint slot_3, S2_Params params_7) {
    bool local_10 = false;
    bool local_11 = false;
    vec3 high_1 = vec3(0.0);
    vec3 low_1 = vec3(0.0);
    vec3 x_1 = vec3(0.0);
    bool local_12 = false;
    bool local_13 = false;
    uint x_2 = 0u;
    vec4 c_4 = (params_7.view * vec4(center_1, 1.0));
    vec4 r = (params_7.view * vec4(right, 0.0));
    vec4 v_14 = (params_7.view * vec4(up, 0.0));
    bool _e18 = all_finite(c_4);
    if (!(!(_e18))) {
        bool _e23 = all_finite(r);
        local_10 = !(_e23);
    } else {
        local_10 = true;
    }
    bool _e26 = local_10;
    if (!(_e26)) {
        bool _e30 = all_finite(v_14);
        local_11 = !(_e30);
    } else {
        local_11 = true;
    }
    bool _e33 = local_11;
    if (_e33) {
        return 0;
    }
    high_1 = (((vec3(c_4.w) - c_4.xyz) + abs((vec3(r.w) - r.xyz))) + abs((vec3(v_14.w) - v_14.xyz)));
    low_1 = (((vec3(c_4.w) + c_4.xyz) + abs((vec3(r.w) + r.xyz))) + abs((vec3(v_14.w) + v_14.xyz)));
    bool volume = (params_7.cull.x > 1.5);
    if (volume) {
        vec3 w = vec3(params_7.view[0].w, params_7.view[1].w, params_7.view[2].w);
        float radius_1 = (half_1 * params_7.near.w);
        x_1 = vec3(params_7.view[0].x, params_7.view[1].x, params_7.view[2].x);
        vec3 y = vec3(params_7.view[0].y, params_7.view[1].y, params_7.view[2].y);
        vec3 z = vec3(params_7.view[0].z, params_7.view[1].z, params_7.view[2].z);
        vec3 _e121 = x_1;
        high_1 = ((vec3(c_4.w) - c_4.xyz) + (radius_1 * vec3(length((w - _e121)), length((w - y)), length((w - z)))));
        vec3 _e135 = x_1;
        low_1 = ((vec3(c_4.w) + c_4.xyz) + (radius_1 * vec3(length((w + _e135)), length((w + y)), length((w + z)))));
    }
    float _e145 = largest(c_4);
    float _e148 = largest(r);
    float _e150 = largest(v_14);
    float room = (1e-5 * (((1.0 + _e145) + _e148) + _e150));
    float _e155 = high_1.x;
    float _e157 = high_1.y;
    float _e160 = high_1.z;
    float _e163 = low_1.x;
    float _e165 = low_1.y;
    float _e168 = low_1.z;
    float least = min(min(min(_e155, _e157), _e160), min(min(_e163, _e165), _e168));
    vec3 _e171 = high_1;
    bool _e173 = all_finite(vec4(_e171, room));
    if (_e173) {
        vec3 _e176 = low_1;
        bool _e179 = all_finite(vec4(_e176, 0.0));
        local_12 = _e179;
    } else {
        local_12 = false;
    }
    bool _e181 = local_12;
    if ((_e181 && (least < -(room)))) {
        return 1;
    }
    if (((volume || (params_7.cull.w <= params_7.near.w)) || (c_4.w <= 0.0))) {
        return 0;
    }
    float nearest = ((c_4.w - abs(r.w)) - abs(v_14.w));
    if ((nearest <= max(1e-6, (c_4.w * 1e-5)))) {
        return 0;
    }
    vec2 ndc = (c_4.xy / vec2(c_4.w));
    vec2 size_2 = (((abs((r.xy - (ndc * r.w))) + abs((v_14.xy - (ndc * v_14.w)))) * params_7.cull.yz) / vec2(nearest));
    float pixels = max(size_2.x, size_2.y);
    float distance_ = length((center_1 - params_7.near.xyz));
    bool _e238 = finite(pixels);
    if (!(!(_e238))) {
        bool _e243 = finite(distance_);
        local_13 = !(_e243);
    } else {
        local_13 = true;
    }
    bool _e246 = local_13;
    if (_e246) {
        return 0;
    }
    float keep = (1.0 - ((0.75 * smoothstep(params_7.near.w, params_7.cull.w, distance_)) * (1.0 - smoothstep(2.0, 8.0, pixels))));
    x_2 = (slot_3 ^ 2654435769u);
    uint _e266 = x_2;
    uint _e267 = x_2;
    x_2 = ((_e266 ^ (_e267 >> 16u)) * 2146121005u);
    uint _e273 = x_2;
    uint _e274 = x_2;
    x_2 = ((_e273 ^ (_e274 >> 15u)) * 2221713035u);
    uint _e280 = x_2;
    uint _e281 = x_2;
    if (((float(((_e280 ^ (_e281 >> 16u)) >> 8u)) * 5.9604645e-8) >= keep)) {
        return 2;
    }
    return 0;
}

)"),
NEMI_COMPUTE_GLSL(R"(float lane(uint kind_1, S1_Spark spark_14, S1_Eight given_6, S1_Eight own_1) {
    int k_3 = int(kind_1);
    if ((k_3 == 0)) {
        return spark_14.place.w;
    }
    if ((k_3 == 1)) {
        return spark_14.velocity.w;
    }
    if ((k_3 == 2)) {
        float _e17 = chance(spark_14.size, 71u);
        return _e17;
    }
    if (((k_3 >= 4) && (k_3 < 8))) {
        return own_1.a[(k_3 - 4)];
    }
    if (((k_3 >= 8) && (k_3 < 12))) {
        return own_1.b[(k_3 - 8)];
    }
    if (((k_3 >= 12) && (k_3 < 16))) {
        return given_6.a[(k_3 - 12)];
    }
    if (((k_3 >= 16) && (k_3 < 20))) {
        return given_6.b[(k_3 - 16)];
    }
    return 0.0;
}

)"),
NEMI_COMPUTE_GLSL(R"(void put_buf0_(uint at_2, vec4 v_10) {
    b_vertices[at_2] = floatBitsToUint(v_10.x);
    b_vertices[(at_2 + 1u)] = floatBitsToUint(v_10.y);
    b_vertices[(at_2 + 2u)] = floatBitsToUint(v_10.z);
    b_vertices[(at_2 + 3u)] = floatBitsToUint(v_10.w);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    uint slot_2 = 0u;
    bool local_2 = false;
    float half_ = 0.0;
    uint n_1 = 0u;
    vec4 color = vec4(0.0);
    vec4 source = vec4(0.0);
    vec3 center = vec3(0.0);
    int corner = 0;
    S2_Params params_8 = b_params;
    uint places = params_8.info.y;
    uint mode = params_8.info.x;
    slot_2 = id_9.x;
    if (((mode == 0u) && (id_9.x >= params_8.info.w))) {
        return;
    }
    if ((mode == 2u)) {
        uint _e23 = b_counts[0];
        local_2 = (id_9.x >= min(_e23, places));
    } else {
        local_2 = false;
    }
    bool _e27 = local_2;
    if (_e27) {
        return;
    }
    if ((id_9.x >= places)) {
        return;
    }
    if ((mode != 1u)) {
        uint _e35 = b_living[id_9.x];
        slot_2 = _e35;
    }
    uint _e36 = slot_2;
    if ((_e36 >= places)) {
        return;
    }
    uint _e39 = slot_2;
    S1_Spark spark_17 = b_sparks[_e39];
    bool lives = ((spark_17.place.w >= 0.0) && (spark_17.velocity.w > 0.0));
    float _e55 = part_of_life(spark_17.place.w, spark_17.velocity.w);
    if (lives) {
        half_ = (max(0.0, spark_17.size.x) * 0.5);
    }
    uint curves = params_8.flags.x;
    int key = (4 + (5 * int(((_e55 * 31.0) + 0.5))));
    if (((curves & 1u) != 0u)) {
        float _e79 = half_;
        uint _e82 = b_sources[key];
        half_ = (_e79 * uintBitsToFloat(_e82));
    }
    float _e87 = half_;
    vec3 right_1 = (params_8.right.xyz * _e87);
    float _e91 = half_;
    vec3 up_1 = (params_8.up.xyz * _e91);
    n_1 = id_9.x;
    if ((mode == 1u)) {
        if (!(lives)) {
            return;
        }
        uint _e101 = atomicAdd(b_counts[0], 1u);
        n_1 = ((_e101 + 1u) - 1u);
    }
    if (((mode == 2u) && (params_8.cull.x > 0.5))) {
        if (!(lives)) {
            return;
        }
        float _e116 = half_;
        uint _e117 = slot_2;
        int _e118 = out_of_view(spark_17.place.xyz, right_1, up_1, _e116, _e117, params_8);
        if ((_e118 == 2)) {
            uint _e124 = atomicAdd(b_counts[7], 1u);
        }
        if ((_e118 != 0)) {
            return;
        }
        uint _e130 = atomicAdd(b_counts[6], 1u);
        n_1 = ((_e130 + 1u) - 1u);
    }
    uint _e135 = n_1;
    if ((_e135 >= places)) {
        return;
    }
    color = spark_17.tint;
    if (((curves & 2u) != 0u)) {
        vec4 _e143 = color;
        uint _e148 = b_sources[(key + 1)];
        uint _e154 = b_sources[(key + 2)];
        uint _e160 = b_sources[(key + 3)];
        uint _e166 = b_sources[(key + 4)];
        color = (_e143 * vec4(uintBitsToFloat(_e148), uintBitsToFloat(_e154), uintBitsToFloat(_e160), uintBitsToFloat(_e166)));
    } else {
        float _e172 = color.w;
        color.w = (_e172 * clamp((1.0 - (spark_17.place.w / spark_17.velocity.w)), 0.0, 1.0));
    }
    if (!(lives)) {
        color.w = 0.0;
    }
    vec4 c_10_ = color;
    uvec4 v_11_ = uvec4(uvec4(((clamp(c_10_, vec4(0.0), vec4(1.0)) * 255.0) + vec4(0.5))));
    uint packed_ = (((v_11_.x | (v_11_.y << 8u)) | (v_11_.z << 16u)) | (v_11_.w << 24u));
    if ((params_8.flags.y != 0u)) {
        uint _e223 = slot_2;
        uint at_4 = (params_8.flags.z + (2u * _e223));
        uint _e228 = b_owners[at_4];
        uint _e234 = b_owners[at_4];
        uint _e242 = b_owners[(at_4 + 1u)];
        uint _e250 = b_owners[(at_4 + 1u)];
        source = vec4(float((_e228 & 65535u)), float((_e234 >> 16u)), float((_e242 & 65535u)), float((_e250 >> 16u)));
    }
    if (lives) {
        center = spark_17.place.xyz;
    }
    uint stride = params_8.flags.w;
    if ((params_8.step_.w > 0.5)) {
        uint _e266 = n_1;
        vec3 _e268 = center;
        float _e269 = half_;
        put_buf0_((_e266 * stride), vec4(_e268, _e269));
        uint _e272 = n_1;
        b_vertices[((_e272 * stride) + 4u)] = floatBitsToUint((lives ? _e55 : 0.0));
        uint _e281 = n_1;
        b_vertices[((_e281 * stride) + 5u)] = packed_;
        uint _e286 = n_1;
        vec4 _e290 = source;
        put_buf0_(((_e286 * stride) + 6u), _e290);
        return;
    }
    int start = max((int(params_8.answer.w) - 1), 0);
    uint _e299 = slot_2;
    S1_Eight mine = b_own[_e299];
    uint _e303 = slot_2;
    S1_Eight from_source = b_given[_e303];
    uint _e308 = b_sources[start];
    float _e309 = lane(_e308, spark_17, from_source, mine);
    uint _e314 = b_sources[(start + 1)];
    float _e315 = lane(_e314, spark_17, from_source, mine);
    uint _e320 = b_sources[(start + 2)];
    float _e321 = lane(_e320, spark_17, from_source, mine);
    uint _e326 = b_sources[(start + 3)];
    float _e327 = lane(_e326, spark_17, from_source, mine);
    vec4 material = vec4(_e309, _e315, _e321, _e327);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e393 = corner;
            corner = (_e393 + 1);
        }
        loop_init = false;
        int _e332 = corner;
        if ((_e332 < 4)) {
        } else {
            break;
        }
        {
            int _e334 = corner;
            int _e337 = corner;
            int _e344 = corner;
            vec2 side = vec2((((_e334 == 1) || (_e337 == 2)) ? 1.0 : 0.0), ((_e344 < 2) ? 1.0 : 0.0));
            uint _e352 = n_1;
            int _e354 = corner;
            uint at_5 = (((4u * _e352) + uint(_e354)) * stride);
            vec3 _e358 = center;
            vec3 place = ((_e358 + (right_1 * ((2.0 * side.x) - 1.0))) + (up_1 * (1.0 - (2.0 * side.y))));
            put_buf0_(at_5, vec4(place, side.x));
            b_vertices[(at_5 + 4u)] = floatBitsToUint(side.y);
            b_vertices[(at_5 + 5u)] = packed_;
            put_buf0_((at_5 + 6u), material);
            if ((stride > 10u)) {
                vec4 _e391 = source;
                put_buf0_((at_5 + 10u), _e391);
            }
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Pack {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_from[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_to[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) readonly buffer Block3 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Pack b_pack; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    uint k = 0u;
    Pack pack = b_pack;
    uint n_2 = b_counts[0];
    if ((((n_2 > pack.info.x) || (n_2 > pack.info.y)) || (id_10.x >= n_2))) {
        return;
    }
    uint slot_4 = b_living[id_10.x];
    if ((slot_4 >= pack.info.x)) {
        return;
    }
    uint k_end13_ = pack.info.z;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            uint _e46 = k;
            k = (_e46 + 1u);
        }
        loop_init = false;
        uint _e27 = k;
        if ((_e27 < k_end13_)) {
        } else {
            break;
        }
        {
            uint _e34 = k;
            uint _e41 = k;
            uint _e44 = b_from[((slot_4 * pack.info.z) + _e41)];
            b_to[((id_10.x * pack.info.z) + _e34)] = _e44;
        }
    }
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Pack {
    uvec4 info;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_counts[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { uint b_living[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_free[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_11 = gl_GlobalInvocationID;
    Pack pack = b_pack;
    uint n_2 = b_counts[0];
    uint places = pack.info.y;
    if ((((n_2 > pack.info.x) || (n_2 > places)) || (id_11.x >= places))) {
        return;
    }
    if ((id_11.x < n_2)) {
        b_living[id_11.x] = id_11.x;
    } else {
        b_free[(id_11.x - n_2)] = ((places - 1u) - (id_11.x - n_2));
    }
    if ((id_11.x == 0u)) {
        b_next[0] = n_2;
        b_next[1] = (places - n_2);
        b_next[2] = 0u;
        b_next[3] = 0u;
        b_next[4] = n_2;
        b_next[5] = n_2;
        uint _e53 = b_counts[6];
        b_next[6] = _e53;
        uint _e58 = b_counts[7];
        b_next[7] = _e58;
        return;
    } else {
        return;
    }
}

)")};

inline Kernel admit() {
    return {joined(kMetal, {0, 1, 2}),
            joined(kGlsl, {0, 1, 2, 3, 4}), 2, 1, 1, 0, 0};
}

inline Kernel givePlaces() {
    return {joined(kMetal, {0, 1, 3}),
            joined(kGlsl, {5, 1, 6, 7, 8, 9, 3, 10}), 5};
}

inline Kernel birth() {
    return {joined(kMetal, {0, 4, 5, 6, 7, 1, 8, 9, 10, 11, 12, 13, 14, 15, 16}),
            joined(kGlsl, {5, 11, 12, 13, 14, 15, 16, 17, 18, 3, 19, 20, 21, 22, 23, 24, 25, 26, 27}), 8};
}

inline Kernel stepSparks() {
    return {joined(kMetal, {0, 4, 5, 6, 7, 17, 1, 18, 8, 9, 10, 11, 12, 13, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31}),
            joined(kGlsl, {5, 28, 29, 30, 31, 32, 33, 34, 35, 3, 19, 20, 21, 22, 23, 24, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48}), 8};
}

inline Kernel gatherLiving() {
    return {joined(kMetal, {0, 7, 1, 32}),
            joined(kGlsl, {5, 49, 50, 51, 52, 53, 54, 55, 3, 56}), 7};
}

inline Kernel kill() {
    return {joined(kMetal, {0, 7, 1, 33}),
            joined(kGlsl, {5, 49, 57, 3, 58}), 2};
}

inline Kernel killSource() {
    return {joined(kMetal, {0, 7, 1, 34}),
            joined(kGlsl, {5, 49, 59, 60, 61, 3, 62}), 4};
}

inline Kernel grow() {
    return {joined(kMetal, {0, 1, 35}),
            joined(kGlsl, {5, 1, 63, 3, 64}), 2};
}

inline Kernel command() {
    return {joined(kMetal, {0, 36, 1, 37}),
            joined(kGlsl, {0, 65, 66, 3, 67}), 2, 1, 1, 0, 0};
}

inline Kernel draw() {
    return {joined(kMetal, {0, 1, 7, 5, 8, 38, 39, 40, 41, 42, 9, 43, 44, 45}),
            joined(kGlsl, {5, 68, 29, 69, 70, 71, 72, 73, 74, 3, 19, 20, 75, 76, 77, 78, 79, 80, 81}), 8};
}

inline Kernel packRows() {
    return {joined(kMetal, {0, 46, 47}),
            joined(kGlsl, {5, 82, 83, 51, 84, 85, 86}), 4};
}

inline Kernel packLists() {
    return {joined(kMetal, {0, 46, 48}),
            joined(kGlsl, {5, 87, 88, 89, 52, 85, 90}), 4};
}

} // namespace nemi::compute::emitter
