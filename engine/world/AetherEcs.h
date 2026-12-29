// AETHER: deterministic multi-species gas transport between ECS cell entities.
// PHYSIS remains the authoritative owner of wind/climate/fire. No renderer code.
// In Fledge: engine/fledge/aether.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <functional>
#include <span>
#include <string>
#include <utility>
#include <vector>

namespace nemi::aether {
using Mass=std::int64_t;
inline constexpr Mass kMaxCellMass=1000000000;
inline constexpr Mass kMaxDuctRate=10000000;
inline constexpr std::size_t kMaxCells=8192;
inline constexpr std::size_t kMaxDucts=32768;
inline constexpr std::size_t kMaxFluxes=8192;

// Arbitrary nonnegative game-quantized mass in equal-volume gas cells.
// All output-affecting gas species and clocks remain authoritative ECS data.
// Never overwrite a PHYSIS Atmosphere component or duplicate weather.
struct GasCell {
    Mass smoke=0, toxin=0, oxygen=0;
    std::uint32_t sampledTick=std::numeric_limits<std::uint32_t>::max();
    bool enabled=true;
};
// A duct allows concentration-driven diffusion. Opening a door can enable the
// duct. The direction restriction is a *one-way valve*, not wind advection.
struct GasDuct {
    Entity from=kNullEntity,to=kNullEntity;
    Mass maximumPerTick=0;
    bool oneWay=false,enabled=true;
};
// Positive source or negative sink applied after diffusion each tick.
// A source can be placed on any ECS entity and target a generation-safe cell.
struct GasFlux {
    Entity cell=kNullEntity;
    Mass smoke=0,toxin=0,oxygen=0;
    bool enabled=true;
};
inline void io(Archive& a,GasCell& value){
    a(value.smoke,value.toxin,value.oxygen,value.sampledTick,value.enabled);
    if(!a.writing() && (value.smoke<0||value.smoke>kMaxCellMass||
                        value.toxin<0||value.toxin>kMaxCellMass||
                        value.oxygen<0||value.oxygen>kMaxCellMass))a.fail();
}
inline void io(Archive& a,GasDuct& value){
    a(value.from,value.to,value.maximumPerTick,value.oneWay,value.enabled);
    if(!a.writing() && (value.maximumPerTick<0||
                        value.maximumPerTick>kMaxDuctRate))a.fail();
}
inline void io(Archive& a,GasFlux& value){
    a(value.cell,value.smoke,value.toxin,value.oxygen,value.enabled);
    if(!a.writing() && (value.smoke< -kMaxDuctRate||
                        value.smoke>kMaxDuctRate||
                        value.toxin< -kMaxDuctRate||
                        value.toxin>kMaxDuctRate||
                        value.oxygen< -kMaxDuctRate||
                        value.oxygen>kMaxDuctRate))a.fail();
}
inline bool inRange(Mass v){return v>=0&&v<=kMaxCellMass;}
inline bool valid(const GasCell& c){
    return inRange(c.smoke)&&inRange(c.toxin)&&inRange(c.oxygen);
}
inline bool valid(const GasDuct& d){
    return d.maximumPerTick>=0 && d.maximumPerTick<=kMaxDuctRate;
}
inline bool valid(const GasFlux& s){
    return s.smoke>= -kMaxDuctRate&&s.smoke<=kMaxDuctRate &&
           s.toxin>= -kMaxDuctRate&&s.toxin<=kMaxDuctRate &&
           s.oxygen>= -kMaxDuctRate&&s.oxygen<=kMaxDuctRate;
}
// Read: GasCell, GasDuct, GasFlux. Write: GasCell ONLY.
// Stages all three species + sources transactionally; a failed budget,
// invalid mass or invalid active flux does not touch authoritative data.
// Stable packed Entity ordering makes results independent of pool layout.
bool advance(World& world,std::uint32_t tick);
// What gravity and warmth add to the difference that drives a gas: for each
// way and each of the three species in thousandths of the mean of both ends.
// Ways run between places of `cells`. False refuses the tick; the World must not change.
struct Ways {
    std::span<const Entity> cells;
    std::span<const std::int32_t> from,to;
    std::span<const Mass> cap;
};
using LeanOf=std::function<bool(const World&,const Ways&,std::vector<Mass>& lean)>;
bool advanceWithLean(World& world,std::uint32_t tick,const LeanOf& lean);
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<GasCell>("aether.gas_cell",1);
    sim.registerPersistentComponent<GasDuct>("aether.duct",1);
    sim.registerPersistentComponent<GasFlux>("aether.flux",1);
}
inline void install(Simulation& sim,std::string name="aether.transport"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<GasDuct, GasFlux>()
        .write<GasCell>().stage("aether"), [](Simulation& s){
        (void)advance(s.world(),s.tick());
    });
}
} // namespace nemi::aether
