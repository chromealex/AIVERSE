#pragma once
#include <nemilib/process/ProcessOptimizer.h>

namespace nemi::lib::process {
// Holdout is independent of the search's service seed domain. Demand is a
// fixed population with stochastic arrival displacement and peak compression.
struct HoldoutLimits {
    std::uint32_t repeats = 20;
    Time arrivalJitter = 0;
    std::uint32_t peakPermille = 2000;
};
struct HoldoutStats {
    std::uint32_t repeats=0, passed=0, completionFailures=0, waitFailures=0, groupFailures=0, elapsedFailures=0;
    std::uint32_t worstCompleted=0;
    std::int64_t completedAcrossRuns=0;
    Time meanWait=0, p95MeanWait=0, meanElapsed=0, worstGroupMeanWait=0;
    bool operator==(const HoldoutStats&) const = default;
};
struct HoldoutResult {
    HoldoutStats nominal, peak;
    bool operator==(const HoldoutResult&) const = default;
};
namespace processDetail {
inline std::array<std::int64_t,3> words(const HoldoutLimits& h) { return {h.repeats,h.arrivalJitter,h.peakPermille}; }
}
inline void validateHoldout(const Scenario& s,const OptimizeLimits& limits,const HoldoutLimits& h) {
    processDetail::check(fledge::soundTrial(processDetail::Sheet(s).rows,processDetail::words(limits),processDetail::words(h)));
}
inline Scenario holdoutDemand(const Scenario& base,const HoldoutLimits& h,std::uint64_t arrivalSeed,bool peak) {
    fledge::LifeRoom room;
    auto &ids=room.row(),&arrivals=room.row(),&demand=room.row();
    for (const auto& j:base.jobs) { ids.push_back(j.id); arrivals.push_back(j.arrival); }
    demand.resize(ids.size());
    if (!fledge::workDemand(ids,arrivals,base.horizon,processDetail::words(h),arrivalSeed,peak,demand)) throw std::invalid_argument("holdout demand limits");
    Scenario s=base;
    for (std::size_t i=0;i<demand.size();++i) s.jobs[i].arrival=demand[i];
    return s;
}
inline HoldoutResult validateCandidate(const Scenario& selected,const OptimizeLimits& limits,const HoldoutLimits& h) {
    std::array<std::int64_t,24> told{};
    processDetail::check(fledge::tryWork(processDetail::Sheet(selected).rows,processDetail::words(limits),processDetail::words(h),limits.seed,told));
    auto read=[&](std::size_t at) {
        const auto* w=told.data()+at;
        const auto small=[&](std::size_t i) { return std::uint32_t(w[i]); };
        return HoldoutStats{small(0),small(1),small(2),small(3),small(4),small(5),small(6),w[7],w[8],w[9],w[10],w[11]};
    };
    return {read(0),read(12)};
}
inline Scenario selectedScenario(Scenario base,const std::vector<PoolChoices>& choices,const RankedOption& ranked) {
    if (ranked.selection.size()!=choices.size()) throw std::invalid_argument("incomplete holdout selection");
    std::set<Id> seen;
    for (const auto& [pool,id]:ranked.selection) {
        const auto d=std::find_if(choices.begin(),choices.end(),[&](const auto& v){return v.pool==pool;});
        const auto p=std::find_if(base.pools.begin(),base.pools.end(),[&](const auto& v){return v.id==pool;});
        if (d==choices.end() || p==base.pools.end() || !seen.insert(pool).second)
            throw std::invalid_argument("invalid holdout selection");
        const auto option=std::find_if(d->options.begin(),d->options.end(),[&](const auto& v){return v.id==id;});
        if (option==d->options.end() || option->pool.id!=pool) throw std::invalid_argument("unknown holdout option");
        *p=option->pool;
    }
    validate(base); return base;
}
} // namespace nemi::lib::process
