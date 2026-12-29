// For the .cpp files that send rays to surfaces in Fledge: the types of the engine as those of the library.
#pragma once
#include "MacroAnalytic.h"
#include "MacroRayGrainVisibility.h"
#include "engine/fledge/Call.h"

namespace nemi::render::macro {
inline ::vec2 flat(float2 v) { return {v.x, v.y}; }
inline ::vec3 flat(float3 v) { return {v.x, v.y, v.z}; }
inline ::vec3 flat(const float4& v) { return {v.x, v.y, v.z}; }
inline float3 from(::vec3 v) { return {v.x, v.y, v.z}; }

inline bool took(const GrainAxes& a, RayGrainAxes& out) {
    if (a.good) out = {from(a.u), from(a.v), from(a.normal)};
    return a.good;
}

inline AnalyticHit hitOf(const GrainMeet& m) {
    if (!m.hit) return {};
    return {true, m.at, from(m.normal), m.seen, m.u, m.v, {m.x, m.y}, m.foot};
}

inline TriangleRay rayAt(const GiGpuBvhTri& t, const std::array<float2, 3>& uv, float3 direction, float u, float v, float at, float most, float2 cone) {
    return {flat(t.a), flat(t.b), flat(t.c), flat(direction), flat(uv[0]), flat(uv[1]), flat(uv[2]), u, v, at, most, cone.x, cone.y};
}
} // namespace nemi::render::macro
