// Presentation-only routing policy. No device or ECS dependency.
#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <string_view>
namespace aiverse::render {
enum class RippleSchedulerMode {Off,Auto,Adaptive,ForceGpu,Invalid};
enum class RippleSchedulerReason {
    Off,Invalid,AwaitingAcceptance,Unavailable,NoWork,NoSlot,Limit,
    GpuPressure,SmallWorkload,TransferCost,AdaptiveGpu,ForcedGpu,DispatchFailed,
    FeedbackCpuProbe,FeedbackGpuProbe,FeedbackCpu,FeedbackGpu
};
inline RippleSchedulerMode parseRippleSchedulerMode(std::string_view s){
    if(s.empty()||s=="auto")return RippleSchedulerMode::Auto;
    if(s=="0"||s=="off")return RippleSchedulerMode::Off;
    if(s=="1"||s=="on")return RippleSchedulerMode::ForceGpu;
    if(s=="adaptive")return RippleSchedulerMode::Adaptive;
    return RippleSchedulerMode::Invalid;
}
struct RippleSchedulerApproval {std::string_view device,evidence;};
// Promotion requires final-scene parity AND physical-device timing evidence.
inline constexpr std::array<RippleSchedulerApproval,0> kRippleSchedulerApprovals{};
inline bool rippleSchedulerAccepted(std::string_view device){
    for(auto a:kRippleSchedulerApprovals)
        if(!a.device.empty()&&!a.evidence.empty()&&a.device==device)return true;
    return false;
}
inline bool rippleSchedulerRequestsProgram(RippleSchedulerMode mode,bool accepted){
    return mode==RippleSchedulerMode::ForceGpu||mode==RippleSchedulerMode::Adaptive||
        (mode==RippleSchedulerMode::Auto&&accepted);
}
struct RippleSchedulerLoad {
    // Measured busy fraction from host; negative/NaN/out-of-range = unknown.
    float cpu=-1.f,gpu=-1.f;
    static bool known(float v){return std::isfinite(v)&&v>=0.f&&v<=1.f;}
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
inline RippleSchedulerDecision chooseRippleScheduler(const RippleSchedulerInput& in){
    using M=RippleSchedulerMode;using R=RippleSchedulerReason;
    RippleSchedulerDecision out{};
    out.candidatePairs=uint64_t(in.events)*in.uniqueQueries;
    // Actual current submission shape: one fixed 8 KiB source texture,
    // 48-byte events and 32-byte rows (including non-water draw rows).
    out.uploadBytes=8192ull+48ull*in.events+32ull*in.dispatchRows;
    const auto finish=[&](R reason,bool gpu=false){out.reason=reason;out.gpu=gpu;return out;};
    if(in.mode==M::Off)return finish(R::Off);
    if(in.mode==M::Invalid)return finish(R::Invalid);
    if(in.mode==M::Auto&&!in.accepted)return finish(R::AwaitingAcceptance);
    if(!in.available)return finish(R::Unavailable);
    if(!in.events||!in.uniqueQueries||!in.eligibleRows)return finish(R::NoWork);
    if(in.events>256||in.dispatchRows>4096||in.uniqueQueries>in.eligibleRows||
       in.eligibleRows>in.dispatchRows)return finish(R::Limit);
    if(!in.slotAvailable)return finish(R::NoSlot);
    if(in.mode==M::ForceGpu)return finish(R::ForcedGpu,true);
    const bool cpuHigh=RippleSchedulerLoad::known(in.load.cpu)&&in.load.cpu>=0.80f;
    const bool gpuHigh=RippleSchedulerLoad::known(in.load.gpu)&&in.load.gpu>=0.80f;
    if(RippleSchedulerLoad::known(in.load.gpu)&&in.load.gpu>=0.90f)return finish(R::GpuPressure);
    // Initial, explicitly uncalibrated workload thresholds. Count distinct
    // queries, not repeated outer-ring sectors, to estimate useful work.
    const uint64_t threshold=gpuHigh?16384ull:(cpuHigh?2048ull:8192ull);
    if(in.events<32||in.uniqueQueries<8||out.candidatePairs<threshold)
        return finish(R::SmallWorkload);
    // Reject sparse dispatches or transfer-heavy work: no assumed GPU speed.
    if(uint64_t(in.eligibleRows)*2<in.dispatchRows||out.uploadBytes>out.candidatePairs*8)
        return finish(R::TransferCost);
    return finish(R::AdaptiveGpu,true);
}
inline const char* rippleSchedulerModeName(RippleSchedulerMode m){
    switch(m){
        case RippleSchedulerMode::Off:return "off";
        case RippleSchedulerMode::Auto:return "auto";
        case RippleSchedulerMode::Adaptive:return "adaptive";
        case RippleSchedulerMode::ForceGpu:return "force-gpu";
        default:return "invalid";
    }
}
inline const char* rippleSchedulerReasonName(RippleSchedulerReason r){
    using R=RippleSchedulerReason;
    switch(r){
        case R::Off:return "off";
        case R::Invalid:return "invalid";
        case R::AwaitingAcceptance:return "awaiting-native-acceptance";
        case R::Unavailable:return "unavailable";
        case R::NoWork:return "no-work";
        case R::NoSlot:return "pool-busy";
        case R::Limit:return "capacity";
        case R::GpuPressure:return "gpu-pressure";
        case R::SmallWorkload:return "small-workload";
        case R::TransferCost:return "transfer-cost";
        case R::AdaptiveGpu:return "adaptive-gpu";
        case R::ForcedGpu:return "forced-gpu";
        case R::DispatchFailed:return "dispatch-fallback";
        case R::FeedbackCpuProbe:return "feedback-cpu-probe";
        case R::FeedbackGpuProbe:return "feedback-gpu-probe";
        case R::FeedbackCpu:return "feedback-cpu";
        case R::FeedbackGpu:return "feedback-gpu";
    }
    return "unknown";
}
}
