// IMPRINT: persistent movement-to-trail emitters for any game's actors.
// The existing movement/NavMesh/Box3D host owns positions and calls
// sampleMotion() at an authoritative ECS barrier. This module only
// converts validated movement into trace deposits on canonical IMPRINT cells.
#pragma once
#include "ImprintEcs.h"
#include "engine/world/ProcessTrails.h" // the tracker and stampMotion(), in Fledge
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::imprint {
inline constexpr std::size_t kMaxTrackers=8192;
inline void io(Archive& a,Tracker& v){
    a(v.source,v.cell,v.lastX,v.lastZ,v.currentX,v.currentZ,
      v.minimumDistance,v.footprint,v.scent,v.residue,v.motionTick,
      v.emittedTick,v.initialized,v.enabled);
    if(!a.writing()&&!valid(v))a.fail();
}
// Record one authoritative position sample. Repeated sample for one tick
// replaces the pending motion snapshot, never applies an extra footprint.
// Source and target are generation-safe and must remain valid at emission.
inline bool sampleMotion(World& world,Entity tracker,
                         std::uint32_t tick,I x,I z){
    if(!world.alive(tracker)||x< -1000000||x>1000000||
       z< -1000000||z>1000000)return false;
    const auto* current=static_cast<const World&>(world)
                         .tryGetConst<Tracker>(tracker);
    if(!current||!valid(*current)||!current->enabled||
       current->emittedTick==tick||
       (current->motionTick!=UINT32_MAX&&tick<current->motionTick))
        return false;
    auto& writable=world.get<Tracker>(tracker);
    writable.currentX=x;
    writable.currentZ=z;
    writable.motionTick=tick;
    return true;
}
// stampMotion() must execute after movement producer data is sampled but before the
// normal imprint::advance; it stages every trace update atomically.
inline void installTrails(Simulation& sim,
                          std::string name="imprint.motion_trails"){
    sim.registerPersistentComponent<Tracker>("imprint.tracker",1);
    sim.addSystem(SystemAccess::named(std::move(name))
        .write<Tracker, Cell>().stage("imprint.trails"), [](Simulation& s){
        (void)stampMotion(s.world(),s.tick());
    });
}
} // namespace nemi::imprint
