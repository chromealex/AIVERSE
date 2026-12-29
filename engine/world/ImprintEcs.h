// IMPRINT: persistent world-cell traces, scent and residue; no VFX/terrain copy.
// Producers send quantized contact/deposit data into existing ECS cells.
// In Fledge: engine/fledge/imprint.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstdint>
#include <string>
#include <utility>

namespace nemi::imprint {
using I=std::int64_t;
inline constexpr I kMaxLevel=1000000,kMaxRate=100000;
inline constexpr std::size_t kMaxCells=8192,kMaxLinks=32768,kMaxSources=8192;
struct Cell {
    I footprint=0,scent=0,residue=0;
    I footprintFade=10,scentFade=10,residueFade=1;
    bool enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Link {
    Entity a=kNullEntity,b=kNullEntity;
    I transfer=0; // maximum concentration-gradient exchange per tick
    bool enabled=true;
};
struct Deposit {
    Entity cell=kNullEntity;
    I footprint=0,scent=0,residue=0;
    bool enabled=true;
};
inline bool inLevel(I v){return v>=0&&v<=kMaxLevel;}
inline bool inRate(I v){return v>=0&&v<=kMaxRate;}
inline bool valid(const Cell& c){
    return inLevel(c.footprint)&&inLevel(c.scent)&&inLevel(c.residue)&&
           inRate(c.footprintFade)&&inRate(c.scentFade)&&inRate(c.residueFade);
}
inline bool valid(const Link& l){return inRate(l.transfer);}
inline bool valid(const Deposit& d){
    return inRate(d.footprint)&&inRate(d.scent)&&inRate(d.residue);
}
inline void io(Archive& a,Cell& v){
    a(v.footprint,v.scent,v.residue,v.footprintFade,v.scentFade,
      v.residueFade,v.enabled,v.sampledTick);
    if(!a.writing()&&!valid(v))a.fail();
}
inline void io(Archive& a,Link& v){
    a(v.a,v.b,v.transfer,v.enabled);
    if(!a.writing()&&!valid(v))a.fail();
}
inline void io(Archive& a,Deposit& v){
    a(v.cell,v.footprint,v.scent,v.residue,v.enabled);
    if(!a.writing()&&!valid(v))a.fail();
}
// Deterministic stage->commit update. Stale generation links are ignored.
// Footprints mostly decay, scent diffuses through authored adjacency;
// the same rules apply to all three independent, nonnegative quantities.
bool advance(World& world,std::uint32_t tick);
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Cell>("imprint.cell",1);
    sim.registerPersistentComponent<Link>("imprint.link",1);
    sim.registerPersistentComponent<Deposit>("imprint.deposit",1);
}
inline void install(Simulation& sim,std::string name="imprint.diffusion"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Link, Deposit>()
        .write<Cell>().stage("imprint"),
        [](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::imprint
