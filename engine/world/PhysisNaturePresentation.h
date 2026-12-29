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
// The sums are in Fledge: engine/fledge/nature_view.fdg; reading the world is here.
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
inline float clamp01(float v) { return std::isfinite(v) ? std::clamp(v, 0.f, 1.f) : 0.f; }
// Fills flames (by key), flameSpacing, burningArea and clusters from the fire of the cells.
void addFlames(NaturePresentationFrame& f, const NaturePresentationPolicy& policy);
// Blocks of changed ground, by key. Cell indices with the change of the ground in metres (positive = up).
struct ScourChange { std::int32_t x, z; float delta; };
std::vector<NatureScourPoint> scourBlocks(const std::vector<ScourChange>& cells, std::int32_t cellMeters, float minX, float minZ, float maxX, float maxZ);
} // namespace nature_detail

// Build one frame from a committed PHYSIS World. Returns an invalid frame if
// PHYSIS is not installed. Cost is bounded by the policy, not by map size.
inline NaturePresentationFrame buildNaturePresentation(
        const World& world, const NaturePresentationPolicy& policy = {}) {
    using namespace nature_detail;
    NaturePresentationFrame f;
    const auto* state = world.resourceConst<physis::State>();
    if (!state || state->settings.cellSizeMeters <= 0) return f;
    if (!std::isfinite(policy.centerX) || !std::isfinite(policy.centerZ) ||
        !std::isfinite(policy.radiusMeters) || policy.radiusMeters <= 0 ||
        policy.maxRegionCells < 2 || policy.maxRegionCells > 512)
        throw std::invalid_argument("PHYSIS presentation region");
    const auto& s = state->settings;
    const float cs = float(s.cellSizeMeters);
    f.cellSize = cs;
    f.tick = state->tick;
    f.seed = s.seed;
    f.hasDisasters = world.resourceConst<physis::DisasterState>() != nullptr;

    // Region in grid coordinates, +1 cell border for bilinear sampling,
    // clamped to the PHYSIS grid and to maxRegionCells.
    const std::int64_t want = std::min<std::int64_t>(policy.maxRegionCells,
        std::int64_t(std::ceil(policy.radiusMeters * 2 / cs)) + 3);
    std::int64_t gx0 = std::int64_t(std::floor(policy.centerX / cs)) - want / 2;
    std::int64_t gz0 = std::int64_t(std::floor(policy.centerZ / cs)) - want / 2;
    gx0 = std::clamp<std::int64_t>(gx0, s.originX, std::int64_t(s.originX) + s.width - 1);
    gz0 = std::clamp<std::int64_t>(gz0, s.originZ, std::int64_t(s.originZ) + s.height - 1);
    const std::int64_t gx1 = std::min<std::int64_t>(gx0 + want, std::int64_t(s.originX) + s.width);
    const std::int64_t gz1 = std::min<std::int64_t>(gz0 + want, std::int64_t(s.originZ) + s.height);
    f.originX = std::int32_t(gx0);
    f.originZ = std::int32_t(gz0);
    f.width = std::int32_t(gx1 - gx0);
    f.height = std::int32_t(gz1 - gz0);
    if (f.width <= 0 || f.height <= 0) return f;
    const std::size_t n = std::size_t(f.width) * std::size_t(f.height);
    f.cells.assign(n, {});
    double sumWx = 0, sumWz = 0;
    std::size_t windCount = 0;
    for (std::int32_t lz = 0; lz < f.height; ++lz)
        for (std::int32_t lx = 0; lx < f.width; ++lx) {
            const std::int32_t gx = f.originX + lx, gz = f.originZ + lz;
            const Entity e = physis::cellAt(world, gx, gz);
            if (e == kNullEntity) continue;
            const auto i = std::size_t(lz) * std::size_t(f.width) + std::size_t(lx);
            const auto* cell = world.tryGetConst<physis::Cell>(e);
            const auto* surface = world.tryGetConst<physis::Surface>(e);
            if (!cell) continue;
            auto& at = f.cells[i];
            at.present = 1;
            at.elevation = toF(cell->elevation);
            if (surface) {
                at.wetness = clamp01(toF(surface->wetness));
                at.snow = clamp01(toF(surface->snowpack) * 4.f);
            }
            if (const auto* hz = world.tryGetConst<physis::HazardCell>(e)) {
                at.fire = clamp01(toF(hz->fire));
                at.charred = clamp01(1.f - toF(hz->fuel));
            }
            // windWithStormsAt = cell atmosphere wind + WindZones - WindShelters
            // + storm / tornado vortices, at cell centre, 2 m above the PHYSIS
            // elevation (grass height).
            const Vec3 p{Real::fromInt(std::int64_t(gx) * s.cellSizeMeters) +
                             Real::fromRatio(s.cellSizeMeters, 2),
                         cell->elevation + Real::fromInt(2),
                         Real::fromInt(std::int64_t(gz) * s.cellSizeMeters) +
                             Real::fromRatio(s.cellSizeMeters, 2)};
            const Vec3 w = physis::windWithStormsAt(world, p);
            at.windX = toF(w.x);
            at.windZ = toF(w.z);
            sumWx += at.windX; sumWz += at.windZ; ++windCount;
            f.maxWindSpeed = std::max(f.maxWindSpeed,
                std::sqrt(at.windX * at.windX + at.windZ * at.windZ));
        }
    if (windCount) {
        f.meanWindX = float(sumWx / double(windCount));
        f.meanWindZ = float(sumWz / double(windCount));
    }
    f.valid = true;

    // Tornadoes touching the region (their outer ring may reach in from outside).
    {
        const float minX = float(f.originX) * cs, minZ = float(f.originZ) * cs;
        const float maxX = minX + float(f.width) * cs, maxZ = minZ + float(f.height) * cs;
        world.eachExistingConst<physis::TornadoTrack>([&](Entity e, const physis::TornadoTrack& t) {
            const auto* st = world.tryGetConst<physis::StormEvent>(e);
            if (!st || !physis::isTornado(*st) || t.intensity <= Real{}) return;
            NatureTornado n;
            n.key = e.packed();
            n.x = toF(st->center.x); n.y = toF(st->center.y); n.z = toF(st->center.z);
            n.coreRadius = toF(st->eyeRadiusMeters);
            n.outerRadius = toF(st->outerRadiusMeters);
            n.height = toF(st->heightMeters);
            n.intensity = clamp01(toF(t.intensity));
            n.tangentialWind = toF(st->tangentialWind);
            n.updraft = toF(st->updraft);
            n.moveX = toF(t.lastMove.x); n.moveZ = toF(t.lastMove.z);
            n.clockwise = st->clockwise;
            if (const auto* nat = world.tryGetConst<physis::TornadoNature>(e)) {
                n.fireness = clamp01(toF(nat->fireness));
                n.spray = clamp01(toF(nat->spray));
                n.soil = std::max(0.f, toF(nat->soil));
                n.waterspout = nat->waterspout;
                n.overWater = nat->overWater;
            }
            const float reach = n.outerRadius + policy.radiusMeters;
            if (n.x < minX - reach || n.x > maxX + reach || n.z < minZ - reach || n.z > maxZ + reach) return;
            if (!std::isfinite(n.x) || !std::isfinite(n.z)) return;
            if (policy.groundHeight) {
                const float g = policy.groundHeight(n.x, n.z);
                if (std::isfinite(g)) n.y = g;
            }
            f.tornadoes.push_back(n);
        });
        std::sort(f.tornadoes.begin(), f.tornadoes.end(),
                  [](const auto& a, const auto& b) { return a.key < b.key; });
        if (const auto* field = world.resourceConst<physis::TornadoDebrisField>())
            for (const auto& p : field->pieces) {
                NatureDebrisPoint d;
                d.key = p.id;
                d.x = toF(p.position.x); d.y = toF(p.position.y); d.z = toF(p.position.z);
                if (d.x < minX || d.x > maxX || d.z < minZ || d.z > maxZ) continue;
                d.vx = toF(p.velocity.x); d.vy = toF(p.velocity.y); d.vz = toF(p.velocity.z);
                d.size = std::clamp(std::sqrt(std::max(0.f, toF(p.areaSqMeters))) * 1.4f, 0.08f, 2.f);
                d.airborne = p.airborne;
                f.debris.push_back(d);
                if (f.debris.size() >= 256) break;
            }
        if (const auto* field = world.resourceConst<physis::TornadoEmberField>())
            for (const auto& p : field->embers) {
                NatureEmberPoint d;
                d.key = p.id;
                d.x = toF(p.position.x); d.y = toF(p.position.y); d.z = toF(p.position.z);
                if (d.x < minX || d.x > maxX || d.z < minZ || d.z > maxZ) continue;
                d.vx = toF(p.velocity.x); d.vy = toF(p.velocity.y); d.vz = toF(p.velocity.z);
                f.embers.push_back(d);
                if (f.embers.size() >= 256) break;
            }
        // Scour blocks (>= 2 m): mean change of the touched scour cells.
        if (const auto* field = world.resourceConst<physis::GroundScourField>();
            field && field->cellMeters > 0 && !field->cells.empty()) {
            f.scourRevision = field->revision;
            std::vector<ScourChange> cells;
            cells.reserve(field->cells.size());
            for (const auto& c : field->cells) cells.push_back({c.x, c.z, toF(c.delta)});
            f.scour = scourBlocks(cells, field->cellMeters, minX, minZ, maxX, maxZ);
        }
    }
    if (f.hasDisasters) addFlames(f, policy);
    return f;
}

// Presentation-only blend of two consecutive frames' samples (render frames
// between fixed PHYSIS ticks). t in [0,1].
NatureGroundSample blendNatureSample(const NatureGroundSample& a, const NatureGroundSample& b, float t);

} // namespace nemi::world
