#pragma once
#include <aiverselib/BehaviorCulture.h>
#include <aiverselib/BehaviorGroupEcs.h>
#include <aiverselib/world/SocietyEcs.h>

namespace aiverse::lib {
struct AiCultureComponent {AiCulture culture;};
struct AiCulturalLearnerComponent {AiCulturalLearner learner;};
inline void io(Archive& a,AiCultureComponent& c){
    auto& s=c.culture;auto& cfg=s.config;
    if(a.writing()&&!validAiCulture(s)){a.fail();return;}
    a(cfg.learningRate,cfg.exchangeRate,cfg.teachingRate,cfg.adoptAt,cfg.retireAt,
        s.revision,s.lastReceipt,s.lastTick,s.generation);
    std::uint32_t n=static_cast<std::uint32_t>(s.norms.size());a(n);
    if(!a.ok()||n>aiCultureLimit){a.fail();return;}
    if(!a.writing())s.norms.resize(n);
    for(auto& row:s.norms)a(row.id,row.strength,row.adopted);
    if(!a.ok()||!validAiCulture(s))a.fail();
}
inline void io(Archive& a,AiCulturalLearnerComponent& c){
    auto& l=c.learner;
    if(a.writing()&&!validAiCulturalLearner(l)){a.fail();return;}
    a(l.revision,l.lastReceipt,l.generation,l.lastTick);
    std::uint32_t n=static_cast<std::uint32_t>(l.preferences.size());a(n);
    if(!a.ok()||n>aiCultureLimit){a.fail();return;}
    if(!a.writing())l.preferences.resize(n);
    for(auto& row:l.preferences)a(row.id,row.strength,row.adopted);
    if(!a.ok()||!validAiCulturalLearner(l))a.fail();
}
inline void registerAiCultureComponents(Simulation& sim){
    sim.registerPersistentComponent<AiCultureComponent>("ai.culture.group",1);
    sim.registerPersistentComponent<AiCulturalLearnerComponent>("ai.culture.learner",1);
}
// All mutations occur at explicit trusted owner barriers; no culture-specific
// population or event bus. An organization can use its existing blackboard.
template<class Verify>
bool recordAiCultureOutcomes(Simulation& sim,Entity group,std::uint64_t revision,
    std::span<const AiCultureOutcome> outcomes,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiCultureComponent>(group);
    if(!c||!read.tryGetConst<AiBlackboardComponent>(group)||outcomes.empty()||
        outcomes.size()>aiCultureLimit||!verify(read,group,outcomes))return false;
    auto staged=c->culture;
    if(!applyAiCultureOutcomes(staged,revision,outcomes,sim.tick()))return false;
    auto* out=w.tryGet<AiCultureComponent>(group);
    if(!out)return false;
    out->culture=std::move(staged);return true;
}
// Existing directed contact and current SOCIETY samples are mandatory.
// Host maps cultural IDs to knowledge/disclosure rules, verifies actual
// contact receipt and supplies an approved subset, never hidden world scans.
template<class Authorize>
bool exchangeAiCulture(Simulation& sim,Entity sourceGroup,Entity targetGroup,Entity contact,
    std::uint64_t revision,std::uint64_t receipt,std::span<const std::uint32_t> allowed,
    Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* link=read.tryGetConst<society::Contact>(contact);
    const auto* source=read.tryGetConst<AiCultureComponent>(sourceGroup);
    const auto* target=read.tryGetConst<AiCultureComponent>(targetGroup);
    if(!link||!link->enabled||!society::valid(*link)||!source||!target||sourceGroup==targetGroup||
        !aiGroupMember(read,sourceGroup,link->source)||!aiGroupMember(read,targetGroup,link->target)||
        allowed.empty()||allowed.size()>aiCultureLimit)return false;
    const auto* a=read.tryGetConst<society::Person>(link->source);
    const auto* b=read.tryGetConst<society::Person>(link->target);
    if(!a||!b||!a->enabled||!b->enabled||!society::valid(*a)||!society::valid(*b)||
        a->sampledTick!=tick||b->sampledTick!=tick||
        std::uint32_t(link->trust)*a->credibility<b->acceptance||
        !authorize(read,sourceGroup,targetGroup,contact,receipt,allowed))return false;
    // The host runs exchanges from frozen source snapshots if multiple
    // transfers share a tick. This single-pair adapter does not schedule them.
    const auto snapshot=source->culture;
    auto staged=target->culture;
    if(!exchangeAiCulture(staged,revision,snapshot,receipt,allowed,link->trust,tick))return false;
    auto* out=w.tryGet<AiCultureComponent>(targetGroup);
    if(!out)return false;
    out->culture=std::move(staged);return true;
}
template<class Verify>
bool teachAiCulture(Simulation& sim,Entity group,Entity learner,std::uint64_t revision,
    std::uint64_t receipt,std::uint32_t generation,std::span<const std::uint32_t> allowed,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* source=read.tryGetConst<AiCultureComponent>(group);
    const auto* target=read.tryGetConst<AiCulturalLearnerComponent>(learner);
    if(!source||!target||!aiGroupMember(read,group,learner)||
        allowed.empty()||allowed.size()>aiCultureLimit||
        !verify(read,group,learner,receipt,generation,allowed))return false;
    auto staged=target->learner;
    if(!teachAiCulture(staged,revision,source->culture,receipt,generation,allowed,sim.tick()))return false;
    auto* out=w.tryGet<AiCulturalLearnerComponent>(learner);
    if(!out)return false;
    out->learner=std::move(staged);return true;
}
template<class Verify>
bool advanceAiCultureGeneration(Simulation& sim,Entity group,std::uint64_t revision,
    std::uint64_t receipt,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiCultureComponent>(group);
    if(!c||!read.tryGetConst<AiBlackboardComponent>(group)||!verify(read,group,receipt))return false;
    auto staged=c->culture;
    if(!advanceAiCultureGeneration(staged,revision,receipt,sim.tick()))return false;
    auto* out=w.tryGet<AiCultureComponent>(group);
    if(!out)return false;
    out->culture=std::move(staged);return true;
}
struct AiCultureGoalMapping {std::uint32_t goal{},norm{};std::int16_t weight{};};
// Called before existing motivation; returns detached adjusted goals. One
// Culture grant per actor; no separate planner or action authority.
inline std::optional<std::vector<AiMotivationGoal>> applyAiCultureToGoals(Simulation& sim,Entity actor,
    std::span<const AiMotivationGoal> goals,std::span<const AiCultureGoalMapping> mapping,std::uint32_t budget){
    auto& w=sim.world();const World& read=w;
    const auto* learner=read.tryGetConst<AiCulturalLearnerComponent>(actor);
    if(!learner||!validAiCulturalLearner(learner->learner)||goals.size()>aiMotivationLimit||
        mapping.size()>aiMotivationLimit||!budget||budget>131072)return {};
    const auto cost=1+goals.size()+mapping.size()*(1+learner->learner.preferences.size());
    if(cost>budget||!read.resourceConst<AiSharedBudget>()||
        !consumeAiChannel(w,actor,sim.tick(),AiChannel::Culture,budget))return {};
    std::vector<AiMotivationGoal> out(goals.begin(),goals.end());
    std::uint32_t previous=0;
    for(const auto& g:out){
        if(g.id<=previous||g.baseUtility< -1000000||g.baseUtility>1000000)return {};
        previous=g.id;
    }
    previous=0;
    for(const auto& m:mapping){
        if(m.goal<=previous||!m.norm||m.weight< -1000||m.weight>1000)return {};
        previous=m.goal;
        auto it=std::lower_bound(out.begin(),out.end(),m.goal,[](const auto& g,auto id){return g.id<id;});
        if(it==out.end()||it->id!=m.goal)return {};
        it->baseUtility=std::clamp(it->baseUtility+aiCulturalUtility(learner->learner,m.norm,m.weight),-1000000,1000000);
    }
    return out;
}
} // namespace aiverse::lib
