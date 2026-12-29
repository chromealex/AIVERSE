// PHYSIS tornadoes from map data: the "physis.tornadoes" array (2026-11-22).
// Shared by the runtime installer (PhysisProjectConfig.h) and the editor/MCP
// validator, so both accept exactly the same documents. Authored per-second
// values are converted to per-tick values with the simulation tick rate.
//
//   "tornadoes": [{
//     "id": "twister",                         // stable ASCII id (spawn order)
//     "center": [20, 0, 12],                   // metres, or [x, z]
//     "coreRadiusMeters": 3,                   // peak-wind ring (StormEvent eye)
//     "outerRadiusMeters": 14, "heightMeters": 60,
//     "tangentialWind": 45, "updraft": 18, "radialInflow": 6,   // m/s
//     "clockwise": false,
//     "startTick": 40, "durationTicks": 1800,  // or startSeconds / durationSeconds
//     "rampSeconds": 5,                        // spin-up and decay (or rampTicks)
//     "path": {"mode": "wander", "speed": 2, "turnDegreesPerSecond": 30,
//              "seed": 3, "heading": 0, "bounds": [4, 4, 60, 44]},
//          // {"mode": "waypoints", "speed": 2.5, "points": [[10,10],[50,30]], "loop": true}
//          // {"mode": "drift", "velocity": [1, 0, 0]}     (m/s)
//     "damagePerSecond": 8, "damageRadiusMeters": 6,
//     "fire": {"suppression": 0.6, "fanning": 0.4,        // shares per second
//              // fire whirl (TornadoNature, on by default; "whirl": false = off):
//              "intake": 0.5, "decay": 0.2, "halfHeat": 60, "quench": 1.5,
//              "ignite": 0.4, "igniteStrength": 0.6, "embersPerSecond": 6,
//              "maxEmbers": 48, "emberLifeSeconds": 8, "emberIgnite": 0.5,
//              "heatDamagePerSecond": 4},
//     "surface": "auto",       // or "land" / "water" or {"kind": "auto",
//              // "waterThresholdMeters": 0.2, "waterDecay": 0.08, "recover": 0.1,
//              // "spoutStrength": 0.55, "spoutLandDecay": 0.6}   (per second)
//     "erosion": {"rate": 0.04, "maxDepthMeters": 0.6, "deposit": 0.25,
//                 "capacityCubicMeters": 40},             // or false
//     "debris": {"max": 48, "perSecond": 8, "massKg": 0.5,
//                "areaSqMeters": 0.05, "lifeSeconds": 20}
//   }]
#pragma once
#include "PhysisTornado.h"
#include "engine/data/Json.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::physis {

struct AuthoredTornado {
    std::string id;
    StormEvent storm{};
    TornadoTrack track{};
    TornadoNature nature{};          // fire whirl / water / ground scour
};

// "physis.ignitions": fires started by the map at a tick (needs enableDisasters).
//   [{"center": [x, z], "radiusMeters": 6, "strength": 1, "startSeconds": 0}]
struct AuthoredIgnition {
    Vec3 center{};
    Real radiusMeters = Real::fromInt(2);
    Real strength = Real::fromInt(1);
    std::uint64_t tick = 1;          // climate tick it is applied on (>= 1)
};

// Parses physisBlock["tornadoes"] (absent = empty). Throws std::invalid_argument
// on malformed data, before anything is installed. Sorted by id.
std::vector<AuthoredTornado> parseTornadoes(const Json& physisBlock, std::uint32_t ticksPerSecond = 20);

inline void spawnTornadoes(World& world, const std::vector<AuthoredTornado>& list) {
    for (const auto& a : list) (void)spawnTornado(world, a.storm, a.track, a.nature);
}

// Parses physisBlock["ignitions"] (absent = empty), sorted by tick then input order.
std::vector<AuthoredIgnition> parseIgnitions(const Json& physisBlock, std::uint32_t ticksPerSecond = 20);

// Sets every PHYSIS cell whose centre is within the radius (and at least the
// cell under the centre) on fire. Returns the number of cells ignited.
inline std::uint32_t applyIgnition(World& world, const AuthoredIgnition& g) {
    const auto* state = world.resourceConst<State>();
    if (!state || !world.resourceConst<DisasterState>()) return 0;
    using namespace tornado_detail;
    const auto grid = gridOf(*state);
    Vec3 place = g.center;
    Lists l;
    l.storm = numbersIn<3>(place);
    const auto box = Rules::window(l, g.radiusMeters, grid);
    std::vector<std::uint8_t> lit(box.cells());
    Rules::circle(l, g.radiusMeters, grid[4], box, lit);
    std::uint32_t n = 0;
    std::size_t i = 0;
    for (std::int32_t z = box.at[1]; z <= box.at[3]; ++z)
        for (std::int32_t x = box.at[0]; x <= box.at[2]; ++x)
            if (lit[i++] && ignite(world, x, z, g.strength)) ++n;
    return n;
}

} // namespace nemi::physis
