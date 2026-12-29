// TerraWeave on a sphere: the same terrain and climate model as TerraWeave.h, sampled at points on a
// sphere instead of a plane, so a cube-sphere planet gets TerraWeave relief and biomes with no seams
// (every face samples one continuous 3D field; duplicated seam corners have equal directions).
// Deterministic integer maths only (centimetres, Q16 directions); no rendering or ECS.
#pragma once

#include "TerraWeave.h"

namespace nemi::terraweave {

struct SphereSettings {
    int64_t radiusCm = 8000;        // sphere the fields are sampled on (not the rendered radius)
    int32_t polarCooling = 450;     // temperature drop at the poles (0..1000), +Y is the polar axis
};

struct SpherePoint { int64_t x = 0, y = 0, z = 0; };   // centimetres from the centre

// A unit direction in Q16 (each component -65536..65536) to a point on the sampling sphere.
inline SpherePoint spherePoint(const SphereSettings& s, int64_t dx, int64_t dy, int64_t dz) {
    if (s.radiusCm <= 0 || s.radiusCm > kWorldLimitCm / 2)
        throw std::invalid_argument("TerraWeave sphere radius");
    return {dx * s.radiusCm / 65536, dy * s.radiusCm / 65536, dz * s.radiusCm / 65536};
}

// Height above the base, the same octave sum as heightAtCm.
inline int32_t heightAtSphere(const TerrainSettings& s, SpherePoint p) {
    detail::checkTerrain(s);
    return fledge::globeHeight(s, p);
}

// Climate and biome for a point whose ground height (centimetres, same scale as b.seaLevelCm) is known:
// temperature and humidity fields on the sphere, colder towards the poles and with altitude.
inline ClimateSample climateAtSphere(const SphereSettings& sph, const BiomeSettings& b, SpherePoint p, int32_t heightCm) {
    detail::checkBiomes(b);
    if (sph.radiusCm <= 0) throw std::invalid_argument("TerraWeave biome settings");
    return fledge::globeClimate(sph, b, p, heightCm);
}

// One cosmetic plant or rock for a point on a sphere (a cell of a cube-sphere body, or any lattice the host
// picks): the same species rules as scatter() (biome mask, height, slope, weights), the biome from the sphere
// climate. `key` is the stable id of the site (e.g. the cell id mixed with the body), so the choice does not
// depend on draw order or LOD. Returns the index into `species`, or -1 for an empty site.
struct SpherePlacement {
    int32_t species = -1;
    uint32_t yawMilliDegrees = 0, scalePermille = 1000;
    uint32_t offsetU = 500, offsetV = 500;   // position inside the site, 0..1000
    Biome biome = Biome::Grassland;
};
inline SpherePlacement placeOnSphere(const SphereSettings& sph, const BiomeSettings& b, SpherePoint p, int32_t heightCm,
                                     int32_t slopePermille, uint64_t key, uint32_t densityPermille,
                                     const std::vector<FoliageSpecies>& species) {
    detail::checkBiomes(b);
    if (sph.radiusCm <= 0) throw std::invalid_argument("TerraWeave biome settings");
    return fledge::globePlant(sph, b, p, heightCm, slopePermille, key, densityPermille, species);
}

} // namespace nemi::terraweave
