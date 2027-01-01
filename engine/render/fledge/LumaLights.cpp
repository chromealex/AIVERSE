// Calls luma_lights.fdg for LumaWeaveQuality.h, LumaWeaveAdaptiveBudget.h, LumaWeaveMobileFallback.h, LumaWeaveDirectReference.h and LumaWeaveGpuPacket.h.
#include "engine/render/LumaWeaveAdaptiveBudget.h"
#include "engine/render/LumaWeaveDirectReference.h"
#include "engine/render/LumaWeaveMobileFallback.h"
#include "engine/render/fledge/LitScene.h"
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(LumaLight) == sizeof(SceneLamp) && sizeof(LumaGpuLight) == sizeof(LumaRow) && offsetof(LumaGpuLight, identity) == offsetof(LumaRow, id));
static_assert(sizeof(LumaGpuClusterEntry) == sizeof(LampCell) && sizeof(PointLight) == sizeof(PointLamp));

static int32_t small(uint64_t x) { return int32_t(std::min<uint64_t>(x, std::numeric_limits<int32_t>::max())); }
static int64_t wide(uint64_t x) { return int64_t(std::min<uint64_t>(x, std::numeric_limits<int64_t>::max())); }

LumaScreenSettings LumaWeaveQualityPolicy::settingsFor(LumaWeaveQuality quality) {
    const LumaLimits l = nemi_fdg_luma_limits(int32_t(quality));
    LumaScreenSettings s;
    s.maxPixels = uint32_t(l.pixels), s.maxSamples = uint32_t(l.samples), s.maxCandidateEvaluations = uint64_t(l.checks), s.maxHistoryWeight = l.history, s.exact = l.exact;
    return s;
}

LumaWeaveDecision LumaWeaveQualityPolicy::choose(LumaWeaveQuality quality, uint32_t viewWidth, uint32_t viewHeight, size_t sources, const LumaScreenSettings& limits,
                                                 size_t worstCandidates, size_t worstShadowCasters) {
    const LumaChoice c = nemi_fdg_luma_choose(int32_t(quality), small(viewWidth), small(viewHeight), wide(sources), wide(worstCandidates), wide(worstShadowCasters),
                                              {wide(limits.maxCandidateEvaluations), small(limits.maxPixels), small(limits.maxSamples), limits.maxHistoryWeight, limits.exact});
    return {c.part != 0, uint32_t(c.wide), uint32_t(c.high), uint32_t(c.samples), uint32_t(c.part), uint64_t(c.checks), uint64_t(c.rays), size_t(c.bytes)};
}

LumaWeaveAdaptiveBudget::LumaWeaveAdaptiveBudget(LumaAdaptiveSettings c, LumaWeaveQuality initial) {
    static_assert(sizeof(Pace) == sizeof(LumaPace) && offsetof(Pace, quality) == offsetof(LumaPace, quality));
    pace_.target = c.targetGpuFrameMs, pace_.slower = c.degradeRatio, pace_.faster = c.upgradeRatio;
    pace_.slowFrames = c.consecutiveSlowFrames, pace_.fastFrames = c.consecutiveFastFrames, pace_.waitFrames = c.cooldownFrames;
    pace_.low = int32_t(c.minimum), pace_.high = int32_t(c.maximum);
    if (!nemi_fdg_luma_good_pace(std::bit_cast<LumaPace>(pace_), int32_t(initial))) throw std::invalid_argument("invalid LumaWeave adaptive GPU budget");
    pace_.quality = nemi_fdg_luma_set_pace(std::bit_cast<LumaPace>(pace_), int32_t(initial)).quality;
}

void LumaWeaveAdaptiveBudget::setQuality(LumaWeaveQuality quality) {
    if (quality == LumaWeaveQuality::Off) throw std::invalid_argument("adaptive quality cannot select Off");
    pace_ = std::bit_cast<Pace>(nemi_fdg_luma_set_pace(std::bit_cast<LumaPace>(pace_), int32_t(quality)));
}

bool LumaWeaveAdaptiveBudget::observe(float completedGpuFrameMs, bool valid) {
    if (!valid) return false;
    const int32_t before = pace_.quality;
    pace_ = std::bit_cast<Pace>(nemi_fdg_luma_observe(std::bit_cast<LumaPace>(pace_), completedGpuFrameMs));
    return pace_.quality != before;
}

LumaMobilePlan LumaWeaveMobileFallback::plan(const LumaWeaveRegistry& sources, float3 focus, float visibleRadius, size_t maxLegacyLights) {
    if (!std::isfinite(focus.x) || !std::isfinite(focus.y) || !std::isfinite(focus.z) || !std::isfinite(visibleRadius) || visibleRadius <= 0 ||
        visibleRadius > 100000 || !maxLegacyLights || maxLegacyLights > LightSystem::kMaxLights)
        throw std::invalid_argument("invalid LumaWeave mobile view/budget");
    LumaMobilePlan r;
    r.totalRegistered = sources.lights().size();
    r.selected.resize(std::min(maxLegacyLights, r.totalRegistered));
    const LumaKept k = nemi_fdg_luma_keep(listAs<fl_arr_SceneLamp>(sources.lights()), v3(focus), visibleRadius, listAs<fl_arr_PointLamp>(r.selected));
    r.selected.resize(size_t(k.count));
    r.candidates = size_t(k.near), r.dropped = size_t(k.near - k.count), r.lossy = r.dropped != 0;
    r.consideredWeight = k.all, r.selectedWeight = k.kept;
    r.retainedImportanceFraction = k.all > 0 ? float(k.kept / k.all) : 1.f;
    return r;
}

// ---- lamps of a place
namespace {
struct Seer {
    const LumaWeaveRegistry& registry;
    const LumaDirectQuery& query;
    const GiGpuBvh* bvh;
    const ShadowVisibilityProvider* provider;
    LumaDirectStats& stats;
    float3 normal;

    float ray(const LumaLight& light) const {
        if (!bvh || !light.castsShadows || bvh->nodes.empty()) return 1;
        const LumaRay r = nemi_fdg_luma_shadow_ray(std::bit_cast<SceneLamp>(light), v3(query.position), v3(normal));
        if (r.limit < 0) return 1;
        ++stats.shadowRays;
        return bvh->trace(back(r.from), back(r.way), r.limit).distance < r.limit ? 0.f : 1.f;
    }
    float seen(const LumaLight& light) const {
        // A lamp that never asked for a map stays with the ray, whatever others in the scene do.
        if (light.shadowMode == ShadowVisibilityMode::Auto && !light.virtualShadowLifetime) return ray(light);
        ShadowVisibilityQuery request{{ShadowSourceOwner::Luma, light.key, light.virtualShadowLifetime}, query.shadowStamp, query.position, normal};
        if (request.stamp.sourceRevision != registry.revision()) request.stamp = {};
        const bool map = light.kind == LumaLightKind::Point || light.kind == LumaLightKind::Spot;
        const auto choice = resolveShadowVisibility(light.shadowMode, light.castsShadows, map, request, provider, [&]() -> ShadowVisibilityResult {
            if (!bvh) return {};
            return {ray(light), ShadowVisibilityPath::Ray};
        });
        if (choice.mapMiss) ++stats.virtualMapMisses;
        if (!choice.result.valid()) return -1;
        if (choice.result.path == ShadowVisibilityPath::VirtualMap) ++stats.virtualMapHits;
        return choice.result.visibility;
    }
};
} // namespace

LumaDirectResult LumaWeaveDirectReference::gather(const LumaWeaveRegistry& registry, const LumaDirectQuery& q, uint32_t samples, const GiGpuBvh* bvh,
                                                  const LumaWeaveClusters* clusters, const ShadowVisibilityProvider* provider) {
    const auto finite = [](float3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); };
    if (!finite(q.position) || !finite(q.normal) || dot(q.normal, q.normal) < 1e-10f) throw std::invalid_argument("invalid LumaWeave direct-light receiver");
    LumaClusterCandidates cell;
    if (clusters) cell = clusters->query(q.position, registry);
    const bool whole = !clusters || cell.requiresFullScan;
    LumaDirectResult r;
    Seer seer{registry, q, bvh, provider, r.stats, normalize(q.normal)};
    const SmallMemory memory;
    const LumaGiven g = nemi_fdg_luma_gather(listAs<fl_arr_SceneLamp>(registry.lights()), {const_cast<uint32_t*>(cell.fastIndices.data()), int64_t(cell.fastIndices.size())}, whole,
                                             v3(q.position), v3(q.normal), int32_t(samples), q.randomSeed,
                                             {[](void* x, int32_t i) {
                                                  const Seer& s = *static_cast<Seer*>(x);
                                                  return s.seen(s.registry.lights()[size_t(i)]);
                                              }, &seer});
    if (g.fault) throw std::overflow_error(g.fault == 1 ? "LumaWeave importance weight overflow" : "LumaWeave total sampling weight overflow");
    r.direct = back(g.light);
    r.stats.sourcesVisited = size_t(g.asked), r.stats.candidates = size_t(g.shares), r.stats.fullScan = whole, r.stats.samples = samples;
    r.stats.unavailableShadows = size_t(g.hidden);
    return r;
}

LumaDirectResult LumaWeaveDirectReference::estimate(const LumaWeaveRegistry& registry, const LumaDirectQuery& query, uint32_t sampleBudget, const GiGpuBvh* shadowBvh,
                                                    const LumaWeaveClusters* clusters, const ShadowVisibilityProvider* provider) {
    if (sampleBudget < 1 || sampleBudget > kMaxShadowSamples) throw std::invalid_argument("LumaWeave samples must be 1..64");
    return gather(registry, query, sampleBudget, shadowBvh, clusters, provider);
}

// ---- for the card
LumaGpuLight packLumaGpuLight(const LumaLight& light) { return std::bit_cast<LumaGpuLight>(nemi_fdg_luma_row(std::bit_cast<SceneLamp>(light))); }

LumaGpuInputPacket packLumaSources(const LumaWeaveRegistry& registry, const LumaWeaveClusters& clusters) {
    auto csr = clusters.exportCsr(registry); // asks whether both are of the same revision
    LumaGpuInputPacket p;
    p.sourceRevision = registry.revision();
    p.clusterGeneration = csr.buildGeneration;
    p.cells = std::move(csr.cells);
    p.candidateIndices = std::move(csr.indices);
    p.lights.resize(registry.lights().size());
    nemi_fdg_luma_rows(listAs<fl_arr_SceneLamp>(registry.lights()), listAs<fl_arr_LumaRow>(p.lights));
    p.shadowSources.reserve(p.lights.size());
    for (const auto& light : registry.lights()) p.shadowSources.push_back({light.key, light.virtualShadowLifetime, light.shadowMode});
    const auto& c = csr.config;
    p.uniforms.origin = {c.origin.x, c.origin.y, c.origin.z, 0};
    p.uniforms.cellSize = {c.cellSize.x, c.cellSize.y, c.cellSize.z, csr.bounded ? 1.0f : 0.0f};
    p.uniforms.dims = {uint32_t(c.nx), uint32_t(c.ny), uint32_t(c.nz), uint32_t(p.cells.size())};
    p.uniforms.limits = {uint32_t(p.lights.size()), uint32_t(p.candidateIndices.size()), 0, 0};
    if (const int wrong = nemi_fdg_luma_check(items(std::span(p.cells)), list(p.candidateIndices), int32_t(p.lights.size())))
        throw std::logic_error(wrong == 1 ? "invalid LumaWeave packed cluster range" : "LumaWeave cluster references missing source");
    return p;
}

} // namespace nemi::render
