// Bounded owner-thread timing history for comparable ripple selection work.
// Cost is a conservative stage proxy, not end-to-end frame latency. The rules are engine/fledge/ripple_plan.fdg (fledge/WaterRules.cpp).
#pragma once
#include "NereidRippleScheduler.h"
#include <array>
#include <cstdint>

namespace nemi::render {
struct RippleFeedbackKey {
    uint32_t events=0,uniqueQueries=0,eligibleRows=0,dispatchRows=0;
    uint32_t totalBudget=0;
    bool operator==(const RippleFeedbackKey&)const=default;
};
struct RippleFeedbackAverage {
    double ms=0;
    uint32_t count=0;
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
public:
    void advance(){++epoch_;}
    uint64_t epoch()const{return epoch_;}
    void clear(){*this={};}
    static bool validMs(double ms){return ms>0&&ms<=1000;}
    // Out-of-order completions do not replace newer observations.
    bool record(RippleFeedbackKey key,bool gpu,double ms,uint64_t observed);
    // Never overrides hard gates, pressure/transfer rejection, or force GPU.
    RippleFeedbackChoice choose(RippleFeedbackKey key,RippleSchedulerDecision baseline,bool adaptive);
};
}
