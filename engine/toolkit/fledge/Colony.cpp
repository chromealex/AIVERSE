#include "engine/toolkit/fledge/ColonyRows.h"

namespace nemi::lib::mechanics {

using namespace fledge::detail;

namespace {

static_assert(sizeof(ColonyEvent) == 40 && sizeof(ColonyCommand) == 56 && sizeof(ColonyRaise) == 24 && sizeof(PowerComponent) == 80 && sizeof(PowerEvent) == 32);

// Takes the next number of a row.
struct Row {
    const int64_t* at;
    int64_t next() { return *at++; }
    template <class T> void list(std::vector<T>& out) {
        const size_t count = size_t(next());
        const auto* first = reinterpret_cast<const T*>(at);
        out.assign(first, first + count);
        at += count * (sizeof(T) / 8);
    }
};

// Makes a map the same as `count` things of a row, which rise by their first number. `write` gets each with its row and moves that on.
template <class Map, class Write> void renew(Map& map, Row& row, int64_t count, Write write) {
    auto it = map.begin();
    for (int64_t i = 0; i < count; ++i) {
        const int64_t id = row.next();
        while (it != map.end() && it->first < id) it = map.erase(it);
        if (it == map.end() || it->first != id) it = map.try_emplace(it, id);
        write(it->second, id);
        ++it;
    }
    map.erase(it, map.end());
}

void renewPairs(systems::Quantities& map, Row& row, int64_t count) {
    renew(map, row, count, [&](int64_t& x, int64_t) { x = row.next(); });
}

const Longs& pairsOf(Longs& out, const auto& map) {
    out.clear();
    addPairs(out, map);
    return out;
}

} // namespace

// ---------------------------------------------------------------- the settlement
bool colonyQuantitiesValid(const systems::Quantities& q, bool allowEmpty) {
    static thread_local Longs row;
    const SmallMemory memory;
    return nemi_fdg_settle_quantities(rows(pairsOf(row, q)), allowEmpty);
}

std::string colonyDefsError(const ColonyDefs& d) {
    const ThreadMemory memory;
    const ColonyLawRows& l = ColonyLawRows::of(d);
    return text(nemi_fdg_settle_fault(COLONY_LAWS(d, l)));
}

bool valid(const ColonyDefs& d) {
    const SmallMemory memory;
    const ColonyLawRows& l = ColonyLawRows::of(d);
    return nemi_fdg_settle_good_laws(COLONY_LAWS(d, l));
}

bool valid(const ColonyColonist& c) {
    static thread_local ColonyRows r;
    r.clear();
    r.add(c.id, c);
    const SmallMemory memory;
    return nemi_fdg_settle_good_folk(rows(r.folk), rows(r.facts));
}

bool valid(const ColonyState& s) {
    const SmallMemory memory;
    const ColonyRows& r = ColonyRows::of(s);
    return nemi_fdg_settle_good(COLONY_STATE(r));
}

bool colonyCommandValid(const ColonyCommand& c) {
    const SmallMemory memory;
    return nemi_fdg_settle_good_command(int32_t(c.kind), c.colonist, c.target, c.ref, c.value, c.stockpile);
}

std::array<ColonyBlock, kColonyHours> colonySchedule(int sleepFrom, int sleepTo, int leisureFrom, int leisureTo) {
    const SmallMemory memory;
    std::array<ColonyBlock, kColonyHours> out{};
    const fl_arr_int hours = nemi_fdg_settle_hours(sleepFrom, sleepTo, leisureFrom, leisureTo);
    for (size_t i = 0; i < out.size(); ++i) out[i] = ColonyBlock(hours.ptr[i]);
    return out;
}

bool colonyAddColonist(const ColonyDefs& d, ColonyState& s, int64_t id, const std::array<ColonyBlock, kColonyHours>& schedule) {
    if (id <= 0 || s.colonists.contains(id) || s.colonists.size() >= kColonyMaxColonists) return false;
    ColonyColonist c;
    c.id = id;
    c.schedule = schedule;
    for (const auto& [need, n] : d.needs) c.needs[need] = n.initial;
    c.mood = d.config.moodBase;
    const SmallMemory memory;
    c.band = ColonyMoodBand(nemi_fdg_settle_first_band(value(d.config)));
    s.colonists.emplace(id, std::move(c));
    return true;
}

bool colonyAddStockpile(ColonyState& s, int64_t id, int64_t capacity, systems::Quantities stock) {
    if (id <= 0 || s.stockpiles.contains(id) || capacity < 0 || capacity > kColonyAmountLimit || !colonyQuantitiesValid(stock, true)) return false;
    s.stockpiles.emplace(id, ColonyStockpile{id, capacity, std::move(stock), {}});
    return true;
}

bool colonyAddWorkstation(ColonyState& s, int64_t id, int64_t type, int64_t stockpile, bool needsPower) {
    if (id <= 0 || type <= 0 || s.workstations.contains(id) || !s.stockpiles.contains(stockpile)) return false;
    s.workstations.emplace(id, ColonyWorkstation{id, type, stockpile, 0, 0, 0, needsPower});
    return true;
}

void colonyRemoveColonist(ColonyState& s, int64_t id) {
    const auto c = s.colonists.find(id);
    if (c == s.colonists.end()) return;
    if (const auto j = s.jobs.find(c->second.job); c->second.job && j != s.jobs.end() && j->second.task.status == TaskStatus::Active) {
        ColonyJob& job = j->second;
        const int64_t worker = job.task.worker;
        releaseWorker(std::span<Task>(&job.task, 1), worker);
        if (job.from)
            if (const auto p = s.stockpiles.find(job.from); p != s.stockpiles.end()) (void)systems::release(p->second.reserved, job.task.id, worker);
        if (const auto other = s.colonists.find(worker); other != s.colonists.end() && other->second.job == job.task.id) other->second.job = 0;
    }
    s.colonists.erase(c);
}

std::optional<ColonyReport> stepColony(const ColonyDefs& d, ColonyState& s, int64_t tick, const ColonyInput& in) {
    static thread_local Longs moods, hurt, gather;
    const SmallMemory memory;
    const ColonyLawRows& l = ColonyLawRows::of(d);
    const ColonyRows& r = ColonyRows::of(s);
    const fl_arr_long out = nemi_fdg_settle_step(COLONY_LAWS(d, l), COLONY_STATE(r), tick, longsOf(in.commands), longsOf(in.raise), rows(in.clear), rows(pairsOf(moods, in.moodModifiers)),
                                                 rows(pairsOf(hurt, in.incapacitated)), rows(in.unpowered), rows(pairsOf(gather, in.gatherAvailable)));
    if (out.len == 0) return std::nullopt;
    Row row{out.ptr};
    ColonyReport report;
    row.list(report.events);
    for (int64_t* to : {&report.working, &report.idle, &report.sleeping, &report.broken, &s.nextJob, &s.nextAlert, &s.nextStructure, &s.lastCommand}) *to = row.next();
    for (int64_t i = row.next(); i > 0; --i) {
        const int64_t folk = row.next(), trade = row.next();
        s.colonists.at(r.folk[size_t(folk)].id).priorities[trade] = row.next();
    }
    const SettleFolk* f = r.folk.data();
    for (auto& [id, c] : s.colonists) {
        std::memcpy(c.schedule.data(), &f->hours_a, sizeof c.schedule);
        const int64_t* need = r.facts.data() + f->needs;
        for (auto& [key, x] : c.needs) x = need[1], need += 2;
        c.mood = f->mood;
        c.band = ColonyMoodBand(f->band);
        c.activity = ColonyActivity(f->activity);
        c.busyUntil = f->busy;
        c.calmUntil = f->calm;
        c.job = f->job;
        c.restoring = f->restoring;
        c.incapacitated = f->hurt;
        ++f;
    }
    for (int64_t i = row.next(); i > 0; --i) {
        ColonyStockpile& p = s.stockpiles.at(r.piles[size_t(row.next())].id);
        const int64_t stock = row.next(), tickets = row.next();
        renewPairs(p.stock, row, stock);
        // Tickets come in the order in which they were taken.
        for (auto it = p.reserved.tickets.begin(); it != p.reserved.tickets.end();) {
            bool there = false;
            const int64_t* at = row.at;
            for (int64_t k = 0; k < tickets && !there; ++k, at += 3 + 2 * at[2]) there = at[0] == it->first;
            it = there ? std::next(it) : p.reserved.tickets.erase(it);
        }
        for (int64_t k = 0; k < tickets; ++k) {
            systems::Reservation& t = p.reserved.tickets[row.next()];
            t.owner = row.next();
            const int64_t count = row.next();
            renewPairs(t.amounts, row, count);
        }
    }
    const SettleStation* w = r.stations.data();
    for (auto& [id, a] : s.workstations) {
        a.recipe = w->recipe;
        a.target = w->target;
        a.job = w->job;
        ++w;
    }
    for (int64_t i = row.next(); i > 0; --i) {
        ColonyWorkstation a;
        a.id = row.next();
        a.type = row.next();
        a.stockpile = row.next();
        a.needsPower = row.next() != 0;
        s.workstations.emplace(a.id, a);
    }
    const int64_t jobs = row.next();
    renew(s.jobs, row, jobs, [&](ColonyJob& j, int64_t id) {
        j.task.id = id;
        j.task.priority = row.next();
        j.task.worker = row.next();
        j.task.status = TaskStatus(row.next());
        j.kind = ColonyJobKind(row.next());
        for (int64_t* to : {&j.workType, &j.ref, &j.site, &j.from, &j.to, &j.node, &j.amount, &j.work, &j.progress, &j.alert, &j.createdAt}) *to = row.next();
        j.blocked = row.next() != 0;
    });
    const int64_t alerts = row.next();
    renew(s.alerts, row, alerts, [&](ColonyAlert& a, int64_t id) {
        a.id = id;
        for (int64_t* to : {&a.kind, &a.ref, &a.severity, &a.raisedAt, &a.worked}) *to = row.next();
    });
    s.lastTick = tick;
    s.initialized = true;
    return report;
}

// ---------------------------------------------------------------- power, water, gas
namespace {

PowerSpot spotOf(int64_t id, const PowerNode& n) {
    return {id, n.medium, n.output, n.demand, n.priority, n.capacity, n.rate, n.charge, n.reconnectAt, int32_t(n.kind), n.enabled, n.powered, n.id != id};
}

const std::vector<PowerSpot>& spotsOf(const PowerGridState& s) {
    static thread_local std::vector<PowerSpot> out;
    out.clear();
    for (const auto& [id, n] : s.nodes) out.push_back(spotOf(id, n));
    return out;
}

using Link = std::pair<int64_t, int64_t>;

} // namespace

bool valid(const PowerNode& n) {
    const SmallMemory memory;
    return nemi_fdg_power_good_spot(spotOf(n.id, n));
}

bool valid(const PowerGridState& s) {
    const SmallMemory memory;
    return nemi_fdg_power_good(rows(spotsOf(s)), longsOf(s.links), s.restoreDelayTicks, s.lastTick);
}

bool powerAddNode(PowerGridState& s, PowerNode n) {
    if (!valid(n) || s.nodes.contains(n.id) || s.nodes.size() >= kPowerMaxNodes) return false;
    n.powered = false;
    s.nodes.emplace(n.id, n);
    return true;
}

bool powerLink(PowerGridState& s, int64_t a, int64_t b) {
    if (a > b) std::swap(a, b);
    const auto x = s.nodes.find(a), y = s.nodes.find(b);
    if (a == b || x == s.nodes.end() || y == s.nodes.end() || x->second.medium != y->second.medium || s.links.size() >= kPowerMaxLinks) return false;
    const auto it = std::lower_bound(s.links.begin(), s.links.end(), Link(a, b));
    if (it != s.links.end() && *it == Link(a, b)) return false;
    s.links.insert(it, {a, b});
    return true;
}

bool powerUnlink(PowerGridState& s, int64_t a, int64_t b) {
    if (a > b) std::swap(a, b);
    const auto it = std::lower_bound(s.links.begin(), s.links.end(), Link(a, b));
    if (it == s.links.end() || *it != Link(a, b)) return false;
    s.links.erase(it);
    return true;
}

bool powerRemoveNode(PowerGridState& s, int64_t id) {
    if (!s.nodes.erase(id)) return false;
    std::erase_if(s.links, [&](const Link& l) { return l.first == id || l.second == id; });
    return true;
}

std::vector<std::vector<int64_t>> powerComponents(const PowerGridState& s) {
    const ThreadMemory memory;
    const fl_arr_long out = nemi_fdg_power_parts(rows(spotsOf(s)), longsOf(s.links), s.restoreDelayTicks, s.lastTick);
    std::vector<std::vector<int64_t>> parts;
    for (Row row{out.ptr}; row.at != out.ptr + out.len;) row.list(parts.emplace_back());
    return parts;
}

std::optional<PowerReport> stepPower(PowerGridState& s, int64_t tick, const PowerInput& in) {
    static thread_local Longs factors, switches;
    const SmallMemory memory;
    const std::vector<PowerSpot>& spots = spotsOf(s);
    const fl_arr_long out = nemi_fdg_power_step(rows(spots), longsOf(s.links), s.restoreDelayTicks, s.lastTick, s.initialized, tick, rows(pairsOf(factors, in.outputMilli)),
                                                rows(pairsOf(switches, in.enabled)));
    if (out.len == 0) return std::nullopt;
    const PowerSpot* a = spots.data();
    for (auto& [id, n] : s.nodes) {
        n.charge = a->charge;
        n.enabled = a->on;
        n.powered = a->served;
        n.reconnectAt = a->dark_until;
        ++a;
    }
    s.lastTick = tick;
    s.initialized = true;
    PowerReport r;
    Row row{out.ptr};
    row.list(r.components);
    row.list(r.events);
    row.list(r.powered);
    row.list(r.unpowered);
    return r;
}

} // namespace nemi::lib::mechanics

// ---------------------------------------------------------------- the bot
namespace nemi::lib::bots {

using namespace mechanics;
using namespace fledge::detail;

namespace {

struct PlanRows {
    std::vector<SettleRule> rules;
    std::vector<ColonyPlanCondition> when;

    static const PlanRows& of(const ColonyPlannerConfig& c) {
        static thread_local PlanRows r;
        r.rules.clear();
        r.when.clear();
        for (const ColonyPlanRule& a : c.rules) {
            r.rules.push_back({a.id, a.priority, a.ref, a.value, a.stockpile, a.maxOpen, a.cooldownTicks, int32_t(r.when.size()), int32_t(a.when.size()), int32_t(a.action)});
            r.when.insert(r.when.end(), a.when.begin(), a.when.end());
        }
        return r;
    }
    // What the rules need of a settlement.
    ColonyParts looksAt(const ColonyPlannerConfig& c) const {
        const auto looks = [&](ColonyPlanMetric what) { return std::any_of(when.begin(), when.end(), [&](const ColonyPlanCondition& w) { return w.metric == what; }); };
        const auto does = [&](ColonyPlanAction what) { return std::any_of(c.rules.begin(), c.rules.end(), [&](const ColonyPlanRule& a) { return a.action == what; }); };
        ColonyParts p;
        p.needs = looks(ColonyPlanMetric::NeedLow);
        p.wishes = does(ColonyPlanAction::Priority);
        p.folk = p.needs || p.wishes || looks(ColonyPlanMetric::StockPerColonist) || looks(ColonyPlanMetric::Colonists);
        p.skills = false;
        p.piles = does(ColonyPlanAction::Build) || looks(ColonyPlanMetric::StockPerColonist) || looks(ColonyPlanMetric::Stock);
        p.stations = does(ColonyPlanAction::Bill) || looks(ColonyPlanMetric::Structures);
        p.jobs = does(ColonyPlanAction::Build) || does(ColonyPlanAction::Gather) || looks(ColonyPlanMetric::OpenJobs);
        return p;
    }
};
#define COLONY_PLAN(c, p) (c).intervalTicks, (c).maxCommands, rows((p).rules), longsOf((p).when)

} // namespace

std::string colonyPlannerError(const ColonyPlannerConfig& c, const ColonyDefs& d) {
    const ThreadMemory memory;
    const ColonyIds& l = ColonyIds::of(d);
    return text(nemi_fdg_settle_plan_fault(COLONY_PLAN(c, PlanRows::of(c)), COLONY_IDS(l)));
}

bool valid(const ColonyPlannerState& s) {
    static thread_local Longs ready;
    const SmallMemory memory;
    return nemi_fdg_settle_good_mind({s.lastPlan, s.nextSeq, s.lastTick, s.planned, s.initialized}, rows(pairsOf(ready, s.readyAt)));
}

int64_t colonyPlanMetric(const ColonyDefs& d, const ColonyState& s, const ColonyPlannerFacts& f, const ColonyPlanCondition& c) {
    static thread_local Longs custom;
    const ThreadMemory memory;
    const ColonyLawRows& l = ColonyLawRows::of(d);
    const ColonyRows& r = ColonyRows::of(s);
    return nemi_fdg_settle_metric(COLONY_LAWS(d, l), COLONY_STATE(r), f.powerDeficit, f.cold, rows(pairsOf(custom, f.custom)), int32_t(c.metric), c.ref);
}

std::optional<ColonyPlanReport> planColony(const ColonyPlannerConfig& c, const ColonyDefs& d, const ColonyState& colony, const ColonyPlannerFacts& facts, ColonyPlannerState& s, int64_t tick) {
    static thread_local Longs ready, custom;
    static const ColonyDefs noLaws;
    static const ColonyState nobody;
    const SmallMemory memory;
    const PlanRows& p = PlanRows::of(c);
    // Between plans it needs nothing of the settlement.
    const bool due = !s.planned || tick >= s.lastPlan + c.intervalTicks;
    const ColonyLawRows& l = ColonyLawRows::of(due ? d : noLaws);
    const ColonyRows& r = ColonyRows::of(due ? colony : nobody, due ? p.looksAt(c) : ColonyParts{});
    const fl_arr_long out = nemi_fdg_settle_plan(COLONY_PLAN(c, p), COLONY_LAWS(due ? d : noLaws, l), COLONY_STATE(r), facts.powerDeficit, facts.cold, longsOf(facts.gatherNodes),
                                                 rows(pairsOf(custom, facts.custom)), {s.lastPlan, s.nextSeq, s.lastTick, s.planned, s.initialized}, rows(pairsOf(ready, s.readyAt)), tick,
                                                 COLONY_IDS(ColonyIds::of(d)));
    if (out.len == 0) return std::nullopt;
    ColonyPlanReport report;
    if (out.len > 1) {
        Row row{out.ptr};
        s.nextSeq = row.next();
        row.list(report.commands);
        for (int64_t i = row.next(); i > 0; --i) {
            const int64_t id = row.next(), again = row.next();
            report.fired.push_back(id);
            if (again) s.readyAt[id] = again;
        }
        s.planned = true;
        s.lastPlan = tick;
    }
    s.lastTick = tick;
    s.initialized = true;
    return report;
}

} // namespace nemi::lib::bots
