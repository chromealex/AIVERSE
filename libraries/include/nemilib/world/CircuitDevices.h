// CIRCUIT -> game objects: generic switches and powered device state.
// Game-independent ECS only: lights, doors, pumps and motors are external
// consumers of this state, never duplicated here.
#pragma once
#include "CircuitEcs.h"
#include "engine/world/ProcessTrails.h" // switches and devices, in Fledge
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::circuit {
inline constexpr std::size_t kMaxDevices=8192,kMaxSwitches=8192;
inline bool valid(const Device& d){
    return static_cast<std::uint8_t>(d.kind)<=5;
}
inline void io(Archive& a,Switch& s){a(s.node,s.closed,s.enabled);}
inline void io(Archive& a,Device& d){
    a(d.node,d.kind,d.requireSignal,d.enabled,d.active,d.valid,
      d.sampledTick,d.changedTick,d.transition);
    if(!a.writing()&&!valid(d))a.fail();
}
// Authoritative input command. This mutates only a switch, not the
// corresponding Node; node.drive is written by synchronizeSwitches in
// a deterministic phase preceding circuit.power_logic.
inline bool setSwitch(World& world,Entity switchEntity,bool closed){
    const auto* original=static_cast<const World&>(world)
                             .tryGetConst<Switch>(switchEntity);
    if(!original||!original->enabled||!world.alive(original->node)||
       !world.has<Node>(original->node))return false;
    world.get<Switch>(switchEntity).closed=closed;
    return true;
}
// synchronizeSwitches() before CIRCUIT and updateDevices() after it are in engine/world/ProcessTrails.h. The host sees edge transitions
// through changedTick+transition, stable under save/rollback and independent of render frame rate.
inline void registerDevicePersistence(Simulation& sim){
    sim.registerPersistentComponent<Switch>("circuit.switch",1);
    sim.registerPersistentComponent<Device>("circuit.device",1);
}
inline void installSwitches(Simulation& sim){
    sim.addSystem(SystemAccess::named("circuit.switch_inputs")
        .read<Switch>()
        .write<Node>().stage("circuit.input"), [](Simulation& s){
        (void)synchronizeSwitches(s.world());
    });
}
inline void installDevices(Simulation& sim){
    sim.addSystem(SystemAccess::named("circuit.device_outputs")
        .read<Node>()
        .write<Device>().stage("circuit.output"), [](Simulation& s){
        (void)updateDevices(s.world(),s.tick());
    });
}
} // namespace nemi::circuit
