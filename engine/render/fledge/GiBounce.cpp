// Calls gi_bounce.fdg for GiEnvironmentLight.h, GiDynamicProbeReference.h and GiDynamicSampling.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/GiDynamicSampling.h"
#include "engine/render/GiLightingComposition.h"
#include <array>
#include <cstddef>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(GiDynamicCoefficient) == 3 * sizeof(vec4));

static fl_arr_vec4 rowsOf(const std::vector<GiDynamicCoefficient>& c) { return {reinterpret_cast<vec4*>(const_cast<GiDynamicCoefficient*>(c.data())), int64_t(c.size() * 3)}; }

static GiSky skyOf(const GiEnvironmentLight& e) { return {v3(e.sunDirection), v3(e.sunColor), v3(e.skyColor), e.sunIntensity, e.skyIntensity}; }

static std::vector<GiLamp> lampsOf(const std::vector<GiMovingLight>& lights) {
    std::vector<GiLamp> out;
    out.reserve(lights.size());
    for (const auto& l : lights) out.push_back({int64_t(l.key), v3(l.position), v3(l.color), v3(l.direction), l.radius, l.intensity, l.cosInner, l.cosOuter});
    return out;
}

static GiMovingLight lightOf(const GiLamp& l) { return {uint64_t(l.key), back(l.place), back(l.color), l.radius, l.power, back(l.way), l.inner, l.outer}; }

bool GiEnvironmentLight::valid() const { return nemi_fdg_gi_good_sky(skyOf(*this)); }

void GiDynamicProbeReference::setLights(std::vector<GiMovingLight> current, std::vector<uint32_t>* cleared) {
    if (current.size() > 64) throw std::invalid_argument("too many dynamic GI lights");
    auto now = lampsOf(current);
    const int32_t fault = nemi_fdg_gi_arrange(list(now));
    if (fault) throw std::invalid_argument(fault == 1 ? "invalid dynamic GI light" : "duplicate dynamic GI light ID");
    for (size_t i = 0; i < now.size(); ++i) current[i] = lightOf(now[i]);
    const auto before = lampsOf(lights_);
    const ThreadMemory memory;
    const auto ids = nemi_fdg_gi_lamps_changed(list(scheduler_.slots_), value(scheduler_.lattice_), list(before), list(now), traceDistance_, scheduler_.serial_);
    scheduler_.take(ids.ptr, size_t(ids.len), cleared);
    for (int64_t i = 0; i < ids.len; ++i) coeffs_[size_t(ids.ptr[i])] = {};
    lights_ = std::move(current);
}

GiDynamicProbeReference::Stats GiDynamicProbeReference::update(size_t probeBudget, float3 camera, std::vector<uint32_t>* published,
                                                               const std::function<float(float3)>& attention) {
    Stats stats;
    if (!geometry_ || probeBudget == 0) return stats;
    const auto tickets = scheduler_.claim(probeBudget, camera, attention);
    stats.claimed = tickets.size();
    if (tickets.empty()) return stats;
    std::vector<GiTicket> work;
    work.reserve(tickets.size());
    for (const auto& t : tickets) work.push_back({int64_t(t.revision), v3(t.position), int32_t(t.index), t.reasons});
    const auto lamps = lampsOf(lights_);
    const ThreadMemory memory;
    const fl_fn_vec3_vec3_f32_bool__GiSeen ask{[](void* x, vec3 from, vec3 way, float limit, bool all) {
                                                   const auto& view = *static_cast<const GiTraceGeometryView*>(x);
                                                   float3 normal, albedo;
                                                   const float distance = view.distance(back(from), back(way), limit, all ? &normal : nullptr, all ? &albedo : nullptr);
                                                   return GiSeen{v3(normal), v3(albedo), distance};
                                               }, &geometry_};
    static const StaticShadowGeometry none;
    const StaticShadowGeometry& solid = geometry_.solid ? *geometry_.solid : none;
    const GiWork done = nemi_fdg_gi_update(list(solid.nodes()), list(solid.rays()), listAs<fl_arr_LitTri>(solid.triangles), listAs<fl_arr_vec3>(solid.albedos),
                                           !geometry_.solid, ask, list(work), list(lamps), skyOf(environment_), sampleCount_, traceDistance_, rowsOf(coeffs_));
    stats.primaryRays = size_t(done.rays);
    stats.visibilityRays = size_t(done.shadows);
    for (const auto& t : tickets) {
        if (!scheduler_.complete(t)) { // cannot be: nobody marks a probe between
            coeffs_[t.index] = {};
            ++stats.stale;
            continue;
        }
        if (published) published->push_back(t.index);
        ++stats.published;
    }
    return stats;
}

float3 sampleDynamicGi(const GiDynamicProbeReference& gi, float3 origin, float spacing, int nx, int ny, int nz, float3 world, float3 normal) {
    if (!std::isfinite(spacing) || spacing <= 0 || nx < 1 || ny < 1 || nz < 1 || gi.coefficients().size() != size_t(nx) * size_t(ny) * size_t(nz))
        throw std::invalid_argument("GI sampling lattice mismatch");
    return back(nemi_fdg_gi_sample(rowsOf(gi.coefficients()), {v3(origin), spacing, nx, ny, nz, 0, 0, 0}, v3(world), v3(normal)));
}

GiIndirectResult composeIndirectGi(const GiIndirectLayers& layers) {
    for (auto v : {layers.hemisphere, layers.bakedLightmap, layers.bakedProbes, layers.scalableProbes, layers.dynamicBounce, layers.screenBounce})
        if (!nemi_fdg_gi_good_light(v3(v))) throw std::invalid_argument("invalid indirect GI radiance");
    if (!(layers.indirectOcclusion >= 0 && layers.indirectOcclusion <= 1)) throw std::invalid_argument("invalid indirect GI occlusion");
    float3 base{};
    switch (layers.baseSource) {
        case GiBaseSource::Hemisphere: base = layers.hemisphere; break;
        case GiBaseSource::BakedLightmap: base = layers.bakedLightmap; break;
        case GiBaseSource::BakedProbes: base = layers.bakedProbes; break;
        case GiBaseSource::ScalableProbes: base = layers.scalableProbes; break;
        default: throw std::invalid_argument("unknown indirect GI owner");
    }
    const GiMixed m = nemi_fdg_gi_mix({v3(base), v3(layers.dynamicBounce), v3(layers.screenBounce), layers.indirectOcclusion});
    return {layers.baseSource, back(m.shown), back(m.whole)};
}
} // namespace nemi::render
