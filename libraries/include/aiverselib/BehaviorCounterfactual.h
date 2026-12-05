#pragma once
#include <aiverselib/BehaviorPrediction.h>
#include <limits>
#include <utility>

namespace aiverse::lib {

// Retrospective comparison of predictions actually available at decision
// time. A hypothetical alternative is not an observed outcome or a reward.
// No live-world rollback, cloning, hidden facts or post-hoc scenario fitting.
inline constexpr std::size_t aiReflectionLimit=16;
inline constexpr std::int64_t aiReflectionUtilityLimit=4400000000000LL;
struct AiReflectionDecision {
    std::uint64_t receipt{},context{},model{};
    std::uint32_t tick{};
    AiForecastRank chosen{},alternative{};
};
struct AiReflectionOutcome {
    AiReflectionDecision decision;
    std::uint32_t tick{};
    std::int64_t actualMilli{};
};
struct AiReflectionConfig {
    std::uint16_t capacity{8};
    std::uint32_t timeoutTicks{600};
};
struct AiReflectionState {
    AiReflectionConfig config;
    std::uint64_t revision{},lastReceipt{};
    std::uint32_t lastTick{};
    std::optional<AiReflectionDecision> pending;
    std::vector<AiReflectionOutcome> history;
};
inline bool validAiReflectionRank(const AiForecastRank& r){
    constexpr auto limit=aiReflectionUtilityLimit;
    return r.action&&r.downsidePermille<=1000&&r.expectedMilli>=-limit&&r.expectedMilli<=limit&&
        r.worstUtility>=-limit/1000&&r.worstUtility<=limit/1000&&
        r.riskAdjustedMilli>=r.worstUtility*1000&&r.riskAdjustedMilli<=r.expectedMilli;
}
inline bool validAiReflectionDecision(const AiReflectionDecision& d){
    if(!d.receipt||!d.context||!d.model||!validAiReflectionRank(d.chosen))return false;
    const auto& a=d.alternative;
    return a.action?validAiReflectionRank(a)&&a.action!=d.chosen.action:
        !a.expectedMilli&&!a.worstUtility&&!a.riskAdjustedMilli&&!a.downsidePermille;
}
inline bool validAiReflection(const AiReflectionState& s){
    if(!s.config.capacity||s.config.capacity>aiReflectionLimit||!s.config.timeoutTicks||
        s.history.size()>s.config.capacity||
        (!s.revision&&(s.lastReceipt||s.lastTick||s.pending||!s.history.empty())))return false;
    std::uint64_t previous=0;std::uint32_t tick=0;
    for(const auto& row:s.history){
        const auto& d=row.decision;
        if(!validAiReflectionDecision(d)||d.receipt<=previous||d.receipt>s.lastReceipt||
            d.tick<tick||row.tick<=d.tick||row.tick-d.tick>=s.config.timeoutTicks||
            row.tick>s.lastTick||row.actualMilli< -aiReflectionUtilityLimit||row.actualMilli>aiReflectionUtilityLimit)return false;
        previous=d.receipt;tick=row.tick;
    }
    return !s.pending||(validAiReflectionDecision(*s.pending)&&
        s.pending->receipt==s.lastReceipt&&s.pending->receipt>previous&&
        s.pending->tick>=tick&&s.pending->tick<=s.lastTick);
}
inline bool beginAiReflection(AiReflectionState& s,std::uint64_t revision,
    std::uint64_t receipt,std::uint64_t context,std::uint64_t model,std::uint32_t tick,
    std::uint32_t action,std::span<const AiForecastRank> ranked){
    if(!validAiReflection(s)||revision!=s.revision||s.revision==UINT64_MAX||s.pending||
        receipt<=s.lastReceipt||!context||!model||tick<s.lastTick||!action||
        ranked.empty()||ranked.size()>aiForecastCandidateLimit)return false;
    AiReflectionDecision d;d.receipt=receipt;d.context=context;d.model=model;d.tick=tick;
    for(std::size_t i=0;i<ranked.size();++i){
        const auto& r=ranked[i];
        if(!validAiReflectionRank(r))return false;
        for(std::size_t k=0;k<i;++k)if(ranked[k].action==r.action)return false;
        if(i&&(ranked[i-1].riskAdjustedMilli<r.riskAdjustedMilli||
            (ranked[i-1].riskAdjustedMilli==r.riskAdjustedMilli&&ranked[i-1].action>=r.action)))return false;
        if(r.action==action)d.chosen=r;
        else if(!d.alternative.action)d.alternative=r; // highest risk-adjusted alternative
    }
    if(!validAiReflectionDecision(d))return false;
    s.pending=d;s.lastReceipt=receipt;s.lastTick=tick;++s.revision;return true;
}
inline bool finishAiReflection(AiReflectionState& s,std::uint64_t revision,
    std::uint64_t receipt,std::uint32_t tick,std::int64_t actualMilli){
    if(!validAiReflection(s)||revision!=s.revision||s.revision==UINT64_MAX||
        !s.pending||s.pending->receipt!=receipt||tick<s.lastTick||
        tick<=s.pending->tick||tick-s.pending->tick>=s.config.timeoutTicks||
        actualMilli< -aiReflectionUtilityLimit||actualMilli>aiReflectionUtilityLimit)return false;
    if(s.history.size()==s.config.capacity)s.history.erase(s.history.begin());
    s.history.push_back({*s.pending,tick,actualMilli});
    s.pending.reset();s.lastTick=tick;++s.revision;return true;
}
// Missing outcomes expire without evidence. Watermark remains consumed.
inline bool expireAiReflection(AiReflectionState& s,std::uint64_t revision,std::uint32_t tick){
    if(!validAiReflection(s)||revision!=s.revision||s.revision==UINT64_MAX||!s.pending||
        tick<s.lastTick||tick-s.pending->tick<s.config.timeoutTicks)return false;
    s.pending.reset();s.lastTick=tick;++s.revision;return true;
}
struct AiReflectionSummary {
    std::uint32_t action{},samples{},comparisons{};
    std::int64_t meanActualMilli{},meanForecastErrorMilli{},meanAbsForecastErrorMilli{},
        meanModeledRiskRegretMilli{};
};
inline constexpr std::uint32_t aiReflectionCredits=512;
// Aggregate only the same owner-pinned context and utility/scenario model.
// Error = actual minus chosen forecast. Regret = positive difference between
// the pre-decision alternative and chosen modeled risk scores, NOT causal loss.
inline std::optional<std::vector<AiReflectionSummary>> summarizeAiReflection(
    const AiReflectionState& s,std::uint64_t context,std::uint64_t model,std::uint32_t budget){
    if(!validAiReflection(s)||!context||!model||budget<aiReflectionCredits||budget>131072)return {};
    std::vector<AiReflectionSummary> out;
    for(const auto& row:s.history){
        const auto& d=row.decision;
        if(d.context!=context||d.model!=model)continue;
        auto at=std::lower_bound(out.begin(),out.end(),d.chosen.action,
            [](const auto& a,auto id){return a.action<id;});
        if(at==out.end()||at->action!=d.chosen.action)at=out.insert(at,{d.chosen.action});
        ++at->samples;
        at->meanActualMilli+=row.actualMilli;
        const auto error=row.actualMilli-d.chosen.expectedMilli;
        at->meanForecastErrorMilli+=error;
        at->meanAbsForecastErrorMilli+=error<0?-error:error;
        if(d.alternative.action){
            ++at->comparisons;
            at->meanModeledRiskRegretMilli+=std::max<std::int64_t>(0,d.alternative.riskAdjustedMilli-d.chosen.riskAdjustedMilli);
        }
    }
    for(auto& a:out){
        a.meanActualMilli/=a.samples;a.meanForecastErrorMilli/=a.samples;
        a.meanAbsForecastErrorMilli/=a.samples;
        if(a.comparisons)a.meanModeledRiskRegretMilli/=a.comparisons;
    }
    return out;
}
// Optional owner-authored penalty for repeated modeled opportunity cost.
// Does not invent a reward, change eligibility or authorize any action.
inline std::int32_t aiReflectionUtilityPenalty(const AiReflectionSummary& a,
    std::int32_t scaleMilli,std::uint16_t weight,std::uint32_t minimumComparisons){
    if(!minimumComparisons||a.comparisons<minimumComparisons||scaleMilli<=0||weight>1000||
        a.meanModeledRiskRegretMilli<=0)return 0;
    return static_cast<std::int32_t>(std::min<std::int64_t>(1000,
        a.meanModeledRiskRegretMilli/scaleMilli)*weight/1000);
}
} // namespace aiverse::lib
