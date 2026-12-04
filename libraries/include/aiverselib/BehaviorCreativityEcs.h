#pragma once
#include <aiverselib/BehaviorCreativity.h>
#include <aiverselib/BehaviorPredictionEcs.h>
#include <aiverselib/BehaviorEcs.h>

namespace aiverse::lib {
struct AiCreativityComponent {
    AiCreativeHistory history;
    AiCreativityResult result;
    std::uint64_t context{},model{},observedRevision{},historyRevision{};
    std::uint32_t tick{},definition{};
    AiFacts facts{};
    AiCondition goal{};
    bool sampled{};
};
inline bool validAiCreativityComponent(const AiCreativityComponent& c){
    const auto& r=c.result;
    if(!validAiCreativeHistory(c.history)||c.historyRevision>c.history.revision||
        static_cast<unsigned>(r.status)>static_cast<unsigned>(AiCreativityStatus::Complete)||
        r.reservedWork>131072||r.plans.size()>aiCreativePlanLimit||!c.goal.valid()||
        ((r.status==AiCreativityStatus::Complete)!=!r.plans.empty()))return false;
    if(!c.sampled)return !c.context&&!c.model&&!c.observedRevision&&!c.historyRevision&&!c.tick&&
        !c.definition&&!c.facts&&!c.goal.yes&&!c.goal.no&&r.status==AiCreativityStatus::Invalid&&!r.reservedWork&&!r.limited;
    if(!c.context||!c.model||!c.definition)return false;
    for(std::size_t i=0;i<r.plans.size();++i){
        const auto& p=r.plans[i];
        if(!validAiCreativeSequence(p.actions)||!p.cost||p.cost>std::uint64_t(UINT32_MAX)*aiCreativeStepLimit||
            p.score< -70000000000000LL||p.score>2000000||
            (i&&!aiCreativePlanBefore(r.plans[i-1],p)))return false;
        for(std::size_t k=0;k<i;++k)if(r.plans[k].actions==p.actions)return false;
    }
    return true;
}
inline void ioAiCreativeSequence(Archive& a,std::vector<std::uint32_t>& actions){
    std::uint32_t n=static_cast<std::uint32_t>(actions.size());a(n);
    if(!a.ok()||!n||n>aiCreativeStepLimit){a.fail();return;}
    if(!a.writing())actions.resize(n);
    for(auto& id:actions)a(id);
}
inline void io(Archive& a,AiCreativityComponent& c){
    if(a.writing()&&!validAiCreativityComponent(c)){a.fail();return;}
    auto& h=c.history;auto& r=c.result;
    a(h.revision,h.lastReceipt);
    std::uint32_t n=static_cast<std::uint32_t>(h.rows.size());a(n);
    if(!a.ok()||n>aiCreativeHistoryLimit){a.fail();return;}
    if(!a.writing())h.rows.resize(n);
    for(auto& row:h.rows){a(row.context,row.model,row.lastReceipt,row.visits);ioAiCreativeSequence(a,row.actions);if(!a.ok())return;}
    a(r.status,r.reservedWork,r.limited);
    n=static_cast<std::uint32_t>(r.plans.size());a(n);
    if(!a.ok()||n>aiCreativePlanLimit){a.fail();return;}
    if(!a.writing())r.plans.resize(n);
    for(auto& p:r.plans){a(p.cost,p.visits,p.score);ioAiCreativeSequence(a,p.actions);if(!a.ok())return;}
    a(c.context,c.model,c.observedRevision,c.historyRevision,c.tick,c.definition,c.facts,c.goal.yes,c.goal.no,c.sampled);
    if(!a.ok()||!validAiCreativityComponent(c))a.fail();
}
inline void registerAiCreativityComponent(Simulation& sim){
    sim.registerPersistentComponent<AiCreativityComponent>("ai.creativity",1);
}
template<class Verify>
bool recordAiCreativeCompletion(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t receipt,std::uint64_t context,std::uint64_t model,
    std::span<const std::uint32_t> actions,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiCreativityComponent>(actor);
    if(!c||!validAiCreativityComponent(*c)||!validAiCreativeSequence(actions)||
        !verify(read,actor,sim.tick(),receipt,context,model,actions))return false;
    auto staged=c->history;
    if(!recordAiCreativeUse(staged,revision,receipt,context,model,actions))return false;
    auto* out=w.tryGet<AiCreativityComponent>(actor);
    if(!out)return false;
    out->history=std::move(staged);return true;
}
// The owner supplies the exact pinned GOAP definition and authorizes the
// current facts, goal, feedback and action vocabulary. Optional Prediction
// contributes only its current first-action risk score, not a full-plan forecast.
template<class Authorize>
AiCreativityStatus evaluateAiCreativity(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t context,const AiPlanningDefinition& definition,const AiCreativityConfig& config,
    std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiCreativityComponent>(actor);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(actor);
    const auto* input=read.tryGetConst<AiPlanningInputComponent>(actor);
    if(!c||!validAiCreativityComponent(*c)||!p||!input||p->revision!=revision||input->revision!=revision||
        p->sampleTick!=tick||input->sampleTick!=tick||input->definition!=definition.id||
        !context||definition.kind!=AiPlannerKind::Goap||definition.actions.size()>aiCreativeActionLimit||
        input->feedback.size()>aiCreativeActionLimit||!validAiCreativityConfig(config)||
        !budget||budget>131072)return AiCreativityStatus::Invalid;
    if(!read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,actor,tick,AiChannel::Creativity,budget))
        return AiCreativityStatus::BudgetExceeded;
    if(!validAiDefinition(definition)||!authorize(read,actor,*input,definition,context))return AiCreativityStatus::Invalid;
    const auto model=aiDefinitionHash(std::span<const AiPlanningDefinition>(&definition,1));
    const auto* forecast=currentAiPrediction(sim,actor);
    if(!model||(config.predictionWeight&&!forecast))return AiCreativityStatus::Invalid;
    auto result=exploreAiCreativePlans(input->facts,input->goal,definition.actions,input->feedback,
        c->history,context,model,config,forecast?std::span<const AiForecastRank>(forecast->ranked):std::span<const AiForecastRank>{},budget);
    const auto status=result.status;
    auto* out=w.tryGet<AiCreativityComponent>(actor);
    if(!out)return AiCreativityStatus::Invalid;
    out->result=std::move(result);out->context=context;out->model=model;out->observedRevision=revision;
    out->historyRevision=out->history.revision;out->tick=tick;out->definition=input->definition;
    out->facts=input->facts;out->goal=input->goal;out->sampled=true;return status;
}
inline const AiCreativityComponent* currentAiCreativity(const Simulation& sim,Entity actor){
    const auto& w=sim.world();const auto* c=w.tryGetConst<AiCreativityComponent>(actor);
    const auto* p=w.tryGetConst<AiBudgetParticipant>(actor);
    const auto* input=w.tryGetConst<AiPlanningInputComponent>(actor);
    if(!c||!p||!input||!validAiCreativityComponent(*c)||!c->sampled||c->tick!=sim.tick()||
        input->sampleTick!=sim.tick()||c->observedRevision!=p->revision||input->revision!=p->revision||
        c->historyRevision!=c->history.revision||c->definition!=input->definition||c->facts!=input->facts||
        c->goal.yes!=input->goal.yes||c->goal.no!=input->goal.no||
        c->result.status!=AiCreativityStatus::Complete||
        !evaluatedAiChannel(w,actor,sim.tick(),AiChannel::Creativity))return nullptr;
    return c;
}
// Advisory first action only. Host must integrate into existing Planning
// owner with its own grant and dispatch gate, and replan after real feedback.
inline std::optional<std::uint32_t> aiCreativeFirstAction(const Simulation& sim,Entity actor,
    std::uint64_t context,std::uint64_t model){
    const auto* c=currentAiCreativity(sim,actor);
    if(!c||c->context!=context||c->model!=model)return {};
    const auto id=c->result.plans.front().actions.front();
    const auto* input=sim.world().tryGetConst<AiPlanningInputComponent>(actor);
    if(!validAiFeedback(input->feedback)||aiFeedback(input->feedback,id)==AiActionFeedback::Active||
        aiFeedback(input->feedback,id)==AiActionFeedback::Failure)return {};
    return id;
}
} // namespace aiverse::lib
