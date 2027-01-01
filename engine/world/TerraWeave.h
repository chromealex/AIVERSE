// TerraWeave: game-independent, deterministic world generation primitives.
// CPU authoritative data only. No rendering API, global RNG, floats, or platform threads.
// The caller owns job scheduling and ECS commit order.
#pragma once
#include "engine/spatial/IntegerCellRange.h"
#include "engine/core/HashPrimitives.h"
#include "engine/world/fledge/Land.h"

#include <algorithm>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

// Explicit supported extent avoids undefined signed overflow on arbitrary input.
// World position is always signed integer centimetres (+/-10,000 km).
inline constexpr int64_t kWorldLimitCm = 1000000000LL;

enum class Biome : uint8_t { Ocean = 0, Tundra, Desert, Grassland, Forest, Wetland, Alpine };
// Grass is stored in aggregated patches, never scattered as one ECS plant.
enum class PlantHabit : uint8_t { Tree=0, Shrub=1, Grass=2 };
constexpr uint32_t biomeBit(Biome biome) { return 1u << static_cast<unsigned>(biome); }
constexpr uint32_t kLandBiomes = biomeBit(Biome::Tundra) | biomeBit(Biome::Desert) |
    biomeBit(Biome::Grassland) | biomeBit(Biome::Forest) |
    biomeBit(Biome::Wetland) | biomeBit(Biome::Alpine);

struct TerrainSettings {
    uint64_t seed = 1;
    int32_t baseHeightCm = 0;
    int32_t reliefCm = 6000;
    int32_t basePeriodCm = 6400;
    uint32_t octaves = 5;  // 1..12
};

struct BiomeSettings {
    uint64_t seed = 2;
    int32_t seaLevelCm = -2500;
    int32_t baseTemperature = 600;  // 0..1000
    int32_t baseHumidity = 550;     // 0..1000
    int32_t climatePeriodCm = 32000;
    int32_t variation = 320;        // 0..1000
    int32_t lapsePer100m = 45;      // temperature drop / 100 m
};

struct ClimateSample {
    int32_t temperature = 0;
    int32_t humidity = 0;
    Biome biome = Biome::Grassland;
};

struct ChunkKey {
    int64_t x = 0, z = 0;
    constexpr bool operator==(const ChunkKey&) const = default;
};

struct TerrainChunk {
    ChunkKey key{};
    uint32_t resolution = 0;    // quads per side
    int32_t spacingCm = 0;
    std::vector<int32_t> heightsCm; // (resolution + 1)^2, row-major
    std::vector<Biome> biomes;
    int32_t height(uint32_t x, uint32_t z) const {
        if (x > resolution || z > resolution) throw std::out_of_range("TerraWeave chunk sample");
        return heightsCm[size_t(z) * (resolution + 1u) + x];
    }
};

struct RectCm {
    int64_t minX = 0, minZ = 0, maxX = 0, maxZ = 0; // half-open
    constexpr bool contains(int64_t x, int64_t z) const {
        return x >= minX && x < maxX && z >= minZ && z < maxZ;
    }
};

// The order of fields is that of LandSpecies in engine/fledge/land.fdg, which reads them in place.
struct FoliageSpecies {
    // 0..1e12 sim ticks, deterministic per-placement age selection.
    uint64_t minAgeTicks = 0;
    uint64_t maxAgeTicks = 0;
    uint64_t matureTicks = 0;      // 0: already mature (old behavior)
    uint64_t lifespanTicks = 0;    // 0: indefinite
    uint32_t id = 0;                  // stable prototype id, not an ECS entity
    uint32_t biomeMask = kLandBiomes;
    uint32_t weight = 1;
    int32_t minHeightCm = std::numeric_limits<int32_t>::min();
    int32_t maxHeightCm = std::numeric_limits<int32_t>::max();
    int32_t maxSlopePermille = 800;   // rise / run * 1000
    uint32_t scaleMinPermille = 850;
    uint32_t scaleMaxPermille = 1150;
    uint32_t lightPermille = 1000;
    uint32_t waterPermille = 1000;
    uint32_t nutrientsPermille = 1000;
    PlantHabit habit = PlantHabit::Tree;
};

struct ScatterSettings {
    uint64_t seed = 3;
    int32_t spacingCm = 450;          // at most one instance per global lattice cell
    uint32_t densityPermille = 850;   // 0..1000
};

struct FoliageInstance {
    uint64_t key = 0;                 // stable across chunking, useful for persistence
    uint32_t speciesId = 0;
    int64_t xCm = 0, zCm = 0;
    int32_t heightCm = 0;
    uint32_t yawMilliDegrees = 0;     // 0..359999
    uint32_t scalePermille = 1000;
    // Seeds/ages are independent of chunk boundaries, draw LOD and order.
    // Individual grass blades are instead derived from a GrassPatch.
    uint64_t ageTicks = 0;
    uint64_t matureTicks = 0;
    uint64_t lifespanTicks = 0;
    uint32_t lightPermille = 1000;
    uint32_t waterPermille = 1000;
    uint32_t nutrientsPermille = 1000;
    PlantHabit habit = PlantHabit::Tree;
    uint32_t foliagePermille = 1000; // derived presentation canopy density
    constexpr bool operator==(const FoliageInstance&) const = default;
};

// ECS-ready patch descriptors: thousands of cosmetic blades/leaves remain in GPU buffers.
struct TerrainChunkComponent {
    ChunkKey key{};
    uint64_t revision = 0;
};
struct VegetationPatchComponent {
    ChunkKey key{};
    uint64_t generation = 0;
    uint32_t instanceCount = 0;
};

namespace detail {
inline uint64_t mix64(uint64_t x) { return splitMix64Finalize(x); }
inline uint64_t hash2(int64_t x, int64_t z, uint64_t seed) {
    return mix64(seed ^ mix64(static_cast<uint64_t>(x) + 0x9e3779b97f4a7c15ULL) ^
                 mix64(static_cast<uint64_t>(z) + 0xd1b54a32d192ed03ULL));
}
inline int64_t floorDiv(int64_t a, int64_t b) {
    return spatial::integerCellFloor(a,b); // b must be positive
}
inline void checkTerrain(const TerrainSettings& s) {
    if (s.basePeriodCm <= 0 || s.octaves == 0 || s.octaves > 12 || s.reliefCm < 0)
        throw std::invalid_argument("TerraWeave terrain settings");
}
inline void checkBiomes(const BiomeSettings& b) {
    if (b.climatePeriodCm <= 0 || b.variation < 0)
        throw std::invalid_argument("TerraWeave biome settings");
}
inline void checkExtent(int64_t x, int64_t z, int64_t border, const char* what) {
    const int64_t limit = kWorldLimitCm - border;
    if (x < -limit || x > limit || z < -limit || z > limit) throw std::out_of_range(what);
}
} // namespace detail

// Independent world-coordinate evaluation means chunk borders agree exactly.
inline int32_t heightAtCm(const TerrainSettings& s, int64_t xCm, int64_t zCm) {
    detail::checkTerrain(s);
    detail::checkExtent(xCm, zCm, 0, "TerraWeave terrain world extent");
    return fledge::landHeight(s, xCm, zCm);
}

inline ClimateSample climateAt(const TerrainSettings& t, const BiomeSettings& b,
                               int64_t xCm, int64_t zCm) {
    detail::checkBiomes(b);
    detail::checkTerrain(t);
    detail::checkExtent(xCm, zCm, 0, "TerraWeave terrain world extent");
    return fledge::landClimate(t, b, xCm, zCm);
}

// Pure function; safe to schedule per chunk on independent worker threads.
inline TerrainChunk generateChunk(const TerrainSettings& t, const BiomeSettings& b,
                                  ChunkKey key, uint32_t resolution = 32,
                                  int32_t spacingCm = 100) {
    if (resolution == 0 || resolution > 1024 || spacingCm <= 0)
        throw std::invalid_argument("TerraWeave chunk settings");
    const int64_t spanCm = int64_t(resolution) * spacingCm;
    if (spanCm > kWorldLimitCm)
        throw std::out_of_range("TerraWeave chunk span");
    const int64_t maxIndex = (kWorldLimitCm - spanCm) / spanCm;
    if (key.x < -maxIndex || key.x > maxIndex ||
        key.z < -maxIndex || key.z > maxIndex)
        throw std::out_of_range("TerraWeave chunk world extent");
    TerrainChunk out;
    out.key = key; out.resolution = resolution; out.spacingCm = spacingCm;
    detail::checkBiomes(b);
    detail::checkTerrain(t);
    fledge::landPiece(t, b, key.x * spanCm, key.z * spanCm, int32_t(resolution), spacingCm, out.heightsCm, out.biomes);
    return out;
}

inline int32_t slopePermilleAt(const TerrainSettings& t, int64_t x, int64_t z,
                              int32_t stepCm = 100) {
    if (stepCm <= 0) throw std::invalid_argument("TerraWeave slope step");
    if (stepCm > kWorldLimitCm) throw std::out_of_range("TerraWeave slope world extent");
    detail::checkExtent(x, z, stepCm, "TerraWeave slope world extent");
    detail::checkTerrain(t);
    return fledge::landSlope(t, x, z, stepCm);
}

// Globally keyed jitter lattice. The same world is generated for ANY partition of bounds.
// FoliageSpecies order is irrelevant; ids must be unique. Placement exclusions are world-space.
inline std::vector<FoliageInstance> scatter(const TerrainSettings& t, const BiomeSettings& b,
        const ScatterSettings& cfg, RectCm bounds,
        const std::vector<FoliageSpecies>& species,
        const std::vector<RectCm>& exclusions = {}) {
    if (cfg.spacingCm <= 0 || cfg.densityPermille > 1000 ||
        bounds.maxX < bounds.minX || bounds.maxZ < bounds.minZ)
        throw std::invalid_argument("TerraWeave scatter settings");
    // Slopes sample +/-100 cm around each point: leave this border clear.
    if (bounds.minX < -kWorldLimitCm + 100 ||
        bounds.minZ < -kWorldLimitCm + 100 ||
        bounds.maxX > kWorldLimitCm - 100 ||
        bounds.maxZ > kWorldLimitCm - 100)
        throw std::out_of_range("TerraWeave scatter world extent");
    if (bounds.maxX == bounds.minX || bounds.maxZ == bounds.minZ ||
        cfg.densityPermille == 0 || species.empty()) return {};

    detail::checkBiomes(b);
    detail::checkTerrain(t);
    auto fault = fledge::ScatterFault::None;
    auto out = fledge::landPlants(t, b, cfg, bounds, species, exclusions, fault);
    if (fault == fledge::ScatterFault::Species)
        throw std::invalid_argument("TerraWeave species settings (grass uses patches)");
    if (fault == fledge::ScatterFault::Twice)
        throw std::invalid_argument("TerraWeave duplicate species id");
    if (fault == fledge::ScatterFault::TooLarge)
        throw std::invalid_argument("TerraWeave scatter region too large");
    return out;
}

} // namespace nemi::terraweave
