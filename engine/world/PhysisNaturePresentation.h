// PHYSIS nature presentation host model (2026-11-21).
//
// Turns one committed PHYSIS tick into renderer-neutral presentation data that
// TerraWeave grass, SpectraFX fire/smoke, lights and audio consume:
//   * smooth bilinear fields (fire, charred ground, wetness, snow, 3D wind);
//   * stable "flame points" sub-sampled inside the coarse PHYSIS cells, so a
//     128 m cell does not light up as one square: the front follows the
//     interpolated fire gradient and is pushed by the wind;
//   * tile clusters for audio loops and fire lights.
//
// Ownership: host-level adapter (engine/world), like PhysisSkyBridge. It only
// READS a PHYSIS World (live Simulation or a private preview World) and never
// installs, advances or writes PHYSIS, TerraWeave, NEREID or game-specific state.
// Floats are presentation-only; nothing here may be fed back into simulation.
// The sums are in Fledge: engine/fledge/nature_view.fdg and nature_places.fdg; engine/world/fledge/NatureView.cpp reads the world.
// Charred ground is derived from authoritative HazardCell::fuel, so it is
// persistent, rollback-safe and needs no extra state.
#pragma once
#include "engine/physis/PhysisDisasters.h"
#include "engine/physis/PhysisWind.h"
#include "engine/physis/PhysisTornado.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

namespace nemi::world {

struct NaturePresentationPolicy {
    // Region of interest in metres (usually around the camera). The frame is
    // bounded to maxRegionCells^2 PHYSIS cells regardless of map size.
    float centerX = 0, centerZ = 0;
    float radiusMeters = 160;
    std::int32_t maxRegionCells = 96;
    // Flame points: lattice spacing in metres; 0 = automatic (see below).
    float flameSpacingMeters = 0;
    float flameThreshold = 0.06f;   // interpolated fire needed for flames
    float smokeThreshold = 0.02f;   // smouldering smoke below the flame level
    std::uint32_t maxFlames = 192;
    std::uint32_t maxLatticeSamples = 24576; // hard CPU budget per build
    std::int32_t clusterCells = 2;  // audio/light cluster tile, in cells
    std::uint32_t maxClusters = 32;
    // Optional ground height for flame Y (scene metres); default: PHYSIS
    // Cell::elevation, bilinear.
    std::function<float(float x, float z)> groundHeight;
};

struct NatureGroundSample {
    float fire = 0;      // 0..1 current flame intensity (interpolated)
    float charred = 0;   // 0..1 burned fuel (1 - HazardCell::fuel)
    float wetness = 0;   // 0..1
    float snow = 0;      // 0..1 normalized snow cover (snowpack, 0.25 m = 1)
    float windX = 0, windZ = 0; // m/s incl. WindZone/WindShelter fields
    bool valid = false;
};

struct NatureFlamePoint {
    std::uint64_t key = 0;       // stable across ticks for the same spot
    float x = 0, y = 0, z = 0;   // scene metres
    float intensity = 0;         // 0..1 flame size (0 = smoke only)
    float smoke = 0;             // 0..1 smoke density
    float wetness = 0;           // 0..1: wet fuel => whiter, thicker smoke
};

struct NatureFireCluster {
    std::uint64_t key = 0;
    float x = 0, y = 0, z = 0;   // intensity-weighted centroid
    float intensity = 0;         // 0..1 (peak flame in the cluster)
    float burningArea = 0;       // m^2, approximate
    std::uint32_t flames = 0;
};

// A tornado in or near the region (PhysisTornado.h), for funnel FX / sound /
// water wind. Positions in scene metres; move = last tick's displacement.
struct NatureTornado {
    std::uint64_t key = 0;           // tornado entity (stable while it exists)
    float x = 0, y = 0, z = 0;       // ground centre
    float coreRadius = 1, outerRadius = 5, height = 50;
    float intensity = 0;             // 0..1 life envelope
    float tangentialWind = 0, updraft = 0; // current m/s (already * intensity)
    float moveX = 0, moveZ = 0;      // metres per tick
    bool clockwise = false;
    // TornadoNature (0 / false for tornadoes without one)
    float fireness = 0;              // 0..1 fire whirl share
    float spray = 0;                 // 0..1 water spray at the base
    float soil = 0;                  // m^3 of soil carried
    bool waterspout = false, overWater = false;
};

// A burning ember thrown by a fire whirl (TornadoEmberField).
struct NatureEmberPoint {
    std::uint64_t key = 0;
    float x = 0, y = 0, z = 0;
    float vx = 0, vy = 0, vz = 0;
};

// Ground changed by tornadoes (GroundScourField), aggregated to blocks of
// `size` metres around (x, z). depth > 0 = scoured, < 0 = deposited.
struct NatureScourPoint {
    std::uint64_t key = 0;
    float x = 0, z = 0, size = 1;
    float depth = 0;
};

// One airborne / resting debris piece (TornadoDebrisField).
struct NatureDebrisPoint {
    std::uint64_t key = 0;
    float x = 0, y = 0, z = 0;
    float vx = 0, vy = 0, vz = 0;    // m/s (extrapolation between ticks)
    float size = 0.3f;               // metres, from the piece's area
    bool airborne = true;
};

// One PHYSIS cell of the region (FieldCell in nature_view.fdg).
struct NatureFieldCell {
    float fire = 0, charred = 0, wetness = 0, snow = 0;
    float windX = 0, windZ = 0;
    float elevation = 0;
    std::int32_t present = 0;
};

struct NaturePresentationFrame {
    bool valid = false;
    std::uint64_t tick = 0;
    std::uint64_t seed = 0;
    float cellSize = 1;
    std::int32_t originX = 0, originZ = 0; // grid coords of field[0]
    std::int32_t width = 0, height = 0;
    std::vector<NatureFieldCell> cells;    // width * height
    std::vector<NatureFlamePoint> flames;     // sorted by key
    std::vector<NatureFireCluster> clusters;  // sorted by intensity desc, key
    float meanWindX = 0, meanWindZ = 0, maxWindSpeed = 0;
    float burningArea = 0;
    float flameSpacing = 0;
    bool hasDisasters = false;
    std::vector<NatureTornado> tornadoes;     // sorted by key
    std::vector<NatureDebrisPoint> debris;    // field order (stable ids)
    std::vector<NatureEmberPoint> embers;     // field order (stable ids)
    std::vector<NatureScourPoint> scour;      // sorted by key
    std::uint32_t scourRevision = 0;

    // Bilinear on cell centres, clamped to the region border.
    NatureGroundSample sample(float x, float z) const;
    float elevationAt(float x, float z) const;

    // Quantized appearance signature of a rectangle (metres). Grass/terrain
    // adapters rebuild a patch only when its burn state visibly changed.
    std::uint64_t signature(float minX, float minZ, float maxX, float maxZ) const;
};

namespace nature_detail {
inline float toF(Real v) { return float(v.toDouble()); }
} // namespace nature_detail

// Build one frame from a committed PHYSIS World. Returns an invalid frame if
// PHYSIS is not installed. Cost is bounded by the policy, not by map size.
NaturePresentationFrame buildNaturePresentation(const World& world, const NaturePresentationPolicy& policy = {});

// Presentation-only blend of two consecutive frames' samples (render frames
// between fixed PHYSIS ticks). t in [0,1].
NatureGroundSample blendNatureSample(const NatureGroundSample& a, const NatureGroundSample& b, float t);

} // namespace nemi::world
