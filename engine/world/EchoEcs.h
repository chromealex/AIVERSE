// ECHO: zone-portal acoustic gameplay propagation. Opt-in, integer-authoritative ECS.
// This is NOT an audio renderer: sound playback is a presentation consumer.
// In Fledge: engine/fledge/echo.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::echo {
using Intensity=std::int64_t;
inline constexpr Intensity kMaxIntensity=1000000;
inline constexpr std::size_t kMaxZones=4096;
inline constexpr std::size_t kMaxPortals=16384;
inline constexpr std::size_t kMaxEmitters=256;

// A zone is a room/region node. No global mutable zone graph or hidden game state.
struct AcousticZone {bool enabled=true;};
struct AcousticPortal {
    Entity from=kNullEntity,to=kNullEntity;
    Intensity loss=0; // attenuation in integer intensity units
    bool bidirectional=true,enabled=true;
};
struct AcousticEmitter {
    Entity zone=kNullEntity;
    Intensity intensity=0; // 1..kMaxIntensity
    bool enabled=true;
};
struct AcousticReceiver {
    Entity zone=kNullEntity;
    Intensity threshold=1; // 0..kMaxIntensity
    bool enabled=true;
};
struct AcousticHearing {
    Entity source=kNullEntity;       // generation-safe source entity
    Intensity intensity=-1;         // -1 when nothing qualifies
    std::uint32_t sampledTick=0;
    bool audible=false,valid=false; // valid means receiver's zone is active
};

inline void io(Archive& a,AcousticZone& v){a(v.enabled);}
inline void io(Archive& a,AcousticPortal& v){
    a(v.from,v.to,v.loss,v.bidirectional,v.enabled);
    if(!a.writing() && (v.loss<0||v.loss>kMaxIntensity))a.fail();
}
inline void io(Archive& a,AcousticEmitter& v){
    a(v.zone,v.intensity,v.enabled);
    if(!a.writing() && (v.intensity<0||v.intensity>kMaxIntensity))a.fail();
}
inline void io(Archive& a,AcousticReceiver& v){
    a(v.zone,v.threshold,v.enabled);
    if(!a.writing() && (v.threshold<0||v.threshold>kMaxIntensity))a.fail();
}
inline void io(Archive& a,AcousticHearing& v){
    a(v.source,v.intensity,v.sampledTick,v.audible,v.valid);
    if(!a.writing() && (v.intensity< -1||v.intensity>kMaxIntensity))a.fail();
}

// Read: Zone, Portal, Emitter, Receiver. Write: Hearing only.
// Stable entity-ID ordering makes results independent of ECS dense insertion order.
// Invalid or destroyed Entity references are ignored, never rebound by index.
// Returns false on excessive graph size; outputs remain cleared for this tick.
bool propagate(World& world,std::uint32_t tick);

// Register only when opted in; old projects retain their save manifest.
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<AcousticZone>("echo.zone",1);
    sim.registerPersistentComponent<AcousticPortal>("echo.portal",1);
    sim.registerPersistentComponent<AcousticEmitter>("echo.emitter",1);
    sim.registerPersistentComponent<AcousticReceiver>("echo.receiver",1);
    sim.registerPersistentComponent<AcousticHearing>("echo.hearing",1);
}
// Call during native GameModule::setup after any authoritative sound emitters.
// Never install twice in the same module.
inline void install(Simulation& sim,std::string name="echo.propagation"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<AcousticReceiver, AcousticZone, AcousticPortal, AcousticEmitter>()
        .write<AcousticHearing>().stage("echo"), [](Simulation& s){
        (void)propagate(s.world(),s.tick());
    });
}
} // namespace nemi::echo
