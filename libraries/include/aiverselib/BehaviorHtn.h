#pragma once
#include <aiverselib/BehaviorPlanning.h>
#include <set>

namespace aiverse::lib {

// Primitive task IDs are action IDs. Compound tasks have one or more methods;
// method IDs define the stable preference order, not an optimal-cost claim.
struct AiMethod {
    std::uint32_t id{}, task{};
    AiCondition requiresFacts{};
    std::vector<std::uint32_t> subtasks;
};
inline AiPlan planHierarchical(AiFacts initial, std::uint32_t root,
                               std::span<const AiAction> actions,
                               std::span<const AiMethod> methods,
                               std::size_t workBudget,AiTraceBuffer* trace=nullptr) {
    if (!root || !workBudget || workBudget>65536 ||
        actions.size()>1024 || methods.size()>1024) return {};
    std::map<std::uint32_t,AiAction> primitives;
    for (const auto& a:actions) {
        if (!a.id || !a.cost || !a.requiresFacts.valid() || (a.set&a.clear) ||
            !primitives.emplace(a.id,a).second) return {};
    }
    std::map<std::uint32_t,std::vector<const AiMethod*>> compounds;
    std::set<std::uint32_t> ids;
    for (const auto& m:methods) {
        if (!m.id || !m.task || !m.requiresFacts.valid() || m.subtasks.size()>64 ||
            primitives.contains(m.task) || !ids.insert(m.id).second) return {};
        compounds[m.task].push_back(&m);
    }
    const auto known=[&](std::uint32_t t){return primitives.contains(t)||compounds.contains(t);};
    if (!known(root)) return {};
    for (auto& [task,alternatives]:compounds) {
        (void)task;
        std::sort(alternatives.begin(),alternatives.end(),[](auto* a,auto* b){return a->id<b->id;});
        for (const auto* m:alternatives)
            for (auto t:m->subtasks) if (!known(t)) return {};
    }
    AiPlan result{AiPlanStatus::Unreachable,0,{}};
    std::vector<std::uint32_t> chosen;
    const auto search=[&](auto&& self,AiFacts facts,std::vector<std::uint32_t> pending,
                          std::uint64_t cost,unsigned depth)->AiPlanStatus {
        if (pending.empty()) {
            result={AiPlanStatus::Found,cost,chosen};
            return AiPlanStatus::Found;
        }
        if (!workBudget || depth>=128 || pending.size()>256)
            return AiPlanStatus::BudgetExceeded;
        --workBudget;
        const auto task=pending.back();
        pending.pop_back();
        recordAiTrace(trace,{AiTraceKind::HtnTask,task,0,0,facts,cost});
        const auto primitive=primitives.find(task);
        if (primitive!=primitives.end()) {
            const auto& a=primitive->second;
            if (!a.requiresFacts.matches(facts)) {
                recordAiTrace(trace,{AiTraceKind::HtnPrimitiveRejected,task,0,0,facts,cost});
                return AiPlanStatus::Unreachable;
            }
            recordAiTrace(trace,{AiTraceKind::HtnPrimitiveChosen,task,0,0,facts,cost});
            chosen.push_back(task);
            const auto status=self(self,(facts|a.set)&~a.clear,std::move(pending),cost+a.cost,depth+1);
            chosen.pop_back();
            return status;
        }
        for (const auto* method:compounds.at(task)) {
            if (!workBudget) return AiPlanStatus::BudgetExceeded;
            --workBudget;
            if (!method->requiresFacts.matches(facts)) {
                recordAiTrace(trace,{AiTraceKind::HtnMethodRejected,method->id,task,0,facts,cost});
                continue;
            }
            recordAiTrace(trace,{AiTraceKind::HtnMethodChosen,method->id,task,0,facts,cost});
            auto next=pending;
            next.insert(next.end(),method->subtasks.rbegin(),method->subtasks.rend());
            const auto status=self(self,facts,std::move(next),cost,depth+1);
            recordAiTrace(trace,{AiTraceKind::HtnMethodReturned,method->id,task,static_cast<std::uint32_t>(status),facts,cost});
            if (status!=AiPlanStatus::Unreachable) return status;
        }
        return AiPlanStatus::Unreachable;
    };
    const auto status=search(search,initial,{root},0,0);
    if (status!=AiPlanStatus::Found) result={status,0,{}};
    return result;
}

} // namespace aiverse::lib
