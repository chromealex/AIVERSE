// Presentation-only routing policy. No device or ECS dependency. The rules are engine/fledge/ripple_plan.fdg (fledge/WaterRules.cpp).
#pragma once
#include <cstdint>
#include <string_view>
namespace nemi::render {
enum class RippleSchedulerMode {Off,Auto,Adaptive,ForceGpu,Invalid};
enum class RippleSchedulerReason {
    Off,Invalid,AwaitingAcceptance,Unavailable,NoWork,NoSlot,Limit,
    GpuPressure,SmallWorkload,TransferCost,AdaptiveGpu,ForcedGpu,DispatchFailed,
    FeedbackCpuProbe,FeedbackGpuProbe,FeedbackCpu,FeedbackGpu
};
RippleSchedulerMode parseRippleSchedulerMode(std::string_view s);
// Promotion requires final-scene parity AND physical-device timing evidence.
bool rippleSchedulerAccepted(std::string_view device);
bool rippleSchedulerRequestsProgram(RippleSchedulerMode mode,bool accepted);
struct RippleSchedulerLoad {
    // Measured busy fraction from host; negative/NaN/out-of-range = unknown.
    float cpu=-1.f,gpu=-1.f;
    static bool known(float v){return v>=0.f&&v<=1.f;}
};
struct RippleSchedulerInput {
    RippleSchedulerMode mode=RippleSchedulerMode::Auto;
    bool accepted=false,available=false,slotAvailable=false;
    uint32_t events=0,uniqueQueries=0,eligibleRows=0,dispatchRows=0;
    RippleSchedulerLoad load{};
};
struct RippleSchedulerDecision {
    bool gpu=false;
    RippleSchedulerReason reason=RippleSchedulerReason::NoWork;
    uint64_t candidatePairs=0,uploadBytes=0;
};
RippleSchedulerDecision chooseRippleScheduler(const RippleSchedulerInput& in);
const char* rippleSchedulerModeName(RippleSchedulerMode m);
const char* rippleSchedulerReasonName(RippleSchedulerReason r);
}
