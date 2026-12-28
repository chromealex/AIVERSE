// Value noise for the "noise" module of particles (internal to engine/fx).
#pragma once
#include <cmath>
#include <cstdint>
#include "../render/Math3D.h"

namespace nemi::fx::detail {

using render::float3;
// 3D value noise in -1..1 per axis ("noise" module): coherent, cheap, no tables.
inline float hash3(int x, int y, int z) {
    uint32_t h = uint32_t(x) * 374761393u + uint32_t(y) * 668265263u + uint32_t(z) * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return float((h ^ (h >> 16)) & 0xffff) / 65535.0f;
}
inline float valueNoise3(float x, float y, float z) {
    int xi = int(std::floor(x)), yi = int(std::floor(y)), zi = int(std::floor(z));
    float fx = x - float(xi), fy = y - float(yi), fz = z - float(zi);
    fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy); fz = fz * fz * (3 - 2 * fz);
    auto layer = [&](int zz) {
        float a = hash3(xi, yi, zz), b = hash3(xi + 1, yi, zz), c = hash3(xi, yi + 1, zz), d = hash3(xi + 1, yi + 1, zz);
        float ab = a + (b - a) * fx, cd = c + (d - c) * fx;
        return ab + (cd - ab) * fy;
    };
    float l0 = layer(zi), l1 = layer(zi + 1);
    return (l0 + (l1 - l0) * fz) * 2 - 1;
}
inline float3 noise3(float3 p) {
    return {valueNoise3(p.x, p.y, p.z), valueNoise3(p.x + 31.4f, p.y + 17.2f, p.z + 5.9f), valueNoise3(p.x + 11.7f, p.y + 43.1f, p.z + 23.3f)};
}

} // namespace nemi::fx::detail
