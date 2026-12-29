// CROWD: deterministic ECS group-slot allocation and bounded local avoidance.
// No renderer/navmesh ownership: game AI supplies candidate slots/targets.
// In Fledge: engine/fledge/crowd.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::crowd {
using I=std::int64_t;
inline constexpr I kCoord=1000000,kMaxRadius=2000,kMaxSpeed=1000;
inline constexpr std::size_t kMaxAgents=2048,kMaxSlots=4096,kMaxPreferences=2048;
struct Agent {
    I x=0,z=0,goalX=0,goalZ=0;
    I radius=20,speed=20;
    Entity allocated=kNullEntity;
    bool enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Slot {I x=0,z=0;bool enabled=true;};
struct Preference {
    Entity agent=kNullEntity;
    Entity options[4]{kNullEntity,kNullEntity,kNullEntity,kNullEntity};
    bool enabled=true;
};
inline void io(Archive& a,Agent& v){
    a(v.x,v.z,v.goalX,v.goalZ,v.radius,v.speed,v.allocated,v.enabled,v.sampledTick);
    if(!a.writing()&&(v.x < -kCoord||v.x>kCoord||v.z < -kCoord||v.z>kCoord||
       v.goalX < -kCoord||v.goalX>kCoord||v.goalZ < -kCoord||v.goalZ>kCoord||
       v.radius<0||v.radius>kMaxRadius||v.speed<0||v.speed>kMaxSpeed))a.fail();
}
inline void io(Archive& a,Slot& v){
    a(v.x,v.z,v.enabled);
    if(!a.writing()&&(v.x < -kCoord||v.x>kCoord||
       v.z < -kCoord||v.z>kCoord))a.fail();
}
inline void io(Archive& a,Preference& v){a(v.agent,v.options,v.enabled);}
inline bool valid(const Agent& v){
    return v.x>=-kCoord&&v.x<=kCoord&&v.z>=-kCoord&&v.z<=kCoord&&
       v.goalX>=-kCoord&&v.goalX<=kCoord&&v.goalZ>=-kCoord&&v.goalZ<=kCoord&&
       v.radius>=0&&v.radius<=kMaxRadius&&v.speed>=0&&v.speed<=kMaxSpeed;
}
inline bool valid(const Slot& v){
    return v.x>=-kCoord&&v.x<=kCoord&&v.z>=-kCoord&&v.z<=kCoord;
}
// Deterministic first-come reservation with a per-agent preferred slot list;
// avoidance only does local one-step collision rejection, not global RVO.
bool advance(World& world,std::uint32_t tick);
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Agent>("crowd.agent",1);
    sim.registerPersistentComponent<Slot>("crowd.slot",1);
    sim.registerPersistentComponent<Preference>("crowd.preference",1);
}
inline void install(Simulation& sim,std::string name="crowd.avoidance"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Slot, Preference>()
        .write<Agent>().stage("crowd"),
        [](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::crowd
