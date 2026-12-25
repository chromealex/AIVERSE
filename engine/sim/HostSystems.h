#pragma once
// The nested system registration shares the simulation lifecycle and typed lookup.
#include "Simulation.h"

namespace aiverse {
// World resource of a match where the grid systems and a HostSystems share one Simulation (GameCore::setup). Setup
// data only: never hashed or saved. A host reads it to leave to the grid what the grid already owns.
struct SharedMatch {
    bool gridVehicles = false;   // rules "driving": the VehicleDrive entities and the map's race are the grid's
};
// Both sides number their SimEvents from 1. In a shared match a host's events are kHostEventBase + its own number,
// so triggers, statistics and views of the grid never take a character's shot for a unit's death.
constexpr uint16_t kHostEventBase = 0x4000;
inline uint16_t hostEventType(const World& w, uint16_t type) {
    return type && w.resourceConst<SharedMatch>() ? uint16_t(kHostEventBase + type) : type;
}
}
