#pragma once
#include <aiverselib/BehaviorSimulationLod.h>
#include "engine/sim/Simulation.h"

namespace aiverse::lib {
struct AiDecisionLodComponent {AiDecisionLod cadence;};
inline void io(Archive& a,AiDecisionLodComponent& c) {
    auto& s=c.cadence;
    if (a.writing() && !validAiDecisionLod(s)) {a.fail();return;}
    auto tier=static_cast<std::uint8_t>(s.tier);
    a(tier,s.period,s.sampleTick,s.lastGrantTick,s.sampled,s.granted,s.promoted);
    s.tier=static_cast<world::SimulationLodTier>(tier);
    if (!a.ok() || !validAiDecisionLod(s)) a.fail();
}
inline void registerAiDecisionLodComponent(Simulation& sim) {
    sim.registerPersistentComponent<AiDecisionLodComponent>("ai.decision.lod",1);
}
// Trusted observation owner calls before shared-budget system. Distance and
// critical status must be sourced from authoritative world queries, not a
// client camera, UI, asset residency or unvalidated network parameters.
inline bool sampleAiDecisionLod(Simulation& sim,Entity actor,const world::SimulationLodConfig& config,
    std::optional<std::uint64_t> distance,std::uint64_t stableId,bool critical=false) {
    auto& w=sim.world();
    const World& read=w;
    const auto* c=read.tryGetConst<AiDecisionLodComponent>(actor);
    if (!c) return false;
    auto staged=c->cadence;
    if (!sampleAiDecisionLod(staged,config,distance,stableId,sim.tick(),critical)) return false;
    auto* out=w.tryGet<AiDecisionLodComponent>(actor);
    if (!out) return false;
    out->cadence=staged;
    return true;
}
} // namespace aiverse::lib
