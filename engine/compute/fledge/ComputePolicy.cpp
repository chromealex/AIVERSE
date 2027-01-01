#include "engine/compute/ComputeRuntime.h"
#include "engine/fledge/Call.h"

namespace nemi::compute {
using namespace fledge::detail;

static_assert(sizeof(TwinFrameStats) == sizeof(::ComputeStats) && offsetof(TwinFrameStats, readbackBytes) == offsetof(::ComputeStats, readback) &&
              offsetof(TwinFrameStats, gpuUntimed) == offsetof(::ComputeStats, gpu_untimed));
static_assert(sizeof(ComputeSwitch) == sizeof(::ComputeSwitch) && offsetof(ComputeSwitch, reason) == offsetof(::ComputeSwitch, reason));

std::array<TwinFrameStats, kComputeTwinCount> ComputeProfiler::totals() const {
    std::array<TwinFrameStats, kComputeTwinCount> sum{};
    const SmallMemory memory;
    for (const ComputeFrame& f : frames_) nemi_fdg_compute_add(items(std::span(sum)), items(std::span(f.twins)));
    return sum;
}

void ComputePolicy::apply(int twin) {
    static_assert(sizeof(Twin) == sizeof(::ComputeTwin) && offsetof(Twin, confirm) == offsetof(::ComputeTwin, confirm) &&
                  offsetof(Twin, probing) == offsetof(::ComputeTwin, probing));
    Twin& t = twins_[size_t(twin)];
    Call& c = calls_[size_t(twin)];
    t.elements = c.elements.load(std::memory_order_relaxed);
    const SmallMemory memory;
    nemi_fdg_compute_apply(items(std::span(twins_)), items(std::span(log_)), items(std::span(counts_)), twin);
    c.path.store(uint8_t(t.path), std::memory_order_relaxed);
}

void ComputePolicy::endFrame(ComputeProfiler& profiler, const ComputeLoad& load) {
    const auto gpu = profiler.takeGpuSamples();
    for (size_t i = 0; i < kComputeTwinCount; ++i) twins_[i].elements = calls_[i].elements.load(std::memory_order_relaxed);
    const int64_t switches = counts_[1];
    const SmallMemory memory;
    nemi_fdg_compute_frame(items(std::span(twins_)), items(std::span(log_)), items(std::span(counts_)), items(std::span(profiler.lastFrame().twins)),
                           items(std::span(gpu)), load.cpuFrameMs, load.gpuFrameMs, load.thermalThrottled);
    if (switches == counts_[1]) return;
    for (size_t i = 0; i < kComputeTwinCount; ++i) calls_[i].path.store(uint8_t(twins_[i].path), std::memory_order_relaxed);
}

void ComputeRuntime::average(HistoryFrame& h) {
    const SmallMemory memory;
    nemi_fdg_compute_averages(items(std::span(profiler_.lastFrame().twins)), items(std::span(seen_)),
                              {averageMs_[0].data(), int64_t(2 * averageMs_.size())}, {&h.computeCpuMs, 2});
}

} // namespace nemi::compute
