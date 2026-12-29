// CIRCUIT: opt-in deterministic ECS power routing and one-tick logic signals.
// Authoritative game economy / electrical supply stays in its owning module;
// this graph reads explicitly provided generator supplies and loads only.
// In Fledge: engine/fledge/circuit.fdg; the C++ side is engine/world/fledge/Processes.cpp (link nemi_fledge).
#pragma once
#include "engine/sim/Simulation.h"
#include "engine/core/GraphPowerAllocation.h"
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nemi::circuit {
using I=std::int64_t;
inline constexpr I kMaxUnits=1000000;
inline constexpr std::size_t kMaxNodes=4096,kMaxWires=16384,kMaxGates=8192;
enum class Op:std::uint8_t {And=0,Or=1,Xor=2,Not=3};
struct Node {
    I supply=0,demand=0; // supply>0 marks generator, demand is optional load
    bool drive=false,powered=false,signal=false,enabled=true;
    std::uint32_t sampledTick=UINT32_MAX;
};
struct Wire {
    Entity from=kNullEntity,to=kNullEntity;
    bool bidirectional=true,enabled=true;
};
struct Gate {
    Entity inputA=kNullEntity,inputB=kNullEntity,output=kNullEntity;
    Op operation=Op::And;
    bool enabled=true;
};
inline bool valid(const Node& n){
    return n.supply>=0&&n.supply<=kMaxUnits&&
           n.demand>=0&&n.demand<=kMaxUnits;
}
inline void io(Archive& a,Node& n){
    a(n.supply,n.demand,n.drive,n.powered,n.signal,n.enabled,n.sampledTick);
    if(!a.writing()&&!valid(n))a.fail();
}
inline void io(Archive& a,Wire& w){a(w.from,w.to,w.bidirectional,w.enabled);}
inline void io(Archive& a,Gate& g){
    a(g.inputA,g.inputB,g.output,g.operation,g.enabled);
    if(!a.writing()&&static_cast<std::uint8_t>(g.operation)>3)a.fail();
}
// Producers own supply/demand and input drive. Output `powered/signal` is
// calculated here. No dynamic entities or nondeterministic circuit settling.
struct PowerCache {
    std::vector<std::int64_t> memberIds;
    lib::PowerRows rows;
};
bool advance(World& world,std::uint32_t tick,PowerCache& cache,
             lib::PowerAllocationActivity* activity=nullptr);
inline bool advance(World& world,std::uint32_t tick){
    PowerCache cache;
    return advance(world,tick,cache);
}
inline void registerPersistence(Simulation& sim){
    sim.registerPersistentComponent<Node>("circuit.node",1);
    sim.registerPersistentComponent<Wire>("circuit.wire",1);
    sim.registerPersistentComponent<Gate>("circuit.gate",1);
}
inline void install(Simulation& sim,std::string name="circuit.power_logic"){
    registerPersistence(sim);
    sim.addSystem(SystemAccess::named(std::move(name))
        .read<Gate, Wire>()
        .write<Node>().stage("circuit"),
        [cache=PowerCache{}](Simulation& s) mutable {(void)advance(s.world(),s.tick(),cache);});
}
} // namespace nemi::circuit
