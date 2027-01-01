#pragma once
#include <cstdint>
#include <cstddef>
#include <span>
#include "engine/toolkit/fledge/Stages.h"
namespace nemi::lib::systems {
struct ActionStage {std::int64_t action=0;std::uint64_t minimumTicks=0,timeoutTicks=0;};
enum class StageResult {Pending,Complete,Failed};
enum class SequencePhase {Ready,Running,Complete,Cancelled,Failed};
struct SequenceState {std::size_t stage=0;std::uint64_t started=0,lastTick=0;bool hasTick=false;SequencePhase phase=SequencePhase::Ready;};
// At most one stage transition per call. All callbacks run synchronously; persist State after the tick. The rules are in Fledge (engine/fledge/stages.fdg).
template<class Begin,class Poll,class Cleanup>
bool advanceSequence(std::span<const ActionStage> plan,SequenceState& state,std::uint64_t tick,Begin begin,Poll poll,Cleanup cleanup){
    static_assert(sizeof(ActionStage)==sizeof(fledge::ActionStep));
    struct Host {Begin& begin;Poll& poll;Cleanup& cleanup;} host{begin,poll,cleanup};
    fledge::ActionRun run{state.stage,state.started,state.lastTick,std::int32_t(state.phase),state.hasTick};
    const bool taken=fledge::stepActions({reinterpret_cast<const fledge::ActionStep*>(plan.data()),plan.size()},run,tick,{
        [](void* h,std::int64_t action)->bool{return static_cast<Host*>(h)->begin(action);},
        [](void* h,std::int64_t action)->std::int32_t{return std::int32_t(static_cast<Host*>(h)->poll(action));},
        [](void* h,std::int64_t action,bool done){static_cast<Host*>(h)->cleanup(action,done);},&host});
    state={std::size_t(run.stage),run.since,run.tick,run.begun,SequencePhase(run.phase)};
    return taken;
}
template<class Cleanup>
bool cancelSequence(std::span<const ActionStage> plan,SequenceState& state,Cleanup cleanup){
    if(state.phase!=SequencePhase::Ready&&state.phase!=SequencePhase::Running)return false;
    if(state.phase==SequencePhase::Running){if(state.stage>=plan.size())return false;cleanup(plan[state.stage].action,false);}
    state.phase=SequencePhase::Cancelled;return true;
}
}
