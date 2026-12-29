#include "engine/world/fledge/WorldPapers.h"
#include "engine/world/fledge/Papers.h"
#include <cstring>

namespace nemi::world::papers {
using namespace fledge::detail;
using namespace terraweave;

namespace {
template <class T> void next(const int64_t*& n, T& to) { to = T(*n++); }
template <class... T> void take(const int64_t*& n, T&... to) { (next(n, to), ...); }
// The numbers of a horizon in the order of world_papers.fdg.
template <class Settings, class F> void farNumbers(Settings& s, const F& f) {
    f(s.middleTileCm, s.middleTilesPerSide, s.distantTileCm, s.distantTilesPerSide, s.closeForestEndCm, s.middleForestEndCm, s.terrainBeginCm, s.terrainSkirtDepthCm,
        s.terrainGridSnapSteps, s.innerTerrainLipCm, s.maxNearClipTriangles, s.maxNearWeldSlopePermille, s.nearSeamNormalBlendPercent, s.terrainResolution,
        s.atlasTilePixels, s.canopyHeightCm, s.crownDetail, s.orientationViews, s.maxCachedRegions, s.maxCachedGpuRegions, s.gpuCacheBudgetMiB, s.regionTransitionMs,
        s.regionHysteresisCm, s.nearBlendCm, s.tierBlendCm);
}
} // namespace

Forest readForest(const Json& manifest) {
    const fledge::RulesDoc doc(manifest);
    const ThreadMemory memory;
    const int64_t* n = numbers(doc, pick<Real>(nemi_fdg_paper_forest, nemi_fdg_paper_forest_float), kWorldLimitCm, int64_t(kForestSunVsmMaxChunks)).ptr;
    Forest out;
    auto& s = out.settings;
    int32_t geometry = 0, wind = 0;
    take(n, s.retainLumaCasterGeometry, s.explicitRigidLod, s.lumaImpostorCasters, s.asynchronous, s.hierarchicalWind, geometry, wind);
    constexpr ArborTreeGeometry ways[] = {ArborTreeGeometry::Auto, ArborTreeGeometry::Merged, ArborTreeGeometry::PerBranch};
    s.treeGeometry = ways[geometry];
    take(n, s.terrain.seed, s.terrain.baseHeightCm, s.terrain.reliefCm, s.terrain.basePeriodCm, s.terrain.octaves, s.biomes.seed, s.biomes.seaLevelCm, s.scatter.seed,
        s.scatter.spacingCm, s.scatter.densityPermille, s.chunkSizeCm, s.radiusChunks, s.maxResidentChunks, s.maxPendingJobs, s.requestsPerUpdate, s.publicationsPerUpdate,
        s.view.highRangeCm, s.view.mediumRangeCm, s.view.lowRangeCm, s.view.cullRangeCm, s.view.farDensityPermille, s.view.impostorBlendWidthCm);
    const int64_t cells = *n++;
    if (cells) s.sunVsmMaxLocalWind = float(wind) * .001f;
    for (int64_t i = 0; i < cells; ++i) out.cells.emplace_back(n[2 * i], n[2 * i + 1]);
    return out;
}

std::vector<std::pair<uint32_t, const TreePreset*>> readPicturedTrees(const Json& forest, bool canRead) {
    const fledge::RulesDoc doc(forest);
    const ThreadMemory memory;
    const auto read = numbers(doc, pick<Real>(nemi_fdg_paper_pictured, nemi_fdg_paper_pictured_float), canRead, kPreset);
    std::vector<std::pair<uint32_t, const TreePreset*>> out;
    for (int64_t i = 1; i < read.len; i += 2) out.emplace_back(uint32_t(read.ptr[i]), &botanicalTreePresets()[size_t(read.ptr[i + 1])]);
    return out;
}

std::vector<RectCm> readClearings(const Json& list) {
    static_assert(sizeof(RectCm) == 4 * sizeof(int64_t)); // least x and z, then the most
    const fledge::RulesDoc doc(list);
    const ThreadMemory memory;
    const auto read = numbers(doc, pick<Real>(nemi_fdg_paper_clearings, nemi_fdg_paper_clearings_float), kWorldLimitCm);
    std::vector<RectCm> out(size_t(read.len / 4));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), read.ptr, out.size() * sizeof(RectCm));
    return out;
}

Horizon readHorizon(const Json& horizon, const ForestSceneSettings* forest) {
    Horizon out;
    if (forest) out.terrain = forest->terrain, out.biomes = forest->biomes;
    auto& t = out.terrain;
    const std::vector<int64_t> usual{int64_t(t.seed), t.baseHeightCm, t.reliefCm, t.basePeriodCm, t.octaves, int64_t(out.biomes.seed), out.biomes.seaLevelCm};
    constexpr HorizonQualityPreset qualities[] = {HorizonQualityPreset::Minimal, HorizonQualityPreset::Mobile, HorizonQualityPreset::Balanced, HorizonQualityPreset::High};
    std::vector<int64_t> each;
    for (const auto q : qualities) {
        const HorizonSettings s = horizonSettingsForQuality(q);
        farNumbers(s, [&](const auto&... v) { (each.push_back(int64_t(v)), ...); });
    }
    const fledge::RulesDoc doc(horizon);
    const ThreadMemory memory;
    const int64_t* n = numbers(doc, pick<Real>(nemi_fdg_paper_horizon, nemi_fdg_paper_horizon_float), items(std::span(usual)),
        forest ? int64_t(forest->view.cullRangeCm) : int64_t(-1), items(std::span(each))).ptr;
    out.settings = horizonSettingsForQuality(qualities[*n++]);
    take(n, t.seed, t.baseHeightCm, t.reliefCm, t.basePeriodCm, t.octaves, out.biomes.seed, out.biomes.seaLevelCm);
    farNumbers(out.settings, [&](auto&... v) { take(n, v...); });
    out.settings.distantTerrain = *n != 0;
    return out;
}

HorizonLook readHorizonLook(const Json& horizon) {
    HorizonAdaptiveQualityConfig c;
    const std::vector<int64_t> usual{c.targetFrameUs, c.downgradePercent, c.upgradePercent, c.downgradeFrames, c.upgradeFrames, c.cooldownFrames};
    const fledge::RulesDoc doc(horizon);
    const ThreadMemory memory;
    const auto read = numbers(doc, pick<Real>(nemi_fdg_paper_shown, nemi_fdg_paper_shown_float), items(std::span(usual)));
    using Look = HorizonPresentationQualityPreset;
    constexpr Look looks[] = {Look::BatterySaver, Look::Mobile, Look::Balanced, Look::Desktop};
    HorizonLook out;
    const int64_t* n = read.ptr;
    out.lumaForestCasters = n[0] != 0;
    if (n[1] >= 0) out.preset = looks[n[1]];
    if (read.len == 2) return out;
    c.enabled = n[2] != 0, c.minimum = looks[n[3]], c.maximum = looks[n[4]], c.initial = looks[n[5]];
    n += 6;
    take(n, c.targetFrameUs, c.downgradePercent, c.upgradePercent, c.downgradeFrames, c.upgradeFrames, c.cooldownFrames);
    out.adaptive = c;
    return out;
}

std::optional<uint64_t> readHorizonStore(const Json& horizon, bool canRead) {
    const fledge::RulesDoc doc(horizon);
    const ThreadMemory memory;
    int64_t hash = -1;
    if (pick<Real>(nemi_fdg_paper_stored, nemi_fdg_paper_stored_float)(doc.texts(), doc.spots(), doc.hears(), doc.tell(), canRead, &hash))
        throw JsonError(nemi_fdg_error());
    return hash < 0 ? std::nullopt : std::optional(uint64_t(hash));
}
} // namespace nemi::world::papers
