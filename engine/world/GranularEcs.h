// GRANULAR: deterministic bounded cellular solid settling and deposition.
// Owns quantized grains only. TerraWeave owns terrain; Box3D owns rigid bodies.
// In Fledge: engine/fledge/granular.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace nemi::granular {
using I=std::int64_t;
inline constexpr std::size_t kMaxFields=16,kMaxSources=4096;
inline constexpr std::uint16_t kMaxDimension=128;
inline constexpr I kMaxCellMass=1000000,kMaxSourceRate=100000;
struct Field {
    std::uint16_t width=1,height=1;
    I capacity=1000;
    std::vector<I> mass{0};
    std::vector<std::uint8_t> solid{0}; // 1=blocking boundary
    bool enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Source {
    Entity field=kNullEntity;
    std::uint16_t x=0,y=0;
    I delta=0; // +deposition, -excavation; owning game decides the source
    bool enabled=true;
};
bool valid(const Field& f);
inline bool valid(const Source& s){
    return s.delta>=-kMaxSourceRate&&s.delta<=kMaxSourceRate;
}
inline void io(Archive& a,Field& f){
    a(f.width,f.height,f.capacity,f.mass,f.solid,f.enabled,f.sampledTick);
    if(!a.writing()&&!valid(f))a.fail();
}
inline void io(Archive& a,Source& s){
    a(s.field,s.x,s.y,s.delta,s.enabled);
    if(!a.writing()&&!valid(s))a.fail();
}
// Derived activity for this invocation only; never serialized or used as a
// reason to skip future ticks. Quiet fields still receive their tick stamp.
struct SettlementActivity {
    std::size_t sourceRows=0,activeRows=0,skippedRows=0;
    std::size_t candidateCells=0,transfers=0;
    I movedMass=0;
};
// Where the grains of a field fall: along its rows (Down) or, by gravity, to another side.
enum class Way:std::uint8_t {None=0,Down=1,Up=2,Left=3,Right=4};
// Moves mass at most one row per tick, from the lowest row up; a parity of
// tick and place decides which diagonal comes first.
bool settle(Field& f,std::uint32_t tick,SettlementActivity* activity=nullptr,Way way=Way::Down);
// The way of an enabled field; nullopt fails the whole tick. Must not change the World.
using WayOf=std::function<std::optional<Way>(const World&,Entity)>;
// All fields settle and all sources give or take, or nothing changes. Without `way` grains fall down the rows.
bool advance(World& world,std::uint32_t tick,const WayOf& way={});
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Field>("granular.field",1);
    sim.registerPersistentComponent<Source>("granular.source",1);
}
inline void install(Simulation& sim,std::string name="granular.settle"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Source>()
        .write<Field>().stage("granular"),
        [](Simulation& s){(void)advance(s.world(),s.tick());});
}
} // namespace nemi::granular
