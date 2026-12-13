#pragma once
// Registers the LIQUA components with the persistent ECS registry and adds the "liqua.step" system.
// Call once in the authoritative Simulation::setup phase, before the registry seals.
#include "LiquaEcs.h"
#include "engine/sim/Simulation.h"

namespace aiverse::fluid {

inline void install(Simulation& sim) {
    sim.registerPersistentComponent<LiquaVolume>("liqua.volume", 1);
    sim.registerPersistentComponent<LiquaEmitterLink>("liqua.emitter", 1);
    sim.registerPersistentComponent<LiquaDrainLink>("liqua.drain", 1);
    sim.registerPersistentComponent<LiquaBodyLink>("liqua.body", 1);
    sim.registerPersistentComponent<LiquaLook>("liqua.look", 1);
    sim.addSystem("liqua.step", [](Simulation& s) { stepVolumes(s.world()); });
}

} // namespace aiverse::fluid
