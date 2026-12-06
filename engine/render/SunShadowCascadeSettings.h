// Shared project/map and renderbench authoring for the existing far sun cascade.
#pragma once
#include "engine/data/Json.h"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>

namespace aiverse::render {
struct SunShadowCascadeSettings {
    float radius = 0.0f;
    int size = 4096;
    int refresh = 1;
};

// Per-key map overrides, including an explicit zero radius to disable the
// project cascade. Validate the entire configuration before touching GPU state.
inline SunShadowCascadeSettings parseSunShadowCascadeSettings(
    const Json& project, const Json& map = Json{}) {
    auto number = [&](const char* key, double fallback) {
        const Json* owner = map.has(key) ? &map : project.has(key) ? &project : nullptr;
        if (!owner) return fallback;
        const auto& value = (*owner)[key];
        const double n = value.toDouble(std::numeric_limits<double>::quiet_NaN());
        if (!value.isNumber() || !std::isfinite(n))
            throw std::runtime_error(std::string("lighting ") + key + " must be a finite number");
        return n;
    };
    const double radius = number("sunShadowCascade", 0);
    const double size = number("sunShadowCascadeSize", 4096);
    const double refresh = number("sunShadowCascadeRefresh", 1);
    if (radius < 0 || radius > 20000)
        throw std::runtime_error("lighting sunShadowCascade must be 0..20000 m");
    if (size != 2048 && size != 4096 && size != 8192)
        throw std::runtime_error("lighting sunShadowCascadeSize must be 2048, 4096 or 8192");
    if (refresh < 1 || refresh > 16 || std::floor(refresh) != refresh)
        throw std::runtime_error("lighting sunShadowCascadeRefresh must be an integer in 1..16 frames");
    return {float(radius), int(size), int(refresh)};
}
} // namespace aiverse::render
