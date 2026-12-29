// EVOLVE: deterministic long-term regional succession and deterioration.
// PHYSIS owns weather, TerraWeave terrain, and the game owns resources.
// EVOLVE stores an independent long-term progression state on selected regions.
// In Fledge: engine/fledge/evolve.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::evolve {
using I=std::int64_t;
inline constexpr I kMaxState=1000000000,kMaxRate=1000000;
inline constexpr std::uint32_t kMaxCatchupTicks=10000;
inline constexpr std::size_t kMaxRegions=8192,kMaxPressures=16384;
struct Region {
    I durability=kMaxState,fertility=500000000,succession=0,pollution=0;
    bool enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
// External, canonical climate/gameplay producers explicitly set these rates.
// A disabled pressure has no effect; all rates are per fixed simulation tick.
struct Pressure {
    Entity region=kNullEntity;
    I wear=0,recovery=0;
    I enrichment=0,consumption=0;
    I contamination=0,purification=0;
    I growth=0,regression=0;
    bool enabled=true;
};
inline bool inState(I v){return v>=0&&v<=kMaxState;}
inline bool inRate(I v){return v>=0&&v<=kMaxRate;}
inline bool valid(const Region& r){
    return inState(r.durability)&&inState(r.fertility)&&
           inState(r.succession)&&inState(r.pollution);
}
inline bool valid(const Pressure& p){
    return inRate(p.wear)&&inRate(p.recovery)&&
           inRate(p.enrichment)&&inRate(p.consumption)&&
           inRate(p.contamination)&&inRate(p.purification)&&
           inRate(p.growth)&&inRate(p.regression);
}
inline void io(Archive& a,Region& r){
    a(r.durability,r.fertility,r.succession,r.pollution,
      r.enabled,r.sampledTick);
    if(!a.writing()&&!valid(r))a.fail();
}
inline void io(Archive& a,Pressure& p){
    a(p.region,p.wear,p.recovery,p.enrichment,p.consumption,
      p.contamination,p.purification,p.growth,p.regression,p.enabled);
    if(!a.writing()&&!valid(p))a.fail();
}
// A tick skipped due to clock discontinuity is not silently applied as
// unlimited fast-forward; cap time jumps and preserve source determinism.
bool advance(World& world,std::uint32_t tick);
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Region>("evolve.region",1);
    sim.registerPersistentComponent<Pressure>("evolve.pressure",1);
}
inline void install(Simulation& sim,std::string name="evolve.succession"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Pressure>()
        .write<Region>().stage("evolve"),
        [](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::evolve
