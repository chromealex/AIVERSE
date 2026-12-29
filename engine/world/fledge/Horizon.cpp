#include "engine/world/fledge/Horizon.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveHorizon.h"
#include <exception>

namespace nemi::fledge {
using namespace terraweave;
using detail::items;
using detail::ThreadMemory;
using detail::value;

static_assert(sizeof(HorizonCluster) == sizeof(HorizonCard) && offsetof(HorizonCluster, atlasX) == offsetof(HorizonCard, left) &&
    offsetof(HorizonCluster, atlasSize) == offsetof(HorizonCard, pixels) && offsetof(HorizonCluster, coverage) == offsetof(HorizonCard, cover));
static_assert(sizeof(HorizonTerrainVertex) == sizeof(HorizonPoint) && offsetof(HorizonTerrainVertex, colorRgba) == offsetof(HorizonPoint, colour) &&
    offsetof(HorizonTerrainVertex, slopeXPermille) == offsetof(HorizonPoint, slope_x));

namespace {
// The landscape of the caller. What it throws waits here until the Fledge call is over.
struct Asked {
    const HorizonSurfaceSources* source;
    std::exception_ptr thrown{};

    template <class Ask> auto ask(const Ask& of) -> decltype(of()) {
        if (thrown) return {};
        try {
            return of();
        } catch (...) {
            thrown = std::current_exception();
            return {};
        }
    }
    void check() const {
        if (thrown) std::rethrow_exception(thrown);
    }
    bool height() const { return source && source->heightAtCm; }
    bool kind() const { return source && source->biomeAt; }
};
int32_t heightOf(void* user, int64_t x, int64_t z) {
    auto& a = *static_cast<Asked*>(user);
    return a.ask([&] {
        const int32_t h = a.source->heightAtCm(x, z);
        if (h < -kWorldLimitCm || h > kWorldLimitCm) throw std::out_of_range("TerraWeave Horizon sampled height extent");
        return h;
    });
}
int32_t kindOf(void* user, int64_t x, int64_t z) {
    auto& a = *static_cast<Asked*>(user);
    return a.ask([&] { return int32_t(a.source->biomeAt(x, z)); });
}
bool allowedAt(void* user, int64_t x, int64_t z) {
    auto& a = *static_cast<Asked*>(user);
    if (!a.source) return true;
    return a.ask([&] {
        if (a.source->vegetationOwnership && !a.source->vegetationOwnership->owns(VegetationOwner::Horizon, x, z)) return false;
        return !a.source->allowsCanopyAt || a.source->allowsCanopyAt(x, z);
    });
}
bool ownedNear(void* user, int64_t x0, int64_t z0, int64_t x1, int64_t z1) {
    auto& a = *static_cast<Asked*>(user);
    return a.ask([&] { return a.source->ownsNearTerrainRect(x0, z0, x1, z1); });
}
} // namespace

void bakeHorizonCards(HorizonBake& bake, const TerrainSettings& terrain, const BiomeSettings& air, const HorizonSettings& s, const HorizonSurfaceSources* source,
    const HorizonBake* previous, std::span<const RectCm> edited) {
    const ThreadMemory memory;
    const CanopyPhenology season = source ? source->phenology : CanopyPhenology{};
    const HorizonRules rules{.seed = terrain.seed, .eye_x = bake.cameraXcm, .eye_z = bake.cameraZcm, .close_end = s.closeForestEndCm,
        .middle_end = s.middleForestEndCm, .close_blend = s.nearBlendCm, .middle_blend = s.tierBlendCm, .pixels = int32_t(s.atlasTilePixels),
        .views = int32_t(s.orientationViews), .crowns = int32_t(s.crownDetail), .tall = s.canopyHeightCm, .broad = int32_t(season.broadleafCoverPermille),
        .needles = int32_t(season.evergreenCoverPermille), .red = int32_t(season.tintRPermille), .green = int32_t(season.tintGPermille),
        .blue = int32_t(season.tintBPermille), .side = int32_t(bake.atlasWidth), .owned = bake.ownershipRevision != 0 || (source && source->vegetationOwnership)};
    // The far ring must stay on the ground of the region, whose middle is up to half a step of its grid away from the camera.
    const int64_t half = bake.sideCm / 2, step = (int64_t(bake.sideCm) + s.terrainResolution - 1) / s.terrainResolution;
    const int64_t safe = std::max<int64_t>(int64_t(s.middleForestEndCm) + 1, half - (int64_t(s.terrainGridSnapSteps) + 1) * step / 2);
    const HorizonRing rings[2]{
        {.salt = 0x9c6f54574d49444dull, .cell = s.middleTileCm, .count = int32_t(s.middleTilesPerSide), .from = std::max(0, s.closeForestEndCm - s.nearBlendCm),
            .to = s.middleForestEndCm + s.tierBlendCm / 2, .slot = 0, .middle = true},
        {.salt = 0x9c6f54574641524dull, .cell = s.distantTileCm, .count = int32_t(s.distantTilesPerSide), .from = s.middleForestEndCm - s.tierBlendCm / 2,
            .to = int32_t(s.distantTerrain ? std::min(half, safe) : half), .slot = int32_t(s.middleTilesPerSide * s.middleTilesPerSide), .middle = false}};
    const std::span<const HorizonCluster> before = previous ? std::span<const HorizonCluster>(previous->clusters) : std::span<const HorizonCluster>();
    Asked asked{source};
    for (const auto& ring : rings) {
        const auto cards = nemi_fdg_horizon_ring(rules, ring, value(terrain), value(air), asked.height(), asked.kind(), {heightOf, &asked}, {kindOf, &asked},
            {allowedAt, &asked}, previous != nullptr, items(edited), items(before), items(std::span(bake.atlasRgba)));
        asked.check();
        for (int64_t i = 0; i < cards.len; ++i) {
            const HorizonCard& c = cards.ptr[i];
            if (c.seen && bake.ownershipRevision) bake.evaluatedOwnershipTiles.push_back({c.x - c.size / 2, c.z - c.size / 2, c.size, ring.middle});
            if (c.drawn)
                bake.clusters.push_back({c.x, c.z, c.size, c.bottom, c.top, uint32_t(c.left), uint32_t(c.high), uint32_t(c.left2), uint32_t(c.high2), uint32_t(c.pixels), c.cover});
        }
    }
}

void bakeHorizonGround(HorizonBake& bake, const TerrainSettings& terrain, const BiomeSettings& air, const HorizonSettings& s, const HorizonSurfaceSources* source,
    bool again, std::span<const RectCm> edited) {
    const ThreadMemory memory;
    const auto lattice = makeHorizonTerrainLattice(s, bake.cameraXcm, bake.cameraZcm);
    const HorizonNet net{.side = lattice.sideCm, .x = lattice.startIndexX, .z = lattice.startIndexZ, .n = int32_t(lattice.resolution)};
    Asked asked{source};
    if (source && source->ownsNearTerrainRect) {
        nemi_fdg_horizon_near(net, again, items(edited), {ownedNear, &asked}, items(std::span(bake.nearOwnedQuads)));
        asked.check();
    }
    nemi_fdg_horizon_ground(net, value(terrain), value(air), asked.height(), asked.kind(), {heightOf, &asked}, {kindOf, &asked}, again, items(edited),
        items(std::span(bake.terrainVertices)));
    asked.check();
}
} // namespace nemi::fledge
