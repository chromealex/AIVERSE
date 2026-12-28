// Made by tools/fledge/shaders.py from texture_patterns.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::texture_patterns {

inline constexpr const char* kGlsl = R"(
uint pattern_hash(int x, int y, uint seed) {
    uint h = 0u;
    h = (((uint(x) * 374761393u) + (uint(y) * 668265263u)) + (seed * 2246822519u));
    uint _e14 = h;
    uint _e15 = h;
    h = ((_e14 ^ (_e15 >> 13u)) * 1274126177u);
    uint _e21 = h;
    uint _e22 = h;
    return (_e21 ^ (_e22 >> 16u));
}

int pattern_wrapped(int i, int p) {
    int _e3 = ((i - p * (i / p)) + p);
    return (_e3 - p * (_e3 / p));
}

float pattern_random(int x_1, int y_1, uint seed_1) {
    uint _e3 = pattern_hash(x_1, y_1, seed_1);
    return (float((_e3 & 16777215u)) / 16777215.0);
}

float pattern_noise(vec2 uv, int p_1, uint seed_2) {
    vec2 at = (uv * float(p_1));
    ivec2 cell = ivec2(ivec2(floor(at)));
    vec2 f = (at - vec2(vec2(cell)));
    vec2 t_1 = ((f * f) * (vec2(3.0) - (2.0 * f)));
    int _e19 = pattern_wrapped(cell.x, p_1);
    int _e21 = pattern_wrapped(cell.y, p_1);
    int _e25 = pattern_wrapped((cell.x + 1), p_1);
    int _e29 = pattern_wrapped((cell.y + 1), p_1);
    float _e30 = pattern_random(_e19, _e21, seed_2);
    float _e31 = pattern_random(_e25, _e21, seed_2);
    float _e32 = pattern_random(_e19, _e29, seed_2);
    float _e33 = pattern_random(_e25, _e29, seed_2);
    return (((_e30 + ((_e31 - _e30) * t_1.x)) + ((_e32 - _e30) * t_1.y)) + (((((_e30 - _e31) - _e32) + _e33) * t_1.x) * t_1.y));
}

float pattern_fractal(vec2 uv_1, int p_2, int octaves, uint seed_3) {
    float sum_1 = 0.0;
    float amount = 0.5;
    float norm = 0.0;
    int o = 0;
    bool loop_init = true;
    while(true) {
        if (!loop_init) {
            int _e34 = o;
            o = (_e34 + 1);
        }
        loop_init = false;
        int _e12 = o;
        if ((_e12 < octaves)) {
        } else {
            break;
        }
        {
            float _e14 = sum_1;
            int _e15 = o;
            int _e18 = o;
            float _e23 = pattern_noise(uv_1, (p_2 << uint(_e15)), (seed_3 + (uint(_e18) * 101u)));
            float _e24 = amount;
            sum_1 = (_e14 + (_e23 * _e24));
            float _e27 = norm;
            float _e28 = amount;
            norm = (_e27 + _e28);
            float _e30 = amount;
            amount = (_e30 * 0.5);
        }
    }
    float _e36 = sum_1;
    float _e37 = norm;
    return (_e36 / _e37);
}

float pattern_cells(vec2 uv_2, int p_3, uint seed_4) {
    float best = 2.0;
    int dy = -1;
    int dx = 0;
    vec2 at_1 = (uv_2 * float(p_3));
    ivec2 c_1 = ivec2(ivec2(floor(at_1)));
    bool loop_init_1 = true;
    while(true) {
        if (!loop_init_1) {
            int _e45 = dy;
            dy = (_e45 + 1);
        }
        loop_init_1 = false;
        int _e13 = dy;
        if ((_e13 < 2)) {
        } else {
            break;
        }
        {
            dx = -1;
            bool loop_init_2 = true;
            while(true) {
                if (!loop_init_2) {
                    int _e42 = dx;
                    dx = (_e42 + 1);
                }
                loop_init_2 = false;
                int _e18 = dx;
                if ((_e18 < 2)) {
                } else {
                    break;
                }
                {
                    int _e21 = dx;
                    int x_5 = (c_1.x + _e21);
                    int _e24 = dy;
                    int y_3 = (c_1.y + _e24);
                    int _e26 = pattern_wrapped(x_5, p_3);
                    int _e27 = pattern_wrapped(y_3, p_3);
                    float _e29 = pattern_random(_e26, _e27, seed_4);
                    float _e34 = pattern_random(_e26, _e27, (seed_4 + 971u));
                    vec2 d = (vec2((float(x_5) + _e29), (float(y_3) + _e34)) - at_1);
                    float _e38 = best;
                    best = min(_e38, dot(d, d));
                }
            }
        }
    }
    float _e47 = best;
    return clamp(sqrt(_e47), 0.0, 1.0);
}

float pattern_fract(float x_2) {
    return (x_2 - floor(x_2));
}

float pattern_ramp(float a, float b, float x_3) {
    float t_2 = clamp(((x_3 - a) / (b - a)), 0.0, 1.0);
    return ((t_2 * t_2) * (3.0 - (2.0 * t_2)));
}

vec2 pattern_sample(vec2 uv_3, int kind, int scale, uint seed_5, int size) {
    int n = 0;
    float x_4 = 0.0;
    float y_2 = 0.0;
    float fx = 0.0;
    float fy = 0.0;
    float t = 0.0;
    float shade = 1.0;
    bool local = false;
    float rivet = 0.0;
    int a_1 = 0;
    int b_1 = 0;
    float first_1 = 1000000000.0;
    float second_1 = 1000000000.0;
    int bi = 0;
    int bj = 0;
    int dj = -1;
    int di = 0;
    int bi_1 = 0;
    int bj_1 = -1000000;
    float near = 1.0;
    int dj_1 = -2;
    int di_1 = 0;
    n = scale;
    float u = uv_3.x;
    float v_1 = uv_3.y;
    int _e8 = n;
    x_4 = (u * float(_e8));
    int _e12 = n;
    y_2 = (v_1 * float(_e12));
    float _e16 = x_4;
    int ix = int(floor(_e16));
    float _e19 = y_2;
    int iy = int(floor(_e19));
    float _e22 = x_4;
    float _e23 = pattern_fract(_e22);
    fx = _e23;
    float _e25 = y_2;
    float _e26 = pattern_fract(_e25);
    fy = _e26;
    if ((kind == 1)) {
        int _e36 = n;
        float _e38 = pattern_fractal(uv_3, _e36, 4, seed_5);
        float _e39 = pattern_ramp(0.25, 0.75, _e38);
        t = _e39;
    } else {
        if ((kind == 2)) {
            int _e42 = n;
            float edge = (float(_e42) / float(size));
            float _e50 = fx;
            float _e51 = pattern_ramp((0.5 - edge), (0.5 + edge), _e50);
            float _e55 = fx;
            float _e56 = pattern_ramp((1.0 - edge), 1.0, _e55);
            t = (1.0 - (_e51 * (1.0 - _e56)));
        } else {
            if ((kind == 3)) {
                t = float(((ix + iy) & 1));
                float _e68 = pattern_random(ix, iy, seed_5);
                shade = (1.0 + ((_e68 - 0.5) * 0.15));
            } else {
                if (((kind == 4) || (kind == 5))) {
                    int _e80 = n;
                    int _e81 = n;
                    int columns = ((kind == 4) ? max(1, (_e81 / 2)) : _e80);
                    float bx = ((u * float(columns)) + (((kind == 4) && ((iy & 1) != 0)) ? 0.5 : 0.0));
                    float _e102 = pattern_fract(bx);
                    int _e108 = n;
                    float _e113 = fy;
                    float _e114 = fy;
                    float _e119 = pattern_ramp(0.045, 0.075, min(((min(_e102, (1.0 - _e102)) * float(_e108)) / float(columns)), min(_e113, (1.0 - _e114))));
                    t = (1.0 - _e119);
                    int _e122 = n;
                    float _e128 = pattern_fractal(uv_3, (_e122 * 4), 3, (seed_5 + 7u));
                    float grain = ((_e128 - 0.5) * 0.12);
                    int _e135 = pattern_wrapped(int(floor(bx)), columns);
                    float _e136 = pattern_random(_e135, iy, seed_5);
                    shade = ((1.0 + ((_e136 - 0.5) * 0.3)) + grain);
                } else {
                    if ((kind == 6)) {
                        float _e150 = pattern_random((ix / 2), iy, (seed_5 + 3u));
                        bool wide = (_e150 > 0.5);
                        if (!(wide)) {
                            float _e160 = pattern_random(ix, (iy / 2), (seed_5 + 5u));
                            local = (_e160 > 0.6);
                        } else {
                            local = false;
                        }
                        bool tall = local;
                        if (wide) {
                            float _e165 = fx;
                            fx = ((_e165 + float((ix & 1))) * 0.5);
                        }
                        if (tall) {
                            float _e172 = fy;
                            fy = ((_e172 + float((iy & 1))) * 0.5);
                        }
                        float sx = (wide ? 0.5 : 1.0);
                        float sy = (tall ? 0.5 : 1.0);
                        float _e187 = fx;
                        float _e188 = fx;
                        float _e193 = fy;
                        float _e194 = fy;
                        float _e200 = pattern_ramp(0.015, 0.03, min((min(_e187, (1.0 - _e188)) / sx), (min(_e193, (1.0 - _e194)) / sy)));
                        t = (1.0 - _e200);
                        bool loop_init_3 = true;
                        while(true) {
                            if (!loop_init_3) {
                                int _e254 = a_1;
                                a_1 = (_e254 + 1);
                            }
                            loop_init_3 = false;
                            int _e208 = a_1;
                            if ((_e208 < 2)) {
                            } else {
                                break;
                            }
                            {
                                b_1 = 0;
                                bool loop_init_4 = true;
                                while(true) {
                                    if (!loop_init_4) {
                                        int _e251 = b_1;
                                        b_1 = (_e251 + 1);
                                    }
                                    loop_init_4 = false;
                                    int _e213 = b_1;
                                    if ((_e213 < 2)) {
                                    } else {
                                        break;
                                    }
                                    {
                                        int _e221 = a_1;
                                        float cx = ((_e221 == 0) ? (0.08 * sx) : (1.0 - (0.08 * sx)));
                                        int _e231 = b_1;
                                        float cy = ((_e231 == 0) ? (0.08 * sy) : (1.0 - (0.08 * sy)));
                                        float _e235 = rivet;
                                        float _e238 = fx;
                                        float _e241 = fy;
                                        float _e246 = pattern_ramp(0.02, 0.035, length(vec2(((_e238 - cx) / sx), ((_e241 - cy) / sy))));
                                        rivet = max(_e235, (1.0 - _e246));
                                    }
                                }
                            }
                        }
                        int _e256 = n;
                        float _e262 = pattern_fractal(uv_3, (_e256 * 8), 2, (seed_5 + 11u));
                        float scratches = ((_e262 - 0.5) * 0.08);
                        float _e273 = pattern_random((wide ? (ix / 2) : ix), (tall ? (iy / 2) : iy), seed_5);
                        float _e280 = rivet;
                        shade = (((1.0 + ((_e273 - 0.5) * 0.3)) + (_e280 * 0.25)) + scratches);
                    } else {
                        if ((kind == 7)) {
                            int _e290 = n;
                            float _e294 = pattern_fractal(vec2((u * 0.0625), v_1), (_e290 * 16), 3, seed_5);
                            int _e297 = n;
                            float _e303 = pattern_fractal(uv_3, (_e297 * 2), 2, (seed_5 + 9u));
                            float streak = ((_e294 * 0.7) + (_e303 * 0.3));
                            shade = (1.0 + ((streak - 0.5) * 0.3));
                        } else {
                            if ((kind == 8)) {
                                int _e315 = n;
                                int planks = max(1, (_e315 / 2));
                                float py = (v_1 * float(planks));
                                int plank = int(floor(py));
                                float _e324 = pattern_fract(py);
                                float _e329 = pattern_fractal(uv_3, 4, 3, (seed_5 + uint(plank)));
                                float warp = (_e329 * 3.0);
                                float _e336 = pattern_random(plank, 0, seed_5);
                                float _e340 = pattern_fract((((_e324 + warp) * 6.0) + (_e336 * 4.0)));
)"
R"(                                float _e348 = pattern_fractal(vec2((u * 0.125), v_1), 64, 2, (seed_5 + 21u));
                                float _e351 = pattern_ramp(0.6, 1.0, _e340);
                                t = clamp(((_e351 * 0.7) + ((_e348 - 0.5) * 0.6)), 0.0, 1.0);
                                float _e367 = pattern_ramp(0.0, 0.04, min(_e324, (1.0 - _e324)));
                                float _e373 = pattern_random(plank, 1, seed_5);
                                shade = ((0.75 + (0.25 * _e367)) * (1.0 + ((_e373 - 0.5) * 0.3)));
                            } else {
                                if ((kind == 9)) {
                                    int _e383 = n;
                                    float _e389 = pattern_fractal(uv_3, max(1, (_e383 / 2)), 3, seed_5);
                                    t = float(min(max(int((((_e389 - 0.3) / 0.4) * 3.0)), 0), 2));
                                } else {
                                    if ((kind == 10)) {
                                        t = v_1;
                                    } else {
                                        if ((kind == 11)) {
                                            float _e407 = fx;
                                            float _e410 = fy;
                                            float _e415 = pattern_ramp(0.22, 0.25, length(vec2((_e407 - 0.5), (_e410 - 0.5))));
                                            t = (1.0 - _e415);
                                        } else {
                                            if ((kind == 12)) {
                                                int _e420 = n;
                                                n = max(2, _e420);
                                                int _e423 = n;
                                                int rows = max(2, (int(floor((((float(_e423) * 1.1547) / 2.0) + 0.5))) * 2));
                                                int _e437 = n;
                                                x_4 = (u * float(_e437));
                                                y_2 = (v_1 * float(rows));
                                                int _e445 = n;
                                                float ys = ((0.866 * float(rows)) / (float(_e445) * 1.1547));
                                                bool loop_init_5 = true;
                                                while(true) {
                                                    if (!loop_init_5) {
                                                        int _e506 = dj;
                                                        dj = (_e506 + 1);
                                                    }
                                                    loop_init_5 = false;
                                                    int _e461 = dj;
                                                    if ((_e461 < 2)) {
                                                    } else {
                                                        break;
                                                    }
                                                    {
                                                        di = -1;
                                                        bool loop_init_6 = true;
                                                        while(true) {
                                                            if (!loop_init_6) {
                                                                int _e503 = di;
                                                                di = (_e503 + 1);
                                                            }
                                                            loop_init_6 = false;
                                                            int _e466 = di;
                                                            if ((_e466 < 2)) {
                                                            } else {
                                                                break;
                                                            }
                                                            {
                                                                float _e468 = y_2;
                                                                int _e471 = dj;
                                                                int j = (int(floor(_e468)) + _e471);
                                                                float _e473 = x_4;
                                                                int _e476 = di;
                                                                int i_1 = (int(floor(_e473)) + _e476);
                                                                float cx_1 = (float(i_1) + (((j & 1) != 0) ? 1.0 : 0.5));
                                                                float _e487 = x_4;
                                                                float _e489 = y_2;
                                                                float d_1 = length(vec2((_e487 - cx_1), ((_e489 - (float(j) + 0.5)) * ys)));
                                                                float _e497 = first_1;
                                                                if ((d_1 < _e497)) {
                                                                    float _e499 = first_1;
                                                                    second_1 = _e499;
                                                                    first_1 = d_1;
                                                                    bi = i_1;
                                                                    bj = j;
                                                                } else {
                                                                    float _e500 = second_1;
                                                                    if ((d_1 < _e500)) {
                                                                        second_1 = d_1;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                                float _e510 = second_1;
                                                float _e511 = first_1;
                                                float _e515 = pattern_ramp(0.03, 0.06, ((_e510 - _e511) * 0.5));
                                                t = (1.0 - _e515);
                                                int _e518 = bi;
                                                int _e519 = n;
                                                int _e520 = pattern_wrapped(_e518, _e519);
                                                int _e521 = bj;
                                                int _e522 = pattern_wrapped(_e521, rows);
                                                float _e523 = pattern_random(_e520, _e522, seed_5);
                                                shade = (1.0 + ((_e523 - 0.5) * 0.15));
                                            } else {
                                                if ((kind == 13)) {
                                                    int _e532 = n;
                                                    int rows_1 = (_e532 * 2);
                                                    y_2 = (v_1 * float(rows_1));
                                                    bool loop_init_7 = true;
                                                    while(true) {
                                                        if (!loop_init_7) {
                                                            int _e596 = dj_1;
                                                            dj_1 = (_e596 + 1);
                                                        }
                                                        loop_init_7 = false;
                                                        int _e546 = dj_1;
                                                        if ((_e546 < 2)) {
                                                        } else {
                                                            break;
                                                        }
                                                        {
                                                            di_1 = -1;
                                                            bool loop_init_8 = true;
                                                            while(true) {
                                                                if (!loop_init_8) {
                                                                    int _e593 = di_1;
                                                                    di_1 = (_e593 + 1);
                                                                }
                                                                loop_init_8 = false;
                                                                int _e551 = di_1;
                                                                if ((_e551 < 2)) {
                                                                } else {
                                                                    break;
                                                                }
                                                                {
                                                                    float _e553 = y_2;
                                                                    int _e556 = dj_1;
                                                                    int j_1 = (int(floor(_e553)) + _e556);
                                                                    float _e558 = x_4;
                                                                    int _e561 = di_1;
                                                                    int i_2 = (int(floor(_e558)) + _e561);
                                                                    float cx_2 = (float(i_2) + (((j_1 & 1) != 0) ? 1.0 : 0.5));
                                                                    float _e572 = x_4;
                                                                    float _e574 = y_2;
                                                                    float d_2 = length(vec2((_e572 - cx_2), ((_e574 - float(j_1)) * 0.5)));
                                                                    int _e583 = bj_1;
                                                                    int _e585 = bj_1;
                                                                    float _e587 = near;
                                                                    if (((d_2 < 0.62) && ((j_1 > _e583) || ((j_1 == _e585) && (d_2 < _e587))))) {
                                                                        bj_1 = j_1;
                                                                        bi_1 = i_2;
                                                                        near = d_2;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                    int _e598 = bj_1;
                                                    if ((_e598 == -1000000)) {
                                                        t = 1.0;
                                                    } else {
                                                        float _e604 = near;
)"
R"(                                                        float _e605 = pattern_ramp(0.5084, 0.62, _e604);
                                                        t = _e605;
                                                        int _e606 = bi_1;
                                                        int _e607 = n;
                                                        int _e608 = pattern_wrapped(_e606, _e607);
                                                        int _e609 = bj_1;
                                                        int _e610 = pattern_wrapped(_e609, rows_1);
                                                        float _e611 = pattern_random(_e608, _e610, seed_5);
                                                        shade = (1.0 + ((_e611 - 0.5) * 0.3));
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
    }
    float _e618 = t;
    float _e619 = shade;
    return vec2(_e618, _e619);
}

vec3 pattern_value(vec2 uv_4, int kind_1, int scale_1, uint seed_6, int size_1, bool mask, vec3 a_2, vec3 b_2, vec3 c) {
    vec3 v = vec3(0.0);
    vec2 _e9 = pattern_sample(uv_4, kind_1, scale_1, seed_6, size_1);
    v = vec3(_e9.x);
    if (mask) {
        if ((kind_1 == 9)) {
            v = vec3(((_e9.x == 1.0) ? 1.0 : 0.0));
        }
    } else {
        if ((kind_1 == 9)) {
            v = c;
            if ((_e9.x == 0.0)) {
                v = a_2;
            }
            if ((_e9.x == 1.0)) {
                v = b_2;
            }
        } else {
            v = (a_2 + ((b_2 - a_2) * clamp(_e9.x, 0.0, 1.0)));
        }
        vec3 _e37 = v;
        v = (_e37 * max(0.0, _e9.y));
    }
    vec3 _e42 = v;
    return (floor(((clamp(_e42, vec3(0.0), vec3(1.0)) * 255.0) + vec3(0.5))) / vec3(255.0));
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
uint pattern_hash(int x, int y, uint seed) {
    uint h = ((uint(x) * 374761393u) + (uint(y) * 668265263u)) + (seed * 2246822519u);
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

int pattern_wrapped(int i, int p) {
    return ((i % p) + p) % p;
}

float pattern_random(int x, int y, uint seed) {
    return float(pattern_hash(x, y, seed) & 16777215u) / 16777215.0f;
}

float pattern_noise(float2 uv, int p, uint seed) {
    float2 at = uv * float(p);
    int2 cell = int2(int2(floor(at)));
    float2 f = at - float2(float2(cell));
    float2 t = f * f * (3.0f - 2.0f * f);
    int x = pattern_wrapped(cell.x, p);
    int y = pattern_wrapped(cell.y, p);
    int x1 = pattern_wrapped(cell.x + 1, p);
    int y1 = pattern_wrapped(cell.y + 1, p);
    float a = pattern_random(x, y, seed);
    float b = pattern_random(x1, y, seed);
    float c = pattern_random(x, y1, seed);
    float d = pattern_random(x1, y1, seed);
    return a + (b - a) * t.x + (c - a) * t.y + (a - b - c + d) * t.x * t.y;
}

float pattern_fractal(float2 uv, int p, int octaves, uint seed) {
    float sum = 0.0f;
    float amount = 0.5f;
    float norm = 0.0f;
    for (int o = 0, o_end1 = octaves; o < o_end1; o++) {
        sum += pattern_noise(uv, p << o, seed + (uint(o) * 101u)) * amount;
        norm += amount;
        amount *= 0.5f;
    }
    return sum / norm;
}

float pattern_cells(float2 uv, int p, uint seed) {
    float2 at = uv * float(p);
    int2 c = int2(int2(floor(at)));
    float best = 2.0f;
    for (int dy = (-1), dy_end2 = 2; dy < dy_end2; dy++) {
        for (int dx = (-1), dx_end3 = 2; dx < dx_end3; dx++) {
            int x = c.x + dx;
            int y = c.y + dy;
            int wx = pattern_wrapped(x, p);
            int wy = pattern_wrapped(y, p);
            float2 d = float2(float(x) + pattern_random(wx, wy, seed), float(y) + pattern_random(wx, wy, seed + 971u)) - at;
            best = min(best, dot(d, d));
        }
    }
    return clamp(sqrt(best), 0.0f, 1.0f);
}

float pattern_fract(float x) {
    return x - floor(x);
}

float pattern_ramp(float a, float b, float x) {
    float t = clamp((x - a) / (b - a), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

float2 pattern_sample(float2 uv, int kind, int scale, uint seed, int size_) {
    int n = scale;
    float u = uv.x;
    float v = uv.y;
    float x = u * float(n);
    float y = v * float(n);
    int ix = int(floor(x));
    int iy = int(floor(y));
    float fx = pattern_fract(x);
    float fy = pattern_fract(y);
    float t = 0.0f;
    float shade = 1.0f;
    if (kind == 1) {
        t = pattern_ramp(0.25f, 0.75f, pattern_fractal(uv, n, 4, seed));
    } else if (kind == 2) {
        float edge = float(n) / float(size_);
        t = 1.0f - pattern_ramp(0.5f - edge, 0.5f + edge, fx) * (1.0f - pattern_ramp(1.0f - edge, 1.0f, fx));
    } else if (kind == 3) {
        t = float((ix + iy) & 1);
        shade = 1.0f + (pattern_random(ix, iy, seed) - 0.5f) * 0.15f;
    } else if ((kind == 4) || (kind == 5)) {
        int columns = select(n, max(1, n / 2), kind == 4);
        float bx = u * float(columns) + select(0.0f, 0.5f, (kind == 4) && ((iy & 1) != 0));
        float f = pattern_fract(bx);
        t = 1.0f - pattern_ramp(0.045f, 0.075f, min(min(f, 1.0f - f) * float(n) / float(columns), min(fy, 1.0f - fy)));
        float grain = (pattern_fractal(uv, n * 4, 3, seed + 7u) - 0.5f) * 0.12f;
        shade = 1.0f + (pattern_random(pattern_wrapped(int(floor(bx)), columns), iy, seed) - 0.5f) * 0.3f + grain;
    } else if (kind == 6) {
        bool wide = pattern_random(ix / 2, iy, seed + 3u) > 0.5f;
        bool tall = (!wide) && (pattern_random(ix, iy / 2, seed + 5u) > 0.6f);
        if (wide) {
            fx = (fx + float(ix & 1)) * 0.5f;
        }
        if (tall) {
            fy = (fy + float(iy & 1)) * 0.5f;
        }
        float sx = select(1.0f, 0.5f, wide);
        float sy = select(1.0f, 0.5f, tall);
        t = 1.0f - pattern_ramp(0.015f, 0.03f, min(min(fx, 1.0f - fx) / sx, min(fy, 1.0f - fy) / sy));
        float rivet = 0.0f;
        for (int a = 0, a_end4 = 2; a < a_end4; a++) {
            for (int b = 0, b_end5 = 2; b < b_end5; b++) {
                float cx = select(1.0f - 0.08f * sx, 0.08f * sx, a == 0);
                float cy = select(1.0f - 0.08f * sy, 0.08f * sy, b == 0);
                rivet = max(rivet, 1.0f - pattern_ramp(0.02f, 0.035f, length(float2((fx - cx) / sx, (fy - cy) / sy))));
            }
        }
        float scratches = (pattern_fractal(uv, n * 8, 2, seed + 11u) - 0.5f) * 0.08f;
        shade = 1.0f + (pattern_random(select(ix, ix / 2, wide), select(iy, iy / 2, tall), seed) - 0.5f) * 0.3f + rivet * 0.25f + scratches;
    } else if (kind == 7) {
        float streak = pattern_fractal(float2(u * 0.0625f, v), n * 16, 3, seed) * 0.7f + pattern_fractal(uv, n * 2, 2, seed + 9u) * 0.3f;
        shade = 1.0f + (streak - 0.5f) * 0.3f;
    } else if (kind == 8) {
        int planks = max(1, n / 2);
        float py = v * float(planks);
        int plank = int(floor(py));
        float f = pattern_fract(py);
        float warp = pattern_fractal(uv, 4, 3, seed + uint(plank)) * 3.0f;
        float rings = pattern_fract((f + warp) * 6.0f + pattern_random(plank, 0, seed) * 4.0f);
        float grain = pattern_fractal(float2(u * 0.125f, v), 64, 2, seed + 21u);
        t = clamp(pattern_ramp(0.6f, 1.0f, rings) * 0.7f + (grain - 0.5f) * 0.6f, 0.0f, 1.0f);
        float gap = pattern_ramp(0.0f, 0.04f, min(f, 1.0f - f));
        shade = (0.75f + 0.25f * gap) * (1.0f + (pattern_random(plank, 1, seed) - 0.5f) * 0.3f);
    } else if (kind == 9) {
        t = float(clamp(int((pattern_fractal(uv, max(1, n / 2), 3, seed) - 0.3f) / (0.7f - 0.3f) * 3.0f), 0, 2));
    } else if (kind == 10) {
        t = v;
    } else if (kind == 11) {
        t = 1.0f - pattern_ramp(0.22f, 0.25f, length(float2(fx - 0.5f, fy - 0.5f)));
    } else if (kind == 12) {
        n = max(2, n);
        int rows = max(2, int(floor(float(n) * 1.1547f / 2.0f + 0.5f)) * 2);
        x = u * float(n);
        y = v * float(rows);
        float ys = 0.866f * float(rows) / (float(n) * 1.1547f);
        float first = 1000000000.0f;
        float second = 1000000000.0f;
        int bi = 0;
        int bj = 0;
        for (int dj = (-1), dj_end6 = 2; dj < dj_end6; dj++) {
            for (int di = (-1), di_end7 = 2; di < di_end7; di++) {
                int j = int(floor(y)) + dj;
                int i = int(floor(x)) + di;
                float cx = float(i) + select(0.5f, 1.0f, (j & 1) != 0);
                float d = length(float2(x - cx, (y - (float(j) + 0.5f)) * ys));
                if (d < first) {
                    second = first;
                    first = d;
                    bi = i;
                    bj = j;
                } else if (d < second) {
                    second = d;
                }
            }
        }
        t = 1.0f - pattern_ramp(0.03f, 0.06f, (second - first) * 0.5f);
        shade = 1.0f + (pattern_random(pattern_wrapped(bi, n), pattern_wrapped(bj, rows), seed) - 0.5f) * 0.15f;
    } else if (kind == 13) {
        int rows = n * 2;
        y = v * float(rows);
        int bi = 0;
        int bj = -1000000;
        float near = 1.0f;
        for (int dj = (-2), dj_end8 = 2; dj < dj_end8; dj++) {
            for (int di = (-1), di_end9 = 2; di < di_end9; di++) {
                int j = int(floor(y)) + dj;
                int i = int(floor(x)) + di;
                float cx = float(i) + select(0.5f, 1.0f, (j & 1) != 0);
                float d = length(float2(x - cx, (y - float(j)) * 0.5f));
                if ((d < 0.62f) && ((j > bj) || ((j == bj) && (d < near)))) {
                    bj = j;
                    bi = i;
                    near = d;
                }
            }
        }
        if (bj == (-1000000)) {
            t = 1.0f;
        } else {
            t = pattern_ramp(0.62f * 0.82f, 0.62f, near);
            shade = 1.0f + (pattern_random(pattern_wrapped(bi, n), pattern_wrapped(bj, rows), seed) - 0.5f) * 0.3f;
        }
    }
    return float2(t, shade);
}

float3 pattern_value(float2 uv, int kind, int scale, uint seed, int size_, bool mask, float3 a, float3 b, float3 c) {
    float2 s = pattern_sample(uv, kind, scale, seed, size_);
    float3 v = float3(s.x);
    if (mask) {
        if (kind == 9) {
            v = float3(select(0.0f, 1.0f, s.x == 1.0f));
        }
    } else {
        if (kind == 9) {
            v = c;
            if (s.x == 0.0f) {
                v = a;
            }
            if (s.x == 1.0f) {
                v = b;
            }
        } else {
            v = a + (b - a) * clamp(s.x, 0.0f, 1.0f);
        }
        v = v * max(0.0f, s.y);
    }
    return floor(clamp(v, float3(0.0f), float3(1.0f)) * 255.0f + 0.5f) / 255.0f;
}
)");

} // namespace nemi::render::texture_patterns
