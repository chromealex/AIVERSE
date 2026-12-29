// Canonical owner-scoped advisory Entity refresh queue. No global scheduler,
// authority, wall clock or persistence schema. EVOLVE and other consumers
// share the exact same selection implementation and WorkBudget primitive.
#pragma once
#include "engine/sim/Simulation.h"
#include "engine/mechanics/world/SimulationLod.h"
#include "engine/fledge/EntityTurns.h"
#include "nemilib/runtime/WorkBudget.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::lib::worldprocess {
struct EntityWorkDecision {
    Entity entity=kNullEntity;
    world::SimulationLodDecision lod{};
};
struct EntityWorkPlan {
    std::vector<EntityWorkDecision> entities;
    world::SimulationLodDiagnostics diagnostics{};
};
struct PendingEntityWork {
    Entity entity=kNullEntity;
    uint32_t firstDueTick=0;
    bool urgent=false;
};
template<class Pending> struct BasicEntityBudgetState {
    std::optional<uint32_t> lastTick;
    uint64_t lastServedId=0;
    std::vector<Pending> pending;
    uint64_t lastUrgentId=0;
    bool preferUrgent=true;
};
template<class Pending> struct BasicEntityBudgetBatch {
    BasicEntityBudgetState<Pending> next;
    std::vector<Pending> selected;
    size_t queued=0,removed=0,remaining=0;
    size_t woken=0,ignoredWake=0,urgentSelected=0,urgentRemaining=0;
};
using EntityBudgetState=BasicEntityBudgetState<PendingEntityWork>;
using EntityBudgetBatch=BasicEntityBudgetBatch<PendingEntityWork>;
struct EntityBudgetOptions {
    size_t maxVisitsPerTick=0;
    std::span<const Entity> wake{};
};
namespace work_detail {
// Key adapter allows the original EVOLVE region-named records to retain
// source compatibility without copying the algorithm or maintaining a mirror.
// Caller owns state; publish next only together with successful outputs.
template<class Pending,class Items,class Key>
inline std::optional<BasicEntityBudgetBatch<Pending>> prepare(
        const Items& items,uint32_t tick,
        const BasicEntityBudgetState<Pending>& state,EntityBudgetOptions options,
        size_t maxItems,Key key){
    std::vector<int64_t> rows,waiting,wake;
    if(items.size()<=maxItems&&state.pending.size()<=maxItems&&options.wake.size()<=maxItems){
        rows.reserve(2*items.size());waiting.reserve(3*state.pending.size());wake.reserve(options.wake.size());
        for(const auto& item:items)rows.insert(rows.end(),{int64_t(key(item).packed()),item.lod.due});
        for(const auto& item:state.pending)waiting.insert(waiting.end(),{int64_t(key(item).packed()),item.firstDueTick,item.urgent});
        for(auto e:options.wake)wake.push_back(int64_t(e.packed()));
    }else return std::nullopt;
    std::array<int64_t,5> turn{state.lastTick.has_value(),state.lastTick.value_or(0),int64_t(state.lastServedId),int64_t(state.lastUrgentId),state.preferUrgent};
    const auto told=fledge::planTurns({rows,waiting,wake,tick,options.maxVisitsPerTick,maxItems},turn);
    if(told.empty())return std::nullopt;
    std::optional<BasicEntityBudgetBatch<Pending>> result(std::in_place);auto& out=*result;
    out.next.lastTick=tick;out.next.lastServedId=uint64_t(turn[2]);out.next.lastUrgentId=uint64_t(turn[3]);out.next.preferUrgent=turn[4]!=0;
    out.removed=size_t(told[0]);out.queued=size_t(told[1]);out.woken=size_t(told[2]);out.ignoredWake=size_t(told[3]);
    out.urgentSelected=size_t(told[4]);out.urgentRemaining=size_t(told[5]);
    const size_t served=size_t(told[6]);out.remaining=(told.size()-7)/3-served;
    out.selected.reserve(served);out.next.pending.reserve(out.remaining);
    for(size_t i=0;i<served+out.remaining;++i){
        const auto* r=&told[7+3*i];
        (i<served?out.selected:out.next.pending).push_back({Entity{uint32_t(r[0]),uint32_t(uint64_t(r[0])>>32)},uint32_t(r[1]),r[2]!=0});
    }
    return result;
}
} // namespace work_detail
inline std::optional<EntityBudgetBatch> prepareEntityBudget(
        const EntityWorkPlan& plan,const EntityBudgetState& state,
        EntityBudgetOptions options,size_t maxItems){
    return work_detail::prepare(plan.entities,plan.diagnostics.tick,state,options,
        maxItems,[](const auto& item){return item.entity;});
}
} // namespace nemi::lib::worldprocess
