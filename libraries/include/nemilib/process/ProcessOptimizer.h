#pragma once
#include <nemilib/process/ProcessSimulation.h>

namespace nemi::lib::process {
// Exact bounded enumeration of explicitly supplied resource alternatives.
// Cost is a caller-defined integer for the complete scenario horizon, not payroll.
struct PoolOption { Id id; Pool pool; std::int64_t cost; };
struct PoolChoices { Id pool; std::vector<PoolOption> options; };
enum class Objective { lowestCost, lowestWait, lowestElapsed };
struct OptimizeLimits {
    std::int64_t budget = 0, fixedCost = 0;
    std::uint32_t minCompleted = 0;
    Time maxMeanWait = maxTime, maxGroupMeanWait = maxTime;
    std::uint32_t repeats = 1, top = 5;
    std::uint64_t seed = 0;
    Objective objective = Objective::lowestCost;
    Time maxMeanElapsed = maxTime;
};
struct RankedOption {
    std::vector<std::pair<Id,Id>> selection;
    std::int64_t cost = 0, completedAcrossRuns = 0;
    std::uint32_t worstCompleted = 0;
    Time meanWait = 0, worstMeanWait = 0, worstGroupMeanWait = 0;
    Time meanElapsed = 0, worstMeanElapsed = 0;
    bool operator==(const RankedOption&) const = default;
};
struct Optimization {
    std::size_t combinations = 0, evaluated = 0, overBudget = 0, infeasible = 0, feasible = 0;
    std::vector<RankedOption> ranked;
    bool operator==(const Optimization&) const = default;
};
namespace processDetail {
inline std::array<std::int64_t,9> words(const OptimizeLimits& l) {
    return {l.budget,l.fixedCost,l.minCompleted,l.maxMeanWait,l.maxGroupMeanWait,l.repeats,l.top,std::int64_t(l.objective),l.maxMeanElapsed};
}
inline std::vector<std::int64_t> words(const RankedOption& o) {
    std::vector<std::int64_t> w{o.cost,o.completedAcrossRuns,o.worstCompleted,o.meanWait,o.worstMeanWait,o.worstGroupMeanWait,o.meanElapsed,o.worstMeanElapsed};
    for (const auto& [pool,option]:o.selection) { w.push_back(pool); w.push_back(option); }
    return w;
}
}
inline bool rankLess(const RankedOption& a, const RankedOption& b, Objective objective) {
    return fledge::workBefore(processDetail::words(a),processDetail::words(b),std::int64_t(objective));
}
inline Optimization optimize(const Scenario& base, std::vector<PoolChoices> choices, const OptimizeLimits& limits) {
    const processDetail::Sheet sheet(base);
    fledge::LifeRoom room;
    auto &dimensions=room.row(),&options=room.row(),&changes=room.row(),&found=room.row();
    for (const auto& d:choices) {
        for (const auto& o:d.options) {
            processDetail::changes(changes,o.pool.calendar);
            fledge::rowAdd(options,o.id,o.pool.id,o.cost,o.pool.capacity,changes.size()/2);
        }
        fledge::rowAdd(dimensions,d.pool,options.size()/5);
    }
    std::array<std::int64_t,5> counts{};
    processDetail::check(fledge::searchWork(sheet.rows,dimensions,options,changes,processDetail::words(limits),limits.seed,counts,found));
    std::sort(choices.begin(),choices.end(),[](const auto& a,const auto& b){return a.pool<b.pool;});
    Optimization out{std::size_t(counts[0]),std::size_t(counts[1]),std::size_t(counts[2]),std::size_t(counts[3]),std::size_t(counts[4]),{}};
    for (auto w=found.begin();w!=found.end();w+=std::ptrdiff_t(8+choices.size())) {
        auto& o=out.ranked.emplace_back();
        o.cost=w[0]; o.completedAcrossRuns=w[1]; o.worstCompleted=std::uint32_t(w[2]); o.meanWait=w[3]; o.worstMeanWait=w[4]; o.worstGroupMeanWait=w[5]; o.meanElapsed=w[6]; o.worstMeanElapsed=w[7];
        for (std::size_t i=0;i<choices.size();++i) o.selection.emplace_back(choices[i].pool,Id(w[std::ptrdiff_t(8+i)]));
    }
    return out;
}
} // namespace nemi::lib::process
