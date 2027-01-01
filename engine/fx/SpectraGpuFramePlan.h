// Nemi SpectraFX Stage 26: one immutable compute-frame dispatch plan.
// The kernels of its phases are in engine/compute/shaders/emitter.fdg. The
// program of the emitter runs inside Spawn and Integrate/MoveAliveList.
// No ECS state, RHI handle, or game-specific dependency is owned here.
#pragma once
#include <array>
#include <cstdint>

namespace nemi::spectra::gpu_pipeline {

enum class Phase : uint8_t {
    ResetCounter, Spawn, Integrate, Compact, PublishIndirectArgs, Gather,
    ReserveFreeSlots, AllocateSpawn, MoveAliveList, UpdateAliveList, PublishAliveList, RenderAliveList
};
struct Dispatch {
    Phase phase{};
    uint32_t threads=0;
};
struct FramePlan {
    std::array<Dispatch,8> dispatches{};
    uint32_t count=0;
    bool needsCompute() const {return count!=0;}
    bool push(Phase phase,uint32_t threads) {
        if(!threads || count>=dispatches.size())return false;
        dispatches[count++]={phase,threads};
        return true;
    }
};

// The caller must compute 'survivors' from its physical slot registry and
// publish a CPU live slot gather map only when gpuIndirect == false.
// Reset must precede atomic compaction; Spawn must precede integration.
// Dispatch order is RHI command-encoder order, not a reordered graph.
inline FramePlan plan(uint32_t capacity,uint32_t births,
                      uint32_t activePrefix,uint32_t survivors,
                      bool gpuIndirect,bool integrate=true) {
    FramePlan p;
    if(!capacity || births>capacity || activePrefix>capacity ||
       survivors>activePrefix)return p; // invalid; caller checks inputs
    if(gpuIndirect)p.push(Phase::ResetCounter,1);
    if(births)p.push(Phase::Spawn,births);
    // A frozen frame can refresh camera-dependent vertices WITHOUT running
    // update VM (which can mutate registers even with dt=0). Keep the GPU
    // particle revision stable for a fresh asynchronous checkpoint export.
    if(activePrefix && integrate)p.push(Phase::Integrate,activePrefix);
    if(gpuIndirect) {
        if(activePrefix)p.push(Phase::Compact,activePrefix);
        p.push(Phase::PublishIndirectArgs,1);
    } else if(survivors) {
        p.push(Phase::Gather,survivors);
    }
    return p;
}
// GPU owns physical slots. Reserve a range from the persistent free stack,
// then allocate independent births. Source kills precede this plan.
inline FramePlan gpuAllocationPlan(uint32_t capacity,uint32_t births,bool integrate){
    FramePlan p;
    if(!capacity||births>capacity)return p;
    // Always publish work count (including no-birth frames) and clear next
    // list counter. Update still compacts when dt is frozen or kills queued.
    p.push(Phase::ReserveFreeSlots,1);
    if(births){p.push(Phase::AllocateSpawn,births);p.push(Phase::Spawn,births);}
    if(integrate)p.push(Phase::MoveAliveList,capacity);
    p.push(Phase::UpdateAliveList,capacity);
    p.push(Phase::PublishAliveList,1);
    p.push(Phase::RenderAliveList,capacity);
    p.push(Phase::PublishIndirectArgs,1);
    return p;
}
} // namespace nemi::spectra::gpu_pipeline
