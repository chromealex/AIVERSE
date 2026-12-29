// Which cloths move at a tick: cloth_lod.fdg.
#include "TemporalLod.h"
#include "engine/fledge/Call.h"
#include <cmath>
#include <stdexcept>
namespace nemi::cloth {
using namespace fledge::detail;
#define RATES items(std::span(settings_.distances)),items(std::span(settings_.periods))
TemporalLod::TemporalLod(LodSettings s):settings_(s){
    const char* const faults[]{"cloth LOD distances must be positive and increasing","cloth LOD periods must increase within 1..6 ticks","cloth LOD hysteresis/near period"};
    if(const int fault=nemi_fdg_cloth_lod_fault(RATES,s.hysteresis))throw std::invalid_argument(faults[fault-1]);
}
void TemporalLod::requestUpdate(size_t i){if(i<states_.size())states_[i].force=true;}
void TemporalLod::reset(){states_.clear();steps_.clear();counts_={};tick_=0;}
void TemporalLod::step(std::span<Cloth> cloths,Batch& batch,Vec camera,const Environment& env,std::span<const Environment> inputs,std::span<const LodHint> hints){
    if(!std::isfinite(camera.x)||!std::isfinite(camera.y)||!std::isfinite(camera.z)||(!inputs.empty()&&inputs.size()!=cloths.size()))return;
    if(!hints.empty()&&hints.size()!=cloths.size())return;
    for(auto hint:hints)if(hint.level < -1||hint.level>3)return;
    ++tick_;
    states_.resize(cloths.size());steps_.resize(cloths.size());counts_={};
    for(size_t i=0;i<cloths.size();++i)if(states_[i].force)cloths[i].wake();
    batch.prepareSleep(cloths,env,inputs);
    static_assert(sizeof(State)==sizeof(::ClothHang));
    const auto hangs=items(std::span(states_));
    for(size_t i=0;i<cloths.size();++i){auto& state=states_[i];auto& cloth=cloths[i];steps_[i]=0;
        state.force=state.force||cloth.forceNext_;
        if(cloth.sleeping_||!cloth.active||(enabled_&&!hints.empty()&&!hints[i].visible)){state.elapsed=0;state.force=false;continue;}
        auto& s=cloth.grid().settings;float distance=render::length(cloth.origin()+Vec{s.width/2,-s.height/2,0}-camera);
        steps_[i]=nemi_fdg_cloth_lod_wait(RATES,settings_.hysteresis,hangs,int32_t(i),distance,hints.empty()?-1:hints[i].level,!enabled_);
    }
    if(!enabled_){
        for(size_t i=0;i<cloths.size();++i)if(cloths[i].active&&!cloths[i].sleeping_){states_[i].elapsed=0;states_[i].force=false;++counts_[0];}
        batch.stepScheduled(cloths,steps_,env,inputs);return;
    }
    // Plan by exact state, current inputs and elapsed time before selecting the group's rate.
    // The nearest member wins; distant clones must not split an otherwise reusable simulation.
    batch.run(cloths,0,env,inputs,steps_,false);
    auto sources=batch.representatives();
    const std::vector<int32_t> leaders(sources.begin(),sources.end());
    std::array<int64_t,4> counts{};
    const ThreadMemory memory;
    nemi_fdg_cloth_lod_plan(RATES,settings_.stagger,hangs,items(std::span(leaders)),items(std::span(steps_)),items(std::span(counts)),int32_t(minimumLevel_),batch.workers(),int64_t(tick_));
    for(size_t i=0;i<counts.size();++i)counts_[i]=size_t(counts[i]);
    batch.stepScheduled(cloths,steps_,env,inputs);
}
}
