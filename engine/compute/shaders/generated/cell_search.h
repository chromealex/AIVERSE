// Made by tools/fledge/shaders.py from cell_search.fdg. Do not edit.
#pragma once
#include "engine/compute/shaders/Kernel.h"
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::compute::cell_search {

inline constexpr const char* kMetal[] = {
NEMI_MSL_SOURCE(R"(#include <metal_stdlib>
using namespace metal;

)"),
NEMI_MSL_SOURCE(R"(struct Params {
    uint4 info;
    uint4 extra;
};

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint none() {
    return uint(4294967295u);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) bool before(uint4 a, uint4 b) {
    if (a.x != b.x) {
        return a.x < b.x;
    }
    if (a.y != b.y) {
        return a.y < b.y;
    }
    if (a.z != b.z) {
        return a.z < b.z;
    }
    return a.w < b.w;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) void push_buf0(device uint4* heap, uint base, uint n, uint4 item) {
    uint k = n;
    while (k > 0u) {
        uint above = (k - 1u) / 2u;
        uint4 other = heap[base + above];
        if (!before(item, other)) {
            break;
        }
        heap[base + k] = other;
        k = above;
    }
    heap[base + k] = item;
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint guess_buf1(const device uint* data, uint how, uint arg, uint goal, uint v) {
    if (how == 1u) {
        uint dx = uint(abs(int(v % arg) - int(goal % arg)));
        uint dy = uint(abs(int(v / arg) - int(goal / arg)));
        return (10u * (dx + dy)) - (6u * min(dx, dy));
    }
    if (how == 2u) {
        return data[arg + v];
    }
    return uint(0);
}

)"),
NEMI_MSL_SOURCE(R"(inline __attribute__((always_inline)) uint4 pop_buf2(device uint4* heap, uint base, uint n) {
    uint4 top = heap[base];
    uint left = n - 1u;
    uint4 last = heap[base + left];
    uint k = uint(0);
    while (true) {
        uint c = (2u * k) + 1u;
        if (c >= left) {
            break;
        }
        uint4 child = heap[base + c];
        if ((c + 1u) < left) {
            uint4 right = heap[(base + c) + 1u];
            if (before(right, child)) {
                child = right;
                c = c + 1u;
            }
        }
        if (!before(child, last)) {
            break;
        }
        heap[base + k] = child;
        k = c;
    }
    if (left > 0u) {
        heap[base + k] = last;
    }
    return top;
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* data [[buffer(0)]], const device uint4* searches [[buffer(1)]], device uint* scratch [[buffer(2)]], device uint4* items [[buffer(3)]], device uint4* results [[buffer(4)]], device uint* path [[buffer(5)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint4 a = searches[3u * i];
    uint4 b = searches[(3u * i) + 1u];
    uint table = a.x;
    uint start = a.z;
    uint goal = a.w;
    uint how = b.z;
    uint arg = b.w;
    uint costs = i * params.info.y;
    uint from = costs + a.y;
    uint base = i * params.info.z;
    uint room = params.info.z;
    uint n = uint(0);
    uint state = uint(0);
    uint settled = uint(0);
    for (int c = 0, c_end1 = int(a.y); c < c_end1; c++) {
        scratch[costs + uint(c)] = none();
        scratch[from + uint(c)] = none();
    }
    uint best = start;
    uint best_guess = uint(0);
    if (b.y == 0u) {
        best_guess = guess_buf1(data, how, arg, goal, start);
        scratch[costs + start] = uint(0);
        if (room > 0u) {
            push_buf0(items, base, n, uint4(best_guess, best_guess, start, 0u));
            n = uint(1);
        }
    } else {
        uint seeds = searches[(3u * i) + 2u].x;
        for (int s = 0, s_end2 = int(b.y); s < s_end2; s++) {
            uint v = data[seeds + (2u * uint(s))];
            uint cost = data[(seeds + (2u * uint(s))) + 1u];
            if (v >= a.y) {
                continue;
            }
            if (cost >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = cost;
            scratch[from + v] = none();
            uint h = guess_buf1(data, how, arg, goal, v);
            if (n < room) {
                push_buf0(items, base, n, uint4(cost + h, h, v, 0u));
                n = n + 1u;
            } else {
                state = state | 2u;
            }
        }
    }
    bool found = false;
    while ((n > 0u) && (settled < b.x)) {
        uint4 top = pop_buf2(items, base, n);
        n = n - 1u;
        uint u = top.z;
        uint cost = scratch[costs + u];
        if (top.x != (cost + top.y)) {
            continue;
        }
        settled = settled + 1u;
        if (u == goal) {
            best = u;
            found = true;
            break;
        }
        if (top.y < best_guess) {
            best_guess = top.y;
            best = u;
        }
        uint step_ = data[table + u];
        uint end = data[(table + u) + 1u];
        while (step_ < end) {
            uint v = data[step_];
            uint next = cost + data[step_ + 1u];
            step_ = step_ + 2u;
            if ((next < cost) || (next == none())) {
                next = uint(4294967294u);
            }
            if (next >= scratch[costs + v]) {
                continue;
            }
            scratch[costs + v] = next;
            scratch[from + v] = u;
            uint h = guess_buf1(data, how, arg, goal, v);
            if (n < room) {
                push_buf0(items, base, n, uint4(next + h, h, v, 0u));
                n = n + 1u;
            } else {
                state = state | 2u;
            }
        }
    }
    uint count = uint(0);
    if ((goal != none()) && (b.y == 0u)) {
        uint c = best;
        while (c != none()) {
            count = count + 1u;
            c = scratch[from + c];
        }
        if (count > params.info.w) {
            state = state | 4u;
        } else {
            uint k = count;
            c = best;
            while (c != none()) {
                k = k - 1u;
                path[(i * params.info.w) + k] = c;
                c = scratch[from + c];
            }
        }
    }
    results[i] = uint4(select(uint(0), uint(1), found), settled, count, state);
}

)"),
NEMI_MSL_SOURCE(R"(// workgroup size 64 1 1
kernel void cs_main(uint3 id [[thread_position_in_grid]], const device uint* data [[buffer(0)]], const device uint* values [[buffer(1)]], device uint* steps [[buffer(2)]], constant Params& params [[buffer(8)]]) {
    uint i = id.x;
    if (i >= params.info.x) {
        return;
    }
    uint field = params.extra.x;
    uint here = values[field + i];
    uint best = none();
    uint low = none();
    uint high = none();
    uint step_ = data[i];
    uint end = data[i + 1u];
    while (step_ < end) {
        uint there = values[field + data[step_]];
        if (there < here) {
            uint sum = there + data[step_ + 1u];
            uint carry = select(uint(0), uint(1), sum < there);
            if ((carry < high) || ((carry == high) && (sum < low))) {
                high = carry;
                low = sum;
                best = (step_ - data[0]) / 2u;
            }
        }
        step_ = step_ + 2u;
    }
    steps[i] = best;
}

)")};

inline constexpr const char* kGlsl[] = {
NEMI_COMPUTE_GLSL(R"(#version 450
layout(local_size_x = 64) in;

)"),
NEMI_COMPUTE_GLSL(R"(struct Params {
    uvec4 info;
    uvec4 extra;
};
layout(std430, binding = 0) readonly buffer Block0 { uint b_data[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uvec4 b_searches[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_scratch[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 3) buffer Block3 { uvec4 b_items[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 4) buffer Block4 { uvec4 b_results[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 5) buffer Block5 { uint b_path[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std140, binding = 8) uniform Block8 { Params b_params; };

)"),
NEMI_COMPUTE_GLSL(R"(uint none() {
    return 4294967295u;
}

)"),
NEMI_COMPUTE_GLSL(R"(bool before(uvec4 a, uvec4 b) {
    if ((a.x != b.x)) {
        return (a.x < b.x);
    }
    if ((a.y != b.y)) {
        return (a.y < b.y);
    }
    if ((a.z != b.z)) {
        return (a.z < b.z);
    }
    return (a.w < b.w);
}

)"),
NEMI_COMPUTE_GLSL(R"(void push_buf0_(uint base, uint n_1, uvec4 item) {
    uint k_1 = 0u;
    k_1 = n_1;
    while(true) {
        uint _e4 = k_1;
        if ((_e4 > 0u)) {
        } else {
            break;
        }
        {
            uint _e7 = k_1;
            uint above = ((_e7 - 1u) / 2u);
            uvec4 other = b_items[(base + above)];
            bool _e16 = before(item, other);
            if (!(_e16)) {
                break;
            }
            uint _e19 = k_1;
            b_items[(base + _e19)] = other;
            k_1 = above;
        }
    }
    uint _e23 = k_1;
    b_items[(base + _e23)] = item;
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(uint guess_buf1_(uint how, uint arg, uint goal, uint v) {
    if ((how == 1u)) {
        uint dx = uint(abs((int((v - arg * (v / arg))) - int((goal - arg * (goal / arg))))));
        uint dy = uint(abs((int((v / arg)) - int((goal / arg)))));
        return ((10u * (dx + dy)) - (6u * min(dx, dy)));
    }
    if ((how == 2u)) {
        uint _e32 = b_data[(arg + v)];
        return _e32;
    }
    return 0u;
}

)"),
NEMI_COMPUTE_GLSL(R"(uvec4 pop_buf2_(uint base_1, uint n_2) {
    uint k_2 = 0u;
    uint c_2 = 0u;
    uvec4 child = uvec4(0u);
    uvec4 top = b_items[base_1];
    uint left = (n_2 - 1u);
    uvec4 last = b_items[(base_1 + left)];
    while(true) {
        if (true) {
        } else {
            break;
        }
        {
            uint _e15 = k_2;
            c_2 = ((2u * _e15) + 1u);
            uint _e20 = c_2;
            if ((_e20 >= left)) {
                break;
            }
            uint _e23 = c_2;
            uvec4 _e26 = b_items[(base_1 + _e23)];
            child = _e26;
            uint _e28 = c_2;
            if (((_e28 + 1u) < left)) {
                uint _e33 = c_2;
                uvec4 right = b_items[((base_1 + _e33) + 1u)];
                uvec4 _e39 = child;
                bool _e40 = before(right, _e39);
                if (_e40) {
                    child = right;
                    uint _e41 = c_2;
                    c_2 = (_e41 + 1u);
                }
            }
            uvec4 _e44 = child;
            bool _e45 = before(_e44, last);
            if (!(_e45)) {
                break;
            }
            uint _e48 = k_2;
            uvec4 _e51 = child;
            b_items[(base_1 + _e48)] = _e51;
            uint _e52 = c_2;
            k_2 = _e52;
        }
    }
    if ((left > 0u)) {
        uint _e56 = k_2;
        b_items[(base_1 + _e56)] = last;
    }
    return top;
}

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id = gl_GlobalInvocationID;
    uint n = 0u;
    uint state = 0u;
    uint settled = 0u;
    int c = 0;
    uint best = 0u;
    uint best_guess = 0u;
    int s = 0;
    bool found = false;
    uint step_ = 0u;
    uint next = 0u;
    bool local = false;
    uint count = 0u;
    uint c_1 = 0u;
    uint k = 0u;
    Params params = b_params;
    uint i = id.x;
    if ((i >= params.info.x)) {
        return;
    }
    uvec4 a_1 = b_searches[(3u * i)];
    uvec4 b_1 = b_searches[((3u * i) + 1u)];
    uint table = a_1.x;
    uint start = a_1.z;
    uint goal_1 = a_1.w;
    uint how_1 = b_1.z;
    uint arg_1 = b_1.w;
    uint costs = (i * params.info.y);
    uint from = (costs + a_1.y);
    uint base_2 = (i * params.info.z);
    uint room = params.info.z;
    int c_end1_ = int(a_1.y);
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e59 = c;
            c = (_e59 + 1);
        }
        loop_init = false;
        int _e44 = c;
        if ((_e44 < c_end1_)) {
        } else {
            break;
        }
        {
            int _e47 = c;
            uint _e51 = none();
            b_scratch[(costs + uint(_e47))] = _e51;
            int _e53 = c;
            uint _e57 = none();
            b_scratch[(from + uint(_e53))] = _e57;
        }
    }
    best = start;
    if ((b_1.y == 0u)) {
        uint _e67 = guess_buf1_(how_1, arg_1, goal_1, start);
        best_guess = _e67;
        b_scratch[(costs + start)] = 0u;
        if ((room > 0u)) {
            uint _e74 = n;
            uint _e75 = best_guess;
            uint _e76 = best_guess;
            push_buf0_(base_2, _e74, uvec4(_e75, _e76, start, 0u));
            n = 1u;
        }
    } else {
        uint seeds = b_searches[((3u * i) + 2u)].x;
        int s_end2_ = int(b_1.y);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e140 = s;
                s = (_e140 + 1);
            }
            loop_init_1 = false;
            int _e92 = s;
            if ((_e92 < s_end2_)) {
            } else {
                break;
            }
            {
                int _e96 = s;
                uint v_1 = b_data[(seeds + (2u * uint(_e96)))];
                int _e104 = s;
                uint cost = b_data[((seeds + (2u * uint(_e104))) + 1u)];
                if ((v_1 >= a_1.y)) {
                    continue;
                }
                uint _e117 = b_scratch[(costs + v_1)];
                if ((cost >= _e117)) {
                    continue;
                }
                b_scratch[(costs + v_1)] = cost;
                uint _e125 = none();
                b_scratch[(from + v_1)] = _e125;
                uint _e126 = guess_buf1_(how_1, arg_1, goal_1, v_1);
                uint _e127 = n;
                if ((_e127 < room)) {
                    uint _e129 = n;
                    push_buf0_(base_2, _e129, uvec4((cost + _e126), _e126, v_1, 0u));
                    uint _e133 = n;
                    n = (_e133 + 1u);
                } else {
                    uint _e136 = state;
                    state = (_e136 | 2u);
                }
            }
        }
    }
    while(true) {
        uint _e144 = n;
        uint _e147 = settled;
        if (((_e144 > 0u) && (_e147 < b_1.x))) {
        } else {
            break;
        }
        {
            uint _e151 = n;
            uvec4 _e152 = pop_buf2_(base_2, _e151);
            uint _e153 = n;
            n = (_e153 - 1u);
            uint u = _e152.z;
            uint cost_1 = b_scratch[(costs + u)];
            if ((_e152.x != (cost_1 + _e152.y))) {
                continue;
            }
            uint _e165 = settled;
            settled = (_e165 + 1u);
            if ((u == goal_1)) {
                best = u;
                found = true;
                break;
            }
            uint _e171 = best_guess;
            if ((_e152.y < _e171)) {
                best_guess = _e152.y;
                best = u;
            }
            uint _e177 = b_data[(table + u)];
            step_ = _e177;
            uint end = b_data[((table + u) + 1u)];
            while(true) {
                uint _e185 = step_;
                if ((_e185 < end)) {
                } else {
                    break;
                }
                {
                    uint _e188 = step_;
                    uint v_2 = b_data[_e188];
                    uint _e192 = step_;
                    uint _e196 = b_data[(_e192 + 1u)];
                    next = (cost_1 + _e196);
                    uint _e199 = step_;
                    step_ = (_e199 + 2u);
                    uint _e202 = next;
                    if (!((_e202 < cost_1))) {
                        uint _e207 = next;
                        uint _e208 = none();
                        local = (_e207 == _e208);
                    } else {
                        local = true;
                    }
                    bool _e211 = local;
                    if (_e211) {
                        next = 4294967294u;
                    }
                    uint _e213 = next;
                    uint _e217 = b_scratch[(costs + v_2)];
                    if ((_e213 >= _e217)) {
                        continue;
                    }
                    uint _e222 = next;
                    b_scratch[(costs + v_2)] = _e222;
                    b_scratch[(from + v_2)] = u;
                    uint _e226 = guess_buf1_(how_1, arg_1, goal_1, v_2);
                    uint _e227 = n;
                    if ((_e227 < room)) {
                        uint _e229 = n;
                        uint _e230 = next;
                        push_buf0_(base_2, _e229, uvec4((_e230 + _e226), _e226, v_2, 0u));
                        uint _e234 = n;
                        n = (_e234 + 1u);
                    } else {
                        uint _e237 = state;
                        state = (_e237 | 2u);
                    }
                }
            }
        }
    }
    uint _e242 = none();
    if (((goal_1 != _e242) && (b_1.y == 0u))) {
        uint _e248 = best;
        c_1 = _e248;
        while(true) {
            uint _e250 = c_1;
            uint _e251 = none();
            if ((_e250 != _e251)) {
            } else {
                break;
            }
            {
                uint _e253 = count;
                count = (_e253 + 1u);
                uint _e257 = c_1;
                uint _e260 = b_scratch[(from + _e257)];
                c_1 = _e260;
            }
        }
        uint _e261 = count;
        if ((_e261 > params.info.w)) {
            uint _e265 = state;
            state = (_e265 | 4u);
        } else {
            uint _e268 = count;
            k = _e268;
            uint _e270 = best;
            c_1 = _e270;
            while(true) {
                uint _e271 = c_1;
                uint _e272 = none();
                if ((_e271 != _e272)) {
                } else {
                    break;
                }
                {
                    uint _e274 = k;
                    k = (_e274 - 1u);
                    uint _e281 = k;
                    uint _e284 = c_1;
                    b_path[((i * params.info.w) + _e281)] = _e284;
                    uint _e286 = c_1;
                    uint _e289 = b_scratch[(from + _e286)];
                    c_1 = _e289;
                }
            }
        }
    }
    bool _e294 = found;
    uint _e296 = settled;
    uint _e297 = count;
    uint _e298 = state;
    b_results[i] = uvec4((_e294 ? 1u : 0u), _e296, _e297, _e298);
    return;
}

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 1) readonly buffer Block1 { uint b_values[]; };

)"),
NEMI_COMPUTE_GLSL(R"(layout(std430, binding = 2) buffer Block2 { uint b_steps[]; };

)"),
NEMI_COMPUTE_GLSL(R"(void main() {
    uvec3 id_1 = gl_GlobalInvocationID;
    uint best_1 = 0u;
    uint low = 0u;
    uint high = 0u;
    uint step_1 = 0u;
    Params params = b_params;
    uint i = id_1.x;
    if ((i >= params.info.x)) {
        return;
    }
    uint field = params.extra.x;
    uint here = b_values[(field + i)];
    uint _e13 = none();
    best_1 = _e13;
    uint _e15 = none();
    low = _e15;
    uint _e17 = none();
    high = _e17;
    uint _e21 = b_data[i];
    step_1 = _e21;
    uint end = b_data[(i + 1u)];
    while(true) {
        uint _e28 = step_1;
        if ((_e28 < end)) {
        } else {
            break;
        }
        {
            uint _e32 = step_1;
            uint _e34 = b_data[_e32];
            uint there = b_values[(field + _e34)];
            if ((there < here)) {
                uint _e40 = step_1;
                uint _e44 = b_data[(_e40 + 1u)];
                uint sum = (there + _e44);
                uint carry = ((sum < there) ? 1u : 0u);
                uint _e50 = high;
                uint _e52 = high;
                uint _e54 = low;
                if (((carry < _e50) || ((carry == _e52) && (sum < _e54)))) {
                    high = carry;
                    low = sum;
                    uint _e58 = step_1;
                    uint _e61 = b_data[0];
                    best_1 = ((_e58 - _e61) / 2u);
                }
            }
            uint _e65 = step_1;
            step_1 = (_e65 + 2u);
        }
    }
    uint _e70 = best_1;
    b_steps[i] = _e70;
    return;
}

)")};

inline Kernel search() {
    return {joined(kMetal, {0, 1, 2, 3, 4, 5, 6, 7}),
            joined(kGlsl, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13}), 6};
}

inline Kernel descend() {
    return {joined(kMetal, {0, 1, 2, 8}),
            joined(kGlsl, {0, 1, 14, 15, 7, 8, 16}), 3};
}

} // namespace nemi::compute::cell_search
