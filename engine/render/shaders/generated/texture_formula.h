// Made by tools/fledge/shaders.py from texture_formula.fdg. Do not edit.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

namespace nemi::render::texture_formula {

inline constexpr const char* kGlsl = R"(
float formula_divide(float a, float b) {
    return (a / ((b < 0.0) ? -(max(-(b), 0.001)) : max(b, 0.001)));
}

float formula_mix(float a_1, float b_1, float t) {
    return (a_1 + ((b_1 - a_1) * t));
}

float formula_root(float a_2) {
    return sqrt(max(a_2, 0.0));
}

float formula_address(float v, bool repeats) {
    return (repeats ? fract(v) : clamp(v, 0.0, 1.0));
}

int formula_wrapped(int x, int n, bool repeats_1) {
    int _e8 = ((x - n * (x / n)) + n);
    return (repeats_1 ? (_e8 - n * (_e8 / n)) : min(max(x, 0), (n - 1)));
}

uint formula_index(int x_1, int y, uint n_1, bool repeats_2) {
    int _e5 = formula_wrapped(y, int(n_1), repeats_2);
    int _e9 = formula_wrapped(x_1, int(n_1), repeats_2);
    return ((uint(_e5) * n_1) + uint(_e9));
}
)";

inline constexpr const char* kMetal = NEMI_MSL_SOURCE(R"(
float formula_divide(float a, float b) {
    return a / select(max(b, 0.001f), -max(-b, 0.001f), b < 0.0f);
}

float formula_mix(float a, float b, float t) {
    return a + (b - a) * t;
}

float formula_root(float a) {
    return sqrt(max(a, 0.0f));
}

float formula_address(float v, bool repeats) {
    return select(clamp(v, 0.0f, 1.0f), fract(v), repeats);
}

int formula_wrapped(int x, int n, bool repeats) {
    return select(clamp(x, 0, n - 1), ((x % n) + n) % n, repeats);
}

uint formula_index(int x, int y, uint n, bool repeats) {
    return (uint(formula_wrapped(y, int(n), repeats)) * n) + uint(formula_wrapped(x, int(n), repeats));
}
)");

} // namespace nemi::render::texture_formula
