// Bounded owner-thread timing history for comparable ripple selection work.
// Cost is a conservative stage proxy, not end-to-end frame latency.
#pragma once
#include "NereidRippleScheduler.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cmath>

namespace aiverse::render {
struct RippleFeedbackKey {
    uint32_t events=0,uniqueQueries=0,eligibleRows=0,dispatchRows=0;
    uint32_t totalBudget=0;
    bool operator==(const RippleFeedbackKey&)const=default;
};
struct RippleFeedbackAverage {
    double ms=0;
    uint32_t count=0;
    void add(double value){
        ms=count?ms*.8+value*.2:value;
        if(count<1000000)++count;
    }
};
struct RippleFeedbackEntry {
    RippleFeedbackKey key{};
    RippleFeedbackAverage cpu,gpu;
    uint64_t created=0,touched=0,lastSwitch=0,lastCpu=0,lastGpu=0;
    bool occupied=false,preferGpu=true;
    uint32_t decisions=0;
};
struct RippleFeedbackChoice {
    RippleSchedulerDecision decision{};
    uint32_t cpuSamples=0,gpuSamples=0;
    double cpuMs=0,gpuCostMs=0;
};
class RippleFeedbackHistory {
    std::array<RippleFeedbackEntry,32> entries_{};
    uint64_t epoch_=0;
    static constexpr uint64_t maxAge=240,minDwell=8,refreshPeriod=32;
    RippleFeedbackEntry& findOrCreate(RippleFeedbackKey key){
        RippleFeedbackEntry* victim=&entries_[0];
        for(auto& e:entries_){
            if(e.occupied&&e.key==key){
                if(epoch_-e.touched>maxAge)e={};
                else {e.touched=epoch_;return e;}
                victim=&e;break;
            }
            if(!e.occupied||e.touched<victim->touched)victim=&e;
        }
        *victim={};victim->occupied=true;victim->key=key;
        victim->created=epoch_;victim->touched=epoch_;victim->lastSwitch=epoch_;return *victim;
    }
    RippleFeedbackEntry* find(RippleFeedbackKey key){
        for(auto& e:entries_)if(e.occupied&&e.key==key)return &e;
        return nullptr;
    }
public:
    void advance(){++epoch_;}
    uint64_t epoch()const{return epoch_;}
    void clear(){*this={};}
    static bool validMs(double ms){return std::isfinite(ms)&&ms>0&&ms<=1000;}
    bool record(RippleFeedbackKey key,bool gpu,double ms,uint64_t observed){
        auto* e=find(key);
        if(!e||!validMs(ms)||observed>epoch_||epoch_-observed>maxAge||
           observed<e->created||epoch_-e->touched>maxAge)return false;
        // Out-of-order completions must not replace newer observations.
        auto& last=gpu?e->lastGpu:e->lastCpu;
        if(observed<=last)return false;
        if(gpu)e->gpu.add(ms);else e->cpu.add(ms);
        last=observed;return true;
    }
    RippleFeedbackChoice choose(RippleFeedbackKey key,RippleSchedulerDecision baseline,bool adaptive){
        RippleFeedbackChoice out{};out.decision=baseline;
        // Never override hard gates, pressure/transfer rejection, or force GPU.
        if(!adaptive||!baseline.gpu||baseline.reason!=RippleSchedulerReason::AdaptiveGpu)return out;
        auto& e=findOrCreate(key);
        if(e.lastCpu&&epoch_-e.lastCpu>maxAge)e.cpu={};
        if(e.lastGpu&&epoch_-e.lastGpu>maxAge)e.gpu={};
        ++e.decisions;
        out.cpuSamples=e.cpu.count;out.gpuSamples=e.gpu.count;
        out.cpuMs=e.cpu.ms;out.gpuCostMs=e.gpu.ms;
        // Do not perturb the CPU path until a genuine GPU timer sample exists.
        if(!e.gpu.count)return out;
        if(e.cpu.count<3&&e.decisions%4==0){
            out.decision.gpu=false;out.decision.reason=RippleSchedulerReason::FeedbackCpuProbe;
            return out;
        }
        if(e.cpu.count>=3&&e.gpu.count>=3){
            if(epoch_-e.lastSwitch>=minDwell){
                if(e.preferGpu&&e.cpu.ms<e.gpu.ms*.8){e.preferGpu=false;e.lastSwitch=epoch_;}
                else if(!e.preferGpu&&e.gpu.ms<e.cpu.ms*.8){e.preferGpu=true;e.lastSwitch=epoch_;}
            }
            out.decision.gpu=e.preferGpu;
            out.decision.reason=e.preferGpu?RippleSchedulerReason::FeedbackGpu:RippleSchedulerReason::FeedbackCpu;
            if(e.decisions%refreshPeriod==0){
                out.decision.gpu=!e.preferGpu;
                out.decision.reason=e.preferGpu?RippleSchedulerReason::FeedbackCpuProbe:RippleSchedulerReason::FeedbackGpuProbe;
            }
        }
        return out;
    }
};
}
