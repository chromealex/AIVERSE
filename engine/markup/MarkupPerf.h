#pragma once
// MARKUP Stage 8A: performance frame ("why is it slow here"). Bounded snapshot
// of the marked frame's existing renderer statistics: Renderer3D CPU render
// sections and draw calls of the same paused frame, plus the device's opt-in
// GPU pass timeline (gfx::Device::takeGpuPassTimeline) for exactly that frame
// serial when the backend supports it. Region contributors come from the
// GPU pixel ownership report (pixels and replayed opaque draws per entity).
// No new profiler, no stall; unsupported data is reported as unavailable.
#include <algorithm>
#include <cstdint>
#include <cmath>
#include <cstddef>
#include <optional>
#include <string>
#include <vector>

namespace nemi::markup {

// Local clip diagnostics: payload and host wall times only; not GPU timings,
// process RSS, or a release-performance comparison. No allocations or new readbacks.
struct ClipPerfCounters {
    std::uint64_t requested=0,accepted=0,rejected=0,timedOut=0;
    std::size_t peakReadbackBytes=0,peakRingBytes=0;
    double lastReadbackMs=0,lastDownscaleMs=0,peakDownscaleMs=0;
    void request() noexcept {++requested;}
    void timeout() noexcept {++timedOut;}
    void reject() noexcept {++rejected;}
    void complete(std::size_t readbackBytes,double readbackMs,double downscaleMs,
                  std::size_t ringBytes,bool stored) noexcept {
        if(stored)++accepted;else ++rejected;
        peakReadbackBytes=std::max(peakReadbackBytes,readbackBytes);
        peakRingBytes=std::max(peakRingBytes,ringBytes);
        if(std::isfinite(readbackMs)&&readbackMs>=0)lastReadbackMs=readbackMs;
        if(std::isfinite(downscaleMs)&&downscaleMs>=0){
            lastDownscaleMs=downscaleMs;peakDownscaleMs=std::max(peakDownscaleMs,downscaleMs);
        }
    }
};

struct PerfEntry { std::string label; double ms=0; };
struct PerfFrame {
    static constexpr std::size_t MaxEntries=64, MaxLabel=64;
    std::uint64_t serial=0;
    std::string backend;
    std::vector<PerfEntry> cpu;    // Renderer3D render sections, this frame
    std::uint32_t drawCalls=0;
    bool gpuAvailable=false;
    double gpuFrameMs=0;           // first encoder start .. last encoder end
    std::uint32_t gpuEncoders=0,gpuDropped=0;
    std::vector<PerfEntry> gpu;    // per label, summed encoder time (overlap possible)
};

std::string perfLabel(const char* s);
// Merge same-label entries and keep the most expensive within the cap.
std::vector<PerfEntry> perfAggregate(const std::vector<PerfEntry>& in);

std::string perfReport(const PerfFrame& f);

} // namespace nemi::markup
