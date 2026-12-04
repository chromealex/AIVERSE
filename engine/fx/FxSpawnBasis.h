#pragma once
#include <cmath>
#include "../render/Math3D.h"

namespace aiverse::fx::detail {
using render::float3;
inline void basisFrom(float3 n, float3& t, float3& b) {
    float3 ref = std::fabs(n.y) < 0.99f ? float3{0, 1, 0} : float3{1, 0, 0};
    t = render::normalize(render::cross(ref, n));
    b = render::cross(n, t);
}
} // namespace aiverse::fx::detail
