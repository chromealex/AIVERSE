#pragma once
#include <aiverselib/BehaviorEvolution.h>
#include <aiverselib/BehaviorGroupEcs.h>

namespace aiverse::lib {
struct AiEvolutionComponent {AiEvolutionState state;};
// A trial assignment is not membership or permission. Actor is the existing
// entity; group generation and exact immutable-per-generation genome slot
// fence delayed outcomes. One pending assignment per actor.
struct AiEvolutionTrialComponent {
    Entity group{kNullEntity};
    std::uint64_t lastAssignment{};
    std::uint32_t generation{},genome{},startedTick{};
    bool active{};
};
inline bool validAiEvolutionTrial(const AiEvolutionTrialComponent& t){
    return t.active?t.group.valid()&&t.lastAssignment&&t.genome&&t.genome<=aiEvolutionPopulationLimit:
        !t.group.valid()&&!t.generation&&!t.genome&&!t.startedTick;
}
inline void io(Archive& a,AiEvolutionComponent& c){
    auto& s=c.state;auto& cfg=s.config;
    if(a.writing()&&!validAiEvolution(s)){a.fail();return;}
    a(cfg.eliteCount,cfg.parentCount,cfg.mutationPermille,cfg.mutationAmplitude,cfg.trialsPerGenome,cfg.seed,
        s.revision,s.lastReceipt,s.generation,s.lastTick,s.hasPrevious,s.previousBestMilli,s.previousMeanMilli);
    std::uint32_t n=static_cast<std::uint32_t>(s.population.size());a(n);
    if(!a.ok()||n<2||n>aiEvolutionPopulationLimit){a.fail();return;}
    if(!a.writing())s.population.resize(n);
    for(auto& g:s.population){
        a(g.id,g.samples,g.fitnessSum);for(auto& v:g.genes)a(v);
    }
    if(!a.ok()||!validAiEvolution(s))a.fail();
}
inline void io(Archive& a,AiEvolutionTrialComponent& t){
    a(t.group,t.lastAssignment,t.generation,t.genome,t.startedTick,t.active);
    if(!a.ok()||!validAiEvolutionTrial(t))a.fail();
}
inline void registerAiEvolutionComponents(Simulation& sim){
    sim.registerPersistentComponent<AiEvolutionComponent>("ai.evolution.population",1);
    sim.registerPersistentComponent<AiEvolutionTrialComponent>("ai.evolution.trial",1);
}
// Owner controls allocation of comparable trials and must not overbook
// remaining samples. Explicit assignment is required; no entity spawning.
template<class Authorize>
bool assignAiEvolutionTrial(Simulation& sim,Entity group,Entity actor,std::uint32_t genome,
    std::uint64_t assignment,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiEvolutionComponent>(group);
    const auto* t=read.tryGetConst<AiEvolutionTrialComponent>(actor);
    if(!c||!t||!validAiEvolution(c->state)||!validAiEvolutionTrial(*t)||t->active||
        assignment<=t->lastAssignment||!aiGroupMember(read,group,actor))return false;
    const auto* g=findAiGenome(c->state,genome);
    if(!g||g->samples>=c->state.config.trialsPerGenome||
        !authorize(read,group,actor,c->state.generation,*g,assignment))return false;
    auto* out=w.tryGet<AiEvolutionTrialComponent>(actor);
    if(!out)return false;
    *out={group,assignment,c->state.generation,genome,sim.tick(),true};return true;
}
// Live group scope and generation are rechecked on every read.
inline const AiStrategyGenome* currentAiEvolutionGenome(const Simulation& sim,Entity actor){
    const auto& w=sim.world();
    const auto* t=w.tryGetConst<AiEvolutionTrialComponent>(actor);
    if(!t||!validAiEvolutionTrial(*t)||!t->active||!aiGroupMember(w,t->group,actor))return nullptr;
    const auto* c=w.tryGetConst<AiEvolutionComponent>(t->group);
    if(!c||!validAiEvolution(c->state)||t->generation!=c->state.generation)return nullptr;
    return findAiGenome(c->state,t->genome);
}
inline void clearAiEvolutionTrial(AiEvolutionTrialComponent& t){
    const auto assignment=t.lastAssignment;t={};t.lastAssignment=assignment;
}
// Actual trial completion and group-scoped receipt come from the game owner.
// Atomic publication at a deterministic barrier, no model-generated reward.
template<class Verify>
bool finishAiEvolutionTrial(Simulation& sim,Entity actor,std::uint64_t assignment,
    std::uint64_t revision,const AiEvolutionFitness& f,Verify verify){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* t=read.tryGetConst<AiEvolutionTrialComponent>(actor);
    const auto* genome=currentAiEvolutionGenome(sim,actor);
    if(!t||!genome||t->lastAssignment!=assignment||tick<=t->startedTick||
        f.generation!=t->generation||f.genome!=t->genome||
        !verify(read,actor,*t,*genome,f,tick))return false;
    const auto group=t->group;
    const auto* c=read.tryGetConst<AiEvolutionComponent>(group);
    if(!c)return false;
    auto staged=c->state;
    if(!recordAiEvolutionFitness(staged,revision,f,tick))return false;
    auto* out=w.tryGet<AiEvolutionComponent>(group);
    auto* trial=w.tryGet<AiEvolutionTrialComponent>(actor);
    if(!out||!trial)return false;
    out->state=std::move(staged);clearAiEvolutionTrial(*trial);return true;
}
// Cancel without inventing fitness, including stale/departed trial cleanup.
template<class Authorize>
bool cancelAiEvolutionTrial(Simulation& sim,Entity actor,std::uint64_t assignment,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* t=read.tryGetConst<AiEvolutionTrialComponent>(actor);
    if(!t||!validAiEvolutionTrial(*t)||!t->active||t->lastAssignment!=assignment||
        !authorize(read,actor,*t))return false;
    auto* out=w.tryGet<AiEvolutionTrialComponent>(actor);
    if(!out)return false;
    clearAiEvolutionTrial(*out);return true;
}
// Group uses the existing shared budget for generation transition. The
// population owner confirms fair trial conditions and no live outstanding
// trial before committing. Old generation assignments never grant advice.
template<class Authorize>
bool evolveAiPopulation(Simulation& sim,Entity group,std::uint64_t revision,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiEvolutionComponent>(group);
    if(!c||!read.tryGetConst<AiBlackboardComponent>(group)||c->state.revision!=revision||
        !aiEvolutionReady(c->state)||!read.resourceConst<AiSharedBudget>()||
        !consumeAiChannel(w,group,sim.tick(),AiChannel::Evolution,aiEvolutionCredits)||
        !authorize(read,group,c->state))return false;
    auto staged=c->state;
    if(!advanceAiEvolution(staged,revision,sim.tick(),aiEvolutionCredits))return false;
    auto* out=w.tryGet<AiEvolutionComponent>(group);
    if(!out)return false;
    out->state=std::move(staged);return true;
}
inline std::optional<std::vector<AiMotivationGoal>> applyAiEvolutionToGoals(Simulation& sim,Entity actor,
    std::span<const AiMotivationGoal> goals,std::span<const AiEvolutionGoalMapping> mapping,std::uint32_t budget){
    auto& w=sim.world();
    const auto* g=currentAiEvolutionGenome(sim,actor);
    if(!g||goals.size()>aiMotivationLimit||mapping.size()>aiMotivationLimit||budget<512||budget>131072||
        !static_cast<const World&>(w).resourceConst<AiSharedBudget>()||
        !consumeAiChannel(w,actor,sim.tick(),AiChannel::Evolution,budget))return {};
    return applyAiEvolutionGenes(g->genes,goals,mapping);
}
} // namespace aiverse::lib
