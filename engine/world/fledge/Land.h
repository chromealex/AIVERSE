// Generated landscapes, made in Fledge: heights, climates and plants on a plane (land.fdg), mountains (mountains.fdg), round planets (globe.fdg).
// Settings and places are checked by the callers in engine/world/TerraWeave*.h.
#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {
struct TerrainSettings;
struct BiomeSettings;
struct ClimateSample;
struct ScatterSettings;
struct RectCm;
struct FoliageSpecies;
struct FoliageInstance;
struct AlpinePeak;
struct SphereSettings;
struct SpherePoint;
struct SpherePlacement;
enum class Biome : uint8_t;
} // namespace nemi::terraweave

namespace nemi::fledge {
namespace tw = terraweave;

// From -65535 to 65535, smooth over `period` cm.
int64_t landNoise(int64_t x, int64_t z, int32_t period, uint64_t seed);
int32_t landHeight(const tw::TerrainSettings& terrain, int64_t x, int64_t z);
// Rise over way along x or z, of 1000.
int32_t landSlope(const tw::TerrainSettings& terrain, int64_t x, int64_t z, int32_t step);
tw::ClimateSample landClimate(const tw::TerrainSettings& terrain, const tw::BiomeSettings& air, int64_t x, int64_t z);
// Heights of across*along corners `step` cm apart, by rows.
std::vector<int32_t> landHeights(const tw::TerrainSettings& terrain, int64_t x0, int64_t z0, int32_t across, int32_t along, int32_t step);
// Of (side+1)² corners.
void landPiece(const tw::TerrainSettings& terrain, const tw::BiomeSettings& air, int64_t x0, int64_t z0, int32_t side, int32_t step,
    std::vector<int32_t>& heights, std::vector<tw::Biome>& kinds);
enum class ScatterFault { None, Species, Twice, TooLarge };
std::vector<tw::FoliageInstance> landPlants(const tw::TerrainSettings& terrain, const tw::BiomeSettings& air, const tw::ScatterSettings& scatter, const tw::RectCm& box,
    std::span<const tw::FoliageSpecies> species, std::span<const tw::RectCm> free, ScatterFault& fault);

enum class MountainFault { None, Mountain, Valley, Terrain };
int32_t mountainHeight(const tw::TerrainSettings& terrain, std::span<const tw::AlpinePeak> peaks, int64_t x, int64_t z, int32_t valley, int32_t blend, MountainFault& fault);

int32_t globeHeight(const tw::TerrainSettings& terrain, const tw::SpherePoint& at);
tw::ClimateSample globeClimate(const tw::SphereSettings& globe, const tw::BiomeSettings& air, const tw::SpherePoint& at, int32_t height);
tw::SpherePlacement globePlant(const tw::SphereSettings& globe, const tw::BiomeSettings& air, const tw::SpherePoint& at, int32_t height, int32_t slope, uint64_t key,
    uint32_t density, std::span<const tw::FoliageSpecies> species);
} // namespace nemi::fledge
