#pragma once
// For the .cpp files here that call lit_scene.fdg, lit_probes.fdg and lamp_grid.fdg.
#include "engine/fledge/Call.h"
#include "engine/render/ProbeEnvironment.h"
#include <span>
#include <stdexcept>

namespace nemi::render {
struct GiEnvironmentLight;
struct GiMovingLight;
} // namespace nemi::render

namespace nemi::render::lit {
using namespace fledge::detail;

constexpr size_t kRows = 10, kPixels = 96;

template <class T> Items list(const std::vector<T>& from) { return items(std::span(const_cast<T*>(from.data()), from.size())); }

template <class Array, class T> Array listAs(const std::vector<T>& from) {
    using Item = std::remove_pointer_t<decltype(Array::ptr)>;
    static_assert(sizeof(Item) == sizeof(T));
    return {reinterpret_cast<Item*>(const_cast<T*>(from.data())), int64_t(from.size())};
}

inline LitField field(const StaticDiffuseField& f) { return {value(f.origin), f.spacing, f.nx, f.ny, f.nz}; }
inline vec3 v3(float3 v) { return {v.x, v.y, v.z}; }
inline float3 back(vec3 v) { return {v.x, v.y, v.z}; }
inline void need(const std::string& fault) {
    if (!fault.empty()) throw std::runtime_error(fault);
}

GiSky skyOf(const GiEnvironmentLight& e);
std::vector<GiLamp> lampsOf(const std::vector<GiMovingLight>& lights);

// The light of all probes as one list, kRows for each.
std::vector<float4> rowsOf(const StaticDiffuseField& f);
void setRows(StaticDiffuseField& f, const std::vector<float4>& rows);
// A field with what its probes see around them.
StaticDiffuseField viewsOf(const StaticShadowGeometry& geometry, float3 lo, float3 hi, float spacing);
} // namespace nemi::render::lit
