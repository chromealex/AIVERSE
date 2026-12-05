#pragma once
#include "engine/sim/Simulation.h"
#include <optional>
#include <vector>

namespace aiverse::lib {

// Explicit project-owned cursor, persisted with the consumer's gameplay
// state. Register at setup; consume once after the relevant command owners
// have finished in the current tick. This is not a second event bus.
struct AiOwnerEventCursor {std::uint32_t tick{};bool initialized{};};
inline void io(Archive& a,AiOwnerEventCursor& c){
    a(c.tick,c.initialized);
    if(!c.initialized&&c.tick)a.fail();
}
struct AiOwnerEvent {
    std::uint32_t kind{};
    Entity actor{kNullEntity},object{kNullEntity};
    std::int64_t value{};
};
struct AiOwnerEventRow {
    std::uint32_t tick{},ordinal{};
    AiOwnerEvent event;
};
enum class AiOwnerEventStatus : std::uint8_t {Complete,AlreadyConsumed,Invalid,BudgetExceeded};
struct AiOwnerEventBatch {
    AiOwnerEventStatus status{AiOwnerEventStatus::Invalid};
    std::vector<AiOwnerEventRow> rows;
};

// Projector validates the actual owner event and permission, returns a
// detached semantic record or nullopt for irrelevant/denied events. It must
// be read-only and must not emit events or mutate the simulation. The whole
// source is bounded before any callback. Ordinals identify events only
// within this tick; no ordering by pointer or text payload. Consume the
// returned batch synchronously in the same deterministic owner stage.
// The consumer's progress and cursor must share the same rollback owner.
template<class Project>
AiOwnerEventBatch consumeAiOwnerEvents(const Simulation& sim,AiOwnerEventCursor& cursor,
    std::size_t budget,Project project){
    if(!budget||budget>65536||(!cursor.initialized&&cursor.tick))return {};
    const auto tick=sim.tick();
    if(cursor.initialized){
        if(cursor.tick==tick)return {AiOwnerEventStatus::AlreadyConsumed,{}};
        if(cursor.tick>tick)return {};
    }
    const auto& events=sim.events();
    if(events.size()>budget)return {AiOwnerEventStatus::BudgetExceeded,{}};
    AiOwnerEventBatch out{AiOwnerEventStatus::Complete,{}};
    for(std::size_t i=0;i<events.size();++i){
        const auto row=project(sim.world(),events[i]);
        if(!row)continue;
        if(!row->kind||!row->actor.valid())return {};
        out.rows.push_back({tick,static_cast<std::uint32_t>(i),*row});
    }
    cursor={tick,true};
    return out;
}
} // namespace aiverse::lib
