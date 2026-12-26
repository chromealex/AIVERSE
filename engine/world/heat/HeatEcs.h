// Heat in the world: fields of matter and what warms or cools them, as entities. Map section "heat" (docs/heat.md).
//
// System "heat.step": air of this tick from the sources (and the climate of PHYSIS where asked), conduction, melting, flow. It
// is the only writer of HeatVolume. A host reads HeatVolume::field for walking, shots and pictures; field.version() tells
// when the shape changed.
#pragma once
#include "HeatField.h"
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include "engine/sim/CommonComponents.h"
#include "engine/sim/Simulation.h"
#include <functional>
#include <string>

namespace aiverse::heat {

struct HeatVolume {
    HeatField field;
    Vec3 origin{};                        // metres, the lowest corner
    bool climate = false;                 // the air follows the weather of PHYSIS
    bool walls = false;                   // solid matter and deep liquid stop walkers of the map
    std::vector<uint8_t> stopped;         // map cells this volume keeps closed, by the host
    uint32_t seen = 0;                    // version() the host has looked at
    uint64_t melted = 0, frozen = 0, boiled = 0;   // cells since the start
};
// A torch, a stove, a frost spell. On an entity with a Transform `at` is an offset, else a place in the world.
struct HeatSource {
    Vec3 at{};
    Real radius = Real::fromInt(1), kelvin = Real::fromInt(900), wind = Real::fromInt(6);
    bool enabled = true;
};
template <class A> void io(A& a, HeatVolume& v) {
    io(a, v.field);
    a(v.origin.x, v.origin.y, v.origin.z, v.climate, v.walls, v.stopped, v.seen, v.melted, v.frozen, v.boiled);
}
template <class A> void io(A& a, HeatSource& s) { a(s.at.x, s.at.y, s.at.z, s.radius, s.kelvin, s.wind, s.enabled); }

// Air temperature in kelvins at a place, false: no weather there.
using HeatClimate = std::function<bool(const World&, Vec3, float&)>;
void stepHeat(World& world, const HeatClimate& climate = {});
void installHeat(Simulation& sim, HeatClimate climate = {});

// {"volumes": [{"at": [x, y, z], "size": [w, h, d], "cell": 0.25, "ambient": 20, "speed": 60, "climate": false, "walls": true, "ground": false, "drains": false,
//   "matter": [{"is": "ice", "at": [x, y, z], "size": [w, h, d], "temperature": -10}]}],
//  "sources": [{"at": [x, y, z], "radius": 2, "temperature": 900, "wind": 6, "enabled": true}]}   metres and degrees Celsius
// Throws std::runtime_error with the path of a bad value.
struct HeatScene { std::vector<HeatVolume> volumes; std::vector<HeatSource> sources; };
HeatScene parseHeat(const Json& j, uint32_t tickRate, const std::string& path = "heat");
void spawnHeat(Simulation& sim, HeatScene scene);

} // namespace aiverse::heat
