// Made by tools/fledge/shaders.py from neural.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::neural {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 step_;
    uint4 from;
    uint4 to;
    int4 n0;
    int4 n1;
    int4 n2;
    int4 n3;
    int4 n4;
    int4 n5;
    int4 n6;
    int4 n7;
    int4 n8;
    int4 n9;
    int4 more0;
    int4 more1;
    int4 more2;
    int4 more3;
    int4 more4;
    int4 more5;
    float4 f0;
    float4 f1;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int eighth(int4 low, int4 high, int d) {
    if (d < 4) {
        return low[d];
    }
    return high[d - 4];
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float remainder(float a, float b) {
    return a - b * trunc(a / b);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float power(float a, float b) {
    if (a >= 0.0f) {
        return powr(a, b);
    }
    if (floor(b) != b) {
        return as_type<float>(uint(2143289344));
    }
    float m = powr(-a, b);
    if (remainder(abs(b), 2.0f) == 1.0f) {
        return -m;
    }
    return m;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float yes(bool a) {
    return select(0.0f, 1.0f, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float of_two(int op, float a, float b, float p) {
    if (op == 1) {
        return a + b;
    }
    if (op == 2) {
        return a - b;
    }
    if (op == 3) {
        return a * b;
    }
    if (op == 4) {
        return a / b;
    }
    if (op == 5) {
        if (b == 0.0f) {
            return 0.0f;
        }
        return trunc(a / b);
    }
    if (op == 6) {
        return power(a, b);
    }
    if (op == 7) {
        return select(b, a, a > b);
    }
    if (op == 8) {
        return select(b, a, a < b);
    }
    if (op == 9) {
        return select(a, a * b, a < 0.0f);
    }
    if (op == 10) {
        return yes(a == b);
    }
    if (op == 11) {
        return yes(a < b);
    }
    if (op == 12) {
        return yes(a > b);
    }
    if (op == 13) {
        return yes(a <= b);
    }
    if (op == 14) {
        return yes(a >= b);
    }
    if (op == 15) {
        return yes((a != 0.0f) && (b != 0.0f));
    }
    if (op == 16) {
        return yes((a != 0.0f) || (b != 0.0f));
    }
    if (b == 0.0f) {
        return 0.0f;
    }
    float m = remainder(a, b);
    if (((p == 0.0f) && (m != 0.0f)) && ((m < 0.0f) != (b < 0.0f))) {
        return m + b;
    }
    return m;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float sigmoid(float x) {
    return 1.0f / (1.0f + exp(-x));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float error_function(float x) {
    float a = abs(x);
    float t = 1.0f / (1.0f + 0.3275911f * a);
    float y = 1.0f - ((((1.0614054f * t - 1.4531521f) * t + 1.4214138f) * t - 0.28449672f) * t + 0.2548296f) * t * exp((-a) * a);
    if (x < 0.0f) {
        return -y;
    }
    return y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float bent(int op, float a, float p, float q) {
    if (op == 20) {
        return select(0.0f, a, a > 0.0f);
    }
    if (op == 21) {
        return select(a, a * p, a < 0.0f);
    }
    if (op == 22) {
        return sigmoid(a);
    }
    if (op == 23) {
        return tanh(a);
    }
    if (op == 24) {
        return 0.5f * a * (1.0f + error_function(a * 0.70710677f));
    }
    if (op == 25) {
        return 0.5f * a * (1.0f + tanh(0.7978846f * (a + 0.044715f * a * a * a)));
    }
    if (op == 26) {
        return select(a, p * (exp(a) - 1.0f), a < 0.0f);
    }
    if (op == 27) {
        return select(q * a, q * (p * exp(a) - p), a <= 0.0f);
    }
    if (op == 28) {
        return max(0.0f, min(1.0f, p * a + q));
    }
    if (op == 29) {
        return a * max(0.0f, min(1.0f, a / 6.0f + 0.5f));
    }
    return max(p, min(q, a));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float soft_plus(float x) {
    if (x > 20.0f) {
        return x;
    }
    return log(1.0f + exp(x));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float even(float x) {
    float low = floor(x);
    float d = x - low;
    if ((d > 0.5f) || ((d == 0.5f) && (remainder(low, 2.0f) != 0.0f))) {
        return low + 1.0f;
    }
    return low;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float of_one(int op, float a) {
    if (op == 31) {
        return sqrt(a);
    }
    if (op == 32) {
        return exp(a);
    }
    if (op == 33) {
        return log(a);
    }
    if (op == 34) {
        return -a;
    }
    if (op == 35) {
        return abs(a);
    }
    if (op == 36) {
        return 1.0f / a;
    }
    if (op == 37) {
        return error_function(a);
    }
    if (op == 38) {
        return soft_plus(a);
    }
    if (op == 39) {
        return yes(a == 0.0f);
    }
    if (op == 40) {
        return floor(a);
    }
    if (op == 41) {
        return ceil(a);
    }
    if (op == 42) {
        return even(a);
    }
    if (op == 43) {
        return trunc(a);
    }
    if (op == 44) {
        return sin(a);
    }
    if (op == 45) {
        return cos(a);
    }
    if (op == 46) {
        return yes(a > 0.0f) - yes(a < 0.0f);
    }
    if (op == 47) {
        return a * tanh(soft_plus(a));
    }
    if (op == 48) {
        return a / (1.0f + abs(a));
    }
    if (op == 49) {
        return atan(a);
    }
    return a;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float apply(int op, float a, float b, float c, float p, float q) {
    if (op == 0) {
        return a;
    }
    if (op < 18) {
        return of_two(op, a, b, p);
    }
    if (op == 18) {
        return select(c, b, a != 0.0f);
    }
    if (op == 19) {
        return a * b + c;
    }
    if (op < 31) {
        return bent(op, a, p, q);
    }
    return of_one(op, a);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float load_buf0(const device float* kept, device float* work, uint slot, uint k) {
    if ((slot & 2147483648u) != 0u) {
        return kept[(slot & 2147483647u) + k];
    }
    return work[slot + k];
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint rest = e;
    uint a = uint(0);
    uint b = uint(0);
    uint c = uint(0);
    int d = params.n0.y - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        uint k = rest % n;
        rest = rest / n;
        a = a + (k * uint(eighth(params.n4, params.n5, d)));
        b = b + (k * uint(eighth(params.n6, params.n7, d)));
        c = c + (k * uint(eighth(params.n8, params.n9, d)));
        d -= 1;
    }
    float x = load_buf0(kept, work, params.from.x, a);
    float y = 0.0f;
    if (params.n0.z > 1) {
        y = load_buf0(kept, work, params.from.y, b);
    }
    float z = 0.0f;
    if (params.n0.z > 2) {
        z = load_buf0(kept, work, params.from.z, c);
    }
    work[params.to.w + e] = apply(params.n0.x, x, y, z, params.f0.x, params.f0.y);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint2 batch(Params params, uint index) {
    uint rest = index;
    uint2 at = uint2(uint(0));
    int d = params.n0.w - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        uint k = rest % n;
        rest = rest / n;
        at = at + uint2(k * uint(eighth(params.n4, params.n5, d)), k * uint(eighth(params.n6, params.n7, d)));
        d -= 1;
    }
    return at;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint rows = uint(params.n0.x);
    uint columns = uint(params.n0.y);
    uint inner = uint(params.n0.z);
    uint column = e % columns;
    uint row = (e / columns) % rows;
    uint2 at = batch(params, e / (columns * rows));
    uint2 a = uint2(at.x + (row * inner), uint(1));
    if (params.n1.x != 0) {
        a = uint2(at.x + row, rows);
    }
    uint2 b = uint2(at.y + column, columns);
    if (params.n1.y != 0) {
        b = uint2(at.y + (column * inner), uint(1));
    }
    float sum = 0.0f;
    for (int k = 0, k_end1 = int(inner); k < k_end1; k++) {
        sum += load_buf0(kept, work, params.from.x, a.x + (uint(k) * a.y)) * load_buf0(kept, work, params.from.y, b.x + (uint(k) * b.y));
    }
    sum = sum * params.f0.x;
    if (params.n1.z != 0) {
        sum += params.f0.y * load_buf0(kept, work, params.from.z, (row * uint(params.n7.z)) + (column * uint(params.n7.w)));
    }
    work[params.to.w + e] = apply(params.n1.w, sum, 0.0f, 0.0f, params.f0.z, params.f0.w);
}

)"),
NEMI_MSL_SOURCE(R"(struct Cell {
    int x;
    int y;
    int channel;
    int image;
    int group;
    int first;
    int count;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) Cell cell(Params params, uint e) {
    uint height = uint(params.n1.y);
    uint width = uint(params.n1.z);
    uint channels = uint(params.n1.x);
    int channel = int((e / (width * height)) % channels);
    int count = params.n0.y / params.n3.w;
    int group = channel / (params.n1.x / params.n3.w);
    return Cell{int(e % width), int((e / width) % height), channel, int(e / ((width * height) * channels)), group, group * count, count};
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    Cell to = cell(params, e);
    int height = params.n0.z;
    int width = params.n0.w;
    float sum = 0.0f;
    for (int c = 0, c_end1 = to.count; c < c_end1; c++) {
        int source = (to.image * params.n0.y + to.first + c) * height;
        int window = (to.channel * to.count + c) * params.n1.w;
        for (int j = 0, j_end2 = params.n1.w; j < j_end2; j++) {
            int y = to.y * params.n2.y - params.n2.w + j * params.n3.y;
            if ((y < 0) || (y >= height)) {
                continue;
            }
            for (int i = 0, i_end3 = params.n2.x; i < i_end3; i++) {
                int x = to.x * params.n2.z - params.n3.x + i * params.n3.z;
                if ((x < 0) || (x >= width)) {
                    continue;
                }
                sum += load_buf0(kept, work, params.from.x, uint((source + y) * width + x)) * load_buf0(kept, work, params.from.y, uint((window + j) * params.n2.x + i));
            }
        }
    }
    if (params.n4.x != 0) {
        sum += load_buf0(kept, work, params.from.z, uint(to.channel));
    }
    work[params.to.w + e] = apply(params.n4.y, sum, 0.0f, 0.0f, params.f0.z, params.f0.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    Cell to = cell(params, e);
    int height = params.n0.z;
    int width = params.n0.w;
    int each = params.n1.x / params.n3.w;
    float sum = 0.0f;
    for (int c = 0, c_end1 = to.count; c < c_end1; c++) {
        int channel = to.first + c;
        int source = (to.image * params.n0.y + channel) * height;
        int window = (channel * each + to.channel - to.group * each) * params.n1.w;
        for (int j = 0, j_end2 = params.n1.w; j < j_end2; j++) {
            int y = to.y + params.n2.w - j * params.n3.y;
            if (y < 0) {
                continue;
            }
            if (((y % params.n2.y) != 0) || (y / params.n2.y >= height)) {
                continue;
            }
            for (int i = 0, i_end3 = params.n2.x; i < i_end3; i++) {
                int x = to.x + params.n3.x - i * params.n3.z;
                if (x < 0) {
                    continue;
                }
                if (((x % params.n2.z) != 0) || (x / params.n2.z >= width)) {
                    continue;
                }
                sum += load_buf0(kept, work, params.from.x, uint((source + y / params.n2.y) * width + x / params.n2.z)) * load_buf0(kept, work, params.from.y, uint((window + j) * params.n2.x + i));
            }
        }
    }
    if (params.n4.x != 0) {
        sum += load_buf0(kept, work, params.from.z, uint(to.channel));
    }
    work[params.to.w + e] = apply(params.n4.y, sum, 0.0f, 0.0f, params.f0.z, params.f0.w);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int height = params.n0.z;
    int width = params.n0.w;
    uint out_height = uint(params.n1.y);
    uint out_width = uint(params.n1.z);
    int to_x = int(e % out_width);
    int to_y = int((e / out_width) % out_height);
    int source = int(e / (out_width * out_height)) * height;
    int mode = params.n3.w;
    float sum = 0.0f;
    if (mode == 0) {
        sum = -3.4028235e38f;
    }
    int count = 0;
    int with_edges = 0;
    for (int j = 0, j_end1 = params.n1.w; j < j_end1; j++) {
        int y = to_y * params.n2.y - params.n2.w + j * params.n3.y;
        for (int i = 0, i_end2 = params.n2.x; i < i_end2; i++) {
            int x = to_x * params.n2.z - params.n3.x + i * params.n3.z;
            if ((((y >= (-params.n2.w)) && (y < height + params.n4.x)) && (x >= (-params.n3.x))) && (x < width + params.n4.y)) {
                with_edges += 1;
            }
            if ((((y < 0) || (y >= height)) || (x < 0)) || (x >= width)) {
                continue;
            }
            float v = load_buf0(kept, work, params.from.x, uint((source + y) * width + x));
            if (mode == 0) {
                sum = max(sum, v);
            } else if (mode == 3) {
                sum += power(abs(v), params.f0.x);
            } else {
                sum += v;
            }
            count += 1;
        }
    }
    if (mode == 2) {
        count = with_edges;
    }
    if ((mode == 1) || (mode == 2)) {
        if (count > 0) {
            sum = sum / float(count);
        } else {
            sum = 0.0f;
        }
    } else if (mode == 3) {
        sum = power(sum, 1.0f / params.f0.x);
    }
    work[params.to.w + e] = sum;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int count = params.n0.y;
    uint inner = uint(params.n0.z);
    uint base = ((e / inner * uint(count)) * inner) + (e % inner);
    uint out = params.to.w + (e * 2u);
    if (params.n0.x == 0) {
        float top = -3.4028235e38f;
        for (int j = 0, j_end1 = count; j < j_end1; j++) {
            top = max(top, load_buf0(kept, work, params.from.x, base + (uint(j) * inner)));
        }
        float sum = 0.0f;
        for (int j = 0, j_end2 = count; j < j_end2; j++) {
            sum += exp(load_buf0(kept, work, params.from.x, base + (uint(j) * inner)) - top);
        }
        work[out] = top;
        work[out + 1u] = sum;
        return;
    }
    float sum = 0.0f;
    for (int j = 0, j_end3 = count; j < j_end3; j++) {
        sum += load_buf0(kept, work, params.from.x, base + (uint(j) * inner));
    }
    float mean = sum / float(count);
    float squares = 0.0f;
    for (int j = 0, j_end4 = count; j < j_end4; j++) {
        float d = load_buf0(kept, work, params.from.x, base + (uint(j) * inner)) - mean;
        squares += d * d;
    }
    work[out] = mean;
    work[out + 1u] = 1.0f / sqrt(squares / float(count) + params.f0.x);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint count = uint(params.n0.y);
    uint inner = uint(params.n0.z);
    uint row = (e / (count * inner) * inner) + (e % inner);
    float x = load_buf0(kept, work, params.from.x, e) - load_buf0(kept, work, params.from.y, row * 2u);
    float by = load_buf0(kept, work, params.from.y, (row * 2u) + 1u);
    float y = 0.0f;
    if (params.n0.x == 0) {
        y = exp(x) / by;
    } else if (params.n0.x == 1) {
        y = x - log(by);
    } else {
        uint k = (e / inner) % count;
        if (params.n0.x != 2) {
            k = row % uint(params.n1.x);
        }
        y = x * by * load_buf0(kept, work, params.from.z, k);
        if (params.n0.w != 0) {
            y += load_buf0(kept, work, params.from.w, k);
        }
    }
    work[params.to.w + e] = y;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint place(Params params, uint index, bool away) {
    uint rest = index;
    uint step_ = uint(1);
    uint at = uint(0);
    int d = params.n0.y - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        if ((eighth(params.n4, params.n5, d) != 0) == away) {
            at = at + ((rest % n) * step_);
            rest = rest / n;
        }
        step_ = step_ * n;
        d -= 1;
    }
    return at;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int mode = params.n0.x;
    int total = params.n0.z;
    bool last = params.n0.w != 0;
    uint base = place(params, e, false);
    float sum = 0.0f;
    if ((mode == 2) || (mode == 9)) {
        sum = -3.4028235e38f;
    } else if ((mode == 3) || (mode == 10)) {
        sum = 3.4028235e38f;
    } else if (mode == 4) {
        sum = 1.0f;
    }
    float top = -3.4028235e38f;
    if (mode == 8) {
        for (int r = 0, r_end1 = total; r < r_end1; r++) {
            top = max(top, load_buf0(kept, work, params.from.x, base + place(params, uint(r), true)));
        }
    }
    int best = 0;
    for (int r = 0, r_end2 = total; r < r_end2; r++) {
        float v = load_buf0(kept, work, params.from.x, base + place(params, uint(r), true));
        if (mode <= 1) {
            sum += v;
        } else if (mode == 2) {
            sum = max(sum, v);
        } else if (mode == 3) {
            sum = min(sum, v);
        } else if (mode == 4) {
            sum = sum * v;
        } else if ((mode == 5) || (mode == 7)) {
            sum += v * v;
        } else if (mode == 6) {
            sum += abs(v);
        } else if (mode == 8) {
            sum += exp(v - top);
        } else if ((((mode == 9) && (v > sum)) || ((mode == 10) && (v < sum))) || (last && (v == sum))) {
            sum = v;
            best = r;
        }
    }
    if (mode == 1) {
        sum = sum / float(total);
    } else if (mode == 7) {
        sum = sqrt(sum);
    } else if (mode == 8) {
        sum = top + log(sum);
    } else if (mode >= 9) {
        sum = float(best);
    }
    work[params.to.w + e] = sum;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint rest = e;
    int from = params.n0.y;
    int to = params.n0.z;
    int d = params.n0.x - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        int k = int(rest % n);
        rest = rest / n;
        from += k * eighth(params.n4, params.n5, d);
        to += k * eighth(params.n6, params.n7, d);
        d -= 1;
    }
    work[params.to.w + uint(to)] = load_buf0(kept, work, params.from.x, uint(from));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int index(float value, int count) {
    int k = int(value);
    if (k < 0) {
        k += count;
    }
    return max(0, min(count - 1, k));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint inner = uint(params.n0.y);
    uint indices = uint(params.n0.z);
    int k = index(load_buf0(kept, work, params.from.y, (e / inner) % indices), params.n0.x);
    work[params.to.w + e] = load_buf0(kept, work, params.from.x, (((e / (inner * indices) * uint(params.n0.x)) + uint(k)) * inner) + (e % inner));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int around(int a, int count) {
    return ((a % count) + count) % count;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int mode = params.n0.y;
    uint rest = e;
    int from = 0;
    int step_ = 1;
    int d = params.n0.x - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        int count = eighth(params.n4, params.n5, d);
        int k = int(rest % n) - eighth(params.n6, params.n7, d);
        rest = rest / n;
        if ((k < 0) || (k >= count)) {
            if (mode == 0) {
                work[params.to.w + e] = params.f0.x;
                return;
            }
            if (mode == 1) {
                int period = max(1, 2 * (count - 1));
                k = around(k, period);
                if (k >= count) {
                    k = period - k;
                }
            } else if (mode == 2) {
                k = clamp(k, 0, count - 1);
            } else {
                k = around(k, count);
            }
        }
        from += k * step_;
        step_ = step_ * count;
        d -= 1;
    }
    work[params.to.w + e] = load_buf0(kept, work, params.from.x, uint(from));
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float source_place(int mode, int to, float scale, int count, int out_count) {
    if (mode == 1) {
        return float(to) / scale;
    }
    if (mode == 2) {
        if (out_count > 1) {
            return float(to) * float(count - 1) / float(out_count - 1);
        }
        return 0.0f;
    }
    if ((mode == 3) && (out_count <= 1)) {
        return 0.0f;
    }
    float at = (float(to) + 0.5f) / scale;
    if (mode == 4) {
        return at;
    }
    return at - 0.5f;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int nearest(int mode, float x, int count) {
    float k = ceil(x - 0.5f);
    if (mode == 1) {
        k = floor(x + 0.5f);
    } else if (mode == 2) {
        k = floor(x);
    } else if (mode == 3) {
        k = ceil(x);
    }
    return max(0, min(count - 1, int(k)));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int height = params.n1.x;
    int width = params.n1.y;
    int out_height = params.n1.z;
    int out_width = params.n1.w;
    int base = int(e / uint(out_width * out_height)) * height;
    float y = source_place(params.n0.y, int((e / uint(out_width)) % uint(out_height)), params.f0.x, height, out_height);
    float x = source_place(params.n0.y, int(e % uint(out_width)), params.f0.y, width, out_width);
    if (params.n0.x == 0) {
        work[params.to.w + e] = load_buf0(kept, work, params.from.x, uint((base + nearest(params.n0.z, y, height)) * width + nearest(params.n0.z, x, width)));
        return;
    }
    float yc = max(0.0f, min(float(height - 1), y));
    float xc = max(0.0f, min(float(width - 1), x));
    int x0 = int(floor(xc));
    int x1 = min(x0 + 1, width - 1);
    int above = (base + int(floor(yc))) * width;
    int below = (base + min(int(floor(yc)) + 1, height - 1)) * width;
    float fy = yc - floor(yc);
    float fx = xc - floor(xc);
    float a = load_buf0(kept, work, params.from.x, uint(above + x0));
    float b = load_buf0(kept, work, params.from.x, uint(above + x1));
    float c = load_buf0(kept, work, params.from.x, uint(below + x0));
    float d = load_buf0(kept, work, params.from.x, uint(below + x1));
    work[params.to.w + e] = (a * (1.0f - fx) + b * fx) * (1.0f - fy) + (c * (1.0f - fx) + d * fx) * fy;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float limited(float v, float limit) {
    if (limit > 0.0f) {
        return max(-limit, min(limit, v));
    }
    return v;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float by_row_buf1(const device float* kept, device float* work, float sum, uint at, uint slot, uint row, int count) {
    float s = sum;
    for (int k = 0, k_end1 = count; k < k_end1; k++) {
        s += load_buf0(kept, work, at, uint(k)) * load_buf0(kept, work, slot, (row * uint(count)) + uint(k));
    }
    return s;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint count = uint(params.n0.y);
    uint inputs = uint(params.n0.z);
    uint size_ = uint(params.n0.w);
    uint direction = uint(params.n1.x);
    uint b = e / size_;
    uint h = e % size_;
    uint source = params.from.x + (((uint(params.n0.x) * count) + b) * inputs);
    float gates[4];
    for (int i_2 = 0; i_2 < 4; i_2++) { gates[i_2] = float(0.0f); }
    for (int k = 0, k_end3 = 4; k < k_end3; k++) {
        uint row = (((direction * 4u) + uint(k)) * size_) + h;
        float sum = by_row_buf1(kept, work, 0.0f, source, params.from.y, row, int(inputs));
        sum = by_row_buf1(kept, work, sum, params.to.x + (b * size_), params.from.z, row, int(size_));
        if (params.n1.z != 0) {
            uint at = (((direction * 8u) + uint(k)) * size_) + h;
            sum += load_buf0(kept, work, params.from.w, at) + load_buf0(kept, work, params.from.w, at + (4u * size_));
        }
        gates[k] = limited(sum, params.f0.x);
    }
    float enter = sigmoid(gates[0]);
    float keep = 1.0f - enter;
    if (params.n1.w == 0) {
        keep = sigmoid(gates[2]);
    }
    float memory = keep * load_buf0(kept, work, params.to.y, (b * size_) + h) + enter * tanh(gates[3]);
    float out = sigmoid(gates[1]) * tanh(memory);
    work[(params.to.z + (b * size_)) + h] = out;
    work[(params.to.z + ((count + b) * size_)) + h] = memory;
    work[(params.to.w + (((((uint(params.n0.x) * uint(params.n1.y)) + direction) * count) + b) * size_)) + h] = out;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint count = uint(params.n0.y);
    uint inputs = uint(params.n0.z);
    uint size_ = uint(params.n0.w);
    uint direction = uint(params.n1.x);
    uint b = e / size_;
    uint h = e % size_;
    bool adds = params.n1.z != 0;
    uint source = params.from.x + (((uint(params.n0.x) * count) + b) * inputs);
    uint old = params.to.x + (b * size_);
    float gates[3];
    for (int i_2 = 0; i_2 < 3; i_2++) { gates[i_2] = float(0.0f); }
    for (int k = 0, k_end3 = 3; k < k_end3; k++) {
        uint row = (((direction * 3u) + uint(k)) * size_) + h;
        uint at = (((direction * 6u) + uint(k)) * size_) + h;
        float sum = by_row_buf1(kept, work, 0.0f, source, params.from.y, row, int(inputs));
        if (adds) {
            sum += load_buf0(kept, work, params.from.w, at);
        }
        if (k < 2) {
            sum = by_row_buf1(kept, work, sum, old, params.from.z, row, int(size_));
            if (adds) {
                sum += load_buf0(kept, work, params.from.w, at + (3u * size_));
            }
        }
        gates[k] = sum;
    }
    float reset = sigmoid(limited(gates[1], params.f0.x));
    if (params.n2.x == 0) {
        work[(params.to.y + (b * size_)) + h] = reset * load_buf0(kept, work, old, h);
        return;
    }
    bool after_matrix = params.n1.w != 0;
    uint by = params.to.y + (b * size_);
    if (after_matrix) {
        by = old;
    }
    float again = by_row_buf1(kept, work, 0.0f, by, params.from.z, (((direction * 3u) + 2u) * size_) + h, int(size_));
    if (adds) {
        again += load_buf0(kept, work, params.from.w, (((direction * 6u) + 5u) * size_) + h);
    }
    if (after_matrix) {
        again = again * reset;
    }
    float update = sigmoid(limited(gates[0], params.f0.x));
    float out = (1.0f - update) * tanh(limited(gates[2] + again, params.f0.x)) + update * load_buf0(kept, work, old, h);
    work[(params.to.z + (b * size_)) + h] = out;
    work[(params.to.w + (((((uint(params.n0.x) * uint(params.n1.y)) + direction) * count) + b) * size_)) + h] = out;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) float to_byte(int v, bool unsigned_) {
    if (unsigned_) {
        return float(clamp(v, 0, 255));
    }
    return float(clamp(v, -128, 127));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint c = uint(0);
    if (params.n0.y > 1) {
        c = (e / uint(params.n0.z)) % uint(params.n0.y);
    }
    float x = load_buf0(kept, work, params.from.x, e);
    float scale = load_buf0(kept, work, params.from.y, c);
    int zero = int(load_buf0(kept, work, params.from.z, c));
    if (params.n0.x == 0) {
        work[params.to.w + e] = to_byte(int(even(x * scale)) + zero, params.n0.w != 0);
    } else {
        work[params.to.w + e] = float(int(x) - zero) * scale;
    }
}

)"),
NEMI_MSL_SOURCE(R"(struct S2_Wide {
    uint low;
    uint high;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide product_u32(uint a, uint b) {
    uint a0 = a & 65535u;
    uint a1 = a >> 16;
    uint b0 = b & 65535u;
    uint b1 = b >> 16;
    uint p00 = a0 * b0;
    uint p01 = a0 * b1;
    uint p10 = a1 * b0;
    uint middle = ((p00 >> 16) + (p01 & 65535u)) + (p10 & 65535u);
    return S2_Wide{(p00 & 65535u) | (middle << 16), (((a1 * b1) + (p01 >> 16)) + (p10 >> 16)) + (middle >> 16)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide product(int a, int b) {
    S2_Wide p = product_u32(uint(a), uint(b));
    return S2_Wide{p.low, (p.high - select(uint(0), uint(b), a < 0)) - select(uint(0), uint(a), b < 0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide op_add(S2_Wide a, S2_Wide b) {
    uint low = a.low + b.low;
    return S2_Wide{low, (a.high + b.high) + select(uint(0), uint(1), low < a.low)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide down(S2_Wide a, uint k) {
    uint sign_ = uint(int(a.high) >> 31);
    if (k == 32u) {
        return S2_Wide{a.high, sign_};
    }
    return S2_Wide{(a.low >> k) | (a.high << (32u - k)), (a.high >> k) | (sign_ << (32u - k))};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) S2_Wide whole(uint low) {
    return S2_Wide{low, uint(0)};
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) int requantized(int a, float scale, float down_var) {
    int n = as_type<int>(down_var);
    S2_Wide p = product(a, as_type<int>(scale));
    if (n > 32) {
        return int(op_add(p, S2_Wide{uint(0), uint(1) << uint(n - 33)}).high) >> (n - 32);
    }
    return int(down(op_add(p, whole(uint(1) << uint(n - 1))), uint(n)).low);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint rows = uint(params.n0.x);
    uint columns = uint(params.n0.y);
    uint inner = uint(params.n0.z);
    uint column = e % columns;
    uint2 at = batch(params, e / (columns * rows));
    uint a = at.x + (((e / columns) % rows) * inner);
    uint b = at.y + column;
    uint own = uint(0);
    if (params.n1.w != 0) {
        own = column;
    }
    int zero_b = int(load_buf0(kept, work, params.from.z, own));
    int sum = 0;
    for (int k = 0, k_end1 = int(inner); k < k_end1; k++) {
        sum += (int(load_buf0(kept, work, params.from.x, a + uint(k))) - params.n1.x) * (int(load_buf0(kept, work, params.from.y, b + (uint(k) * columns))) - zero_b);
    }
    int y = requantized(sum, load_buf0(kept, work, params.from.w, own), load_buf0(kept, work, params.to.x, own)) + params.n1.y;
    work[params.to.w + e] = to_byte(y, params.n1.z != 0);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    Cell to = cell(params, e);
    int height = params.n0.z;
    int width = params.n0.w;
    uint own = uint(0);
    if (params.n5.x != 0) {
        own = uint(to.channel);
    }
    int zero = int(load_buf0(kept, work, params.to.y, own));
    int sum = 0;
    if (params.n4.x != 0) {
        sum = as_type<int>(load_buf0(kept, work, params.from.z, uint(to.channel)));
    }
    for (int c = 0, c_end1 = to.count; c < c_end1; c++) {
        int source = (to.image * params.n0.y + to.first + c) * height;
        int window = (to.channel * to.count + c) * params.n1.w;
        for (int j = 0, j_end2 = params.n1.w; j < j_end2; j++) {
            int y = to.y * params.n2.y - params.n2.w + j * params.n3.y;
            if ((y < 0) || (y >= height)) {
                continue;
            }
            for (int i = 0, i_end3 = params.n2.x; i < i_end3; i++) {
                int x = to.x * params.n2.z - params.n3.x + i * params.n3.z;
                if ((x < 0) || (x >= width)) {
                    continue;
                }
                int a = int(load_buf0(kept, work, params.from.x, uint((source + y) * width + x))) - params.n4.y;
                sum += a * (int(load_buf0(kept, work, params.from.y, uint((window + j) * params.n2.x + i))) - zero);
            }
        }
    }
    int y = requantized(sum, load_buf0(kept, work, params.from.w, own), load_buf0(kept, work, params.to.x, own)) + params.n4.z;
    work[params.to.w + e] = to_byte(y, params.n4.w != 0);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint rest = e;
    uint from = uint(0);
    int d = params.n0.x - 1;
    while (d >= 0) {
        uint n = uint(eighth(params.n2, params.n3, d));
        uint k = rest % n;
        rest = rest / n;
        if (d == params.n0.y) {
            k = uint(index(load_buf0(kept, work, params.from.y, e), params.n0.z));
        }
        from = from + (k * uint(eighth(params.n4, params.n5, d)));
        d -= 1;
    }
    work[params.to.w + e] = load_buf0(kept, work, params.from.x, from);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint row_place_buf1(const device float* kept, device float* work, Params params, uint row) {
    uint at = uint(0);
    for (int t = 0, t_end1 = params.n0.x; t < t_end1; t++) {
        int k = index(load_buf0(kept, work, params.from.y, (row * uint(params.n0.x)) + uint(t)), eighth(params.n2, params.n3, t));
        at = at + (uint(k) * uint(eighth(params.n4, params.n5, t)));
    }
    return at;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint inner = uint(params.n0.y);
    uint row = e / inner;
    work[params.to.w + e] = load_buf0(kept, work, params.from.x, ((row / uint(params.n0.z) * uint(params.n0.w)) + (e % inner)) + row_place_buf1(kept, work, params, row));
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint inner = uint(params.n0.y);
    int mode = params.n0.w;
    float v = load_buf0(kept, work, params.from.x, e);
    for (int r = 0, r_end2 = params.n0.z; r < r_end2; r++) {
        if (row_place_buf1(kept, work, params, uint(r)) != (e / inner)) {
            continue;
        }
        float u = load_buf0(kept, work, params.from.z, (uint(r) * inner) + (e % inner));
        if (mode == 0) {
            v = u;
        } else if (mode == 1) {
            v += u;
        } else if (mode == 2) {
            v = v * u;
        } else if (mode == 3) {
            v = max(v, u);
        } else {
            v = min(v, u);
        }
    }
    work[params.to.w + e] = v;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int count = params.n0.x;
    uint inner = uint(params.n0.y);
    int own = int((e / inner) % uint(count));
    uint base = ((e / (inner * uint(count)) * uint(count)) * inner) + (e % inner);
    float sum = 0.0f;
    if (params.n0.w == 0) {
        for (int j = 0, j_end1 = (own + 1 - params.n0.z); j < j_end1; j++) {
            sum += load_buf0(kept, work, params.from.x, base + (uint(j) * inner));
        }
    } else {
        int j = count - 1;
        while (j >= own + params.n0.z) {
            sum += load_buf0(kept, work, params.from.x, base + (uint(j) * inner));
            j -= 1;
        }
    }
    work[params.to.w + e] = sum;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device float* kept [[buffer(0)]], device float* work [[buffer(1)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    int count = params.n0.y;
    uint places = uint(max(1, params.n0.z));
    uint wanted = e % places;
    uint seen = uint(0);
    uint at = uint(max(count - 1, 0));
    for (int q = 0, q_end1 = count; q < q_end1; q++) {
        if (load_buf0(kept, work, params.from.x, uint(q)) == 0.0f) {
            continue;
        }
        if (seen == wanted) {
            at = uint(q);
            break;
        }
        seen = seen + 1u;
    }
    uint out = uint(0);
    int t = params.n0.x - 1;
    while (t >= 0) {
        uint n = uint(eighth(params.n2, params.n3, t));
        if (t == int(e / places)) {
            out = at % n;
        }
        at = at / n;
        t -= 1;
    }
    work[params.to.w + e] = float(out);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], device float* work [[buffer(0)]], constant Params& params [[buffer(8)]]) {
    uint e = id.x + params.step_.z;
    if (e >= params.step_.x) {
        return;
    }
    uint seed = uint(params.n0.y);
    float u1 = float((mixed(seed ^ mixed((e * 2u) + 1u)) >> 8) + 1u) * (1.0f / 16777216.0f);
    float u2 = float(mixed(seed ^ mixed((e * 2u) + 2u)) >> 8) * (1.0f / 16777216.0f);
    float v = params.f0.x + (params.f0.y - params.f0.x) * u2;
    if (params.n0.x == 0) {
        v = params.f0.x + params.f0.y * sqrt((-2.0f) * log(u1)) * cos(6.2831855f * u2);
    }
    work[params.to.w + e] = v;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 step_;
    uvec4 from;
    uvec4 to;
    ivec4 n0_;
    ivec4 n1_;
    ivec4 n2_;
    ivec4 n3_;
    ivec4 n4_;
    ivec4 n5_;
    ivec4 n6_;
    ivec4 n7_;
    ivec4 n8_;
    ivec4 n9_;
    ivec4 more0_;
    ivec4 more1_;
    ivec4 more2_;
    ivec4 more3_;
    ivec4 more4_;
    ivec4 more5_;
    vec4 f0_;
    vec4 f1_;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) buffer Block1 { float b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(int eighth(ivec4 low, ivec4 high, int d_4) {
    if ((d_4 < 4)) {
        return low[d_4];
    }
    return high[(d_4 - 4)];
}

)"),
NEMI_COMPUTE_GLSL(R"(float remainder(float a_2, float b_2) {
    return (a_2 - (b_2 * trunc((a_2 / b_2))));
}

)"),
NEMI_COMPUTE_GLSL(R"(float power(float a_3, float b_3) {
    if ((a_3 >= 0.0)) {
        return pow(a_3, b_3);
    }
    if ((floor(b_3) != b_3)) {
        return uintBitsToFloat(2143289344u);
    }
    float m = pow(-(a_3), b_3);
    float _e13 = remainder(abs(b_3), 2.0);
    if ((_e13 == 1.0)) {
        return -(m);
    }
    return m;
}

)"),
NEMI_COMPUTE_GLSL(R"(float yes(bool a_4) {
    return (a_4 ? 1.0 : 0.0);
}

)"),
NEMI_COMPUTE_GLSL(R"(float of_two(int op, float a_5, float b_4, float p) {
    if ((op == 1)) {
        return (a_5 + b_4);
    }
    if ((op == 2)) {
        return (a_5 - b_4);
    }
    if ((op == 3)) {
        return (a_5 * b_4);
    }
    if ((op == 4)) {
        return (a_5 / b_4);
    }
    if ((op == 5)) {
        if ((b_4 == 0.0)) {
            return 0.0;
        }
        return trunc((a_5 / b_4));
    }
    if ((op == 6)) {
        float _e25 = power(a_5, b_4);
        return _e25;
    }
    if ((op == 7)) {
        return ((a_5 > b_4) ? a_5 : b_4);
    }
    if ((op == 8)) {
        return ((a_5 < b_4) ? a_5 : b_4);
    }
    if ((op == 9)) {
        return ((a_5 < 0.0) ? (a_5 * b_4) : a_5);
    }
    if ((op == 10)) {
        float _e43 = yes((a_5 == b_4));
        return _e43;
    }
    if ((op == 11)) {
        float _e47 = yes((a_5 < b_4));
        return _e47;
    }
    if ((op == 12)) {
        float _e51 = yes((a_5 > b_4));
        return _e51;
    }
    if ((op == 13)) {
        float _e55 = yes((a_5 <= b_4));
        return _e55;
    }
    if ((op == 14)) {
        float _e59 = yes((a_5 >= b_4));
        return _e59;
    }
    if ((op == 15)) {
        float _e67 = yes(((a_5 != 0.0) && (b_4 != 0.0)));
        return _e67;
    }
    if ((op == 16)) {
        float _e75 = yes(((a_5 != 0.0) || (b_4 != 0.0)));
        return _e75;
    }
    if ((b_4 == 0.0)) {
        return 0.0;
    }
    float _e79 = remainder(a_5, b_4);
    if ((((p == 0.0) && (_e79 != 0.0)) && ((_e79 < 0.0) != (b_4 < 0.0)))) {
        return (_e79 + b_4);
    }
    return _e79;
}

)"),
NEMI_COMPUTE_GLSL(R"(float sigmoid(float x) {
    return (1.0 / (1.0 + exp(-(x))));
}

)"),
NEMI_COMPUTE_GLSL(R"(float error_function(float x_1) {
    float a_14 = abs(x_1);
    float t_3 = (1.0 / (1.0 + (0.3275911 * a_14)));
    float y_2 = (1.0 - ((((((((((1.0614054 * t_3) - 1.4531521) * t_3) + 1.4214138) * t_3) - 0.28449672) * t_3) + 0.2548296) * t_3) * exp((-(a_14) * a_14))));
    if ((x_1 < 0.0)) {
        return -(y_2);
    }
    return y_2;
}

)"),
NEMI_COMPUTE_GLSL(R"(float bent(int op_1, float a_6, float p_1, float q_1) {
    if ((op_1 == 20)) {
        return ((a_6 > 0.0) ? a_6 : 0.0);
    }
    if ((op_1 == 21)) {
        return ((a_6 < 0.0) ? (a_6 * p_1) : a_6);
    }
    if ((op_1 == 22)) {
        float _e18 = sigmoid(a_6);
        return _e18;
    }
    if ((op_1 == 23)) {
        return tanh(a_6);
    }
    if ((op_1 == 24)) {
        float _e28 = error_function((a_6 * 0.70710677));
        return ((0.5 * a_6) * (1.0 + _e28));
    }
    if ((op_1 == 25)) {
        return ((0.5 * a_6) * (1.0 + tanh((0.7978846 * (a_6 + (((0.044715 * a_6) * a_6) * a_6))))));
    }
    if ((op_1 == 26)) {
        return ((a_6 < 0.0) ? (p_1 * (exp(a_6) - 1.0)) : a_6);
    }
    if ((op_1 == 27)) {
        return ((a_6 <= 0.0) ? (q_1 * ((p_1 * exp(a_6)) - p_1)) : (q_1 * a_6));
    }
    if ((op_1 == 28)) {
        return max(0.0, min(1.0, ((p_1 * a_6) + q_1)));
    }
    if ((op_1 == 29)) {
        return (a_6 * max(0.0, min(1.0, ((a_6 / 6.0) + 0.5))));
    }
    return max(p_1, min(q_1, a_6));
}

)"),
NEMI_COMPUTE_GLSL(R"(float soft_plus(float x_2) {
    if ((x_2 > 20.0)) {
        return x_2;
    }
    return log((1.0 + exp(x_2)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float even(float x_3) {
    bool local = false;
    bool local_1 = false;
    float low_1 = floor(x_3);
    float d_7 = (x_3 - low_1);
    if (!((d_7 > 0.5))) {
        if ((d_7 == 0.5)) {
            float _e13 = remainder(low_1, 2.0);
            local_1 = (_e13 != 0.0);
        } else {
            local_1 = false;
        }
        bool _e17 = local_1;
        local = _e17;
    } else {
        local = true;
    }
    bool _e19 = local;
    if (_e19) {
        return (low_1 + 1.0);
    }
    return low_1;
}

)"),
NEMI_COMPUTE_GLSL(R"(float of_one(int op_2, float a_7) {
    if ((op_2 == 31)) {
        return sqrt(a_7);
    }
    if ((op_2 == 32)) {
        return exp(a_7);
    }
    if ((op_2 == 33)) {
        return log(a_7);
    }
    if ((op_2 == 34)) {
        return -(a_7);
    }
    if ((op_2 == 35)) {
        return abs(a_7);
    }
    if ((op_2 == 36)) {
        return (1.0 / a_7);
    }
    if ((op_2 == 37)) {
        float _e23 = error_function(a_7);
        return _e23;
    }
    if ((op_2 == 38)) {
        float _e26 = soft_plus(a_7);
        return _e26;
    }
    if ((op_2 == 39)) {
        float _e31 = yes((a_7 == 0.0));
        return _e31;
    }
    if ((op_2 == 40)) {
        return floor(a_7);
    }
    if ((op_2 == 41)) {
        return ceil(a_7);
    }
    if ((op_2 == 42)) {
        float _e40 = even(a_7);
        return _e40;
    }
    if ((op_2 == 43)) {
        return trunc(a_7);
    }
    if ((op_2 == 44)) {
        return sin(a_7);
    }
    if ((op_2 == 45)) {
        return cos(a_7);
    }
    if ((op_2 == 46)) {
        float _e54 = yes((a_7 > 0.0));
        float _e57 = yes((a_7 < 0.0));
        return (_e54 - _e57);
    }
    if ((op_2 == 47)) {
        float _e61 = soft_plus(a_7);
        return (a_7 * tanh(_e61));
    }
    if ((op_2 == 48)) {
        return (a_7 / (1.0 + abs(a_7)));
    }
    if ((op_2 == 49)) {
        return atan(a_7);
    }
    return a_7;
}

)"),
NEMI_COMPUTE_GLSL(R"(float apply(int op_3, float a_8, float b_5, float c_5, float p_2, float q_2) {
    if ((op_3 == 0)) {
        return a_8;
    }
    if ((op_3 < 18)) {
        float _e10 = of_two(op_3, a_8, b_5, p_2);
        return _e10;
    }
    if ((op_3 == 18)) {
        return ((a_8 != 0.0) ? b_5 : c_5);
    }
    if ((op_3 == 19)) {
        return ((a_8 * b_5) + c_5);
    }
    if ((op_3 < 31)) {
        float _e22 = bent(op_3, a_8, p_2, q_2);
        return _e22;
    }
    float _e23 = of_one(op_3, a_8);
    return _e23;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_(uint slot, uint k_7) {
    if (((slot & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot & 2147483647u) + k_7)];
        return _e11;
    }
    float _e15 = b_work[(slot + k_7)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint rest = 0u;
    uint a = 0u;
    uint b = 0u;
    uint c = 0u;
    int d = 0;
    float y = 0.0;
    float z = 0.0;
    Params params_5 = b_params;
    uint e_1 = (id.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    rest = e_1;
    d = (params_5.n0_.y - 1);
    while(true) {
        int _e22 = d;
        if ((_e22 >= 0)) {
        } else {
            break;
        }
        {
            int _e27 = d;
            int _e28 = eighth(params_5.n2_, params_5.n3_, _e27);
            uint n_3 = uint(_e28);
            uint _e30 = rest;
            uint k_35 = (_e30 - n_3 * (_e30 / n_3));
            uint _e32 = rest;
            rest = (_e32 / n_3);
            uint _e34 = a;
            int _e37 = d;
            int _e38 = eighth(params_5.n4_, params_5.n5_, _e37);
            a = (_e34 + (k_35 * uint(_e38)));
            uint _e42 = b;
            int _e45 = d;
            int _e46 = eighth(params_5.n6_, params_5.n7_, _e45);
            b = (_e42 + (k_35 * uint(_e46)));
            uint _e50 = c;
            int _e53 = d;
            int _e54 = eighth(params_5.n8_, params_5.n9_, _e53);
            c = (_e50 + (k_35 * uint(_e54)));
            int _e58 = d;
            d = (_e58 - 1);
        }
    }
    uint _e63 = a;
    float _e64 = load_buf0_(params_5.from.x, _e63);
    if ((params_5.n0_.z > 1)) {
        uint _e73 = b;
        float _e74 = load_buf0_(params_5.from.y, _e73);
        y = _e74;
    }
    if ((params_5.n0_.z > 2)) {
        uint _e83 = c;
        float _e84 = load_buf0_(params_5.from.z, _e83);
        z = _e84;
    }
    float _e92 = y;
    float _e93 = z;
    float _e98 = apply(params_5.n0_.x, _e64, _e92, _e93, params_5.f0_.x, params_5.f0_.y);
    b_work[(params_5.to.w + e_1)] = _e98;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec2 batch(Params params, uint index_var) {
    uint rest_4 = 0u;
    uvec2 at_1 = uvec2(0u);
    int d_5 = 0;
    rest_4 = index_var;
    d_5 = (params.n0_.w - 1);
    while(true) {
        int _e11 = d_5;
        if ((_e11 >= 0)) {
        } else {
            break;
        }
        {
            int _e16 = d_5;
            int _e17 = eighth(params.n2_, params.n3_, _e16);
            uint n = uint(_e17);
            uint _e19 = rest_4;
            uint k_34 = (_e19 - n * (_e19 / n));
            uint _e21 = rest_4;
            rest_4 = (_e21 / n);
            uvec2 _e23 = at_1;
            int _e26 = d_5;
            int _e27 = eighth(params.n4_, params.n5_, _e26);
            int _e32 = d_5;
            int _e33 = eighth(params.n6_, params.n7_, _e32);
            at_1 = (_e23 + uvec2((k_34 * uint(_e27)), (k_34 * uint(_e33))));
            int _e38 = d_5;
            d_5 = (_e38 - 1);
        }
    }
    uvec2 _e41 = at_1;
    return _e41;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res(uint slot_1, uint k_8) {
    if (((slot_1 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_1 & 2147483647u) + k_8)];
        return _e11;
    }
    float _e15 = b_work[(slot_1 + k_8)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uvec2 a_1 = uvec2(0u);
    uvec2 b_1 = uvec2(0u);
    float sum = 0.0;
    int k = 0;
    Params params_5 = b_params;
    uint e_1 = (id_1.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint rows = uint(params_5.n0_.x);
    uint columns = uint(params_5.n0_.y);
    uint inner = uint(params_5.n0_.z);
    uint column = (e_1 - columns * (e_1 / columns));
    uint _e20 = (e_1 / columns);
    uint row_4 = (_e20 - rows * (_e20 / rows));
    uvec2 _e24 = batch(params_5, (e_1 / (columns * rows)));
    a_1 = uvec2((_e24.x + (row_4 * inner)), 1u);
    if ((params_5.n1_.x != 0)) {
        a_1 = uvec2((_e24.x + row_4), rows);
    }
    b_1 = uvec2((_e24.y + column), columns);
    if ((params_5.n1_.y != 0)) {
        b_1 = uvec2((_e24.y + (column * inner)), 1u);
    }
    int k_end1_ = int(inner);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e84 = k;
            k = (_e84 + 1);
        }
        loop_init = false;
        int _e56 = k;
        if ((_e56 < k_end1_)) {
        } else {
            break;
        }
        {
            float _e58 = sum;
            uint _e62 = a_1.x;
            int _e63 = k;
            uint _e66 = a_1.y;
            float _e69 = load_buf0_res(params_5.from.x, (_e62 + (uint(_e63) * _e66)));
            uint _e73 = b_1.x;
            int _e74 = k;
            uint _e77 = b_1.y;
            float _e80 = load_buf0_res(params_5.from.y, (_e73 + (uint(_e74) * _e77)));
            sum = (_e58 + (_e69 * _e80));
        }
    }
    float _e86 = sum;
    sum = (_e86 * params_5.f0_.x);
    if ((params_5.n1_.z != 0)) {
        float _e94 = sum;
        float _e108 = load_buf0_res(params_5.from.z, ((row_4 * uint(params_5.n7_.z)) + (column * uint(params_5.n7_.w))));
        sum = (_e94 + (params_5.f0_.y * _e108));
    }
    float _e118 = sum;
    float _e125 = apply(params_5.n1_.w, _e118, 0.0, 0.0, params_5.f0_.z, params_5.f0_.w);
    b_work[(params_5.to.w + e_1)] = _e125;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 step_;
    uvec4 from;
    uvec4 to;
    ivec4 n0_;
    ivec4 n1_;
    ivec4 n2_;
    ivec4 n3_;
    ivec4 n4_;
    ivec4 n5_;
    ivec4 n6_;
    ivec4 n7_;
    ivec4 n8_;
    ivec4 n9_;
    ivec4 more0_;
    ivec4 more1_;
    ivec4 more2_;
    ivec4 more3_;
    ivec4 more4_;
    ivec4 more5_;
    vec4 f0_;
    vec4 f1_;
};
struct Cell {
    int x;
    int y;
    int channel;
    int image;
    int group;
    int first;
    int count;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(Cell cell(Params params_1, uint e) {
    uint height = uint(params_1.n1_.y);
    uint width = uint(params_1.n1_.z);
    uint channels = uint(params_1.n1_.x);
    uint _e12 = (e / (width * height));
    int channel = int((_e12 - channels * (_e12 / channels)));
    int count_7 = (params_1.n0_.y / params_1.n3_.w);
    int group = (channel / (params_1.n1_.x / params_1.n3_.w));
    uint _e28 = (e / width);
    return Cell(int((e - width * (e / width))), int((_e28 - height * (_e28 / height))), channel, int((e / ((width * height) * channels))), group, (group * count_7), count_7);
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res(uint slot_2, uint k_9) {
    if (((slot_2 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_2 & 2147483647u) + k_9)];
        return _e11;
    }
    float _e15 = b_work[(slot_2 + k_9)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_2 = gl_GlobalInvocationID;
    float sum_1 = 0.0;
    int c_1 = 0;
    int j = 0;
    int i = 0;
    Params params_5 = b_params;
    uint e_1 = (id_2.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    Cell _e10 = cell(params_5, e_1);
    int height_1 = params_5.n0_.z;
    int width_1 = params_5.n0_.w;
    int c_end2_ = _e10.count;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e111 = c_1;
            c_1 = (_e111 + 1);
        }
        loop_init = false;
        int _e20 = c_1;
        if ((_e20 < c_end2_)) {
        } else {
            break;
        }
        {
            int _e28 = c_1;
            int source = ((((_e10.image * params_5.n0_.y) + _e10.first) + _e28) * height_1);
            int _e34 = c_1;
            int window = (((_e10.channel * _e10.count) + _e34) * params_5.n1_.w);
            int j_end3_ = params_5.n1_.w;
            j = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e108 = j;
                    j = (_e108 + 1);
                }
                loop_init_1 = false;
                int _e43 = j;
                if ((_e43 < j_end3_)) {
                } else {
                    break;
                }
                {
                    int _e52 = j;
                    int y_3 = (((_e10.y * params_5.n2_.y) - params_5.n2_.w) + (_e52 * params_5.n3_.y));
                    if (((y_3 < 0) || (y_3 >= height_1))) {
                        continue;
                    }
                    int i_end4_ = params_5.n2_.x;
                    i = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e105 = i;
                            i = (_e105 + 1);
                        }
                        loop_init_2 = false;
                        int _e65 = i;
                        if ((_e65 < i_end4_)) {
                        } else {
                            break;
                        }
                        {
                            int _e74 = i;
                            int x_6 = (((_e10.x * params_5.n2_.z) - params_5.n3_.x) + (_e74 * params_5.n3_.z));
                            if (((x_6 < 0) || (x_6 >= width_1))) {
                                continue;
                            }
                            float _e83 = sum_1;
                            float _e90 = load_buf0_res_res(params_5.from.x, uint((((source + y_3) * width_1) + x_6)));
                            int _e93 = j;
                            int _e98 = i;
                            float _e101 = load_buf0_res_res(params_5.from.y, uint((((window + _e93) * params_5.n2_.x) + _e98)));
                            sum_1 = (_e83 + (_e90 * _e101));
                        }
                    }
                }
            }
        }
    }
    if ((params_5.n4_.x != 0)) {
        float _e117 = sum_1;
        float _e122 = load_buf0_res_res(params_5.from.z, uint(_e10.channel));
        sum_1 = (_e117 + _e122);
    }
    float _e131 = sum_1;
    float _e138 = apply(params_5.n4_.y, _e131, 0.0, 0.0, params_5.f0_.z, params_5.f0_.w);
    b_work[(params_5.to.w + e_1)] = _e138;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res(uint slot_3, uint k_10) {
    if (((slot_3 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_3 & 2147483647u) + k_10)];
        return _e11;
    }
    float _e15 = b_work[(slot_3 + k_10)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_3 = gl_GlobalInvocationID;
    float sum_2 = 0.0;
    int c_2 = 0;
    int j_1 = 0;
    int i_1 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_3.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    Cell _e10 = cell(params_5, e_1);
    int height_1 = params_5.n0_.z;
    int width_1 = params_5.n0_.w;
    int each = (params_5.n1_.x / params_5.n3_.w);
    int c_end5_ = _e10.count;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e133 = c_2;
            c_2 = (_e133 + 1);
        }
        loop_init = false;
        int _e25 = c_2;
        if ((_e25 < c_end5_)) {
        } else {
            break;
        }
        {
            int _e28 = c_2;
            int channel_1 = (_e10.first + _e28);
            int source = (((_e10.image * params_5.n0_.y) + channel_1) * height_1);
            int window = ((((channel_1 * each) + _e10.channel) - (_e10.group * each)) * params_5.n1_.w);
            int j_end6_ = params_5.n1_.w;
            j_1 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e130 = j_1;
                    j_1 = (_e130 + 1);
                }
                loop_init_1 = false;
                int _e49 = j_1;
                if ((_e49 < j_end6_)) {
                } else {
                    break;
                }
                {
                    int _e55 = j_1;
                    int y_3 = ((_e10.y + params_5.n2_.w) - (_e55 * params_5.n3_.y));
                    if ((y_3 < 0)) {
                        continue;
                    }
                    int _e63 = params_5.n2_.y;
                    if ((((y_3 - _e63 * (y_3 / _e63)) != 0) || ((y_3 / params_5.n2_.y) >= height_1))) {
                        continue;
                    }
                    int i_end7_ = params_5.n2_.x;
                    i_1 = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e127 = i_1;
                            i_1 = (_e127 + 1);
                        }
                        loop_init_2 = false;
                        int _e76 = i_1;
                        if ((_e76 < i_end7_)) {
                        } else {
                            break;
                        }
                        {
                            int _e82 = i_1;
                            int x_6 = ((_e10.x + params_5.n3_.x) - (_e82 * params_5.n3_.z));
                            if ((x_6 < 0)) {
                                continue;
                            }
                            int _e90 = params_5.n2_.z;
                            if ((((x_6 - _e90 * (x_6 / _e90)) != 0) || ((x_6 / params_5.n2_.z) >= width_1))) {
                                continue;
                            }
                            float _e99 = sum_2;
                            float _e112 = load_buf0_res_res_res(params_5.from.x, uint((((source + (y_3 / params_5.n2_.y)) * width_1) + (x_6 / params_5.n2_.z))));
                            int _e115 = j_1;
                            int _e120 = i_1;
                            float _e123 = load_buf0_res_res_res(params_5.from.y, uint((((window + _e115) * params_5.n2_.x) + _e120)));
                            sum_2 = (_e99 + (_e112 * _e123));
                        }
                    }
                }
            }
        }
    }
    if ((params_5.n4_.x != 0)) {
        float _e139 = sum_2;
        float _e144 = load_buf0_res_res_res(params_5.from.z, uint(_e10.channel));
        sum_2 = (_e139 + _e144);
    }
    float _e153 = sum_2;
    float _e160 = apply(params_5.n4_.y, _e153, 0.0, 0.0, params_5.f0_.z, params_5.f0_.w);
    b_work[(params_5.to.w + e_1)] = _e160;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res(uint slot_4, uint k_11) {
    if (((slot_4 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_4 & 2147483647u) + k_11)];
        return _e11;
    }
    float _e15 = b_work[(slot_4 + k_11)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_4 = gl_GlobalInvocationID;
    float sum_3 = 0.0;
    int count = 0;
    int with_edges = 0;
    int j_2 = 0;
    int i_2 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_4.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int height_1 = params_5.n0_.z;
    int width_1 = params_5.n0_.w;
    uint out_height = uint(params_5.n1_.y);
    uint out_width = uint(params_5.n1_.z);
    int to_x = int((e_1 - out_width * (e_1 / out_width)));
    uint _e22 = (e_1 / out_width);
    int to_y = int((_e22 - out_height * (_e22 / out_height)));
    int source = (int((e_1 / (out_width * out_height))) * height_1);
    int mode_2 = params_5.n3_.w;
    if ((mode_2 == 0)) {
        sum_3 = -3.4028235e38;
    }
    int j_end8_ = params_5.n1_.w;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e133 = j_2;
            j_2 = (_e133 + 1);
        }
        loop_init = false;
        int _e44 = j_2;
        if ((_e44 < j_end8_)) {
        } else {
            break;
        }
        {
            int _e52 = j_2;
            int y_3 = (((to_y * params_5.n2_.y) - params_5.n2_.w) + (_e52 * params_5.n3_.y));
            int i_end9_ = params_5.n2_.x;
            i_2 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e130 = i_2;
                    i_2 = (_e130 + 1);
                }
                loop_init_1 = false;
                int _e61 = i_2;
                if ((_e61 < i_end9_)) {
                } else {
                    break;
                }
                {
                    int _e69 = i_2;
                    int x_6 = (((to_x * params_5.n2_.z) - params_5.n3_.x) + (_e69 * params_5.n3_.z));
                    if (((((y_3 >= -(params_5.n2_.w)) && (y_3 < (height_1 + params_5.n4_.x))) && (x_6 >= -(params_5.n3_.x))) && (x_6 < (width_1 + params_5.n4_.y)))) {
                        int _e93 = with_edges;
                        with_edges = (_e93 + 1);
                    }
                    if (((((y_3 < 0) || (y_3 >= height_1)) || (x_6 < 0)) || (x_6 >= width_1))) {
                        continue;
                    }
                    float _e111 = load_buf0_res_res_res_res(params_5.from.x, uint((((source + y_3) * width_1) + x_6)));
                    if ((mode_2 == 0)) {
                        float _e114 = sum_3;
                        sum_3 = max(_e114, _e111);
                    } else {
                        if ((mode_2 == 3)) {
                            float _e118 = sum_3;
                            float _e122 = power(abs(_e111), params_5.f0_.x);
                            sum_3 = (_e118 + _e122);
                        } else {
                            float _e124 = sum_3;
                            sum_3 = (_e124 + _e111);
                        }
                    }
                    int _e126 = count;
                    count = (_e126 + 1);
                }
            }
        }
    }
    if ((mode_2 == 2)) {
        int _e137 = with_edges;
        count = _e137;
    }
    if (((mode_2 == 1) || (mode_2 == 2))) {
        int _e143 = count;
        if ((_e143 > 0)) {
            float _e146 = sum_3;
            int _e147 = count;
            sum_3 = (_e146 / float(_e147));
        } else {
            sum_3 = 0.0;
        }
    } else {
        if ((mode_2 == 3)) {
            float _e153 = sum_3;
            float _e158 = power(_e153, (1.0 / params_5.f0_.x));
            sum_3 = _e158;
        }
    }
    float _e164 = sum_3;
    b_work[(params_5.to.w + e_1)] = _e164;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res(uint slot_5, uint k_12) {
    if (((slot_5 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_5 & 2147483647u) + k_12)];
        return _e11;
    }
    float _e15 = b_work[(slot_5 + k_12)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_5 = gl_GlobalInvocationID;
    float top = -3.4028235e38;
    int j_3 = 0;
    float sum_4 = 0.0;
    int j_4 = 0;
    float sum_5 = 0.0;
    int j_5 = 0;
    float squares = 0.0;
    int j_6 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_5.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int j_end13_ = params_5.n0_.y;
    uint inner = uint(params_5.n0_.z);
    uint base = ((((e_1 / inner) * uint(j_end13_)) * inner) + (e_1 - inner * (e_1 / inner)));
    uint out_1 = (params_5.to.w + (e_1 * 2u));
    if ((params_5.n0_.x == 0)) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e46 = j_3;
                j_3 = (_e46 + 1);
            }
            loop_init = false;
            int _e34 = j_3;
            if ((_e34 < j_end13_)) {
            } else {
                break;
            }
            {
                float _e36 = top;
                int _e39 = j_3;
                float _e43 = load_buf0_res_res_res_res_res(params_5.from.x, (base + (uint(_e39) * inner)));
                top = max(_e36, _e43);
            }
        }
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e67 = j_4;
                j_4 = (_e67 + 1);
            }
            loop_init_1 = false;
            int _e52 = j_4;
            if ((_e52 < j_end13_)) {
            } else {
                break;
            }
            {
                float _e54 = sum_4;
                int _e57 = j_4;
                float _e61 = load_buf0_res_res_res_res_res(params_5.from.x, (base + (uint(_e57) * inner)));
                float _e62 = top;
                sum_4 = (_e54 + exp((_e61 - _e62)));
            }
        }
        float _e71 = top;
        b_work[out_1] = _e71;
        float _e76 = sum_4;
        b_work[(out_1 + 1u)] = _e76;
        return;
    }
    bool loop_init_2 = true;
    while(true) {
        if (!loop_init_2) {
            int _e93 = j_5;
            j_5 = (_e93 + 1);
        }
        loop_init_2 = false;
        int _e81 = j_5;
        if ((_e81 < j_end13_)) {
        } else {
            break;
        }
        {
            float _e83 = sum_5;
            int _e86 = j_5;
            float _e90 = load_buf0_res_res_res_res_res(params_5.from.x, (base + (uint(_e86) * inner)));
            sum_5 = (_e83 + _e90);
        }
    }
    float _e95 = sum_5;
    float mean = (_e95 / float(j_end13_));
    bool loop_init_3 = true;
    while(true) {
        if (!loop_init_3) {
            int _e116 = j_6;
            j_6 = (_e116 + 1);
        }
        loop_init_3 = false;
        int _e102 = j_6;
        if ((_e102 < j_end13_)) {
        } else {
            break;
        }
        {
            int _e106 = j_6;
            float _e110 = load_buf0_res_res_res_res_res(params_5.from.x, (base + (uint(_e106) * inner)));
            float d_8 = (_e110 - mean);
            float _e112 = squares;
            squares = (_e112 + (d_8 * d_8));
        }
    }
    b_work[out_1] = mean;
    float _e124 = squares;
    b_work[(out_1 + 1u)] = (1.0 / sqrt(((_e124 / float(j_end13_)) + params_5.f0_.x)));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res(uint slot_6, uint k_13) {
    if (((slot_6 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_6 & 2147483647u) + k_13)];
        return _e11;
    }
    float _e15 = b_work[(slot_6 + k_13)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_6 = gl_GlobalInvocationID;
    float y_1 = 0.0;
    uint k_1 = 0u;
    Params params_5 = b_params;
    uint e_1 = (id_6.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint count_8 = uint(params_5.n0_.y);
    uint inner = uint(params_5.n0_.z);
    uint row_4 = (((e_1 / (count_8 * inner)) * inner) + (e_1 - inner * (e_1 / inner)));
    float _e23 = load_buf0_res_res_res_res_res_res(params_5.from.x, e_1);
    float _e28 = load_buf0_res_res_res_res_res_res(params_5.from.y, (row_4 * 2u));
    float x_6 = (_e23 - _e28);
    float _e36 = load_buf0_res_res_res_res_res_res(params_5.from.y, ((row_4 * 2u) + 1u));
    if ((params_5.n0_.x == 0)) {
        y_1 = (exp(x_6) / _e36);
    } else {
        if ((params_5.n0_.x == 1)) {
            y_1 = (x_6 - log(_e36));
        } else {
            uint _e51 = (e_1 / inner);
            k_1 = (_e51 - count_8 * (_e51 / count_8));
            if ((params_5.n0_.x != 2)) {
                uint _e60 = uint(params_5.n1_.x);
                k_1 = (row_4 - _e60 * (row_4 / _e60));
            }
            uint _e65 = k_1;
            float _e66 = load_buf0_res_res_res_res_res_res(params_5.from.z, _e65);
            y_1 = ((x_6 * _e36) * _e66);
            if ((params_5.n0_.w != 0)) {
                float _e72 = y_1;
                uint _e75 = k_1;
                float _e76 = load_buf0_res_res_res_res_res_res(params_5.from.w, _e75);
                y_1 = (_e72 + _e76);
            }
        }
    }
    float _e83 = y_1;
    b_work[(params_5.to.w + e_1)] = _e83;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint place(Params params_2, uint index_var_1, bool away) {
    uint rest_5 = 0u;
    uint step_1 = 1u;
    uint at_2 = 0u;
    int d_6 = 0;
    rest_5 = index_var_1;
    d_6 = (params_2.n0_.y - 1);
    while(true) {
        int _e13 = d_6;
        if ((_e13 >= 0)) {
        } else {
            break;
        }
        {
            int _e18 = d_6;
            int _e19 = eighth(params_2.n2_, params_2.n3_, _e18);
            uint n_1 = uint(_e19);
            int _e23 = d_6;
            int _e24 = eighth(params_2.n4_, params_2.n5_, _e23);
            if (((_e24 != 0) == away)) {
                uint _e28 = at_2;
                uint _e29 = rest_5;
                uint _e31 = step_1;
                at_2 = (_e28 + ((_e29 - n_1 * (_e29 / n_1)) * _e31));
                uint _e34 = rest_5;
                rest_5 = (_e34 / n_1);
            }
            uint _e36 = step_1;
            step_1 = (_e36 * n_1);
            int _e38 = d_6;
            d_6 = (_e38 - 1);
        }
    }
    uint _e41 = at_2;
    return _e41;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res(uint slot_7, uint k_14) {
    if (((slot_7 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_7 & 2147483647u) + k_14)];
        return _e11;
    }
    float _e15 = b_work[(slot_7 + k_14)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_7 = gl_GlobalInvocationID;
    float sum_6 = 0.0;
    float top_1 = -3.4028235e38;
    int r = 0;
    int best = 0;
    int r_1 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_7.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int mode_2 = params_5.n0_.x;
    int r_end15_ = params_5.n0_.z;
    bool last = (params_5.n0_.w != 0);
    uint _e19 = place(params_5, e_1, false);
    if (((mode_2 == 2) || (mode_2 == 9))) {
        sum_6 = -3.4028235e38;
    } else {
        if (((mode_2 == 3) || (mode_2 == 10))) {
            sum_6 = 3.4028235e38;
        } else {
            if ((mode_2 == 4)) {
                sum_6 = 1.0;
            }
        }
    }
    if ((mode_2 == 8)) {
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e56 = r;
                r = (_e56 + 1);
            }
            loop_init = false;
            int _e43 = r;
            if ((_e43 < r_end15_)) {
            } else {
                break;
            }
            {
                float _e45 = top_1;
                int _e48 = r;
                uint _e51 = place(params_5, uint(_e48), true);
                float _e53 = load_buf0_res_res_res_res_res_res_res(params_5.from.x, (_e19 + _e51));
                top_1 = max(_e45, _e53);
            }
        }
    }
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e125 = r_1;
            r_1 = (_e125 + 1);
        }
        loop_init_1 = false;
        int _e62 = r_1;
        if ((_e62 < r_end15_)) {
        } else {
            break;
        }
        {
            int _e66 = r_1;
            uint _e69 = place(params_5, uint(_e66), true);
            float _e71 = load_buf0_res_res_res_res_res_res_res(params_5.from.x, (_e19 + _e69));
            if ((mode_2 <= 1)) {
                float _e74 = sum_6;
                sum_6 = (_e74 + _e71);
            } else {
                if ((mode_2 == 2)) {
                    float _e78 = sum_6;
                    sum_6 = max(_e78, _e71);
                } else {
                    if ((mode_2 == 3)) {
                        float _e82 = sum_6;
                        sum_6 = min(_e82, _e71);
                    } else {
                        if ((mode_2 == 4)) {
                            float _e86 = sum_6;
                            sum_6 = (_e86 * _e71);
                        } else {
                            if (((mode_2 == 5) || (mode_2 == 7))) {
                                float _e93 = sum_6;
                                sum_6 = (_e93 + (_e71 * _e71));
                            } else {
                                if ((mode_2 == 6)) {
                                    float _e98 = sum_6;
                                    sum_6 = (_e98 + abs(_e71));
                                } else {
                                    if ((mode_2 == 8)) {
                                        float _e103 = sum_6;
                                        float _e104 = top_1;
                                        sum_6 = (_e103 + exp((_e71 - _e104)));
                                    } else {
                                        float _e110 = sum_6;
                                        float _e115 = sum_6;
                                        float _e119 = sum_6;
                                        if (((((mode_2 == 9) && (_e71 > _e110)) || ((mode_2 == 10) && (_e71 < _e115))) || (last && (_e71 == _e119)))) {
                                            sum_6 = _e71;
                                            int _e123 = r_1;
                                            best = _e123;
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
    if ((mode_2 == 1)) {
        float _e129 = sum_6;
        sum_6 = (_e129 / float(r_end15_));
    } else {
        if ((mode_2 == 7)) {
            float _e134 = sum_6;
            sum_6 = sqrt(_e134);
        } else {
            if ((mode_2 == 8)) {
                float _e138 = top_1;
                float _e139 = sum_6;
                sum_6 = (_e138 + log(_e139));
            } else {
                if ((mode_2 >= 9)) {
                    int _e144 = best;
                    sum_6 = float(_e144);
                }
            }
        }
    }
    float _e151 = sum_6;
    b_work[(params_5.to.w + e_1)] = _e151;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res(uint slot_8, uint k_15) {
    if (((slot_8 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_8 & 2147483647u) + k_15)];
        return _e11;
    }
    float _e15 = b_work[(slot_8 + k_15)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_8 = gl_GlobalInvocationID;
    uint rest_1 = 0u;
    int from = 0;
    int to = 0;
    int d_1 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_8.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    rest_1 = e_1;
    from = params_5.n0_.y;
    to = params_5.n0_.z;
    d_1 = (params_5.n0_.x - 1);
    while(true) {
        int _e22 = d_1;
        if ((_e22 >= 0)) {
        } else {
            break;
        }
        {
            int _e27 = d_1;
            int _e28 = eighth(params_5.n2_, params_5.n3_, _e27);
            uint n_3 = uint(_e28);
            uint _e30 = rest_1;
            int k_35 = int((_e30 - n_3 * (_e30 / n_3)));
            uint _e33 = rest_1;
            rest_1 = (_e33 / n_3);
            int _e35 = from;
            int _e38 = d_1;
            int _e39 = eighth(params_5.n4_, params_5.n5_, _e38);
            from = (_e35 + (k_35 * _e39));
            int _e42 = to;
            int _e45 = d_1;
            int _e46 = eighth(params_5.n6_, params_5.n7_, _e45);
            to = (_e42 + (k_35 * _e46));
            int _e49 = d_1;
            d_1 = (_e49 - 1);
        }
    }
    int _e55 = to;
    int _e61 = from;
    float _e63 = load_buf0_res_res_res_res_res_res_res_res(params_5.from.x, uint(_e61));
    b_work[(params_5.to.w + uint(_e55))] = _e63;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(int index(float value, int count_1) {
    int k_16 = 0;
    k_16 = int(value);
    int _e4 = k_16;
    if ((_e4 < 0)) {
        int _e7 = k_16;
        k_16 = (_e7 + count_1);
    }
    int _e11 = k_16;
    return max(0, min((count_1 - 1), _e11));
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res(uint slot_9, uint k_17) {
    if (((slot_9 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_9 & 2147483647u) + k_17)];
        return _e11;
    }
    float _e15 = b_work[(slot_9 + k_17)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_9 = gl_GlobalInvocationID;
    Params params_5 = b_params;
    uint e_1 = (id_9.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint inner = uint(params_5.n0_.y);
    uint indices = uint(params_5.n0_.z);
    uint _e18 = (e_1 / inner);
    float _e20 = load_buf0_res_res_res_res_res_res_res_res_res(params_5.from.y, (_e18 - indices * (_e18 / indices)));
    int _e23 = index(_e20, params_5.n0_.x);
    float _e42 = load_buf0_res_res_res_res_res_res_res_res_res(params_5.from.x, (((((e_1 / (inner * indices)) * uint(params_5.n0_.x)) + uint(_e23)) * inner) + (e_1 - inner * (e_1 / inner))));
    b_work[(params_5.to.w + e_1)] = _e42;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(int around(int a_9, int count_2) {
    int _e3 = ((a_9 - count_2 * (a_9 / count_2)) + count_2);
    return (_e3 - count_2 * (_e3 / count_2));
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res(uint slot_10, uint k_18) {
    if (((slot_10 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_10 & 2147483647u) + k_18)];
        return _e11;
    }
    float _e15 = b_work[(slot_10 + k_18)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_10 = gl_GlobalInvocationID;
    uint rest_2 = 0u;
    int from_1 = 0;
    int step_ = 1;
    int d_2 = 0;
    int k_2 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_10.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int mode_2 = params_5.n0_.y;
    rest_2 = e_1;
    d_2 = (params_5.n0_.x - 1);
    while(true) {
        int _e22 = d_2;
        if ((_e22 >= 0)) {
        } else {
            break;
        }
        {
            int _e27 = d_2;
            int _e28 = eighth(params_5.n2_, params_5.n3_, _e27);
            uint n_3 = uint(_e28);
            int _e32 = d_2;
            int _e33 = eighth(params_5.n4_, params_5.n5_, _e32);
            uint _e34 = rest_2;
            int _e39 = d_2;
            int _e40 = eighth(params_5.n6_, params_5.n7_, _e39);
            k_2 = (int((_e34 - n_3 * (_e34 / n_3))) - _e40);
            uint _e43 = rest_2;
            rest_2 = (_e43 / n_3);
            int _e45 = k_2;
            int _e48 = k_2;
            if (((_e45 < 0) || (_e48 >= _e33))) {
                if ((mode_2 == 0)) {
                    b_work[(params_5.to.w + e_1)] = params_5.f0_.x;
                    return;
                }
                if ((mode_2 == 1)) {
                    int period = max(1, (2 * (_e33 - 1)));
                    int _e68 = k_2;
                    int _e69 = around(_e68, period);
                    k_2 = _e69;
                    int _e70 = k_2;
                    if ((_e70 >= _e33)) {
                        int _e72 = k_2;
                        k_2 = (period - _e72);
                    }
                } else {
                    if ((mode_2 == 2)) {
                        int _e76 = k_2;
                        k_2 = min(max(_e76, 0), (_e33 - 1));
                    } else {
                        int _e81 = k_2;
                        int _e82 = around(_e81, _e33);
                        k_2 = _e82;
                    }
                }
            }
            int _e83 = from_1;
            int _e84 = k_2;
            int _e85 = step_;
            from_1 = (_e83 + (_e84 * _e85));
            int _e88 = step_;
            step_ = (_e88 * _e33);
            int _e90 = d_2;
            d_2 = (_e90 - 1);
        }
    }
    int _e100 = from_1;
    float _e102 = load_buf0_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint(_e100));
    b_work[(params_5.to.w + e_1)] = _e102;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float source_place(int mode, int to_1, float scale, int count_3, int out_count) {
    if ((mode == 1)) {
        return (float(to_1) / scale);
    }
    if ((mode == 2)) {
        if ((out_count > 1)) {
            return ((float(to_1) * float((count_3 - 1))) / float((out_count - 1)));
        }
        return 0.0;
    }
    if (((mode == 3) && (out_count <= 1))) {
        return 0.0;
    }
    float at_7 = ((float(to_1) + 0.5) / scale);
    if ((mode == 4)) {
        return at_7;
    }
    return (at_7 - 0.5);
}

)"),
NEMI_COMPUTE_GLSL(R"(int nearest(int mode_1, float x_4, int count_4) {
    float k_19 = 0.0;
    k_19 = ceil((x_4 - 0.5));
    if ((mode_1 == 1)) {
        k_19 = floor((x_4 + 0.5));
    } else {
        if ((mode_1 == 2)) {
            k_19 = floor(x_4);
        } else {
            if ((mode_1 == 3)) {
                k_19 = ceil(x_4);
            }
        }
    }
    float _e20 = k_19;
    return max(0, min((count_4 - 1), int(_e20)));
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res(uint slot_11, uint k_20) {
    if (((slot_11 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_11 & 2147483647u) + k_20)];
        return _e11;
    }
    float _e15 = b_work[(slot_11 + k_20)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_11 = gl_GlobalInvocationID;
    Params params_5 = b_params;
    uint e_1 = (id_11.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int height_1 = params_5.n1_.x;
    int width_1 = params_5.n1_.y;
    int out_height = params_5.n1_.z;
    int out_width = params_5.n1_.w;
    int base = (int((e_1 / uint((out_width * out_height)))) * height_1);
    uint _e26 = (e_1 / uint(out_width));
    uint _e27 = uint(out_height);
    float _e32 = source_place(params_5.n0_.y, int((_e26 - _e27 * (_e26 / _e27))), params_5.f0_.x, height_1, out_height);
    uint _e35 = uint(out_width);
    float _e40 = source_place(params_5.n0_.y, int((e_1 - _e35 * (e_1 / _e35))), params_5.f0_.y, width_1, out_width);
    if ((params_5.n0_.x == 0)) {
        int _e54 = nearest(params_5.n0_.z, _e32, height_1);
        int _e59 = nearest(params_5.n0_.z, _e40, width_1);
        float _e62 = load_buf0_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((((base + _e54) * width_1) + _e59)));
        b_work[(params_5.to.w + e_1)] = _e62;
        return;
    }
    float yc = max(0.0, min(float((height_1 - 1)), _e32));
    float xc = max(0.0, min(float((width_1 - 1)), _e40));
    int x0_ = int(floor(xc));
    int x1_ = min((x0_ + 1), (width_1 - 1));
    int above = ((base + int(floor(yc))) * width_1);
    int below = ((base + min((int(floor(yc)) + 1), (height_1 - 1))) * width_1);
    float fy = (yc - floor(yc));
    float fx = (xc - floor(xc));
    float _e103 = load_buf0_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((above + x0_)));
    float _e108 = load_buf0_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((above + x1_)));
    float _e113 = load_buf0_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((below + x0_)));
    float _e118 = load_buf0_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((below + x1_)));
    b_work[(params_5.to.w + e_1)] = ((((_e103 * (1.0 - fx)) + (_e108 * fx)) * (1.0 - fy)) + (((_e113 * (1.0 - fx)) + (_e118 * fx)) * fy));
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float limited(float v_2, float limit) {
    if ((limit > 0.0)) {
        return max(-(limit), min(limit, v_2));
    }
    return v_2;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_12, uint k_21) {
    if (((slot_12 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_12 & 2147483647u) + k_21)];
        return _e11;
    }
    float _e15 = b_work[(slot_12 + k_21)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(float by_row_buf1_(float sum_12, uint at_3, uint slot_13, uint row, int count_5) {
    float s = 0.0;
    int k_22 = 0;
    s = sum_12;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e23 = k_22;
            k_22 = (_e23 + 1);
        }
        loop_init = false;
        int _e8 = k_22;
        if ((_e8 < count_5)) {
        } else {
            break;
        }
        {
            float _e10 = s;
            int _e11 = k_22;
            float _e13 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(at_3, uint(_e11));
            int _e16 = k_22;
            float _e19 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(slot_13, ((row * uint(count_5)) + uint(_e16)));
            s = (_e10 + (_e13 * _e19));
        }
    }
    float _e25 = s;
    return _e25;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_12 = gl_GlobalInvocationID;
    float gates[4] = float[4](0.0, 0.0, 0.0, 0.0);
    int k_3 = 0;
    float sum_7 = 0.0;
    float keep = 0.0;
    Params params_5 = b_params;
    uint e_1 = (id_12.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint count_8 = uint(params_5.n0_.y);
    uint inputs = uint(params_5.n0_.z);
    uint size = uint(params_5.n0_.w);
    uint direction = uint(params_5.n1_.x);
    uint b_7 = (e_1 / size);
    uint h = (e_1 - size * (e_1 / size));
    uint source = (params_5.from.x + (((uint(params_5.n0_.x) * count_8) + b_7) * inputs));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e96 = k_3;
            k_3 = (_e96 + 1);
        }
        loop_init_1 = false;
        int _e42 = k_3;
        if ((_e42 < 4)) {
        } else {
            break;
        }
        {
            int _e46 = k_3;
            uint row_4 = ((((direction * 4u) + uint(_e46)) * size) + h);
            float _e55 = by_row_buf1_(0.0, source, params_5.from.y, row_4, int(inputs));
            sum_7 = _e55;
            float _e57 = sum_7;
            float _e65 = by_row_buf1_(_e57, (params_5.to.x + (b_7 * size)), params_5.from.z, row_4, int(size));
            sum_7 = _e65;
            if ((params_5.n1_.z != 0)) {
                int _e72 = k_3;
                uint at_8 = ((((direction * 8u) + uint(_e72)) * size) + h);
                float _e77 = sum_7;
                float _e80 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, at_8);
                float _e86 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, (at_8 + (4u * size)));
                sum_7 = (_e77 + (_e80 + _e86));
            }
            int _e89 = k_3;
            float _e91 = sum_7;
            float _e94 = limited(_e91, params_5.f0_.x);
            gates[_e89] = _e94;
        }
    }
    float _e99 = gates[0];
    float _e100 = sigmoid(_e99);
    keep = (1.0 - _e100);
    if ((params_5.n1_.w == 0)) {
        float _e109 = gates[2];
        float _e110 = sigmoid(_e109);
        keep = _e110;
    }
    float _e111 = keep;
    float _e116 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res(params_5.to.y, ((b_7 * size) + h));
    float _e119 = gates[3];
    float memory = ((_e111 * _e116) + (_e100 * tanh(_e119)));
    float _e124 = gates[1];
    float _e125 = sigmoid(_e124);
    float out_1 = (_e125 * tanh(memory));
    b_work[((params_5.to.z + (b_7 * size)) + h)] = out_1;
    b_work[((params_5.to.z + ((count_8 + b_7) * size)) + h)] = memory;
    b_work[((params_5.to.w + (((((uint(params_5.n0_.x) * uint(params_5.n1_.y)) + direction) * count_8) + b_7) * size)) + h)] = out_1;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_14, uint k_23) {
    if (((slot_14 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_14 & 2147483647u) + k_23)];
        return _e11;
    }
    float _e15 = b_work[(slot_14 + k_23)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(float by_row_buf1_res(float sum_13, uint at_4, uint slot_15, uint row_1, int count_6) {
    float s_1 = 0.0;
    int k_24 = 0;
    s_1 = sum_13;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e23 = k_24;
            k_24 = (_e23 + 1);
        }
        loop_init = false;
        int _e8 = k_24;
        if ((_e8 < count_6)) {
        } else {
            break;
        }
        {
            float _e10 = s_1;
            int _e11 = k_24;
            float _e13 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(at_4, uint(_e11));
            int _e16 = k_24;
            float _e19 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(slot_15, ((row_1 * uint(count_6)) + uint(_e16)));
            s_1 = (_e10 + (_e13 * _e19));
        }
    }
    float _e25 = s_1;
    return _e25;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_13 = gl_GlobalInvocationID;
    float gates_1[3] = float[3](0.0, 0.0, 0.0);
    int k_4 = 0;
    float sum_8 = 0.0;
    uint by = 0u;
    float again = 0.0;
    Params params_5 = b_params;
    uint e_1 = (id_13.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint count_8 = uint(params_5.n0_.y);
    uint inputs = uint(params_5.n0_.z);
    uint size = uint(params_5.n0_.w);
    uint direction = uint(params_5.n1_.x);
    uint b_7 = (e_1 / size);
    uint h = (e_1 - size * (e_1 / size));
    bool adds = (params_5.n1_.z != 0);
    uint source = (params_5.from.x + (((uint(params_5.n0_.x) * count_8) + b_7) * inputs));
    uint old = (params_5.to.x + (b_7 * size));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e96 = k_4;
            k_4 = (_e96 + 1);
        }
        loop_init_1 = false;
        int _e49 = k_4;
        if ((_e49 < 3)) {
        } else {
            break;
        }
        {
            int _e53 = k_4;
            uint row_4 = ((((direction * 3u) + uint(_e53)) * size) + h);
            int _e60 = k_4;
            uint at_8 = ((((direction * 6u) + uint(_e60)) * size) + h);
            float _e69 = by_row_buf1_res(0.0, source, params_5.from.y, row_4, int(inputs));
            sum_8 = _e69;
            if (adds) {
                float _e71 = sum_8;
                float _e74 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, at_8);
                sum_8 = (_e71 + _e74);
            }
            int _e76 = k_4;
            if ((_e76 < 2)) {
                float _e79 = sum_8;
                float _e83 = by_row_buf1_res(_e79, old, params_5.from.z, row_4, int(size));
                sum_8 = _e83;
                if (adds) {
                    float _e84 = sum_8;
                    float _e90 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, (at_8 + (3u * size)));
                    sum_8 = (_e84 + _e90);
                }
            }
            int _e92 = k_4;
            float _e94 = sum_8;
            gates_1[_e92] = _e94;
        }
    }
    float _e99 = gates_1[1];
    float _e102 = limited(_e99, params_5.f0_.x);
    float _e103 = sigmoid(_e102);
    if ((params_5.n2_.x == 0)) {
        float _e115 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(old, h);
        b_work[((params_5.to.y + (b_7 * size)) + h)] = (_e103 * _e115);
        return;
    }
    bool after_matrix = (params_5.n1_.w != 0);
    by = (params_5.to.y + (b_7 * size));
    if (after_matrix) {
        by = old;
    }
    uint _e127 = by;
    float _e137 = by_row_buf1_res(0.0, _e127, params_5.from.z, ((((direction * 3u) + 2u) * size) + h), int(size));
    again = _e137;
    if (adds) {
        float _e139 = again;
        float _e148 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, ((((direction * 6u) + 5u) * size) + h));
        again = (_e139 + _e148);
    }
    if (after_matrix) {
        float _e150 = again;
        again = (_e150 * _e103);
    }
    float _e153 = gates_1[0];
    float _e156 = limited(_e153, params_5.f0_.x);
    float _e157 = sigmoid(_e156);
    float _e161 = gates_1[2];
    float _e162 = again;
    float _e166 = limited((_e161 + _e162), params_5.f0_.x);
    float _e169 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res(old, h);
    float out_1 = (((1.0 - _e157) * tanh(_e166)) + (_e157 * _e169));
    b_work[((params_5.to.z + (b_7 * size)) + h)] = out_1;
    b_work[((params_5.to.w + (((((uint(params_5.n0_.x) * uint(params_5.n1_.y)) + direction) * count_8) + b_7) * size)) + h)] = out_1;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float to_byte(int v_3, bool unsigned_) {
    if (unsigned_) {
        return float(min(max(v_3, 0), 255));
    }
    return float(min(max(v_3, -128), 127));
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_16, uint k_25) {
    if (((slot_16 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_16 & 2147483647u) + k_25)];
        return _e11;
    }
    float _e15 = b_work[(slot_16 + k_25)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_14 = gl_GlobalInvocationID;
    uint c_3 = 0u;
    Params params_5 = b_params;
    uint e_1 = (id_14.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    if ((params_5.n0_.y > 1)) {
        uint _e19 = (e_1 / uint(params_5.n0_.z));
        uint _e22 = uint(params_5.n0_.y);
        c_3 = (_e19 - _e22 * (_e19 / _e22));
    }
    float _e26 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, e_1);
    uint _e29 = c_3;
    float _e30 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.y, _e29);
    uint _e33 = c_3;
    float _e34 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.z, _e33);
    int zero = int(_e34);
    if ((params_5.n0_.x == 0)) {
        float _e46 = even((_e26 * _e30));
        float _e53 = to_byte((int(_e46) + zero), (params_5.n0_.w != 0));
        b_work[(params_5.to.w + e_1)] = _e53;
        return;
    } else {
        b_work[(params_5.to.w + e_1)] = (float((int(_e26) - zero)) * _e30);
        return;
    }
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 step_;
    uvec4 from;
    uvec4 to;
    ivec4 n0_;
    ivec4 n1_;
    ivec4 n2_;
    ivec4 n3_;
    ivec4 n4_;
    ivec4 n5_;
    ivec4 n6_;
    ivec4 n7_;
    ivec4 n8_;
    ivec4 n9_;
    ivec4 more0_;
    ivec4 more1_;
    ivec4 more2_;
    ivec4 more3_;
    ivec4 more4_;
    ivec4 more5_;
    vec4 f0_;
    vec4 f1_;
};
struct S2_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide op_add(S2_Wide a_10, S2_Wide b_6) {
    uint low_2 = (a_10.low + b_6.low);
    return S2_Wide(low_2, ((a_10.high + b_6.high) + ((low_2 < a_10.low) ? 1u : 0u)));
}

)"),
NEMI_COMPUTE_GLSL(R"(S2_Wide down(S2_Wide a_11, uint k_26) {
    uint sign_ = uint((int(a_11.high) >> 31u));
    if ((k_26 == 32u)) {
        return S2_Wide(a_11.high, sign_);
    }
    return S2_Wide(((a_11.low >> uint(k_26)) | (a_11.high << uint((32u - k_26)))), ((a_11.high >> uint(k_26)) | (sign_ << uint((32u - k_26)))));
}

)"),
NEMI_COMPUTE_GLSL(R"(int requantized(int a_12, float scale_1, float down_var) {
    int n_2 = floatBitsToInt(down_var);
    int b_23_ = floatBitsToInt(scale_1);
    uint a_24_ = uint(a_12);
    uint b_25_ = uint(b_23_);
    uint a0_26_ = (a_24_ & 65535u);
    uint a1_27_ = (a_24_ >> 16u);
    uint b0_28_ = (b_25_ & 65535u);
    uint b1_29_ = (b_25_ >> 16u);
    uint p00_30_ = (a0_26_ * b0_28_);
    uint p01_31_ = (a0_26_ * b1_29_);
    uint p10_32_ = (a1_27_ * b0_28_);
    uint middle_33_ = (((p00_30_ >> 16u) + (p01_31_ & 65535u)) + (p10_32_ & 65535u));
    S2_Wide p_34_ = S2_Wide(((p00_30_ & 65535u) | (middle_33_ << 16u)), ((((a1_27_ * b1_29_) + (p01_31_ >> 16u)) + (p10_32_ >> 16u)) + (middle_33_ >> 16u)));
    S2_Wide p_3 = S2_Wide(p_34_.low, ((p_34_.high - ((a_12 < 0) ? uint(b_23_) : 0u)) - ((b_23_ < 0) ? uint(a_12) : 0u)));
    if ((n_2 > 32)) {
        S2_Wide _e67 = op_add(p_3, S2_Wide(0u, (1u << uint(uint((n_2 - 33))))));
        return (int(_e67.high) >> uint((n_2 - 32)));
    }
    uint low_35_ = (1u << uint(uint((n_2 - 1))));
    S2_Wide _e82 = op_add(p_3, S2_Wide(low_35_, 0u));
    S2_Wide _e84 = down(_e82, uint(n_2));
    return int(_e84.low);
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_17, uint k_27) {
    if (((slot_17 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_17 & 2147483647u) + k_27)];
        return _e11;
    }
    float _e15 = b_work[(slot_17 + k_27)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_15 = gl_GlobalInvocationID;
    uint own = 0u;
    int sum_9 = 0;
    int k_5 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_15.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint rows = uint(params_5.n0_.x);
    uint columns = uint(params_5.n0_.y);
    uint inner = uint(params_5.n0_.z);
    uint column = (e_1 - columns * (e_1 / columns));
    uvec2 _e22 = batch(params_5, (e_1 / (columns * rows)));
    uint _e24 = (e_1 / columns);
    uint a_15 = (_e22.x + ((_e24 - rows * (_e24 / rows)) * inner));
    uint b_7 = (_e22.y + column);
    if ((params_5.n1_.w != 0)) {
        own = column;
    }
    uint _e38 = own;
    float _e39 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.z, _e38);
    int zero_b = int(_e39);
    int k_end36_ = int(inner);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e71 = k_5;
            k_5 = (_e71 + 1);
        }
        loop_init = false;
        int _e46 = k_5;
        if ((_e46 < k_end36_)) {
        } else {
            break;
        }
        {
            int _e48 = sum_9;
            int _e51 = k_5;
            float _e54 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, (a_15 + uint(_e51)));
            int _e61 = k_5;
            float _e65 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.y, (b_7 + (uint(_e61) * columns)));
            sum_9 = (_e48 + ((int(_e54) - params_5.n1_.x) * (int(_e65) - zero_b)));
        }
    }
    int _e73 = sum_9;
    uint _e76 = own;
    float _e77 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, _e76);
    uint _e80 = own;
    float _e81 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.to.x, _e80);
    int _e82 = requantized(_e73, _e77, _e81);
    int y_3 = (_e82 + params_5.n1_.y);
    float _e95 = to_byte(y_3, (params_5.n1_.z != 0));
    b_work[(params_5.to.w + e_1)] = _e95;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 step_;
    uvec4 from;
    uvec4 to;
    ivec4 n0_;
    ivec4 n1_;
    ivec4 n2_;
    ivec4 n3_;
    ivec4 n4_;
    ivec4 n5_;
    ivec4 n6_;
    ivec4 n7_;
    ivec4 n8_;
    ivec4 n9_;
    ivec4 more0_;
    ivec4 more1_;
    ivec4 more2_;
    ivec4 more3_;
    ivec4 more4_;
    ivec4 more5_;
    vec4 f0_;
    vec4 f1_;
};
struct Cell {
    int x;
    int y;
    int channel;
    int image;
    int group;
    int first;
    int count;
};
struct S2_Wide {
    uint low;
    uint high;
};
layout(std430, binding = 0) readonly buffer Block0 { float b_kept[]; };

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_18, uint k_28) {
    if (((slot_18 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_18 & 2147483647u) + k_28)];
        return _e11;
    }
    float _e15 = b_work[(slot_18 + k_28)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_16 = gl_GlobalInvocationID;
    uint own_1 = 0u;
    int sum_10 = 0;
    int c_4 = 0;
    int j_7 = 0;
    int i_3 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_16.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    Cell _e10 = cell(params_5, e_1);
    int height_1 = params_5.n0_.z;
    int width_1 = params_5.n0_.w;
    if ((params_5.n5_.x != 0)) {
        own_1 = uint(_e10.channel);
    }
    uint _e25 = own_1;
    float _e26 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.to.y, _e25);
    int zero = int(_e26);
    if ((params_5.n4_.x != 0)) {
        float _e38 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.z, uint(_e10.channel));
        sum_10 = floatBitsToInt(_e38);
    }
    int c_end37_ = _e10.count;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e140 = c_4;
            c_4 = (_e140 + 1);
        }
        loop_init = false;
        int _e43 = c_4;
        if ((_e43 < c_end37_)) {
        } else {
            break;
        }
        {
            int _e51 = c_4;
            int source = ((((_e10.image * params_5.n0_.y) + _e10.first) + _e51) * height_1);
            int _e57 = c_4;
            int window = (((_e10.channel * _e10.count) + _e57) * params_5.n1_.w);
            int j_end38_ = params_5.n1_.w;
            j_7 = 0;
            bool loop_init_1 = true;
            while(true) {
                if (!loop_init_1) {
                    int _e137 = j_7;
                    j_7 = (_e137 + 1);
                }
                loop_init_1 = false;
                int _e66 = j_7;
                if ((_e66 < j_end38_)) {
                } else {
                    break;
                }
                {
                    int _e75 = j_7;
                    int y_3 = (((_e10.y * params_5.n2_.y) - params_5.n2_.w) + (_e75 * params_5.n3_.y));
                    if (((y_3 < 0) || (y_3 >= height_1))) {
                        continue;
                    }
                    int i_end39_ = params_5.n2_.x;
                    i_3 = 0;
                    bool loop_init_2 = true;
                    while(true) {
                        if (!loop_init_2) {
                            int _e134 = i_3;
                            i_3 = (_e134 + 1);
                        }
                        loop_init_2 = false;
                        int _e88 = i_3;
                        if ((_e88 < i_end39_)) {
                        } else {
                            break;
                        }
                        {
                            int _e97 = i_3;
                            int x_6 = (((_e10.x * params_5.n2_.z) - params_5.n3_.x) + (_e97 * params_5.n3_.z));
                            if (((x_6 < 0) || (x_6 >= width_1))) {
                                continue;
                            }
                            float _e112 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint((((source + y_3) * width_1) + x_6)));
                            int a_15 = (int(_e112) - params_5.n4_.y);
                            int _e117 = sum_10;
                            int _e120 = j_7;
                            int _e125 = i_3;
                            float _e128 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.y, uint((((window + _e120) * params_5.n2_.x) + _e125)));
                            sum_10 = (_e117 + (a_15 * (int(_e128) - zero)));
                        }
                    }
                }
            }
        }
    }
    int _e142 = sum_10;
    uint _e145 = own_1;
    float _e146 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.w, _e145);
    uint _e149 = own_1;
    float _e150 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.to.x, _e149);
    int _e151 = requantized(_e142, _e146, _e150);
    int y_4 = (_e151 + params_5.n4_.z);
    float _e164 = to_byte(y_4, (params_5.n4_.w != 0));
    b_work[(params_5.to.w + e_1)] = _e164;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_19, uint k_29) {
    if (((slot_19 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_19 & 2147483647u) + k_29)];
        return _e11;
    }
    float _e15 = b_work[(slot_19 + k_29)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_17 = gl_GlobalInvocationID;
    uint rest_3 = 0u;
    uint from_2 = 0u;
    int d_3 = 0;
    uint k_6 = 0u;
    Params params_5 = b_params;
    uint e_1 = (id_17.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    rest_3 = e_1;
    d_3 = (params_5.n0_.x - 1);
    while(true) {
        int _e18 = d_3;
        if ((_e18 >= 0)) {
        } else {
            break;
        }
        {
            int _e23 = d_3;
            int _e24 = eighth(params_5.n2_, params_5.n3_, _e23);
            uint n_3 = uint(_e24);
            uint _e26 = rest_3;
            k_6 = (_e26 - n_3 * (_e26 / n_3));
            uint _e29 = rest_3;
            rest_3 = (_e29 / n_3);
            int _e31 = d_3;
            if ((_e31 == params_5.n0_.y)) {
                float _e37 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.y, e_1);
                int _e40 = index(_e37, params_5.n0_.z);
                k_6 = uint(_e40);
            }
            uint _e42 = from_2;
            uint _e43 = k_6;
            int _e46 = d_3;
            int _e47 = eighth(params_5.n4_, params_5.n5_, _e46);
            from_2 = (_e42 + (_e43 * uint(_e47)));
            int _e51 = d_3;
            d_3 = (_e51 - 1);
        }
    }
    uint _e61 = from_2;
    float _e62 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, _e61);
    b_work[(params_5.to.w + e_1)] = _e62;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_20, uint k_30) {
    if (((slot_20 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_20 & 2147483647u) + k_30)];
        return _e11;
    }
    float _e15 = b_work[(slot_20 + k_30)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint row_place_buf1_(Params params_3, uint row_2) {
    uint at_5 = 0u;
    int t_1 = 0;
    int t_end40_ = params_3.n0_.x;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e35 = t_1;
            t_1 = (_e35 + 1);
        }
        loop_init = false;
        int _e8 = t_1;
        if ((_e8 < t_end40_)) {
        } else {
            break;
        }
        {
            int _e16 = t_1;
            float _e19 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_3.from.y, ((row_2 * uint(params_3.n0_.x)) + uint(_e16)));
            int _e22 = t_1;
            int _e23 = eighth(params_3.n2_, params_3.n3_, _e22);
            int _e24 = index(_e19, _e23);
            uint _e25 = at_5;
            int _e29 = t_1;
            int _e30 = eighth(params_3.n4_, params_3.n5_, _e29);
            at_5 = (_e25 + (uint(_e24) * uint(_e30)));
        }
    }
    uint _e37 = at_5;
    return _e37;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_18 = gl_GlobalInvocationID;
    Params params_5 = b_params;
    uint e_1 = (id_18.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint inner = uint(params_5.n0_.y);
    uint row_4 = (e_1 / inner);
    uint _e31 = row_place_buf1_(params_5, row_4);
    float _e33 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, ((((row_4 / uint(params_5.n0_.z)) * uint(params_5.n0_.w)) + (e_1 - inner * (e_1 / inner))) + _e31));
    b_work[(params_5.to.w + e_1)] = _e33;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_21, uint k_31) {
    if (((slot_21 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_21 & 2147483647u) + k_31)];
        return _e11;
    }
    float _e15 = b_work[(slot_21 + k_31)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint row_place_buf1_res(Params params_4, uint row_3) {
    uint at_6 = 0u;
    int t_2 = 0;
    int t_end41_ = params_4.n0_.x;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e35 = t_2;
            t_2 = (_e35 + 1);
        }
        loop_init = false;
        int _e8 = t_2;
        if ((_e8 < t_end41_)) {
        } else {
            break;
        }
        {
            int _e16 = t_2;
            float _e19 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_4.from.y, ((row_3 * uint(params_4.n0_.x)) + uint(_e16)));
            int _e22 = t_2;
            int _e23 = eighth(params_4.n2_, params_4.n3_, _e22);
            int _e24 = index(_e19, _e23);
            uint _e25 = at_6;
            int _e29 = t_2;
            int _e30 = eighth(params_4.n4_, params_4.n5_, _e29);
            at_6 = (_e25 + (uint(_e24) * uint(_e30)));
        }
    }
    uint _e37 = at_6;
    return _e37;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_19 = gl_GlobalInvocationID;
    float v = 0.0;
    int r_2 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_19.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint inner = uint(params_5.n0_.y);
    int mode_2 = params_5.n0_.w;
    float _e17 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, e_1);
    v = _e17;
    int r_end42_ = params_5.n0_.z;
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e55 = r_2;
            r_2 = (_e55 + 1);
        }
        loop_init_1 = false;
        int _e23 = r_2;
        if ((_e23 < r_end42_)) {
        } else {
            break;
        }
        {
            int _e25 = r_2;
            uint _e27 = row_place_buf1_res(params_5, uint(_e25));
            if ((_e27 != (e_1 / inner))) {
                continue;
            }
            int _e32 = r_2;
            float _e37 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.z, ((uint(_e32) * inner) + (e_1 - inner * (e_1 / inner))));
            if ((mode_2 == 0)) {
                v = _e37;
            } else {
                if ((mode_2 == 1)) {
                    float _e42 = v;
                    v = (_e42 + _e37);
                } else {
                    if ((mode_2 == 2)) {
                        float _e46 = v;
                        v = (_e46 * _e37);
                    } else {
                        if ((mode_2 == 3)) {
                            float _e50 = v;
                            v = max(_e50, _e37);
                        } else {
                            float _e52 = v;
                            v = min(_e52, _e37);
                        }
                    }
                }
            }
        }
    }
    float _e62 = v;
    b_work[(params_5.to.w + e_1)] = _e62;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_22, uint k_32) {
    if (((slot_22 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_22 & 2147483647u) + k_32)];
        return _e11;
    }
    float _e15 = b_work[(slot_22 + k_32)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_20 = gl_GlobalInvocationID;
    float sum_11 = 0.0;
    int j_8 = 0;
    int j_9 = 0;
    Params params_5 = b_params;
    uint e_1 = (id_20.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int count_8 = params_5.n0_.x;
    uint inner = uint(params_5.n0_.y);
    uint _e15 = (e_1 / inner);
    uint _e16 = uint(count_8);
    int own_2 = int((_e15 - _e16 * (_e15 / _e16)));
    uint base = ((((e_1 / (inner * uint(count_8))) * uint(count_8)) * inner) + (e_1 - inner * (e_1 / inner)));
    if ((params_5.n0_.w == 0)) {
        int j_end43_ = ((own_2 + 1) - params_5.n0_.z);
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e52 = j_8;
                j_8 = (_e52 + 1);
            }
            loop_init = false;
            int _e40 = j_8;
            if ((_e40 < j_end43_)) {
            } else {
                break;
            }
            {
                float _e42 = sum_11;
                int _e45 = j_8;
                float _e49 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, (base + (uint(_e45) * inner)));
                sum_11 = (_e42 + _e49);
            }
        }
    } else {
        j_9 = (count_8 - 1);
        while(true) {
            int _e57 = j_9;
            if ((_e57 >= (own_2 + params_5.n0_.z))) {
            } else {
                break;
            }
            {
                float _e62 = sum_11;
                int _e65 = j_9;
                float _e69 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, (base + (uint(_e65) * inner)));
                sum_11 = (_e62 + _e69);
                int _e71 = j_9;
                j_9 = (_e71 - 1);
            }
        }
    }
    float _e79 = sum_11;
    b_work[(params_5.to.w + e_1)] = _e79;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(float load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(uint slot_23, uint k_33) {
    if (((slot_23 & 2147483648u) != 0u)) {
        float _e11 = b_kept[((slot_23 & 2147483647u) + k_33)];
        return _e11;
    }
    float _e15 = b_work[(slot_23 + k_33)];
    return _e15;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_21 = gl_GlobalInvocationID;
    uint seen = 0u;
    uint at = 0u;
    int q = 0;
    uint out_ = 0u;
    int t = 0;
    Params params_5 = b_params;
    uint e_1 = (id_21.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    int q_end44_ = params_5.n0_.y;
    uint places = uint(max(1, params_5.n0_.z));
    uint wanted = (e_1 - places * (e_1 / places));
    at = uint(max((q_end44_ - 1), 0));
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e45 = q;
            q = (_e45 + 1);
        }
        loop_init = false;
        int _e28 = q;
        if ((_e28 < q_end44_)) {
        } else {
            break;
        }
        {
            int _e32 = q;
            float _e34 = load_buf0_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res_res(params_5.from.x, uint(_e32));
            if ((_e34 == 0.0)) {
                continue;
            }
            uint _e37 = seen;
            if ((_e37 == wanted)) {
                int _e39 = q;
                at = uint(_e39);
                break;
            }
            uint _e41 = seen;
            seen = (_e41 + 1u);
        }
    }
    t = (params_5.n0_.x - 1);
    while(true) {
        int _e54 = t;
        if ((_e54 >= 0)) {
        } else {
            break;
        }
        {
            int _e59 = t;
            int _e60 = eighth(params_5.n2_, params_5.n3_, _e59);
            uint n_3 = uint(_e60);
            int _e62 = t;
            if ((_e62 == int((e_1 / places)))) {
                uint _e66 = at;
                out_ = (_e66 - n_3 * (_e66 / n_3));
            }
            uint _e68 = at;
            at = (_e68 / n_3);
            int _e70 = t;
            t = (_e70 - 1);
        }
    }
    uint _e78 = out_;
    b_work[(params_5.to.w + e_1)] = float(_e78);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 step_;
    uvec4 from;
    uvec4 to;
    ivec4 n0_;
    ivec4 n1_;
    ivec4 n2_;
    ivec4 n3_;
    ivec4 n4_;
    ivec4 n5_;
    ivec4 n6_;
    ivec4 n7_;
    ivec4 n8_;
    ivec4 n9_;
    ivec4 more0_;
    ivec4 more1_;
    ivec4 more2_;
    ivec4 more3_;
    ivec4 more4_;
    ivec4 more5_;
    vec4 f0_;
    vec4 f1_;
};
layout(std430, binding = 0) buffer Block0 { float b_work[]; };

)"),
NEMI_COMPUTE_GLSL(R"(uint mixed(uint a_13) {
    uint x_5 = 0u;
    x_5 = a_13;
    uint _e2 = x_5;
    uint _e3 = x_5;
    x_5 = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x_5;
    uint _e10 = x_5;
    x_5 = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x_5;
    uint _e17 = x_5;
    return (_e16 ^ (_e17 >> 16u));
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_22 = gl_GlobalInvocationID;
    float v_1 = 0.0;
    Params params_5 = b_params;
    uint e_1 = (id_22.x + params_5.step_.z);
    if ((e_1 >= params_5.step_.x)) {
        return;
    }
    uint seed = uint(params_5.n0_.y);
    uint _e17 = mixed(((e_1 * 2u) + 1u));
    uint _e19 = mixed((seed ^ _e17));
    float u1_ = (float(((_e19 >> 8u) + 1u)) * 5.9604645e-8);
    uint _e31 = mixed(((e_1 * 2u) + 2u));
    uint _e33 = mixed((seed ^ _e31));
    float u2_ = (float((_e33 >> 8u)) * 5.9604645e-8);
    v_1 = (params_5.f0_.x + ((params_5.f0_.y - params_5.f0_.x) * u2_));
    if ((params_5.n0_.x == 0)) {
        v_1 = (params_5.f0_.x + ((params_5.f0_.y * sqrt((-2.0 * log(u1_)))) * cos((6.2831855 * u2_))));
    }
    float _e72 = v_1;
    b_work[(params_5.to.w + e_1)] = _e72;
    return;
}

)")};

inline Kernel pointwise() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17}), 2};
}

inline Kernel matrices() {
    return {joined(kMetal, {0, 1, 2, 16, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 18, 19, 20}), 2};
}

inline Kernel convolution() {
    return {joined(kMetal, {0, 1, 18, 19, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 20}),
            joined(kGlsl, {0, 21, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 22, 23, 24}), 2};
}

inline Kernel convolutionBack() {
    return {joined(kMetal, {0, 1, 18, 19, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 21}),
            joined(kGlsl, {0, 21, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 22, 25, 26}), 2};
}

inline Kernel pool() {
    return {joined(kMetal, {0, 1, 3, 4, 14, 22}),
            joined(kGlsl, {0, 1, 2, 3, 5, 6, 27, 28}), 2};
}

inline Kernel measureRows() {
    return {joined(kMetal, {0, 1, 14, 23}),
            joined(kGlsl, {0, 1, 2, 3, 29, 30}), 2};
}

inline Kernel scaleRows() {
    return {joined(kMetal, {0, 1, 14, 24}),
            joined(kGlsl, {0, 1, 2, 3, 31, 32}), 2};
}

inline Kernel reduce() {
    return {joined(kMetal, {0, 1, 2, 25, 14, 26}),
            joined(kGlsl, {0, 1, 2, 3, 4, 33, 34, 35}), 2};
}

inline Kernel copy() {
    return {joined(kMetal, {0, 1, 2, 14, 27}),
            joined(kGlsl, {0, 1, 2, 3, 4, 36, 37}), 2};
}

inline Kernel gather() {
    return {joined(kMetal, {0, 1, 28, 14, 29}),
            joined(kGlsl, {0, 1, 2, 3, 38, 39, 40}), 2};
}

inline Kernel pad() {
    return {joined(kMetal, {0, 1, 2, 30, 14, 31}),
            joined(kGlsl, {0, 1, 2, 3, 4, 41, 42, 43}), 2};
}

inline Kernel resize() {
    return {joined(kMetal, {0, 1, 32, 33, 14, 34}),
            joined(kGlsl, {0, 1, 2, 3, 44, 45, 46, 47}), 2};
}

inline Kernel longMemory() {
    return {joined(kMetal, {0, 1, 35, 7, 14, 36, 37}),
            joined(kGlsl, {0, 1, 2, 3, 9, 48, 49, 50, 51}), 2};
}

inline Kernel gated() {
    return {joined(kMetal, {0, 1, 7, 35, 14, 36, 38}),
            joined(kGlsl, {0, 1, 2, 3, 9, 48, 52, 53, 54}), 2};
}

inline Kernel quantize() {
    return {joined(kMetal, {0, 1, 39, 3, 11, 14, 40}),
            joined(kGlsl, {0, 1, 2, 3, 5, 13, 55, 56, 57}), 2};
}

inline Kernel matricesOfBytes() {
    return {joined(kMetal, {0, 1, 41, 2, 16, 42, 43, 44, 45, 46, 47, 39, 14, 48}),
            joined(kGlsl, {0, 58, 2, 3, 4, 18, 55, 59, 60, 61, 62, 63}), 2};
}

inline Kernel convolutionOfBytes() {
    return {joined(kMetal, {0, 1, 18, 41, 19, 42, 43, 44, 45, 46, 47, 39, 14, 49}),
            joined(kGlsl, {0, 64, 2, 3, 22, 55, 59, 60, 61, 65, 66}), 2};
}

inline Kernel gatherEach() {
    return {joined(kMetal, {0, 1, 2, 28, 14, 50}),
            joined(kGlsl, {0, 1, 2, 3, 4, 38, 67, 68}), 2};
}

inline Kernel gatherRows() {
    return {joined(kMetal, {0, 1, 28, 2, 14, 51, 52}),
            joined(kGlsl, {0, 1, 2, 3, 4, 38, 69, 70, 71}), 2};
}

inline Kernel scatterRows() {
    return {joined(kMetal, {0, 1, 28, 2, 14, 51, 53}),
            joined(kGlsl, {0, 1, 2, 3, 4, 38, 72, 73, 74}), 2};
}

inline Kernel runningSum() {
    return {joined(kMetal, {0, 1, 14, 54}),
            joined(kGlsl, {0, 1, 2, 3, 75, 76}), 2};
}

inline Kernel placesNotZero() {
    return {joined(kMetal, {0, 1, 2, 14, 55}),
            joined(kGlsl, {0, 1, 2, 3, 4, 77, 78}), 2};
}

inline Kernel noise() {
    return {joined(kMetal, {0, 1, 56, 57}),
            joined(kGlsl, {0, 79, 3, 80, 81}), 1};
}

} // namespace nemi::compute::neural
