#pragma once
// The rules are in engine/fledge/workflows.fdg.
#include "engine/mechanics/fledge/Workflows.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace nemi::lib::process {
// Isolated analytical scenario, never an authoritative live simulation world.
// All timestamps and durations use the same caller-selected integer unit.
using Time = std::int64_t;
using Id = std::uint32_t;
inline constexpr Time maxTime = 366LL * 24 * 60 * 60 * 1000;
struct CapacityChange { Time at; std::uint32_t capacity; };
struct Pool { Id id; std::uint32_t capacity; std::vector<CapacityChange> calendar{}; };
struct Step { Id pool; Time duration; Time jitter = 0; std::vector<Id> additionalPools{}; std::uint32_t sampleKey = 0; };
struct Job { Id id; Time arrival; std::vector<Step> steps; std::vector<Id> retainedPools{}; std::uint32_t priority = 0; };
struct Scenario { Time horizon; std::vector<Pool> pools; std::vector<Job> jobs; };
enum class State { queued, inService, completed };
struct JobResult {
    Id id;
    State state;
    Time observedWait;
    Time completedAt; // -1 if censored by horizon
    std::uint32_t priority = 0;
    bool operator==(const JobResult&) const = default;
};
struct PoolResult {
    Id id;
    std::uint32_t capacity;
    Time busyTime; // sum over slots, clipped to horizon
    std::uint32_t maxQueue, queuedAtEnd, inServiceAtEnd; // occupied slots, including retained leases
    Time availableSlotTime = 0, overCapacitySlotTime = 0;
    std::uint32_t availableAtEnd = 0;
    bool operator==(const PoolResult&) const = default;
};
struct Result {
    std::uint32_t completed = 0, queued = 0, inService = 0;
    Time meanObservedWait = 0; // includes elapsed wait of unfinished jobs
    std::vector<JobResult> jobs;
    std::vector<PoolResult> pools;
    bool operator==(const Result&) const = default;
};
namespace processDetail {
inline void changes(fledge::LifeRow& to,const std::vector<CapacityChange>& from){auto* w=fledge::rowEnd(to,2*from.size());for(const auto& c:from)fledge::rowWrite(w,c.at,c.capacity);}
struct Sheet {
    fledge::LifeRoom room;fledge::WorkSheet rows;
    explicit Sheet(const Scenario& s):rows(room,s.horizon) {
        for(const auto& p:s.pools){changes(rows.changes,p.calendar);fledge::rowAdd(rows.pools,p.id,p.capacity,rows.changes.size()/2);}
        auto* w=fledge::rowEnd(rows.jobs,5*s.jobs.size());std::size_t steps=0;
        for(const auto& j:s.jobs){
            rows.kept.insert(rows.kept.end(),j.retainedPools.begin(),j.retainedPools.end());steps+=j.steps.size();fledge::rowWrite(w,j.id,j.arrival,j.priority,steps,rows.kept.size());
        }
        auto* k=fledge::rowEnd(rows.steps,5*steps);
        for(const auto& j:s.jobs)for(const auto& t:j.steps){
            rows.more.insert(rows.more.end(),t.additionalPools.begin(),t.additionalPools.end());fledge::rowWrite(k,t.pool,t.duration,t.jitter,t.sampleKey,rows.more.size());
        }
    }
};
inline void check(std::int32_t wrong) { if (wrong) throw std::invalid_argument(fledge::workFault(wrong)); }
template <class T> std::span<std::int64_t> words(std::vector<T>& v) { return {reinterpret_cast<std::int64_t*>(v.data()),v.size()*(sizeof(T)/8)}; }
// The rules write the results where they lie, in words of 64 bits.
static_assert(sizeof(JobResult)==32&&offsetof(JobResult,state)==4&&offsetof(JobResult,observedWait)==8&&offsetof(JobResult,completedAt)==16&&offsetof(JobResult,priority)==24);
static_assert(sizeof(PoolResult)==56&&offsetof(PoolResult,capacity)==4&&offsetof(PoolResult,busyTime)==8&&offsetof(PoolResult,maxQueue)==16&&offsetof(PoolResult,queuedAtEnd)==20
    &&offsetof(PoolResult,inServiceAtEnd)==24&&offsetof(PoolResult,availableSlotTime)==32&&offsetof(PoolResult,overCapacitySlotTime)==40&&offsetof(PoolResult,availableAtEnd)==48);
}
inline std::size_t validate(const Scenario& s) {
    std::int64_t work = 0;
    processDetail::check(fledge::soundWork(processDetail::Sheet(s).rows, work));
    return std::size_t(work);
}
inline Time sampledDuration(const Step& step, std::uint64_t seed, Id job, std::size_t index) {
    return fledge::workTime(std::array<std::int64_t,5>{step.pool, step.duration, step.jitter, step.sampleKey, 0}, std::int32_t(index), seed, job);
}
inline Result run(const Scenario& s, std::uint64_t seed = 0) {
    const processDetail::Sheet sheet(s);
    Result out;
    if (s.pools.size() <= 4096 && s.jobs.size() <= 100000) { out.jobs.resize(s.jobs.size()); out.pools.resize(s.pools.size()); }
    std::array<std::int64_t,4> sums{};
    processDetail::check(fledge::runWork(sheet.rows, seed, processDetail::words(out.jobs), processDetail::words(out.pools), sums));
    out.completed = std::uint32_t(sums[0]); out.queued = std::uint32_t(sums[1]); out.inService = std::uint32_t(sums[2]); out.meanObservedWait = sums[3];
    return out;
}
struct PairedRun {
    std::uint64_t seed;
    Time baselineWait, variantWait;
    std::int64_t baselineCompleted, variantCompleted;
    bool operator==(const PairedRun&) const = default;
};
struct Comparison {
    std::vector<PairedRun> runs;
    Time meanWaitDelta = 0, p05WaitDelta = 0, p95WaitDelta = 0;
    std::int64_t meanCompletedDelta = 0;
    bool operator==(const Comparison&) const = default;
};
inline Comparison compare(const Scenario& baseline, const Scenario& variant,
                          std::uint32_t repeats, std::uint64_t seed) {
    const processDetail::Sheet a(baseline), b(variant);
    static_assert(sizeof(PairedRun) == 40);
    Comparison out;
    out.runs.resize(std::min(repeats, 1000u));
    std::array<std::int64_t,4> sums{};
    processDetail::check(fledge::compareWork(a.rows, b.rows, repeats, seed, processDetail::words(out.runs), sums));
    out.meanWaitDelta = sums[0]; out.meanCompletedDelta = sums[1]; out.p05WaitDelta = sums[2]; out.p95WaitDelta = sums[3];
    return out;
}
} // namespace nemi::lib::process
