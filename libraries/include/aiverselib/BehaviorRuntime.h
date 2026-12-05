#pragma once
#include <aiverselib/BehaviorHtn.h>
#include <aiverselib/BehaviorAdmission.h>
#include <aiverselib/runtime/WorkBudget.h>
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::lib {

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
inline bool validAiFeedback(std::span<const AiFeedback> feedback) {
    if (feedback.size()>1024) return false;
    std::uint32_t previous=0;
    for (const auto& f:feedback) {
        if (f.action<=previous || static_cast<std::uint8_t>(f.status)>3) return false;
        previous=f.action;
    }
    return true;
}
inline AiActionFeedback aiFeedback(std::span<const AiFeedback> feedback,std::uint32_t action) {
    const auto it=std::lower_bound(feedback.begin(),feedback.end(),action,
        [](auto f,auto id){return f.action<id;});
    return it!=feedback.end() && it->action==action?it->status:AiActionFeedback::Ready;
}
inline bool validAiDefinition(const AiPlanningDefinition& d) {
    if (!d.id || !d.workBudget || d.workBudget>65536 ||
        planActions(0,{},d.actions,d.stateBudget,d.workBudget).status!=AiPlanStatus::Found)
        return false;
    switch(d.kind) {
    case AiPlannerKind::Goap:return !d.root && d.methods.empty() && d.nodes.empty() && d.edges.empty();
    case AiPlannerKind::Htn:
        return d.nodes.empty() && d.edges.empty() &&
            planHierarchical(0,d.root,d.actions,d.methods,1).status!=AiPlanStatus::Invalid;
    case AiPlannerKind::Tree:
        if (d.root || !d.methods.empty() || !validateAiTree(d.nodes,d.edges)) return false;
        for (const auto& n:d.nodes)
            if (n.kind==AiNodeKind::Intent &&
                std::none_of(d.actions.begin(),d.actions.end(),[&](auto a){return a.id==n.intent;}))
                return false;
        return true;
    }
    return false;
}
// One pure decision, shared by every host. HTN is reactive decomposition from
// fresh facts, not a long-lived task cursor. Active actions never issue a
// second proposal. The command owner supplies completion/failure feedback.
inline AiRuntimeDecision evaluateAiDefinitionImpl(const AiPlanningDefinition& d,AiFacts facts,
    AiCondition goal,std::span<const AiFeedback> feedback,AiTraceBuffer* trace) {
    if (!validAiDefinition(d) || !goal.valid() || !validAiFeedback(feedback)) return {};
    if (d.kind==AiPlannerKind::Tree) {
        const auto result=evaluateAiTree(d.nodes,d.edges,facts,d.workBudget,[&](auto id){
            switch(aiFeedback(feedback,id)) {
            case AiActionFeedback::Success:return AiTreeStatus::Success;
            case AiActionFeedback::Failure:return AiTreeStatus::Failure;
            case AiActionFeedback::Active:return AiTreeStatus::Running;
            case AiActionFeedback::Ready:
                for (const auto& a:d.actions) if (a.id==id)
                    return a.requiresFacts.matches(facts)?AiTreeStatus::Running:AiTreeStatus::Failure;
                return AiTreeStatus::Invalid;
            default:return AiTreeStatus::Invalid;
            }
        },trace);
        switch(result.status) {
        case AiTreeStatus::Success:return {AiPlanStatus::Found,0,0,false};
        case AiTreeStatus::Failure:return {AiPlanStatus::Unreachable,0,0,false};
        case AiTreeStatus::BudgetExceeded:return {AiPlanStatus::BudgetExceeded,0,0,false};
        case AiTreeStatus::Running:
            if (aiFeedback(feedback,result.intent)==AiActionFeedback::Active)
                return {AiPlanStatus::Found,0,0,true};
            for (const auto& a:d.actions) if (a.id==result.intent) {
                if (!a.requiresFacts.matches(facts)) return {AiPlanStatus::Unreachable,0,0,false};
                return {AiPlanStatus::Found,a.id,a.cost,false};
            }
            return {};
        default:return {};
        }
    }
    const auto plan=d.kind==AiPlannerKind::Goap?
        planActions(facts,goal,d.actions,d.stateBudget,d.workBudget,trace):
        planHierarchical(facts,d.root,d.actions,d.methods,d.workBudget,trace);
    if (plan.status!=AiPlanStatus::Found || plan.actions.empty())
        return {plan.status,0,0,false};
    const auto action=plan.actions.front();
    if (aiFeedback(feedback,action)==AiActionFeedback::Active)
        return {AiPlanStatus::Found,0,0,true};
    if (aiFeedback(feedback,action)==AiActionFeedback::Failure)
        return {AiPlanStatus::Unreachable,0,0,false};
    return {AiPlanStatus::Found,action,plan.cost,false};
}

inline AiRuntimeDecision evaluateAiDefinition(const AiPlanningDefinition& d,AiFacts facts,
    AiCondition goal,std::span<const AiFeedback> feedback,AiTraceBuffer* trace=nullptr) {
    recordAiTrace(trace,{AiTraceKind::Definition,d.id,static_cast<std::uint32_t>(d.kind),0,facts,0});
    const auto result=evaluateAiDefinitionImpl(d,facts,goal,feedback,trace);
    recordAiTrace(trace,{AiTraceKind::Decision,d.id,result.action,
        static_cast<std::uint32_t>(result.status),facts,result.cost});
    return result;
}

struct AiVisitCursor {std::uint64_t last{};bool initialized{};};
struct AiVisitPlan {bool valid{};std::uint32_t reservedCredits{};std::vector<std::uint64_t> ids;};
// Uniform credit reservation is deliberately conservative; the budget covers
// declared planner work, not world scans, sorting, validation or wall time.
// The stable last-visited ID survives removals and insertions without an
// array-index cursor skipping the next surviving agent.
inline AiVisitPlan scheduleAiVisits(std::span<const std::uint64_t> sortedIds,
    AiVisitCursor& cursor,std::uint32_t tickCredits,std::uint32_t creditsPerVisit,
    std::uint32_t desiredPeriod=1) {
    if (!creditsPerVisit || !tickCredits || creditsPerVisit>tickCredits ||
        !desiredPeriod || sortedIds.size()>1000000 ||
        !std::is_sorted(sortedIds.begin(),sortedIds.end()) ||
        std::adjacent_find(sortedIds.begin(),sortedIds.end())!=sortedIds.end()) return {};
    AiVisitPlan out{true,0,{}};
    if (sortedIds.empty()) return out;
    const auto n=static_cast<std::uint32_t>(sortedIds.size());
    const auto work=runtime::planRecurringWork(n,desiredPeriod,tickCredits/creditsPerVisit);
    if (!work.valid) return {};
    auto start=cursor.initialized?
        std::upper_bound(sortedIds.begin(),sortedIds.end(),cursor.last):sortedIds.begin();
    std::uint32_t index=static_cast<std::uint32_t>(start-sortedIds.begin())%n;
    out.ids.reserve(work.visitsPerTick);
    for (std::uint32_t i=0;i<work.visitsPerTick;++i) {
        const auto next=runtime::nextRecurringIndex(n,index);
        out.ids.push_back(sortedIds[*next]);
    }
    out.reservedCredits=work.visitsPerTick*creditsPerVisit;
    cursor={out.ids.back(),true};
    return out;
}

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

} // namespace aiverse::lib
