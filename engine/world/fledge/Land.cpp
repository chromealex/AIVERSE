#include "engine/world/fledge/Land.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveAlpine.h"
#include "engine/world/TerraWeaveSphere.h"

namespace nemi::fledge {
using namespace terraweave;
using detail::items;
using detail::SmallMemory;
using detail::ThreadMemory;
using detail::value;

// These are read by Fledge as they are.
static_assert(sizeof(TerrainSettings) == sizeof(LandShape) && offsetof(TerrainSettings, basePeriodCm) == offsetof(LandShape, period) &&
    offsetof(TerrainSettings, octaves) == offsetof(LandShape, octaves));
static_assert(sizeof(BiomeSettings) == sizeof(LandAir) && offsetof(BiomeSettings, climatePeriodCm) == offsetof(LandAir, period) &&
    offsetof(BiomeSettings, lapsePer100m) == offsetof(LandAir, cools));
static_assert(sizeof(FoliageSpecies) == sizeof(LandSpecies) && offsetof(FoliageSpecies, weight) == offsetof(LandSpecies, weight) &&
    offsetof(FoliageSpecies, scaleMinPermille) == offsetof(LandSpecies, smallest) && offsetof(FoliageSpecies, habit) == offsetof(LandSpecies, habit));
static_assert(sizeof(RectCm) == sizeof(LandBox) && offsetof(RectCm, maxX) == offsetof(LandBox, x1));
static_assert(sizeof(AlpinePeak) == sizeof(Mountain) && offsetof(AlpinePeak, heightCm) == offsetof(Mountain, height) &&
    offsetof(AlpinePeak, morphology) == offsetof(Mountain, form));
static_assert(sizeof(SpherePoint) == sizeof(GlobePlace) && sizeof(SphereSettings) == sizeof(GlobeShape));

static ClimateSample climateOf(LandClimate c) { return {c.warm, c.damp, Biome(c.kind)}; }

int64_t landNoise(int64_t x, int64_t z, int32_t period, uint64_t seed) { return nemi_fdg_land_noise(x, z, period, seed); }
int32_t landHeight(const TerrainSettings& t, int64_t x, int64_t z) { return nemi_fdg_land_height(value(t), x, z); }
int32_t landSlope(const TerrainSettings& t, int64_t x, int64_t z, int32_t step) { return nemi_fdg_land_slope(value(t), x, z, step); }
ClimateSample landClimate(const TerrainSettings& t, const BiomeSettings& b, int64_t x, int64_t z) {
    return climateOf(nemi_fdg_land_climate(value(t), value(b), x, z));
}

std::vector<int32_t> landHeights(const TerrainSettings& t, int64_t x0, int64_t z0, int32_t across, int32_t along, int32_t step) {
    const ThreadMemory memory;
    return detail::copiedAs<int32_t>(nemi_fdg_land_heights(value(t), x0, z0, across, along, step));
}

void landPiece(const TerrainSettings& t, const BiomeSettings& b, int64_t x0, int64_t z0, int32_t side, int32_t step, std::vector<int32_t>& heights,
    std::vector<Biome>& kinds) {
    const ThreadMemory memory;
    const auto all = nemi_fdg_land_piece(value(t), value(b), x0, z0, side, step);
    const auto half = all.len / 2;
    heights.assign(all.ptr, all.ptr + half);
    kinds.resize(size_t(half));
    for (int64_t i = 0; i < half; ++i) kinds[size_t(i)] = Biome(all.ptr[half + i]);
}

std::vector<FoliageInstance> landPlants(const TerrainSettings& t, const BiomeSettings& b, const ScatterSettings& s, const RectCm& box,
    std::span<const FoliageSpecies> species, std::span<const RectCm> free, ScatterFault& fault) {
    const ThreadMemory memory;
    const LandSpread spread{.seed = s.seed, .step = s.spacingCm, .density = int32_t(s.densityPermille)};
    fault = ScatterFault(nemi_fdg_land_check(value(box), spread, items(species)));
    if (fault != ScatterFault::None) return {};
    const auto found = nemi_fdg_land_plants(value(t), value(b), spread, value(box), items(species), items(free));
    std::vector<FoliageInstance> out;
    out.reserve(size_t(found.len));
    for (int64_t i = 0; i < found.len; ++i) {
        const LandPlant& p = found.ptr[i];
        const FoliageSpecies& kind = species[size_t(p.species)];
        out.push_back({p.key, kind.id, p.x, p.z, p.height, p.turn, p.size, p.age, kind.matureTicks, kind.lifespanTicks, kind.lightPermille, kind.waterPermille,
            kind.nutrientsPermille, kind.habit});
    }
    return out;
}

int32_t mountainHeight(const TerrainSettings& t, std::span<const AlpinePeak> peaks, int64_t x, int64_t z, int32_t valley, int32_t blend, MountainFault& fault) {
    const SmallMemory memory;
    const int32_t height = nemi_fdg_mountains(value(t), items(peaks), x, z, valley, blend);
    fault = height > 1000000 ? MountainFault(height - 1000000) : MountainFault::None;
    return height;
}

int32_t globeHeight(const TerrainSettings& t, const SpherePoint& at) { return nemi_fdg_globe_height(value(t), value(at)); }
ClimateSample globeClimate(const SphereSettings& g, const BiomeSettings& b, const SpherePoint& at, int32_t height) {
    return climateOf(nemi_fdg_globe_climate(value(g), value(b), value(at), height));
}
SpherePlacement globePlant(const SphereSettings& g, const BiomeSettings& b, const SpherePoint& at, int32_t height, int32_t slope, uint64_t key, uint32_t density,
    std::span<const FoliageSpecies> species) {
    const SmallMemory memory;
    const auto p = nemi_fdg_globe_plant(value(g), value(b), value(at), height, slope, key, int32_t(density), items(species));
    return {p.species, p.turn, p.size, p.u, p.v, Biome(p.kind)};
}
} // namespace nemi::fledge
