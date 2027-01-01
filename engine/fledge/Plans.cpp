#include "Plans.h"
#include "RawMemory.h"
#include <algorithm>
#include <limits>

namespace nemi::lib {
namespace {
using fledge::detail::Call;
using fledge::detail::list;
using fledge::detail::raw;
using fledge::detail::SmallMemory;

static_assert(sizeof(AiAction) == 40 && offsetof(AiAction, cost) == 4 && offsetof(AiAction, requiresFacts) == 8 && offsetof(AiAction, set) == 24 && offsetof(AiAction, clear) == 32);
static_assert(sizeof(AiNode) == 32 && offsetof(AiNode, first) == 4 && offsetof(AiNode, count) == 8 && offsetof(AiNode, intent) == 12 && offsetof(AiNode, condition) == 16);
static_assert(sizeof(AiFeedback) == 8 && offsetof(AiFeedback, status) == 4);
static_assert(sizeof(AiForecastRank) == 40 && offsetof(AiForecastRank, riskAdjustedMilli) == 24);

// What a debugger wants of the events, and what Fledge tells of them.
struct Trace {
    AiTraceBuffer& to;
    int64_t want[3]{0, -1, 0};
    int64_t told[5];
    explicit Trace(AiTraceBuffer& t) : to(t) {
        want[0] = int64_t(t.room());
        if (const AiTraceMatch* m = t.waits()) {
            want[1] = int64_t(m->kind);
            want[2] = m->id;
        }
    }
    // `cut`: which number tells that events were left out. The ids of a plan go to `ids`.
    void take(const fl_arr_PlanEvent& rows, int cut, std::vector<uint32_t>* ids = nullptr) {
        for (const PlanEvent* r = rows.ptr; r < rows.ptr + rows.len; ++r) {
            if (r->kind == -1) ids->push_back(r->id);
            else if (r->kind == -2) to.push({AiTraceKind(r->id), uint32_t(want[2]), r->other, uint32_t(r->status), r->facts, uint64_t(r->cost)}); // no room for it, so it only counts as found
            else to.push({AiTraceKind(r->kind), r->id, r->other, uint32_t(r->status), r->facts, uint64_t(r->cost)});
        }
        if (told[cut]) to.more();
    }
    AiPlan plan(const fl_arr_PlanEvent& rows) {
        AiPlan out{AiPlanStatus(told[0]), uint64_t(told[1]), {}};
        take(rows, 2, &out.actions);
        return out;
    }
};

// Methods as rows of six numbers with their parts behind each other.
struct Methods {
    std::vector<uint64_t>& rows;
    std::vector<uint32_t>& parts;
    bool fine = true;
    explicit Methods(std::span<const AiMethod> methods) : rows(kept()), parts(keptParts()) {
        rows.clear();
        parts.clear();
        for (const AiMethod& m : methods) {
            if (m.subtasks.size() > 64) fine = false;
            if (!fine) return;
            rows.insert(rows.end(), {m.id, m.task, m.requiresFacts.yes, m.requiresFacts.no, parts.size(), m.subtasks.size()});
            parts.insert(parts.end(), m.subtasks.begin(), m.subtasks.end());
        }
    }
    static std::vector<uint64_t>& kept() {
        static thread_local std::vector<uint64_t> v;
        return v;
    }
    static std::vector<uint32_t>& keptParts() {
        static thread_local std::vector<uint32_t> v;
        return v;
    }
};
AiPlan planOf(const int64_t (&told)[2], const fl_arr_long& rows) { return {AiPlanStatus(told[0]), uint64_t(told[1]), {rows.ptr, rows.ptr + rows.len}}; }
int64_t most(size_t n) { return int64_t(std::min<uint64_t>(n, uint64_t(1) << 40)); }
} // namespace

// ---- Actions to a goal, tasks ----

AiPlan planActions(AiFacts initial, AiCondition goal, std::span<const AiAction> actions, size_t stateBudget, size_t workBudget, AiTraceBuffer* trace) {
    const SmallMemory memory;
    if (trace) {
        Trace events(*trace);
        return events.plan(nemi_fdg_plan_goap_told(initial, goal.yes, goal.no, list(actions), most(stateBudget), most(workBudget), raw(events.want), raw(events.told)));
    }
    int64_t told[2];
    const auto rows = nemi_fdg_plan_goap(initial, goal.yes, goal.no, list(actions), most(stateBudget), most(workBudget), raw(told));
    return planOf(told, rows);
}
AiPlan planHierarchical(AiFacts initial, uint32_t root, std::span<const AiAction> actions, std::span<const AiMethod> methods, size_t workBudget, AiTraceBuffer* trace) {
    if (methods.size() > 1024) return {};
    const Methods ways(methods);
    if (!ways.fine) return {};
    const SmallMemory memory;
    if (trace) {
        Trace events(*trace);
        return events.plan(nemi_fdg_plan_split_told(initial, root, list(actions), list(ways.rows), list(ways.parts), most(workBudget), raw(events.want), raw(events.told)));
    }
    int64_t told[2];
    const auto rows = nemi_fdg_plan_split(initial, root, list(actions), list(ways.rows), list(ways.parts), most(workBudget), raw(told));
    return planOf(told, rows);
}

// ---- Behaviour trees ----

bool validateAiTree(std::span<const AiNode> nodes, std::span<const uint32_t> edges) { return nemi_fdg_plan_tree(list(nodes), list(nodes), list(edges)); }
AiTreeResult evaluateAiTree(std::span<const AiNode> nodes, std::span<const uint32_t> edges, AiFacts facts, size_t budget, fledge::Asked readIntent, AiTraceBuffer* trace) {
    if (trace) {
        const SmallMemory memory;
        Trace events(*trace);
        events.take(nemi_fdg_plan_walk_told(list(nodes), list(nodes), list(edges), facts, most(budget), Call{readIntent}, raw(events.want), raw(events.told)), 2);
        return {AiTreeStatus(events.told[0]), uint32_t(events.told[1])};
    }
    const int64_t told = nemi_fdg_plan_walk(list(nodes), list(nodes), list(edges), facts, most(budget), Call{readIntent});
    return {AiTreeStatus(told >> 32), uint32_t(told)};
}

// ---- A character decides ----

bool validAiFeedback(std::span<const AiFeedback> feedback) { return nemi_fdg_plan_sound_feedback(list(feedback)); }
AiActionFeedback aiFeedback(std::span<const AiFeedback> feedback, uint32_t action) { return AiActionFeedback(nemi_fdg_plan_feedback(list(feedback), action)); }

#define NEMI_DEFINITION(d, ways) raw(head), list((d).actions), list((ways).rows), list((ways).parts), list((d).nodes), list((d).nodes), list((d).edges)
#define NEMI_HEAD(d) const int64_t head[5]{(d).id, int64_t((d).kind), (d).root, most((d).stateBudget), most((d).workBudget)}

bool validAiDefinition(const AiPlanningDefinition& d) {
    const Methods ways(d.methods);
    if (!ways.fine) return false;
    NEMI_HEAD(d);
    return nemi_fdg_plan_sound(NEMI_DEFINITION(d, ways));
}
AiRuntimeDecision evaluateAiDefinition(const AiPlanningDefinition& d, AiFacts facts, AiCondition goal, std::span<const AiFeedback> feedback, AiTraceBuffer* trace) {
    const Methods ways(d.methods);
    NEMI_HEAD(d);
    const auto decision = [](const int64_t* told) { return AiRuntimeDecision{AiPlanStatus(told[0]), uint32_t(told[1]), uint64_t(told[2]), told[3] != 0}; };
    if (!trace) {
        if (!ways.fine) return {};
        int64_t told[4];
        nemi_fdg_plan_decide(NEMI_DEFINITION(d, ways), facts, goal.yes, goal.no, list(feedback), raw(told));
        return decision(told);
    }
    AiRuntimeDecision out;
    trace->push({AiTraceKind::Definition, d.id, uint32_t(d.kind), 0, facts, 0});
    if (ways.fine) {
        const SmallMemory memory;
        Trace events(*trace);
        events.take(nemi_fdg_plan_decide_told(NEMI_DEFINITION(d, ways), facts, goal.yes, goal.no, list(feedback), raw(events.want), raw(events.told)), 4);
        out = decision(events.told);
    }
    trace->push({AiTraceKind::Decision, d.id, out.action, uint32_t(out.status), facts, out.cost});
    return out;
}
AiVisitPlan scheduleAiVisits(std::span<const uint64_t> sortedIds, AiVisitCursor& cursor, uint32_t tickCredits, uint32_t creditsPerVisit, uint32_t desiredPeriod) {
    int32_t at[2];
    if (!nemi_fdg_plan_turns(list(sortedIds), cursor.last, cursor.initialized, tickCredits, creditsPerVisit, desiredPeriod, raw(at))) return {};
    AiVisitPlan out{true, uint32_t(at[1]) * creditsPerVisit, {}};
    if (!at[1]) return out;
    const size_t first = std::min(size_t(at[1]), sortedIds.size() - size_t(at[0]));
    out.ids.reserve(size_t(at[1]));
    out.ids.assign(sortedIds.begin() + at[0], sortedIds.begin() + at[0] + ptrdiff_t(first));
    out.ids.insert(out.ids.end(), sortedIds.begin(), sortedIds.begin() + ptrdiff_t(size_t(at[1]) - first));
    cursor = {out.ids.back(), true};
    return out;
}

// ---- Several good plans ----

namespace {
struct Past {
    uint64_t rows[6 * aiCreativeHistoryLimit];
    uint32_t ids[aiCreativeHistoryLimit * aiCreativeStepLimit];
    size_t numbers = 0, parts = 0;
    bool fine;
    explicit Past(const AiCreativeHistory& h) : fine(h.rows.size() <= aiCreativeHistoryLimit) {
        if (!fine) return;
        for (const AiCreativeUsage& r : h.rows) {
            if (r.actions.size() > aiCreativeStepLimit) fine = false;
            if (!fine) return;
            for (const uint64_t v : {r.context, r.model, r.lastReceipt, uint64_t(r.visits), uint64_t(parts), uint64_t(r.actions.size())}) rows[numbers++] = v;
            for (const uint32_t id : r.actions) ids[parts++] = id;
        }
    }
};
#define NEMI_PAST(h, p) (h).revision, (h).lastReceipt, list(std::span<const uint64_t>((p).rows, (p).numbers)), list(std::span<const uint32_t>((p).ids, (p).parts))
} // namespace

bool validAiCreativeSequence(std::span<const uint32_t> actions) { return nemi_fdg_plan_sound_steps(list(actions)); }
bool validAiCreativeHistory(const AiCreativeHistory& h) {
    const Past past(h);
    return past.fine && nemi_fdg_plan_sound_past(NEMI_PAST(h, past));
}
bool recordAiCreativeUse(AiCreativeHistory& h, uint64_t revision, uint64_t receipt, uint64_t context, uint64_t model, std::span<const uint32_t> actions) {
    const Past past(h);
    if (!past.fine) return false;
    const int32_t at = nemi_fdg_plan_used(NEMI_PAST(h, past), revision, receipt, context, model, list(actions));
    if (at < 0) return false;
    AiCreativeUsage row{context, model, receipt, 1, {actions.begin(), actions.end()}};
    if (size_t(at) < h.rows.size()) {
        const uint32_t visits = h.rows[size_t(at)].visits;
        row.visits = visits == UINT32_MAX ? visits : visits + 1;
        h.rows.erase(h.rows.begin() + at);
    } else if (h.rows.size() == aiCreativeHistoryLimit) h.rows.erase(h.rows.begin());
    h.rows.push_back(std::move(row));
    h.lastReceipt = receipt;
    ++h.revision;
    return true;
}
#define NEMI_LIMITS(c) const int64_t limits[7]{(c).stateBudget, (c).workPerSearch, (c).variants, (c).costWeight, (c).noveltyWeight, (c).predictionWeight, (c).predictionScale}
bool validAiCreativityConfig(const AiCreativityConfig& c) {
    NEMI_LIMITS(c);
    return nemi_fdg_plan_sound_limits(raw(limits));
}
bool aiCreativePlanBefore(const AiCreativePlan& a, const AiCreativePlan& b) { return nemi_fdg_plan_before(a.score, b.score, a.cost, b.cost, list(a.actions), list(b.actions)); }
bool validateAiCreativePlan(AiFacts facts, AiCondition goal, std::span<const AiAction> actions, const AiCreativePlan& plan) {
    return nemi_fdg_plan_leads(facts, goal.yes, goal.no, list(actions), list(plan.actions), plan.cost);
}
AiCreativityResult exploreAiCreativePlans(AiFacts facts, AiCondition goal, std::span<const AiAction> actions, std::span<const AiFeedback> feedback, const AiCreativeHistory& history, uint64_t context,
                                          uint64_t model, const AiCreativityConfig& config, std::span<const AiForecastRank> prediction, uint32_t budget) {
    const Past past(history);
    if (!past.fine) return {};
    const SmallMemory memory;
    NEMI_LIMITS(config);
    int64_t told[3];
    const auto rows = nemi_fdg_plan_explore(facts, goal.yes, goal.no, list(actions), list(feedback), NEMI_PAST(history, past), context, model, raw(limits), list(prediction), list(prediction), budget, raw(told));
    AiCreativityResult out{AiCreativityStatus(told[0]), uint32_t(told[1]), told[2] != 0, {}};
    for (const int64_t* r = rows.ptr; r < rows.ptr + rows.len; r += 4 + r[3]) out.plans.push_back({{r + 4, r + 4 + r[3]}, uint64_t(r[1]), uint32_t(r[2]), r[0]});
    return out;
}

} // namespace nemi::lib
