#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <queue>
#include <span>
#include <utility>
#include <vector>

namespace aiverse::lib {

// Pure policy. The ECS owner supplies facts, stores selected intents and executes
// them via its validated command path. No action side effects during search.
using AiFacts = std::uint64_t;

// Optional, caller-owned diagnostic output. No allocation, callbacks or
// simulation state. A full buffer truncates observation, never planner work.
enum class AiTraceKind : std::uint8_t {
    Definition, Decision, GoapState, GoapActionRejected, GoapActionQueued,
    HtnTask, HtnPrimitiveRejected, HtnPrimitiveChosen, HtnMethodRejected,
    HtnMethodChosen, HtnMethodReturned, TreeEnter, TreeExit
};
struct AiTraceEvent {
    AiTraceKind kind{};
    std::uint32_t id{}, related{}, status{};
    AiFacts facts{};
    std::uint64_t cost{};
};
// Match independently of retained event capacity: a late breakpoint is not lost.
struct AiTraceMatch {AiTraceKind kind{};std::uint32_t id{};bool hit{};AiTraceEvent event{};};
class AiTraceBuffer {
public:
    explicit AiTraceBuffer(std::span<AiTraceEvent> storage,AiTraceMatch* match=nullptr) noexcept:
        storage_(storage.first(std::min<std::size_t>(storage.size(),4096))),match_(match) {}
    void reset() noexcept {size_=0;truncated_=false;if(match_){match_->hit=false;match_->event={};}}
    void push(AiTraceEvent event) noexcept {
        if(match_&&!match_->hit&&event.kind==match_->kind&&event.id==match_->id){
            match_->hit=true;match_->event=event;
        }
        if(size_<storage_.size()) storage_[size_++]=event;
        else truncated_=true;
    }
    std::span<const AiTraceEvent> events() const noexcept {return storage_.first(size_);}
    bool truncated() const noexcept {return truncated_;}
private:
    std::span<AiTraceEvent> storage_;
    AiTraceMatch* match_{};
    std::size_t size_{};
    bool truncated_{};
};
inline void recordAiTrace(AiTraceBuffer* trace,AiTraceEvent event) noexcept {
    if(trace) trace->push(event);
}
struct AiCondition {
    AiFacts yes{}, no{};
    constexpr bool valid() const { return (yes & no) == 0; }
    constexpr bool matches(AiFacts facts) const {
        return (facts & yes) == yes && (facts & no) == 0;
    }
};
struct AiAction {
    std::uint32_t id{}, cost{};
    AiCondition requiresFacts{};
    AiFacts set{}, clear{};
};
enum class AiPlanStatus : std::uint8_t { Found, Unreachable, BudgetExceeded, Invalid };
struct AiPlan {
    AiPlanStatus status{AiPlanStatus::Invalid};
    std::uint64_t cost{};
    std::vector<std::uint32_t> actions;
};

// Uniform-cost search with positive costs, stable action-ID expansion,
// first-discovered equal-cost paths and a hard unique-state/work bound.
inline AiPlan planActions(AiFacts initial, AiCondition goal,
                          std::span<const AiAction> actions,
                          std::size_t stateBudget, std::size_t workBudget,
                          AiTraceBuffer* trace=nullptr) {
    if (!goal.valid() || stateBudget == 0 || stateBudget > 65536 ||
        workBudget == 0 || workBudget > 16777216 || actions.size() > 1024)
        return {};
    std::vector<AiAction> sorted(actions.begin(), actions.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) {
        return a.id < b.id;
    });
    for (std::size_t i = 0; i < sorted.size(); ++i) {
        const auto& a = sorted[i];
        if (!a.id || !a.cost || !a.requiresFacts.valid() || (a.set & a.clear) ||
            (i && sorted[i-1].id == a.id)) return {};
    }
    struct Record { std::uint64_t cost; AiFacts parent; std::uint32_t action; };
    struct Entry { std::uint64_t cost; AiFacts facts; };
    const auto later = [](const Entry& a, const Entry& b) {
        return std::pair{a.cost, a.facts} > std::pair{b.cost, b.facts};
    };
    std::priority_queue<Entry, std::vector<Entry>, decltype(later)> open(later);
    std::map<AiFacts, Record> records;
    records.emplace(initial, Record{0, initial, 0});
    open.push({0, initial});
    std::size_t work = 0;
    while (!open.empty()) {
        const auto entry = open.top();
        open.pop();
        if (records.at(entry.facts).cost != entry.cost) continue;
        recordAiTrace(trace,{AiTraceKind::GoapState,0,0,0,entry.facts,entry.cost});
        if (goal.matches(entry.facts)) {
            AiPlan result{AiPlanStatus::Found, entry.cost, {}};
            auto at = entry.facts;
            while (at != initial) {
                const auto& r = records.at(at);
                result.actions.push_back(r.action);
                at = r.parent;
            }
            std::reverse(result.actions.begin(), result.actions.end());
            return result;
        }
        for (const auto& a : sorted) {
            if (work == workBudget) return {AiPlanStatus::BudgetExceeded, 0, {}};
            ++work;
            if (!a.requiresFacts.matches(entry.facts)) {
                recordAiTrace(trace,{AiTraceKind::GoapActionRejected,a.id,0,0,entry.facts,entry.cost});
                continue;
            }
            const auto next = (entry.facts | a.set) & ~a.clear;
            if (next == entry.facts) continue;
            const auto cost = entry.cost + a.cost;
            auto it = records.find(next);
            if (it != records.end() && it->second.cost <= cost) continue;
            if (it == records.end() && records.size() == stateBudget)
                return {AiPlanStatus::BudgetExceeded, 0, {}};
            records.insert_or_assign(next, Record{cost, entry.facts, a.id});
            open.push({cost, next});
            recordAiTrace(trace,{AiTraceKind::GoapActionQueued,a.id,0,0,next,cost});
        }
    }
    return {AiPlanStatus::Unreachable, 0, {}};
}

enum class AiNodeKind : std::uint8_t { Sequence, Selector, Condition, Intent };
enum class AiTreeStatus : std::uint8_t { Success, Failure, Running, Invalid, BudgetExceeded };
// Nodes are immutable, indexed from zero. Children are a contiguous range in
// the edge table. Intent nodes only propose an ID; the owner executes it once.
struct AiNode {
    AiNodeKind kind{};
    std::uint32_t first{}, count{}, intent{};
    AiCondition condition{};
};
struct AiTreeResult {
    AiTreeStatus status{AiTreeStatus::Invalid};
    std::uint32_t intent{};
};
inline bool validateAiTree(std::span<const AiNode> nodes,
                           std::span<const std::uint32_t> edges) {
    if (nodes.empty() || nodes.size() > 1024 || edges.size() != nodes.size()-1)
        return false;
    std::vector<bool> visited(nodes.size()), used(edges.size());
    const auto visit = [&](auto&& self, std::size_t id, unsigned depth) -> bool {
        if (id >= nodes.size() || visited[id] || depth > 64) return false;
        visited[id] = true;
        const auto& n = nodes[id];
        switch (n.kind) {
        case AiNodeKind::Condition:
            return n.count == 0 && n.intent == 0 && n.condition.valid();
        case AiNodeKind::Intent:
            return n.count == 0 && n.intent != 0;
        case AiNodeKind::Sequence:
        case AiNodeKind::Selector:
            if (!n.count || n.intent || n.first > edges.size() ||
                n.count > edges.size()-n.first) return false;
            for (std::size_t i = n.first; i < std::size_t(n.first)+n.count; ++i) {
                if (used[i]) return false;
                used[i] = true;
                if (!self(self, edges[i], depth+1)) return false;
            }
            return true;
        }
        return false;
    };
    return visit(visit, 0, 1) &&
        std::all_of(visited.begin(), visited.end(), [](bool v) { return v; }) &&
        std::all_of(used.begin(), used.end(), [](bool v) { return v; });
}

// Reactive traversal. Completed/failed intent states are read from the owner;
// an unresolved intent returns Running and its ID, with no writes to the world.
template<class ReadIntent>
AiTreeResult evaluateAiTree(std::span<const AiNode> nodes,
                            std::span<const std::uint32_t> edges,
                            AiFacts facts, std::size_t budget, ReadIntent readIntent,
                            AiTraceBuffer* trace=nullptr) {
    if (!validateAiTree(nodes, edges)) return {};
    const auto visit = [&](auto&& self, std::uint32_t id) -> AiTreeResult {
        recordAiTrace(trace,{AiTraceKind::TreeEnter,id,0,0,facts,0});
        const auto finish=[&](AiTreeResult result) {
            recordAiTrace(trace,{AiTraceKind::TreeExit,id,result.intent,
                static_cast<std::uint32_t>(result.status),facts,0});
            return result;
        };
        if (budget == 0) return finish({AiTreeStatus::BudgetExceeded, 0});
        --budget;
        const auto& n = nodes[id];
        if (n.kind == AiNodeKind::Condition)
            return finish({n.condition.matches(facts) ? AiTreeStatus::Success : AiTreeStatus::Failure, 0});
        if (n.kind == AiNodeKind::Intent) {
            const auto status = readIntent(n.intent);
            if (status == AiTreeStatus::Running) return finish({status, n.intent});
            if (status == AiTreeStatus::Success || status == AiTreeStatus::Failure)
                return finish({status, 0});
            return finish({});
        }
        const auto pass = n.kind == AiNodeKind::Sequence ? AiTreeStatus::Success : AiTreeStatus::Failure;
        for (std::size_t i = n.first; i < std::size_t(n.first)+n.count; ++i) {
            const auto r = self(self, edges[i]);
            if (r.status != pass) return finish(r);
        }
        return finish({pass, 0});
    };
    return visit(visit, 0);
}

} // namespace aiverse::lib
