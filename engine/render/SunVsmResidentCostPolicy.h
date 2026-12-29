#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace nemi::render {
// Diagnostic only. Workload identity must be independently certified by
// the benchmark owner (same scene revision, camera, projection, extent,
// lights, post effects, backend and configuration). Never infer it from
// camera entity ID or triangle count alone. No production host consumes
// this recommendation until native image/lifetime acceptance passes.
enum class SunVsmCostMode : uint8_t { Original=1, Exact=2, CoarseConventional=3, CoarseDirectional=4 };
struct SunVsmCostSample {
    uint64_t workload=0,frame=0;
    SunVsmCostMode mode=SunVsmCostMode::Exact;
    double cpuMs=0,gpuMs=0;
    uint64_t cameraTriangles=0;
    uint64_t retainedRecords=0;
    bool gpuValid=false,matched=false,admitted=false,clean=false,qualityApproved=false;
};
constexpr size_t sunVsmCostIndex(SunVsmCostMode mode) noexcept {
    const auto n=static_cast<unsigned>(mode);
    return n>=1&&n<=4?n-1:4;
}
struct SunVsmCostSummary {
    double cpuMs=0,gpuMs=0;
    uint64_t cameraTriangles=0;
    uint64_t retainedRecords=0;
    bool ready=false;
};

// The code is engine/fledge/sun_costs.fdg.
class SunVsmCostWindow {
public:
    static constexpr size_t kSamples=8;
    explicit SunVsmCostWindow(uint64_t workload=0,uint64_t serial=0) noexcept
        :workload_(workload),serial_(serial){}
    uint64_t workload()const noexcept{return workload_;}
    uint64_t serial()const noexcept{return serial_;}
    // One sample per frame/mode, strictly monotonic. Delayed or duplicate
    // samples cannot fill a window twice. No sliding reuse of evidence.
    bool add(const SunVsmCostSample& s)noexcept;
    SunVsmCostSummary summary(SunVsmCostMode mode)const noexcept;
    uint64_t firstFrame()const noexcept;
    uint64_t lastFrame()const noexcept;
private:
    friend class SunVsmCostPolicy;
    std::array<SunVsmCostSample,4*kSamples> samples_{};   // of one mode after the other
    std::array<int32_t,4> counts_{};
    std::array<uint64_t,4> last_{};
    uint64_t workload_=0,serial_=0;
};

class SunVsmCostPolicy {
public:
    static constexpr unsigned kConfirmWindows=3,kHoldWindows=2;
    SunVsmCostMode current()const noexcept{return SunVsmCostMode(state_.now);}
    // A recommendation is not shader admission. Caller must independently
    // approve quality for every sample and revoke permission on scene change,
    // refusal, device loss, or any unsafe rendering path.
    SunVsmCostMode evaluate(const SunVsmCostWindow& window,bool nativeApproved,
                            uint64_t nowFrame)noexcept;
    void reset()noexcept{state_={};}
private:
    struct State{uint64_t workload=0,serial=0,frame=0;int32_t now=2,wanted=2,streak=0,hold=0;} state_;   // CostState
};
} // namespace nemi::render
