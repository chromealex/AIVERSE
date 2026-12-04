#pragma once
#include <aiverselib/BehaviorPersonalityEcs.h>
#include <aiverselib/BehaviorGroupEcs.h>
#include <aiverselib/BehaviorSimulationLodEcs.h>
#include <aiverselib/BehaviorEcs.h>

namespace aiverse::lib {

// One trusted owner receipt, two persistent projections. Both stage before
// either is committed; no event queue, new identity or gameplay authority.
struct AiLivingEvent {
    AiEpisode episode;
    AiAffectEvent affect;
};
inline AiRememberResult applyAiLivingEvent(AiMemory& memory,AiPersonality& personality,
    std::uint64_t memoryRevision,std::uint64_t personalityRevision,AiLivingEvent event,
    std::uint64_t now) {
    if (event.episode.id!=event.affect.id || event.episode.confidence!=event.affect.confidence)
        return AiRememberResult::Invalid;
    auto stagedMemory=memory;
    auto stagedPersonality=personality;
    event.episode.learnedAt=now;
    const auto result=rememberAiEpisode(stagedMemory,memoryRevision,event.episode,now);
    if (result==AiRememberResult::Invalid ||
        !applyAiAffect(stagedPersonality,personalityRevision,event.affect,now))
        return AiRememberResult::Invalid;
    memory=std::move(stagedMemory);
    personality=stagedPersonality;
    return result;
}
// Authorize must verify the current actual owner receipt and its exact mapping
// to the event, and must be read-only. Call at the synchronous owner barrier.
template<class Authorize>
AiRememberResult recordAiLivingEvent(Simulation& sim,Entity observer,
    std::uint64_t memoryRevision,std::uint64_t personalityRevision,AiLivingEvent event,
    Authorize authorize) {
    auto& w=sim.world();
    const World& read=w;
    const auto* memory=read.tryGetConst<AiMemoryComponent>(observer);
    const auto* personality=read.tryGetConst<AiPersonalityComponent>(observer);
    event.episode.learnedAt=sim.tick();
    if (!memory || !personality || !authorize(read,observer,sim.tick(),event))
        return AiRememberResult::Invalid;
    auto stagedMemory=memory->memory;
    auto stagedPersonality=personality->personality;
    const auto result=applyAiLivingEvent(stagedMemory,stagedPersonality,
        memoryRevision,personalityRevision,event,sim.tick());
    if (result==AiRememberResult::Invalid) return result;
    // Acquire both existing writable components before publishing either.
    // These are distinct pools; no structural operations occur at this barrier.
    auto* outMemory=w.tryGet<AiMemoryComponent>(observer);
    auto* outPersonality=w.tryGet<AiPersonalityComponent>(observer);
    if (!outMemory || !outPersonality) return AiRememberResult::Invalid;
    outMemory->memory=std::move(stagedMemory);
    outPersonality->personality=stagedPersonality;
    return result;
}
struct AiMotivatedPlanBinding {
    std::uint32_t definition{};
    AiCondition goal{};
};
// Run after the shared budget and before ai.plan. The observation owner
// supplies the current revision and a read-only mapping from goal ID to an
// already-authorized planner definition/goal. No new action gate. An opted-in
// actor with no admitted goal fails closed for this tick, never falls back to
// its previous goal. Owner must advance revision for semantic retries.
template<class Resolve>
AiMotivationChoice bindAiMotivationToPlanning(Simulation& sim,Entity actor,
    std::span<const AiMotivationGoal> goals,std::uint32_t workBudget,Resolve resolve) {
    auto& w=sim.world();const World& read=w;
    const auto* participant=read.tryGetConst<AiBudgetParticipant>(actor);
    const auto* input=read.tryGetConst<AiPlanningInputComponent>(actor);
    if (!participant || !input || participant->sampleTick!=sim.tick() ||
        input->sampleTick!=sim.tick() || input->revision!=participant->revision) return {};
    const auto revision=input->revision;
    const auto choice=chooseAiMotivationForGrant(sim,actor,goals,workBudget);
    const auto binding=choice.valid&&choice.goal?resolve(choice.goal):
        std::optional<AiMotivatedPlanBinding>{};
    auto* out=w.tryGet<AiPlanningInputComponent>(actor);
    if (!out || out->revision!=revision || out->sampleTick!=sim.tick()) return {};
    if (!binding || !binding->definition || !binding->goal.valid()) {
        out->sampleTick=UINT32_MAX;
        return {};
    }
    const auto* gate=read.tryGetConst<AiDispatchComponent>(actor);
    const bool changed=out->definition!=binding->definition ||
        out->goal.yes!=binding->goal.yes || out->goal.no!=binding->goal.no;
    if (changed && gate && gate->stamp.consumed && gate->stamp.revision>=revision) {
        out->sampleTick=UINT32_MAX;
        return {};
    }
    out->definition=binding->definition;out->goal=binding->goal;
    return choice;
}
} // namespace aiverse::lib
