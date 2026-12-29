// What characters do next (engine/fledge/Plans.h, DecisionLod.h): random actions, tasks, trees and choices of plans, wrong ones among them, with what a debugger
// sees of them. The digests come from the C++ that they took the place of.
#include "nemilib/BehaviorCreativity.h"
#include "nemilib/BehaviorSimulationLod.h"
#include "engine/core/Random.h"
#include <cstdio>
#ifndef TIMES
#define TIMED(k, ...) (__VA_ARGS__)
#else
#include <chrono>
#include <map>
#include <string>
struct T { double ns = 0; long n = 0; };
std::map<std::string, T> times;
#define TIMED(k, ...) [&] { auto t = std::chrono::steady_clock::now(); auto r = (__VA_ARGS__); times[k].ns += std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count(); times[k].n++; return r; }()
#ifndef OLD
extern "C" void nemi_fdg_on_error(void (*)(void*, const char*), void*);
#endif
#endif

using namespace nemi;
using namespace nemi::lib;

namespace {
uint64_t sum = 0;
struct H {
    uint64_t v = 1469598103934665603ull;
    template <class T> requires std::is_arithmetic_v<T> || std::is_enum_v<T> void a(T x) { v = (v ^ uint64_t(int64_t(x))) * 1099511628211ull; v ^= v >> 29; }
    template <class T> void a(const std::vector<T>& x) { a(x.size()); for (auto& e : x) a(e); }
    template <class... T> void all(const T&... x) { (a(x), ...); }
    void a(const AiPlan& p) { all(p.status, p.cost, p.actions); }
    void a(const AiTreeResult& r) { all(r.status, r.intent); }
    void a(const AiRuntimeDecision& d) { all(d.status, d.action, d.cost, d.waiting); }
    void a(const AiTraceEvent& e) { all(e.kind, e.id, e.related, e.status, e.facts, e.cost); }
    void a(const AiCreativePlan& p) { all(p.actions, p.cost, p.visits, p.score); }
    void a(const AiCreativityResult& r) { all(r.status, r.reservedWork, r.limited, r.plans); }
    void a(const AiCreativeUsage& u) { all(u.context, u.model, u.lastReceipt, u.visits, u.actions); }
    void a(const AiCreativeHistory& h) { all(h.revision, h.lastReceipt, h.rows); }
    void a(const AiDecisionLod& s) { all(s.tier, s.period, s.sampleTick, s.lastGrantTick, s.sampled, s.granted, s.promoted); }
};
struct Dice {
    Random r;
    int wrong = 0;
    int operator()(int a, int b) { return a + int(r.below(uint32_t(b - a + 1))); }
    bool chance(int n) { return (*this)(0, n) == 0; }
    bool bad(int n) { return wrong && chance(wrong * n); }
    AiFacts some(int bits, int of) { AiFacts f = 0; for (int i = 0; i < of; ++i) f |= AiFacts(1) << (*this)(0, bits - 1); return f; }
};
AiCondition condition(Dice& d, int bits, int yes, int no) {
    AiCondition c;
    c.yes = d.some(bits, d(0, yes));
    c.no = d.some(bits, d(0, no)) & ~c.yes;
    if (d.bad(8)) c.no |= c.yes;
    return c;
}
std::vector<AiAction> actionsOf(Dice& d, int many, int bits) {
    std::vector<AiAction> out;
    uint32_t id = 0;
    for (int i = 0; i < many; ++i) {
        AiAction a;
        id += uint32_t(d(1, 3));
        a.id = d.bad(20) ? 0 : id;
        a.cost = d.bad(20) ? 0 : uint32_t(d.chance(60) ? 4000000000u : uint32_t(d(1, 20)));
        a.requiresFacts = condition(d, bits, 2, 1);
        a.set = d.some(bits, d(0, 2));
        a.clear = d.some(bits, d(0, 1)) & ~a.set;
        if (d.bad(20)) a.clear |= a.set;
        out.push_back(a);
    }
    if (d.chance(2)) for (size_t i = out.size(); i > 1; --i) std::swap(out[i - 1], out[size_t(d(0, int(i) - 1))]);
    return out;
}
std::vector<AiMethod> methodsOf(Dice& d, const std::vector<AiAction>& actions, int tasks, int bits) {
    std::vector<AiMethod> out;
    uint32_t id = 0;
    for (int t = 0; t < tasks; ++t)
        for (int k = d(1, 3); k > 0; --k) {
            AiMethod m;
            m.id = id += uint32_t(d.bad(20) ? 0 : d(1, 2));
            m.task = uint32_t(9000 + t);
            m.requiresFacts = condition(d, bits, 1, 1);
            for (int p = d(0, 4); p > 0; --p) {
                const bool deeper = t + 1 < tasks && d.chance(2);
                m.subtasks.push_back(deeper ? uint32_t(9000 + d(d.chance(12) ? 0 : t + 1, tasks - 1)) : actions.empty() ? 1 : actions[size_t(d(0, int(actions.size()) - 1))].id);
            }
            if (d.bad(20)) m.subtasks.push_back(77777);
            out.push_back(m);
        }
    if (d.chance(2)) for (size_t i = out.size(); i > 1; --i) std::swap(out[i - 1], out[size_t(d(0, int(i) - 1))]);
    return out;
}
void treeOf(Dice& d, int many, int bits, const std::vector<AiAction>& actions, std::vector<AiNode>& nodes, std::vector<uint32_t>& edges) {
    // Each node gets its children behind all nodes that are there.
    nodes.assign(1, {});
    for (size_t i = 0; i < nodes.size(); ++i) {
        const int room = many - int(nodes.size());
        AiNode n;
        if (room > 0 && (i == 0 || d(0, 2))) {
            n.kind = d(0, 1) ? AiNodeKind::Sequence : AiNodeKind::Selector;
            n.first = uint32_t(edges.size());
            n.count = uint32_t(d(1, std::min(room, 4)));
            for (uint32_t k = 0; k < n.count; ++k) { edges.push_back(uint32_t(nodes.size())); nodes.push_back({}); }
        } else if (d(0, 1) || actions.empty()) {
            n.kind = AiNodeKind::Condition;
            n.condition = condition(d, bits, 1, 1);
        } else {
            n.kind = AiNodeKind::Intent;
            n.intent = actions[size_t(d(0, int(actions.size()) - 1))].id;
        }
        if (d.bad(20)) n.intent ^= 1;
        if (d.bad(30)) n.count += 1;
        if (d.bad(30)) n.kind = AiNodeKind(d(0, 4));
        nodes[i] = n;
    }
    if (!edges.empty() && d.bad(3)) edges[0] = uint32_t(d(0, many));
    if (d.bad(9)) edges.push_back(0);
}
// The events of a run, with a place that is often too small and something to wait for.
struct Watch {
    std::vector<AiTraceEvent> room;
    AiTraceMatch match;
    AiTraceBuffer buffer;
    Watch(Dice& d) : room(size_t(d.chance(3) ? d(0, 12) : 4096)), match{AiTraceKind(d(0, 12)), uint32_t(d(0, 12)), false, {}}, buffer(room, d(0, 1) ? &match : nullptr) {}
    void tell(H& h) const {
        h.a(buffer.truncated());
        h.a(buffer.events().size());
        for (const auto& e : buffer.events()) h.a(e);
        h.all(match.hit, match.event);
    }
};
void goals(int c) {
    Dice d{Random(c, 1), c % 4 ? 0 : 2};
    H h;
    const int bits = c % 5 ? d(4, 9) : 12;
    const auto actions = actionsOf(d, c % 7 ? d(0, 12) : d(20, 60), bits);
    for (int i = 0; i < 12; ++i) {
        const AiFacts now = d.some(bits, 3);
        const auto goal = condition(d, bits, 3, 1);
        const size_t states = size_t(d.chance(9) ? d(0, 20) : 4096), work = size_t(d.chance(9) ? d(0, 200) : 65536);
        h.a(TIMED(bits == 12 ? "goal large" : "goal", planActions(now, goal, actions, states, work)));
        Watch w(d);
        h.a(TIMED("goal watched", planActions(now, goal, actions, states, work, &w.buffer)));
        w.tell(h);
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void tasks(int c) {
    Dice d{Random(c, 2), c % 4 ? 0 : 2};
    H h;
    const int bits = d(3, 9), many = d(1, 6);
    const auto actions = actionsOf(d, d(1, 20), bits);
    const auto methods = methodsOf(d, actions, many, bits);
    for (int i = 0; i < 20; ++i) {
        const AiFacts now = d.some(bits, 3);
        const uint32_t root = d.chance(9) ? actions[0].id : uint32_t(9000 + d(0, d.chance(20) ? many : 0));
        const size_t work = size_t(d.chance(9) ? d(0, 30) : d.chance(30) ? 65537 : 4096);
        h.a(TIMED("tasks", planHierarchical(now, root, actions, methods, work)));
        Watch w(d);
        h.a(planHierarchical(now, root, actions, methods, work, &w.buffer));
        w.tell(h);
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void trees(int c) {
    Dice d{Random(c, 3), c % 4 ? 0 : 2};
    H h;
    const int bits = d(3, 9);
    const auto actions = actionsOf(d, d(1, 12), bits);
    std::vector<AiNode> nodes;
    std::vector<uint32_t> edges;
    treeOf(d, c % 5 ? d(1, 20) : d(60, 300), bits, actions, nodes, edges);
    h.a(TIMED("tree check", validateAiTree(nodes, edges)));
    for (int i = 0; i < 20; ++i) {
        const AiFacts now = d.some(bits, 3);
        const int salt = d(0, 50), odd = d.chance(5);
        const auto stands = [&](uint32_t id) { const int v = int(id * 7 + uint32_t(salt)) % 11; return odd && v == 0 ? AiTreeStatus::Invalid : AiTreeStatus(v % 3); };
        const size_t work = size_t(d.chance(9) ? d(0, 12) : 4096);
        h.a(TIMED(c % 5 ? "tree" : "tree large", evaluateAiTree(nodes, edges, now, work, stands)));
        Watch w(d);
        h.a(evaluateAiTree(nodes, edges, now, work, stands, &w.buffer));
        w.tell(h);
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
std::vector<AiFeedback> feedbackOf(Dice& d, const std::vector<AiAction>& actions, int rare) {
    std::vector<AiFeedback> out;
    for (uint32_t id = 1; id < 60; ++id)
        for (const auto& a : actions)
            if (a.id == id && d.chance(rare)) out.push_back({id, AiActionFeedback(d.bad(20) ? 4 : d(0, 3))});
    if (out.size() > 1 && d.bad(5)) std::swap(out[0], out[1]);
    return out;
}
void decisions(int c) {
    Dice d{Random(c, 4), c % 4 ? 0 : 6};
    H h;
    const int bits = d(3, 9);
    AiPlanningDefinition x;
    x.id = uint32_t(d.bad(9) ? 0 : 5);
    x.kind = AiPlannerKind(c % 3);
    x.actions = actionsOf(d, d(1, 12), bits);
    if (d.chance(9)) x.workBudget = size_t(d(0, 40));
    if (d.chance(9)) x.stateBudget = size_t(d(0, 40));
    if (x.kind == AiPlannerKind::Htn || d.bad(9)) { x.root = 9000; x.methods = methodsOf(d, x.actions, d(1, 5), bits); }
    if (x.kind == AiPlannerKind::Tree || d.bad(9)) treeOf(d, d(1, 20), bits, x.actions, x.nodes, x.edges);
    static const char* const names[] = {"decide goal", "decide tasks", "decide tree"};
    static const char* const checks[] = {"check goal", "check tasks", "check tree"};
    (void)names;
    (void)checks;
    for (int i = 0; i < 20; ++i) {
        const AiFacts now = d.some(bits, 3);
        const auto goal = condition(d, bits, 2, 1);
        const auto feedback = feedbackOf(d, x.actions, 3);
        h.a(validAiFeedback(feedback));
        for (uint32_t id = 0; id < 12; ++id) h.a(TIMED("feedback", aiFeedback(feedback, id)));
        h.a(TIMED(checks[c % 3], validAiDefinition(x)));
        h.a(TIMED(names[c % 3], evaluateAiDefinition(x, now, goal, feedback)));
        Watch w(d);
        h.a(evaluateAiDefinition(x, now, goal, feedback, &w.buffer));
        w.tell(h);
    }
    // Whose turn it is.
    AiVisitCursor cursor;
    std::vector<uint64_t> ids;
    uint64_t id = 0;
    for (int i = d(0, c % 5 ? 30 : 3000); i > 0; --i) ids.push_back(id += uint64_t(d(d.bad(300) ? 0 : 1, 4)) << (i % 9 ? 0 : 20));
    for (int i = 0; i < 20; ++i) {
        const uint32_t credits = uint32_t(d.chance(20) ? 0 : d(1, 4000)), each = uint32_t(d.chance(20) ? 0 : d(1, 400)), period = uint32_t(d.chance(20) ? 0 : d(1, 9));
        const auto plan = TIMED(c % 5 ? "turns" : "turns many", scheduleAiVisits(ids, cursor, credits, each, period));
        h.all(plan.valid, plan.reservedCredits, plan.ids, cursor.last, cursor.initialized);
        if (!ids.empty() && d(0, 1)) ids.erase(ids.begin() + d(0, int(ids.size()) - 1));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void choices(int c) {
    Dice d{Random(c, 5), c % 4 ? 0 : 6};
    H h;
    const int bits = d(3, 8);
    auto actions = actionsOf(d, d(1, c % 6 ? 14 : 64), bits);
    if (d(0, 9)) std::sort(actions.begin(), actions.end(), [](auto& a, auto& b) { return a.id < b.id; });
    AiCreativeHistory past;
    for (int i = 0; i < 20; ++i) {
        AiCreativityConfig k;
        k.stateBudget = uint32_t(d.chance(20) ? d(0, 20) : 256);
        k.workPerSearch = uint32_t(d.chance(20) ? d(0, 60) : 1024);
        k.variants = uint16_t(d(d.bad(5) ? 0 : 1, 8));
        k.costWeight = uint16_t(d(0, 1000));
        k.noveltyWeight = uint16_t(d(0, 1000));
        k.predictionWeight = uint16_t(d(0, 1) ? d(0, d.bad(5) ? 1001 : 1000) : 0);
        k.predictionScale = uint32_t(d(1, 3000));
        h.a(validAiCreativityConfig(k));
        std::vector<AiForecastRank> forecast;
        for (const auto& a : actions) if (forecast.size() < 32 && d(0, 5)) { AiForecastRank r; r.action = a.id; r.riskAdjustedMilli = int64_t(d(-4000, 4000)) * 1000; forecast.push_back(r); }
        if (!forecast.empty() && d.bad(5)) forecast[0].action = forecast.back().action;
        const AiFacts now = d.some(bits, 2);
        const auto goal = condition(d, bits, 3, 1);
        const auto feedback = feedbackOf(d, actions, 12);
        const uint64_t context = uint64_t(d(d.bad(9) ? 0 : 1, 2));
        const uint32_t budget = uint32_t(d.chance(20) ? 900 : 131072);
        const auto r = TIMED("explore", exploreAiCreativePlans(now, goal, actions, feedback, past, context, 3, k, forecast, budget));
        h.a(r);
        for (const auto& p : r.plans) {
            h.a(TIMED("leads", validateAiCreativePlan(now, goal, actions, p)));
            auto q = p;
            if (d(0, 1)) q.cost += 1;
            else q.actions[size_t(d(0, int(q.actions.size()) - 1))] = uint32_t(d(0, 20));
            h.a(validateAiCreativePlan(now, goal, actions, q));
            h.all(aiCreativePlanBefore(p, q), aiCreativePlanBefore(q, p));
            if (d(0, 1)) {
                const uint64_t revision = past.revision + uint64_t(d.chance(9)), receipt = past.lastReceipt + uint64_t(d(0, 9) != 0);
                h.a(TIMED("used", recordAiCreativeUse(past, revision, receipt, context, 3, p.actions)));
            }
        }
        h.all(past, TIMED("check past", validAiCreativeHistory(past)));
        auto x = past;
        if (x.rows.size() > 1) { if (d(0, 1)) std::swap(x.rows[0], x.rows[1]); else x.rows[1].actions = x.rows[0].actions; h.a(validAiCreativeHistory(x)); }
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
void distances(int c) {
    Dice d{Random(c, 6), c % 3 ? 0 : 1};
    H h;
    AiDecisionLod s;
    world::SimulationLodConfig k;
    k.enabled = d(0, 9) != 0;
    k.warmTicks = uint32_t(d(1, 5));
    k.coldTicks = uint32_t(d(5, 20));
    uint32_t now = 0;
    for (int i = 0; i < 60; ++i) {
        now += uint32_t(d(0, 3));
        const auto far = d.chance(9) ? std::optional<uint64_t>() : std::optional<uint64_t>(uint64_t(d(0, 40)));
        const uint64_t id = uint64_t(d(0, 9));
        const bool critical = d.chance(9);
        h.all(TIMED("look", sampleAiDecisionLod(s, k, far, id, now, critical)), s);
        const uint32_t at = now + uint32_t(d.chance(9));
        const bool due = TIMED("due", aiDecisionDue(s, at));
        h.a(due);
        if (due && d(0, 2)) h.all(noteAiDecisionGrant(s, at), s);
        auto x = s;
        if (d.bad(3)) { x.period = uint32_t(d(0, 130)); x.sampled = d(0, 1); }
        h.a(validAiDecisionLod(x));
    }
    sum = (sum ^ h.v) * 1099511628211ull;
}
struct Part { const char* name; void (*run)(int); int cases; uint64_t expected; };
const Part parts[] = {
    {"goals", goals, 150, 0x0ull}, {"tasks", tasks, 200, 0x0ull}, {"trees", trees, 200, 0x0ull}, {"decisions", decisions, 300, 0x0ull}, {"choices", choices, 150, 0x0ull}, {"distances", distances, 100, 0x0ull},
};
} // namespace

int main() {
    int failures = 0;
#ifdef TIMES
#ifndef OLD
    nemi_fdg_on_error([](void*, const char* t) { fprintf(stderr, "FLEDGE %s\n", t); }, nullptr);
#endif
    for (const Part& part : parts)
        for (int i = 0; i < part.cases; ++i) { sum = 14695981039346656037ull; part.run(i); printf("%s%d %llx\n", part.name, i, (unsigned long long)sum); }
    for (auto& [k, t] : times) fprintf(stderr, "%s\t%ld\t%.1f\n", k.c_str(), t.n, t.ns / double(t.n));
    return 0;
#endif
    for (const Part& part : parts) {
        sum = 14695981039346656037ull;
        for (int i = 0; i < part.cases; ++i) part.run(i);
        if (sum == part.expected) continue;
        std::printf("%s: 0x%llxull\n", part.name, static_cast<unsigned long long>(sum));
        ++failures;
    }
    if (!failures) std::puts("plans: ok");
    return failures;
}
