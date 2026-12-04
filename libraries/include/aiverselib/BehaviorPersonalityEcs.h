#pragma once
#include <aiverselib/BehaviorMemoryEcs.h>
#include <aiverselib/BehaviorPersonality.h>
#include <aiverselib/BehaviorBudgetEcs.h>

namespace aiverse::lib {
struct AiPersonalityComponent {AiPersonality personality;};
inline void io(Archive& a,AiPersonalityComponent& c) {
    auto& p=c.personality;
    if (a.writing() && !validAiPersonality(p)) {a.fail();return;}
    for (auto& v:p.traits) a(v);
    a(p.recoveryPerTick,p.revision,p.lastEvent,p.lastTick);
    for (auto& v:p.affect) a(v);
    if (!validAiPersonality(p)) a.fail();
}
inline void registerAiPersonalityComponent(Simulation& sim) {
    sim.registerPersistentComponent<AiPersonalityComponent>("ai.personality",1);
}
// Owner maps authorized receipts to affect impulses. No arbitrary client events.
template<class Authorize>
bool recordAiAffect(Simulation& sim,Entity observer,std::uint64_t revision,
                    const AiAffectEvent& event,Authorize authorize) {
    auto& world=sim.world();
    const World& read=world;
    const auto* c=read.tryGetConst<AiPersonalityComponent>(observer);
    if (!c || !authorize(observer,event)) return false;
    auto staged=c->personality;
    if (!applyAiAffect(staged,revision,event,sim.tick())) return false;
    auto* out=world.tryGet<AiPersonalityComponent>(observer);
    if (!out) return false;
    out->personality=staged;
    return true;
}
inline AiMotivationChoice chooseAiMotivation(const Simulation& sim,Entity observer,
    std::span<const AiMotivationGoal> goals,std::size_t workBudget) {
    const auto& world=sim.world();
    const auto* p=world.tryGetConst<AiPersonalityComponent>(observer);
    const auto* m=world.tryGetConst<AiMemoryComponent>(observer);
    if (!p) return {};
    return chooseAiMotivation(p->personality,m?&m->memory:nullptr,goals,sim.tick(),workBudget);
}
// Advisory ranking consumes the declared work cap once. The result is not
// an action and cannot use the command admission gate.
inline AiMotivationChoice chooseAiMotivationForGrant(Simulation& sim,Entity observer,
    std::span<const AiMotivationGoal> goals,std::uint32_t workBudget) {
    auto& w=sim.world();
    if (!w.resourceConst<AiSharedBudget>() || !workBudget || workBudget>65536 ||
        goals.size()>aiMotivationLimit ||
        !consumeAiChannel(w,observer,sim.tick(),AiChannel::Motivation,workBudget)) return {};
    return chooseAiMotivation(static_cast<const Simulation&>(sim),observer,goals,workBudget);
}
} // namespace aiverse::lib
