#pragma once
#include <aiverselib/BehaviorCounterfactual.h>
#include <aiverselib/BehaviorPredictionEcs.h>
#include <aiverselib/BehaviorEcs.h>
#include <aiverselib/BehaviorPersonality.h>

namespace aiverse::lib {
struct AiCounterfactualComponent {
    AiReflectionState state;
    std::vector<AiReflectionSummary> summaries;
    std::uint64_t context{},model{},observedRevision{},historyRevision{};
    std::uint32_t tick{};
    bool sampled{};
};
inline bool validAiCounterfactual(const AiCounterfactualComponent& c){
    if(!validAiReflection(c.state)||c.summaries.size()>aiReflectionLimit||
        c.historyRevision>c.state.revision)return false;
    if(!c.sampled)return !c.context&&!c.model&&!c.observedRevision&&!c.historyRevision&&!c.tick&&c.summaries.empty();
    if(!c.context||!c.model)return false;
    std::uint32_t previous=0,total=0;
    constexpr auto limit=aiReflectionUtilityLimit;
    for(const auto& a:c.summaries){
        if(a.action<=previous||!a.samples||a.samples>aiReflectionLimit||a.comparisons>a.samples||
            a.meanActualMilli< -limit||a.meanActualMilli>limit||
            a.meanForecastErrorMilli< -2*limit||a.meanForecastErrorMilli>2*limit||
            a.meanAbsForecastErrorMilli<0||a.meanAbsForecastErrorMilli>2*limit||
            a.meanModeledRiskRegretMilli<0||a.meanModeledRiskRegretMilli>2*limit||
            (!a.comparisons&&a.meanModeledRiskRegretMilli))return false;
        previous=a.action;total+=a.samples;
    }
    return total<=aiReflectionLimit;
}
inline void ioAiReflectionRank(Archive& a,AiForecastRank& r){
    a(r.action,r.expectedMilli,r.worstUtility,r.riskAdjustedMilli,r.downsidePermille);
}
inline void ioAiReflectionDecision(Archive& a,AiReflectionDecision& d){
    a(d.receipt,d.context,d.model,d.tick);ioAiReflectionRank(a,d.chosen);ioAiReflectionRank(a,d.alternative);
}
inline void io(Archive& a,AiCounterfactualComponent& c){
    if(a.writing()&&!validAiCounterfactual(c)){a.fail();return;}
    auto& s=c.state;
    a(s.config.capacity,s.config.timeoutTicks,s.revision,s.lastReceipt,s.lastTick);
    bool pending=s.pending.has_value();a(pending);
    if(!a.ok())return;
    if(!a.writing()){if(pending)s.pending.emplace();else s.pending.reset();}
    if(pending)ioAiReflectionDecision(a,*s.pending);
    std::uint32_t n=static_cast<std::uint32_t>(s.history.size());a(n);
    if(!a.ok()||n>aiReflectionLimit||n>s.config.capacity){a.fail();return;}
    if(!a.writing())s.history.resize(n);
    for(auto& row:s.history){ioAiReflectionDecision(a,row.decision);a(row.tick,row.actualMilli);}
    a(c.context,c.model,c.observedRevision,c.historyRevision,c.tick,c.sampled);
    n=static_cast<std::uint32_t>(c.summaries.size());a(n);
    if(!a.ok()||n>aiReflectionLimit){a.fail();return;}
    if(!a.writing())c.summaries.resize(n);
    for(auto& row:c.summaries)a(row.action,row.samples,row.comparisons,row.meanActualMilli,
        row.meanForecastErrorMilli,row.meanAbsForecastErrorMilli,row.meanModeledRiskRegretMilli);
    if(!a.ok()||!validAiCounterfactual(c))a.fail();
}
inline void registerAiCounterfactualComponent(Simulation& sim){
    sim.registerPersistentComponent<AiCounterfactualComponent>("ai.counterfactual",1);
}
// After actual accepted action receipt: capture only a current Prediction
// result. The trusted owner verifies exact action, receipt, prior context and
// model identity; a consumed stamp alone is NOT proof of acceptance.
template<class Verify>
bool recordAiReflectionDecision(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t receipt,std::uint64_t context,std::uint64_t model,std::uint32_t action,Verify verify){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiCounterfactualComponent>(actor);
    const auto* prediction=currentAiPrediction(sim,actor);
    const auto* gate=read.tryGetConst<AiDispatchComponent>(actor);
    if(!c||!validAiCounterfactual(*c)||!prediction||!gate||!gate->stamp.consumed||
        gate->stamp.tick!=tick||gate->stamp.revision!=receipt||prediction->revision!=receipt||
        !verify(read,actor,tick,receipt,context,model,action,*prediction))return false;
    auto staged=c->state;
    if(!beginAiReflection(staged,revision,receipt,context,model,tick,action,prediction->ranked))return false;
    auto* out=w.tryGet<AiCounterfactualComponent>(actor);
    if(!out)return false;
    out->state=std::move(staged);return true;
}
// Actual utility is independently verified in the SAME unit/model as the
// pre-action forecast. It is not inferred from the forecast or intent.
template<class Verify>
bool recordAiReflectionOutcome(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t receipt,std::int64_t actualMilli,Verify verify){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiCounterfactualComponent>(actor);
    if(!c||!validAiCounterfactual(*c)||!c->state.pending||
        c->state.pending->receipt!=receipt||
        !verify(read,actor,sim.tick(),*c->state.pending,actualMilli))return false;
    auto staged=c->state;
    if(!finishAiReflection(staged,revision,receipt,sim.tick(),actualMilli))return false;
    auto* out=w.tryGet<AiCounterfactualComponent>(actor);
    if(!out)return false;
    out->state=std::move(staged);return true;
}
inline bool expireAiReflection(Simulation& sim,Entity actor){
    auto& w=sim.world();const World& read=w;
    const auto* c=read.tryGetConst<AiCounterfactualComponent>(actor);
    if(!c||!validAiCounterfactual(*c))return false;
    auto staged=c->state;
    if(!expireAiReflection(staged,staged.revision,sim.tick()))return false;
    auto* out=w.tryGet<AiCounterfactualComponent>(actor);
    if(!out)return false;
    out->state=std::move(staged);return true;
}
template<class Authorize>
bool evaluateAiCounterfactual(Simulation& sim,Entity actor,std::uint64_t revision,
    std::uint64_t context,std::uint64_t model,std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;const auto tick=sim.tick();
    const auto* c=read.tryGetConst<AiCounterfactualComponent>(actor);
    const auto* p=read.tryGetConst<AiBudgetParticipant>(actor);
    if(!c||!validAiCounterfactual(*c)||!p||p->revision!=revision||p->sampleTick!=tick||
        !context||!model||budget<aiReflectionCredits||budget>131072||
        !read.resourceConst<AiSharedBudget>()||!consumeAiChannel(w,actor,tick,AiChannel::Counterfactual,budget)||
        !authorize(read,actor,context,model))return false;
    const auto result=summarizeAiReflection(c->state,context,model,budget);
    if(!result)return false;
    const auto historyRevision=c->state.revision;
    auto* out=w.tryGet<AiCounterfactualComponent>(actor);
    if(!out)return false;
    out->summaries=*result;out->context=context;out->model=model;out->observedRevision=revision;
    out->historyRevision=historyRevision;out->tick=tick;out->sampled=true;return true;
}
inline const AiCounterfactualComponent* currentAiCounterfactual(const Simulation& sim,Entity actor){
    const auto& w=sim.world();const auto* c=w.tryGetConst<AiCounterfactualComponent>(actor);
    const auto* p=w.tryGetConst<AiBudgetParticipant>(actor);
    if(!c||!p||!validAiCounterfactual(*c)||!c->sampled||c->tick!=sim.tick()||
        c->observedRevision!=p->revision||c->historyRevision!=c->state.revision||
        !evaluatedAiChannel(w,actor,sim.tick(),AiChannel::Counterfactual))return nullptr;
    return c;
}
// Host explicitly maps one existing motivation goal to a historical action
// in the same context/model. Returns a detached goal; no automatic rewards.
inline std::optional<AiMotivationGoal> applyAiReflectionToGoal(const Simulation& sim,Entity actor,
    AiMotivationGoal goal,std::uint32_t action,std::uint64_t context,std::uint64_t model,
    std::int32_t scaleMilli,std::uint16_t weight,std::uint32_t minimumComparisons){
    const auto* c=currentAiCounterfactual(sim,actor);
    if(!c||c->context!=context||c->model!=model||!goal.id||!action||
        goal.baseUtility< -1000000||goal.baseUtility>1000000||scaleMilli<=0||
        weight>1000||!minimumComparisons)return {};
    const auto it=std::lower_bound(c->summaries.begin(),c->summaries.end(),action,
        [](const auto& a,auto id){return a.action<id;});
    if(it!=c->summaries.end()&&it->action==action)
        goal.baseUtility=std::max(-1000000,goal.baseUtility-
            aiReflectionUtilityPenalty(*it,scaleMilli,weight,minimumComparisons));
    return goal;
}
} // namespace aiverse::lib
