#pragma once
// The nested system registration shares the simulation lifecycle and typed lookup.
#include "Simulation.h"
#include "../core/Archive.h"
#include <string>
#include <vector>

namespace aiverse {
// World resource of a match where the grid systems and a HostSystems share one Simulation (GameCore::setup). Setup
// data only: never hashed or saved. A host reads it to leave to the grid what the grid already owns.
struct SharedMatch {
    bool gridVehicles = false;   // rules "driving": the VehicleDrive entities and the map's race are the grid's
    std::vector<std::string> damageTypes;   // the grid's damage types: GridHit::damageType is an index of this list
};
// Component of every unit and building that the host's characters can meet. "shared.bodies" writes it from the grid's
// components when a tick starts. `team` is the owner's team; 0 = passive neutral, 255 = hostile to everybody.
struct GridBody {
    uint8_t team = 0;
    bool structure = false;   // solid box of its footprint; a unit is an upright cylinder of `radius` inside the box
    Real radius{};
    Vec3 min{}, max{};
    bool hostileTo(uint8_t other) const { return team == 255 || (team && team != other); }
    // Where a character of `reach` around its axis and `height` stands inside this unit: the way out of it. Zero = apart.
    Vec3 pushOut(Vec3 feet, Real reach, Real height) const {
        if (structure) return {};
        reach += radius;
        Vec2 away{feet.x - (min.x + max.x) / 2, feet.z - (min.z + max.z) / 2};
        if (fxAbs(away.x) >= reach || fxAbs(away.y) >= reach || feet.y >= max.y || feet.y + height <= min.y) return {};
        const Real distance = away.length();
        if (distance >= reach) return {};
        away = distance > Real{} ? away / distance : Vec2{Real::fromInt(1), Real{}};
        return {away.x * (reach - distance), Real{}, away.y * (reach - distance)};
    }
    bool operator==(const GridBody&) const = default;
    friend void io(Archive& a, GridBody& b) { a(b.team, b.structure, b.radius, b.min, b.max); }
};
constexpr uint16_t kNoDamageType = 0xffff;   // no damage table
// A character's hit on a grid body. The grid applies it with its own damage rules right after the host's systems.
struct GridHit {
    Entity target;
    uint8_t slot = 0;
    int32_t amount = 0;
    uint16_t damageType = kNoDamageType;
};
struct GridHits { std::vector<GridHit> queue; };   // World resource, in the order they happened; empty between ticks
// One character as the grid sees it (HostSystems::characters).
struct HostCharacter {
    uint8_t slot = 0;
    int32_t health = 0;   // 0..100, 0 = dead
    Vec3 pos{};           // feet
    Real yaw{};           // turns; 0 looks along +Z
};
// Both sides number their SimEvents from 1. In a shared match a host's events are kHostEventBase + its own number,
// so triggers, statistics and views of the grid never take a character's shot for a unit's death.
constexpr uint16_t kHostEventBase = 0x4000;
inline uint16_t hostEventType(const World& w, uint16_t type) {
    return type && w.resourceConst<SharedMatch>() ? uint16_t(kHostEventBase + type) : type;
}
}
