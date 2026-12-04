#pragma once
#include <aiverselib/BehaviorPrediction.h>
#include <aiverselib/BehaviorBudgetEcs.h>

namespace aiverse::lib {
// Persistent last advisory result, never executable. Exact observation epoch
// prevents stale predictions from being interpreted as current knowledge.
struct AiPredictionComponent {
    std::uint32_t tick{};
    std::uint64_t revision{};
    AiForecastStatus status{AiForecastStatus::Invalid};
    std::uint32_t work{};
    std::vector<AiForecastRank> ranked;
    bool sampled{};
};
inline bool validAiPrediction(const AiPredictionComponent& c){
    if(static_cast<unsigned>(c.status)>static_cast<unsigned>(AiForecastStatus::Complete)||
        c.ranked.size()>aiForecastCandidateLimit||c.work>131072||
        (!c.sampled&&(c.tick||c.revision||c.work||c.status!=AiForecastStatus::Invalid))||
        (c.status!=AiForecastStatus::Complete&&!c.ranked.empty()))return false;
    constexpr std::int64_t limit=4400000000000LL;
    for(std::size_t i=0;i<c.ranked.size();++i){
        const auto& x=c.ranked[i];
        if(!x.action||x.downsidePermille>1000||x.expectedMilli < -limit||x.expectedMilli>limit||
            x.worstUtility < -limit/1000||x.worstUtility>limit/1000||
            x.riskAdjustedMilli<x.worstUtility*1000||x.riskAdjustedMilli>x.expectedMilli)return false;
        if(i){const auto& p=c.ranked[i-1];if(p.riskAdjustedMilli<x.riskAdjustedMilli||
            (p.riskAdjustedMilli==x.riskAdjustedMilli&&p.action>=x.action))return false;}
        for(std::size_t k=0;k<i;++k)if(c.ranked[k].action==x.action)return false;
    }
    return true;
}
inline void io(Archive& a,AiPredictionComponent& c){
    if(a.writing()&&!validAiPrediction(c)){a.fail();return;}
    a(c.tick,c.revision,c.status,c.work,c.sampled);
    std::uint32_t n=static_cast<std::uint32_t>(c.ranked.size());a(n);
    if(!a.ok()||n>aiForecastCandidateLimit){a.fail();return;}
    if(!a.writing())c.ranked.resize(n);
    for(auto& x:c.ranked)a(x.action,x.expectedMilli,x.worstUtility,x.riskAdjustedMilli,x.downsidePermille);
    if(!a.ok()||!validAiPrediction(c))a.fail();
}
inline void registerAiPredictionComponent(Simulation& sim){
    sim.registerPersistentComponent<AiPredictionComponent>("ai.prediction",1);
}
// Trusted owner calls after shared budget and before its planning stage.
// Authorize must verify the live observation revision, permitted facts and
// complete candidate/scenario model; no hidden world state or mutation.
template<class Authorize>
AiForecastStatus evaluateAiPrediction(Simulation& sim,Entity actor,std::uint64_t revision,
    AiFacts facts,std::span<const AiForecastCandidate> candidates,
    std::span<const AiForecastUtility> utilities,std::uint16_t riskAversion,
    std::int32_t downsideThreshold,std::uint32_t budget,Authorize authorize){
    auto& w=sim.world();const World& read=w;
    const auto* p=read.tryGetConst<AiBudgetParticipant>(actor);
    if(!read.tryGetConst<AiPredictionComponent>(actor)||!p||p->sampleTick!=sim.tick()||
        evaluatedAiChannel(read,actor,sim.tick(),AiChannel::Prediction)||
        p->revision!=revision||!read.resourceConst<AiSharedBudget>()||!budget||budget>131072||
        candidates.size()>aiForecastCandidateLimit||utilities.size()>aiForecastUtilityLimit||
        !consumeAiChannel(w,actor,sim.tick(),AiChannel::Prediction,budget))return AiForecastStatus::BudgetExceeded;
    AiForecastResult result;
    if(authorize(read,actor,revision,facts,candidates,utilities))
        result=forecastAiActions(facts,candidates,utilities,riskAversion,downsideThreshold,budget);
    const auto status=result.status;
    auto* out=w.tryGet<AiPredictionComponent>(actor);
    if(!out)return AiForecastStatus::Invalid;
    *out={sim.tick(),revision,status,result.work,std::move(result.ranked),true};
    return status;
}
inline const AiPredictionComponent* currentAiPrediction(const Simulation& sim,Entity actor){
    const auto& w=sim.world();const auto* c=w.tryGetConst<AiPredictionComponent>(actor);
    const auto* p=w.tryGetConst<AiBudgetParticipant>(actor);
    if(!c||!p||!c->sampled||c->tick!=sim.tick()||c->revision!=p->revision||
        c->status!=AiForecastStatus::Complete||!validAiPrediction(*c)||
        !evaluatedAiChannel(w,actor,sim.tick(),AiChannel::Prediction))return nullptr;
    return c;
}
} // namespace aiverse::lib
