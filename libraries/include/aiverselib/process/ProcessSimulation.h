#pragma once
#include <aiverselib/algorithms/Random.h>
#include <algorithm>
#include <cstdint>
#include <deque>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace aiverse::lib::process {
// Isolated analytical scenario, never an authoritative live simulation world.
// All timestamps and durations use the same caller-selected integer unit.
using Time = std::int64_t;
using Id = std::uint32_t;
inline constexpr Time maxTime = 366LL * 24 * 60 * 60 * 1000;
struct Pool { Id id; std::uint32_t capacity; };
struct Step { Id pool; Time duration; Time jitter = 0; };
struct Job { Id id; Time arrival; std::vector<Step> steps; };
struct Scenario { Time horizon; std::vector<Pool> pools; std::vector<Job> jobs; };
enum class State { queued, inService, completed };
struct JobResult {
    Id id;
    State state;
    Time observedWait;
    Time completedAt; // -1 if censored by horizon
    bool operator==(const JobResult&) const = default;
};
struct PoolResult {
    Id id;
    std::uint32_t capacity;
    Time busyTime; // sum over slots, clipped to horizon
    std::uint32_t maxQueue, queuedAtEnd, inServiceAtEnd;
    bool operator==(const PoolResult&) const = default;
};
struct Result {
    std::uint32_t completed = 0, queued = 0, inService = 0;
    Time meanObservedWait = 0; // includes elapsed wait of unfinished jobs
    std::vector<JobResult> jobs;
    std::vector<PoolResult> pools;
    bool operator==(const Result&) const = default;
};
inline std::size_t validate(const Scenario& s) {
    if (s.horizon <= 0 || s.horizon > maxTime || s.pools.empty() ||
        s.pools.size() > 4096 || s.jobs.size() > 100000)
        throw std::invalid_argument("process scenario limits");
    std::set<Id> pools, jobs;
    for (const auto& p : s.pools)
        if (!p.id || !p.capacity || p.capacity > 100000 || !pools.insert(p.id).second)
            throw std::invalid_argument("invalid or duplicate pool");
    std::size_t steps = 0;
    for (const auto& j : s.jobs) {
        if (!j.id || !jobs.insert(j.id).second || j.arrival < 0 ||
            j.arrival >= s.horizon || j.steps.empty() || j.steps.size() > 1024)
            throw std::invalid_argument("invalid or duplicate job");
        steps += j.steps.size();
        if (steps > 1000000) throw std::invalid_argument("process step budget");
        for (const auto& k : j.steps)
            if (!pools.contains(k.pool) || k.duration <= 0 || k.duration > maxTime ||
                k.jitter < 0 || k.jitter >= k.duration || k.jitter > maxTime - k.duration)
                throw std::invalid_argument("invalid process step");
    }
    return steps;
}
inline Time sampledDuration(const Step& step, std::uint64_t seed, Id job, std::size_t index) {
    if (!step.jitter) return step.duration;
    // Keyed draws: unaffected by event order or resource capacities.
    algorithms::Pcg32 rng(algorithms::deriveSeed(seed, job, index));
    return step.duration - step.jitter + Time(*rng.below(std::uint64_t(2 * step.jitter + 1)));
}
inline Result run(const Scenario& s, std::uint64_t seed = 0) {
    validate(s);
    struct Cursor {
        std::size_t step = 0;
        State state = State::queued;
        Time queuedAt = 0, wait = 0, completedAt = -1;
    };
    struct PoolState {
        PoolResult metrics;
        std::deque<std::size_t> waiting;
    };
    struct Event {
        Time at;
        bool arrival; // completion before arrival at same timestamp
        Id id;
        std::size_t index;
    };
    auto later = [](const Event& a, const Event& b) {
        return std::tie(a.at, a.arrival, a.id) > std::tie(b.at, b.arrival, b.id);
    };
    std::priority_queue<Event, std::vector<Event>, decltype(later)> events(later);
    std::map<Id, PoolState> pools;
    for (const auto& p : s.pools)
        pools.emplace(p.id, PoolState{PoolResult{p.id, p.capacity, 0, 0, 0, 0}, {}});
    std::vector<Cursor> cursors(s.jobs.size());
    for (std::size_t i = 0; i < s.jobs.size(); ++i)
        events.push(Event{s.jobs[i].arrival, true, s.jobs[i].id, i});
    while (!events.empty() && events.top().at <= s.horizon) {
        const Time now = events.top().at;
        // Handle the whole timestamp before dispatch. Equal-time requests use job ID.
        std::map<Id, std::vector<std::size_t>> incoming;
        std::set<Id> touched;
        while (!events.empty() && events.top().at == now) {
            const Event e = events.top();
            events.pop();
            auto& c = cursors[e.index];
            const auto& job = s.jobs[e.index];
            if (!e.arrival) {
                const Id released = job.steps[c.step].pool;
                --pools.at(released).metrics.inServiceAtEnd;
                touched.insert(released);
                if (++c.step == job.steps.size()) {
                    c.state = State::completed;
                    c.completedAt = now;
                    continue;
                }
            }
            c.state = State::queued;
            c.queuedAt = now;
            const Id pool = job.steps[c.step].pool;
            incoming[pool].push_back(e.index);
            touched.insert(pool);
        }
        for (auto& [id, list] : incoming) {
            std::sort(list.begin(), list.end(), [&](auto a, auto b) {
                return s.jobs[a].id < s.jobs[b].id;
            });
            auto& waiting = pools.at(id).waiting;
            for (auto i : list) waiting.push_back(i);
        }
        for (Id id : touched) {
            auto& p = pools.at(id);
            auto& m = p.metrics;
            while (now < s.horizon && !p.waiting.empty() && m.inServiceAtEnd < m.capacity) {
                const auto i = p.waiting.front();
                p.waiting.pop_front();
                auto& c = cursors[i];
                const auto& job = s.jobs[i];
                c.wait += now - c.queuedAt;
                c.state = State::inService;
                ++m.inServiceAtEnd;
                const Time duration = sampledDuration(job.steps[c.step], seed, job.id, c.step);
                m.busyTime += std::min(duration, s.horizon - now);
                events.push(Event{now + duration, false, job.id, i});
            }
            m.queuedAtEnd = static_cast<std::uint32_t>(p.waiting.size());
            m.maxQueue = std::max(m.maxQueue, m.queuedAtEnd);
        }
    }
    Result out;
    Time waitSum = 0;
    for (std::size_t i = 0; i < s.jobs.size(); ++i) {
        auto& c = cursors[i];
        if (c.state == State::queued) { ++out.queued; c.wait += s.horizon - c.queuedAt; }
        else if (c.state == State::inService) ++out.inService;
        else ++out.completed;
        waitSum += c.wait;
        out.jobs.push_back({s.jobs[i].id, c.state, c.wait, c.completedAt});
    }
    if (!s.jobs.empty()) out.meanObservedWait = waitSum / Time(s.jobs.size());
    std::sort(out.jobs.begin(), out.jobs.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
    for (const auto& [id, p] : pools) out.pools.push_back(p.metrics);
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
    const auto work = validate(baseline) + validate(variant);
    if (!repeats || repeats > 1000 || work > 2000000 / repeats ||
        baseline.horizon != variant.horizon || baseline.jobs.size() != variant.jobs.size())
        throw std::invalid_argument("comparison horizon, population or budget");
    std::map<Id, Time> arrivals;
    for (const auto& j : baseline.jobs) arrivals.emplace(j.id, j.arrival);
    for (const auto& j : variant.jobs)
        if (!arrivals.contains(j.id) || arrivals.at(j.id) != j.arrival)
            throw std::invalid_argument("comparison requires matching arrivals");
    Comparison out;
    std::vector<Time> deltas;
    for (std::uint32_t i = 0; i < repeats; ++i) {
        const auto key = algorithms::deriveSeed(seed, 0, i);
        const auto b = run(baseline, key), v = run(variant, key);
        out.runs.push_back({key, b.meanObservedWait, v.meanObservedWait, b.completed, v.completed});
        const Time delta = v.meanObservedWait - b.meanObservedWait;
        deltas.push_back(delta);
        out.meanWaitDelta += delta;
        out.meanCompletedDelta += std::int64_t(v.completed) - b.completed;
    }
    std::sort(deltas.begin(), deltas.end());
    out.meanWaitDelta /= repeats;
    out.meanCompletedDelta /= repeats;
    out.p05WaitDelta = deltas[(repeats * 5 + 99) / 100 - 1];
    out.p95WaitDelta = deltas[(repeats * 95 + 99) / 100 - 1];
    return out;
}
} // namespace aiverse::lib::process
