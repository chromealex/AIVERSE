// Made by tools/fledge/shaders.py from macro_morph.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::macro_morph {

inline constexpr const char* kGlsl = R"(
uint morph_mixed(uint a) {
    uint x = 0u;
    x = a;
    uint _e2 = x;
    uint _e3 = x;
    x = ((_e2 ^ (_e3 >> 16u)) * 2146121005u);
    uint _e9 = x;
    uint _e10 = x;
    x = ((_e9 ^ (_e10 >> 15u)) * 2221713035u);
    uint _e16 = x;
    uint _e17 = x;
    return (_e16 ^ (_e17 >> 16u));
}

int morph_wrapped(int x_1, int n) {
    int _e3 = ((x_1 - n * (x_1 / n)) + n);
    return (_e3 - n * (_e3 / n));
}

float morph_random(int x_2, int y, int period_u, int period_v, uint seed, uint channel) {
    int _e6 = morph_wrapped(x_2, period_u);
    uint _e8 = morph_mixed(uint(_e6));
    int _e10 = morph_wrapped(y, period_v);
    uint _e14 = morph_mixed((uint(_e10) ^ 2839729435u));
    uint _e16 = morph_mixed(channel);
    uint _e18 = morph_mixed((((seed ^ _e8) ^ _e14) ^ _e16));
    return (float((_e18 >> 8u)) * 5.960465e-8);
}

float morph_fract(float x_3) {
    return (x_3 - floor(x_3));
}

float morph_field(vec2 uv, int kind, int period_u_1, int period_v_1, float width, float jitter, float density, uint seed_1, bool along_u, float fade) {
    float mask = 0.0;
    int k = -1;
    bool local = false;
    float shift = 0.0;
    float ridge = 0.0;
    float first_1 = 10.0;
    float second_1 = 10.0;
    int dy = 0;
    int dx = 0;
    bool local_1 = false;
    float shape = 0.0;
    float _e11 = morph_fract(uv.x);
    float x_4 = (_e11 * float(period_u_1));
    float _e15 = morph_fract(uv.y);
    float y_1 = (_e15 * float(period_v_1));
    if ((fade <= 0.0)) {
        return 0.0;
    }
    int ix = int(floor(x_4));
    int iy = int(floor(y_1));
    float fx = (x_4 - float(ix));
    float fy = (y_1 - float(iy));
    if ((((kind == 1) || (kind == 3)) || (kind == 7))) {
        float along = (along_u ? x_4 : y_1);
        float across = (along_u ? y_1 : x_4);
        int row = int(floor(across));
        bool loop_init = true;
        while(true) {
            if (!loop_init) {
                int _e143 = k;
                k = (_e143 + 1);
            }
            loop_init = false;
            int _e46 = k;
            if ((_e46 < 2)) {
            } else {
                break;
            }
            {
                int _e48 = k;
                int r = (row + _e48);
                int a_1 = (along_u ? 0 : r);
                int b = (along_u ? r : 0);
                if ((density < 1.0)) {
                    float _e59 = morph_random(a_1, b, period_u_1, period_v_1, seed_1, 0u);
                    local = (_e59 >= density);
                } else {
                    local = false;
                }
                bool _e62 = local;
                if (_e62) {
                    continue;
                }
                float _e67 = morph_random(a_1, b, period_u_1, period_v_1, seed_1, 1u);
                float center = ((float(r) + 0.5) + (((_e67 - 0.5) * jitter) * 0.5));
                float _e74 = morph_fract(along);
                float wave = (abs((_e74 - 0.5)) * 2.0);
                shift = 0.0;
                if ((kind == 3)) {
                    shift = (0.35 * wave);
                }
                if ((kind == 1)) {
                    shift = ((0.12 * jitter) * wave);
                }
                float _e92 = shift;
                ridge = (1.0 - smoothstep(0.0, width, abs(((across - center) - _e92))));
                if ((kind == 3)) {
                    float _e102 = ridge;
                    float _e106 = shift;
                    ridge = max(_e102, ((1.0 - smoothstep(0.0, (width * 0.65), abs(((across - center) + _e106)))) * 0.75));
                }
                if ((kind == 7)) {
                    int part = int(floor(along));
                    float _e123 = morph_random((along_u ? part : r), (along_u ? r : part), period_u_1, period_v_1, seed_1, 2u);
                    float long_ = (0.24 + (0.24 * _e123));
                    float _e128 = ridge;
                    float _e131 = morph_fract(along);
                    ridge = (_e128 * (1.0 - smoothstep((long_ * 0.65), long_, abs((_e131 - 0.5)))));
                }
                float _e139 = mask;
                float _e140 = ridge;
                mask = max(_e139, _e140);
            }
        }
    } else {
        int reach = ((((kind != 2) && (kind != 4)) && ((width + (jitter * 0.25)) < 0.5)) ? 0 : 1);
        int dy_end2_ = (reach + 1);
        dy = -(reach);
        bool loop_init_1 = true;
        while(true) {
            if (!loop_init_1) {
                int _e274 = dy;
                dy = (_e274 + 1);
            }
            loop_init_1 = false;
            int _e167 = dy;
            if ((_e167 < dy_end2_)) {
            } else {
                break;
            }
            {
                int dx_end3_ = (reach + 1);
                dx = -(reach);
                bool loop_init_2 = true;
                while(true) {
                    if (!loop_init_2) {
                        int _e271 = dx;
                        dx = (_e271 + 1);
                    }
                    loop_init_2 = false;
                    int _e173 = dx;
                    if ((_e173 < dx_end3_)) {
                    } else {
                        break;
                    }
                    {
                        int _e175 = dx;
                        int a_2 = (ix + _e175);
                        int _e177 = dy;
                        int b_1 = (iy + _e177);
                        int _e179 = dx;
                        float _e184 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 1u);
                        float cx = (((float(_e179) + 0.5) + (((_e184 - 0.5) * jitter) * 0.5)) - fx);
                        int _e192 = dy;
                        float _e197 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 2u);
                        float cy = (((float(_e192) + 0.5) + (((_e197 - 0.5) * jitter) * 0.5)) - fy);
                        float d = sqrt(((cx * cx) + (cy * cy)));
                        float _e209 = first_1;
                        if ((d < _e209)) {
                            float _e211 = first_1;
                            second_1 = _e211;
                            first_1 = d;
                        } else {
                            float _e212 = second_1;
                            second_1 = min(_e212, d);
                        }
                        if (((kind == 2) || (kind == 4))) {
                            continue;
                        }
                        if ((density < 1.0)) {
                            float _e224 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 0u);
                            local_1 = (_e224 >= density);
                        } else {
                            local_1 = false;
                        }
                        bool _e227 = local_1;
                        if (_e227) {
                            continue;
                        }
                        float _e229 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 3u);
                        float radius = (width * (0.6 + (0.4 * _e229)));
                        float q = (d / radius);
                        shape = sqrt(max(0.0, (1.0 - (q * q))));
                        if ((kind == 6)) {
                            shape = max(0.0, (1.0 - ((abs(cx) + abs(cy)) / radius)));
                        }
                        if ((kind == 5)) {
                            shape = max(0.0, (1.0 - (q * q)));
                        }
                        float _e260 = mask;
                        float _e261 = shape;
                        float _e263 = morph_random(a_2, b_1, period_u_1, period_v_1, seed_1, 4u);
                        mask = max(_e260, (_e261 * (0.55 + (0.45 * _e263))));
                    }
                }
            }
        }
        if (((kind == 2) || (kind == 4))) {
            float _e281 = second_1;
            float _e282 = first_1;
            float inside = smoothstep(0.0, width, max(0.0, (_e281 - _e282)));
            mask = (((kind == 2) ? inside : (1.0 - inside)) * density);
        }
    }
    float _e294 = mask;
    return clamp((_e294 * fade), 0.0, 1.0);
}

float morph(vec2 uv_1, int kind_1, int period_u_2, int period_v_2, float width_1, float jitter_1, float density_1, uint seed_2, bool along_u_1, int resolution) {
    float fade_1 = smoothstep(1.0, 3.0, (((float(resolution) / float(max(period_u_2, period_v_2))) * width_1) * 2.0));
    float _e20 = morph_field(uv_1, kind_1, period_u_2, period_v_2, width_1, jitter_1, density_1, seed_2, along_u_1, fade_1);
    return _e20;
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
uint morph_mixed(uint a) {
    uint x = a;
    x = (x ^ (x >> 16)) * 2146121005u;
    x = (x ^ (x >> 15)) * 2221713035u;
    return x ^ (x >> 16);
}

int morph_wrapped(int x, int n) {
    return ((x % n) + n) % n;
}

float morph_random(int x, int y, int period_u, int period_v, uint seed, uint channel) {
    uint h = morph_mixed(((seed ^ morph_mixed(uint(morph_wrapped(x, period_u)))) ^ morph_mixed(uint(morph_wrapped(y, period_v)) ^ 2839729435u)) ^ morph_mixed(channel));
    return float(h >> 8) * (1.0f / 16777215.0f);
}

float morph_fract(float x) {
    return x - floor(x);
}

float morph_field(float2 uv, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, float fade) {
    float x = morph_fract(uv.x) * float(period_u);
    float y = morph_fract(uv.y) * float(period_v);
    if (fade <= 0.0f) {
        return 0.0f;
    }
    int ix = int(floor(x));
    int iy = int(floor(y));
    float fx = x - float(ix);
    float fy = y - float(iy);
    float mask = 0.0f;
    if (((kind == 1) || (kind == 3)) || (kind == 7)) {
        float along = select(y, x, along_u);
        float across = select(x, y, along_u);
        int row = int(floor(across));
        for (int k = (-1), k_end1 = 2; k < k_end1; k++) {
            int r = row + k;
            int a = select(r, 0, along_u);
            int b = select(0, r, along_u);
            if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                continue;
            }
            float center = float(r) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f;
            float wave = abs(morph_fract(along) - 0.5f) * 2.0f;
            float shift = 0.0f;
            if (kind == 3) {
                shift = 0.35f * wave;
            }
            if (kind == 1) {
                shift = 0.12f * jitter * wave;
            }
            float ridge = 1.0f - smoothstep(0.0f, width, abs(across - center - shift));
            if (kind == 3) {
                ridge = max(ridge, (1.0f - smoothstep(0.0f, width * 0.65f, abs(across - center + shift))) * 0.75f);
            }
            if (kind == 7) {
                int part = int(floor(along));
                float long_ = 0.24f + 0.24f * morph_random(select(r, part, along_u), select(part, r, along_u), period_u, period_v, seed, 2u);
                ridge *= 1.0f - smoothstep(long_ * 0.65f, long_, abs(morph_fract(along) - 0.5f));
            }
            mask = max(mask, ridge);
        }
    } else {
        float first = 10.0f;
        float second = 10.0f;
        int reach = select(1, 0, ((kind != 2) && (kind != 4)) && (width + jitter * 0.25f < 0.5f));
        for (int dy = (-reach), dy_end2 = (reach + 1); dy < dy_end2; dy++) {
            for (int dx = (-reach), dx_end3 = (reach + 1); dx < dx_end3; dx++) {
                int a = ix + dx;
                int b = iy + dy;
                float cx = float(dx) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 1u) - 0.5f) * jitter * 0.5f - fx;
                float cy = float(dy) + 0.5f + (morph_random(a, b, period_u, period_v, seed, 2u) - 0.5f) * jitter * 0.5f - fy;
                float d = sqrt(cx * cx + cy * cy);
                if (d < first) {
                    second = first;
                    first = d;
                } else {
                    second = min(second, d);
                }
                if ((kind == 2) || (kind == 4)) {
                    continue;
                }
                if ((density < 1.0f) && (morph_random(a, b, period_u, period_v, seed, 0u) >= density)) {
                    continue;
                }
                float radius = width * (0.6f + 0.4f * morph_random(a, b, period_u, period_v, seed, 3u));
                float q = d / radius;
                float shape = sqrt(max(0.0f, 1.0f - q * q));
                if (kind == 6) {
                    shape = max(0.0f, 1.0f - (abs(cx) + abs(cy)) / radius);
                }
                if (kind == 5) {
                    shape = max(0.0f, 1.0f - q * q);
                }
                mask = max(mask, shape * (0.55f + 0.45f * morph_random(a, b, period_u, period_v, seed, 4u)));
            }
        }
        if ((kind == 2) || (kind == 4)) {
            float inside = smoothstep(0.0f, width, max(0.0f, second - first));
            mask = select(1.0f - inside, inside, kind == 2) * density;
        }
    }
    return clamp(mask * fade, 0.0f, 1.0f);
}

float morph(float2 uv, int kind, int period_u, int period_v, float width, float jitter, float density, uint seed, bool along_u, int resolution) {
    float fade = smoothstep(1.0f, 3.0f, float(resolution) / float(max(period_u, period_v)) * width * 2.0f);
    return morph_field(uv, kind, period_u, period_v, width, jitter, density, seed, along_u, fade);
}
)");

} // namespace nemi::render::macro_morph
