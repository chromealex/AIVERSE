#pragma once
// What a character does next: the cheapest actions to a goal, tasks that split into smaller ones, behaviour trees, several plans to choose from, and whose turn it is to
// think. The rules are in plans.fdg; the search is Fledge's package `planning`.
#include "Facts.h"
#include "Minds.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::lib {

// ---- What a debugger sees ----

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
    // For planners that keep events themselves.
    std::size_t room() const noexcept {return storage_.size()-size_;}
    const AiTraceMatch* waits() const noexcept {return match_&&!match_->hit?match_:nullptr;}
    void more() noexcept {truncated_=true;}
private:
    std::span<AiTraceEvent> storage_;
    AiTraceMatch* match_{};
    std::size_t size_{};
    bool truncated_{};
};
inline void recordAiTrace(AiTraceBuffer* trace,AiTraceEvent event) noexcept {
    if(trace) trace->push(event);
}
enum class AiPlanStatus : std::uint8_t { Found, Unreachable, BudgetExceeded, Invalid };
struct AiPlan {
    AiPlanStatus status{AiPlanStatus::Invalid};
    std::uint64_t cost{};
    std::vector<std::uint32_t> actions;
};

// Uniform-cost search with positive costs, stable action-ID expansion,
// first-discovered equal-cost paths and a hard unique-state/work bound.
AiPlan planActions(AiFacts initial, AiCondition goal, std::span<const AiAction> actions, std::size_t stateBudget, std::size_t workBudget, AiTraceBuffer* trace = nullptr);

// Primitive task IDs are action IDs. Compound tasks have one or more methods;
// method IDs define the stable preference order, not an optimal-cost claim.
struct AiMethod {
    std::uint32_t id{}, task{};
    AiCondition requiresFacts{};
    std::vector<std::uint32_t> subtasks;
};
AiPlan planHierarchical(AiFacts initial, std::uint32_t root, std::span<const AiAction> actions, std::span<const AiMethod> methods, std::size_t workBudget, AiTraceBuffer* trace = nullptr);

// ---- Behaviour trees ----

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
bool validateAiTree(std::span<const AiNode> nodes, std::span<const std::uint32_t> edges);
AiTreeResult evaluateAiTree(std::span<const AiNode> nodes, std::span<const std::uint32_t> edges, AiFacts facts, std::size_t budget, fledge::Asked readIntent, AiTraceBuffer* trace = nullptr);
// Reactive traversal. Completed/failed intent states are read from the owner;
// an unresolved intent returns Running and its ID, with no writes to the world.
template <class ReadIntent>
AiTreeResult evaluateAiTree(std::span<const AiNode> nodes, std::span<const std::uint32_t> edges, AiFacts facts, std::size_t budget, ReadIntent readIntent, AiTraceBuffer* trace = nullptr) {
    auto ask = [&](std::int64_t id) { return static_cast<int>(readIntent(std::uint32_t(id))); };
    return evaluateAiTree(nodes, edges, facts, budget, fledge::asked(ask), trace);
}

// ---- A character decides ----

enum class AiPlannerKind : std::uint8_t { Goap, Htn, Tree };
enum class AiActionFeedback : std::uint8_t { Ready, Active, Success, Failure };
struct AiFeedback {std::uint32_t action{};AiActionFeedback status{};};
struct AiPlanningDefinition {
    std::uint32_t id{};
    std::vector<AiAction> actions;
    std::size_t stateBudget{256},workBudget{4096};
    AiPlannerKind kind{AiPlannerKind::Goap};
    std::uint32_t root{};
    std::vector<AiMethod> methods{};
    std::vector<AiNode> nodes{};
    std::vector<std::uint32_t> edges{};
};
struct AiRuntimeDecision {
    AiPlanStatus status{AiPlanStatus::Invalid};
    std::uint32_t action{};
    std::uint64_t cost{};
    bool waiting{};
};
bool validAiFeedback(std::span<const AiFeedback> feedback);
AiActionFeedback aiFeedback(std::span<const AiFeedback> feedback, std::uint32_t action);
bool validAiDefinition(const AiPlanningDefinition& d);
// One pure decision, shared by every host. HTN is reactive decomposition from
// fresh facts, not a long-lived task cursor. Active actions never issue a
// second proposal. The command owner supplies completion/failure feedback.
AiRuntimeDecision evaluateAiDefinition(const AiPlanningDefinition& d, AiFacts facts, AiCondition goal, std::span<const AiFeedback> feedback, AiTraceBuffer* trace = nullptr);

struct AiVisitCursor {std::uint64_t last{};bool initialized{};};
struct AiVisitPlan {bool valid{};std::uint32_t reservedCredits{};std::vector<std::uint64_t> ids;};
// Uniform credit reservation is deliberately conservative; the budget covers
// declared planner work, not world scans, sorting, validation or wall time.
// The stable last-visited ID survives removals and insertions without an
// array-index cursor skipping the next surviving agent.
AiVisitPlan scheduleAiVisits(std::span<const std::uint64_t> sortedIds, AiVisitCursor& cursor, std::uint32_t tickCredits, std::uint32_t creditsPerVisit, std::uint32_t desiredPeriod = 1);

struct AiIntentToken {
    std::uint32_t tick{},definition{},action{};
    std::uint64_t revision{};
};
using AiDispatchStatus=AiChannelAdmission;
// One attempt per actor per monotonic observation revision and tick. A denied
// command consumes the attempt too. Host refreshes the revision to retry.
// Authorization/commit is atomic at the existing command owner; no effects
// are performed by this gate itself.
template<class Commit>
AiDispatchStatus dispatchAiToken(AiDispatchStamp& stamp,const AiIntentToken& token,
    std::uint32_t tick,std::uint32_t definition,std::uint64_t revision,Commit commit) {
    if (!token.action || !token.definition || token.tick!=tick ||
        token.definition!=definition || token.revision!=revision)
        return AiDispatchStatus::Stale;
    return admitAiChannelProposal(stamp,{AiChannel::Planning,token.action,{token.tick,token.revision}},
        {tick,revision},[&](AiChannel,std::uint64_t action){return commit(static_cast<std::uint32_t>(action));});
}

// ---- Several good plans ----

// Reuse GOAP, not a second executable planner. Each variant removes one
// action from the baseline vocabulary. This explores alternatives, not all
// possible plans, and never creates new action IDs or world facts.
inline constexpr std::size_t aiCreativePlanLimit=8,aiCreativeStepLimit=16,aiCreativeHistoryLimit=16,aiCreativeActionLimit=64;
struct AiCreativeUsage {
    std::uint64_t context{},model{},lastReceipt{};
    std::uint32_t visits{};
    std::vector<std::uint32_t> actions;
};
struct AiCreativeHistory {
    std::uint64_t revision{},lastReceipt{};
    std::vector<AiCreativeUsage> rows;
};
bool validAiCreativeSequence(std::span<const std::uint32_t> actions);
bool validAiCreativeHistory(const AiCreativeHistory& h);
// Only verified completion of an exact sequence counts as experience.
// An emitted proposal or accepted first action does not count.
bool recordAiCreativeUse(AiCreativeHistory& h, std::uint64_t revision, std::uint64_t receipt, std::uint64_t context, std::uint64_t model, std::span<const std::uint32_t> actions);
struct AiCreativityConfig {
    std::uint32_t stateBudget{256},workPerSearch{1024};
    std::uint16_t variants{4},costWeight{100},noveltyWeight{100},predictionWeight{};
    std::uint32_t predictionScale{1000};
};
bool validAiCreativityConfig(const AiCreativityConfig& c);
struct AiCreativePlan {
    std::vector<std::uint32_t> actions;
    std::uint64_t cost{};
    std::uint32_t visits{};
    std::int64_t score{};
};
enum class AiCreativityStatus:std::uint8_t {Invalid,BudgetExceeded,NoPlan,Complete};
struct AiCreativityResult {
    AiCreativityStatus status{AiCreativityStatus::Invalid};
    std::uint32_t reservedWork{};
    bool limited{};
    std::vector<AiCreativePlan> plans;
};
bool aiCreativePlanBefore(const AiCreativePlan& a, const AiCreativePlan& b);
// Validate a complete sequence against the exact admitted vocabulary.
bool validateAiCreativePlan(AiFacts facts, AiCondition goal, std::span<const AiAction> actions, const AiCreativePlan& plan);
AiCreativityResult exploreAiCreativePlans(AiFacts facts, AiCondition goal, std::span<const AiAction> actions, std::span<const AiFeedback> feedback, const AiCreativeHistory& history,
                                          std::uint64_t context, std::uint64_t model, const AiCreativityConfig& config, std::span<const AiForecastRank> prediction, std::uint32_t budget);

} // namespace nemi::lib
