#pragma once
// Settlements as rows for settlement.fdg. Only for Colony.cpp and ColonyFiles.cpp. The rows stay between calls, so that a tick needs no new memory.
#include "engine/fledge/Call.h"
#include "engine/toolkit/fledge/Colony.h"

namespace nemi::lib::mechanics {

static_assert(sizeof(ColonyConfig) == sizeof(SettleConfig));

using Longs = std::vector<int64_t>;

template <class T> fledge::detail::Items rows(const std::vector<T>& from) { return fledge::detail::items(std::span<const T>(from)); }
// Memory that is made of 8 byte numbers, with small ones in the lowest byte of theirs.
template <class T> fledge::detail::Items longsOf(const T* data, size_t count) {
    static_assert(sizeof(T) % 8 == 0 && alignof(T) == 8);
    return {const_cast<T*>(data), count * (sizeof(T) / 8), 8};
}
template <class T> fledge::detail::Items longsOf(const std::vector<T>& from) { return longsOf(from.data(), from.size()); }

template <class Map> int32_t addPairs(Longs& out, const Map& from) {
    const int32_t at = int32_t(out.size());
    for (const auto& [key, x] : from) {
        out.push_back(key);
        out.push_back(int64_t(x));
    }
    return at;
}

// What a call needs of a settlement; the rest stays empty, which saves time.
struct ColonyParts {
    bool folk = true, needs = true, wishes = true, skills = true, piles = true, stations = true, jobs = true;
};

struct ColonyLawRows {
    SettleConfig config;
    int64_t rest;
    std::vector<SettleNeed> needs;
    std::vector<SettleTrade> trades;
    std::vector<SettleRecipe> recipes;
    std::vector<SettlePlan> plans;
    std::vector<SettleGather> gathers;
    std::vector<SettleHaul> hauls;
    std::vector<SettleDanger> dangers;
    Longs pairs;

    static const ColonyLawRows& of(const ColonyDefs& d) {
        static thread_local ColonyLawRows r;
        r.fill(d);
        return r;
    }

private:
    void fill(const ColonyDefs& d) {
        config = fledge::detail::value(d.config);
        rest = d.restNeed;
        needs.clear(), trades.clear(), recipes.clear(), plans.clear(), gathers.clear(), hauls.clear(), dangers.clear(), pairs.clear();
        for (const auto& [id, n] : d.needs) {
            const int32_t from = int32_t(pairs.size());
            for (const ColonyMoodStep& s : n.mood) pairs.insert(pairs.end(), {s.below, s.mood});
            needs.push_back({id, n.decayPerTick, n.initial, n.lowAt, n.criticalAt, n.recoveredAt, from, int32_t(n.mood.size()), n.id != id});
        }
        for (const auto& [id, w] : d.workTypes) trades.push_back({id, w.defaultPriority, w.id != id});
        for (const auto& [id, r] : d.recipes) {
            const int32_t from = addPairs(pairs, r.inputs), out = addPairs(pairs, r.outputs);
            recipes.push_back({id, r.workstationType, r.workType, r.work, from, int32_t(r.inputs.size()), out, int32_t(r.outputs.size()), r.id != id});
        }
        for (const auto& [id, b] : d.blueprints) {
            const int32_t from = addPairs(pairs, b.cost);
            plans.push_back({id, b.workType, b.work, b.workstationType, from, int32_t(b.cost.size()), b.needsPower, b.id != id});
        }
        for (const auto& [id, g] : d.gathers) gathers.push_back({id, g.workType, g.resource, g.yield, g.work, g.id != id});
        for (const auto& [id, h] : d.hauls) hauls.push_back({id, h.from, h.to, h.resource, h.keep, h.batch, h.work, h.workType, h.id != id});
        for (const auto& [id, a] : d.alerts) dangers.push_back({id, a.workType, a.priority, a.workPerSeverity, a.mood, a.preempt, a.ignoreSchedule, a.id != id});
    }
};
#define COLONY_LAWS(d, l)                                                                                                                                                                   \
    (l).config, (l).rest, rows((l).needs), longsOf((d).restores), longsOf((d).meals), rows((l).trades), rows((l).recipes), rows((l).plans), rows((l).gathers), rows((l).hauls),             \
        rows((l).dangers), rows((l).pairs)

// The ids that rules of the bot may name: trades, recipes, blueprints and gathers, and where each kind ends.
struct ColonyIds {
    Longs ids;
    int32_t ends[4];

    static const ColonyIds& of(const ColonyDefs& d) {
        static thread_local ColonyIds r;
        r.ids.clear();
        int32_t* end = r.ends;
        const auto add = [&](const auto& map) {
            for (const auto& [id, x] : map) r.ids.push_back(id);
            *end++ = int32_t(r.ids.size());
        };
        add(d.workTypes), add(d.recipes), add(d.blueprints), add(d.gathers);
        return r;
    }
};
#define COLONY_IDS(l) rows((l).ids), fledge::detail::items(std::span((l).ends))

struct ColonyRows {
    std::vector<SettleFolk> folk;
    std::vector<SettlePile> piles;
    std::vector<SettleTicket> tickets;
    std::vector<SettleStation> stations;
    std::vector<SettleJob> jobs;
    std::vector<SettleAlarm> alarms;
    Longs facts;
    SettleClock clock;

    static const ColonyRows& of(const ColonyState& s, const ColonyParts& parts = {}) {
        static thread_local ColonyRows r;
        r.clear();
        if (parts.folk)
            for (const auto& [id, c] : s.colonists) r.add(id, c, parts);
        if (parts.piles) r.addPiles(s);
        if (parts.stations)
            for (const auto& [id, w] : s.workstations) r.stations.push_back({id, w.type, w.stockpile, w.recipe, w.target, w.job, w.needsPower, w.id != id});
        if (parts.jobs)
            for (const auto& [id, j] : s.jobs)
                r.jobs.push_back({id, j.task.priority, j.task.worker, int64_t(j.task.status), j.workType, j.ref, j.site, j.from, j.to, j.node, j.amount, j.work, j.progress, j.alert, j.createdAt,
                                  int32_t(j.kind), j.blocked, j.task.id != id});
        for (const auto& [id, a] : s.alerts) r.alarms.push_back({id, a.kind, a.ref, a.severity, a.raisedAt, a.worked, a.id != id});
        r.clock = {s.nextJob, s.nextAlert, s.nextStructure, s.lastCommand, s.lastTick, s.initialized};
        return r;
    }

    void clear() { folk.clear(), piles.clear(), tickets.clear(), stations.clear(), jobs.clear(), alarms.clear(), facts.clear(); }
    void add(int64_t id, const ColonyColonist& c, const ColonyParts& parts = {}) {
        int64_t hours[3];
        static_assert(sizeof hours == sizeof c.schedule);
        std::memcpy(hours, c.schedule.data(), sizeof hours);
        const int32_t wishes = parts.wishes ? addPairs(facts, c.priorities) : 0, skills = parts.skills ? addPairs(facts, c.skills) : 0, needs = parts.needs ? addPairs(facts, c.needs) : 0;
        folk.push_back({id, hours[0], hours[1], hours[2], c.mood, c.busyUntil, c.calmUntil, c.job, c.restoring, wishes, int32_t(c.priorities.size()), skills, int32_t(c.skills.size()), needs,
                        int32_t(c.needs.size()), int32_t(c.band), int32_t(c.activity), c.incapacitated, c.id != id});
    }

private:
    void addPiles(const ColonyState& s) {
        for (const auto& [id, p] : s.stockpiles) {
            const int32_t stock = addPairs(facts, p.stock), first = int32_t(tickets.size());
            for (const auto& [job, t] : p.reserved.tickets) {
                const int32_t from = addPairs(facts, t.amounts);
                tickets.push_back({job, t.owner, from, int32_t(t.amounts.size())});
            }
            piles.push_back({id, p.capacity, stock, int32_t(p.stock.size()), first, int32_t(p.reserved.tickets.size()), p.id != id});
        }
    }
};
#define COLONY_STATE(s) rows((s).folk), rows((s).piles), rows((s).tickets), rows((s).stations), rows((s).jobs), rows((s).alarms), rows((s).facts), (s).clock

} // namespace nemi::lib::mechanics
