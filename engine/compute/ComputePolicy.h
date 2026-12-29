// Nemi compute policy: which path (CPU reference or GPU twin) each catalogued algorithm takes, per device.
//
// Modes per algorithm: Cpu, Gpu, or Auto. Auto follows the device's current load: every frame the host passes the
// measured CPU and GPU frame times; the policy estimates each algorithm's cost on both paths (measured while it runs,
// started from the twin bench on this device) and keeps the path that makes the frame shortest. A GPU-bound frame
// therefore moves work to the CPU and a CPU-bound frame moves it to the GPU.
//
// Safety of a switch:
//   - BitExact twins return the CPU's bits, so the path may change between any two calls, in both numeric modes, and
//     each machine may choose differently (the choice is local and never part of simulation state or checksums).
//   - Tolerance / Conservative twins change path only at a safe point the call site names (new request, rebuild,
//     load); until then the current path stays, so a result never jumps visibly in the middle of a sequence.
//   - A call whose result feeds simulation state in the deterministic numeric mode runs on the GPU only when its twin
//     is BitExact.
// Against flapping: a switch needs a clear gain (kMinGainMs and kMinGainRatio of the algorithm's cost) for kConfirmFrames frames in a row and at least kDwellFrames
// frames on the current path. The decisions are in engine/fledge/compute_policy.fdg. When the other path's cost is unknown, a bit-exact twin probes it once every
// kProbeFrames frames (results are identical, so a probe is invisible).
//
// Owned by the host next to its ComputeProfiler; not a global. choose() is thread-safe (atomic reads); endFrame() and
// the setters run on the host thread.
#pragma once
#include "ComputeProfile.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <span>
#include <string_view>

namespace nemi::compute {

enum class ComputeMode : uint8_t { Auto, Cpu, Gpu };
enum class SwitchReason : uint8_t { Mode, GpuUnavailable, GpuBound, CpuBound, Faster, Probe, ProbeDone, Thermal };

inline constexpr std::string_view computeModeName(ComputeMode m) {
    return m == ComputeMode::Cpu ? "cpu" : m == ComputeMode::Gpu ? "gpu" : "auto";
}
inline constexpr std::string_view switchReasonName(SwitchReason r) {
    switch (r) {
        case SwitchReason::Mode: return "mode";
        case SwitchReason::GpuUnavailable: return "gpu-unavailable";
        case SwitchReason::GpuBound: return "gpu-bound";
        case SwitchReason::CpuBound: return "cpu-bound";
        case SwitchReason::Faster: return "faster";
        case SwitchReason::Probe: return "probe";
        case SwitchReason::ProbeDone: return "probe-done";
        case SwitchReason::Thermal: return "thermal";
    }
    return "mode";
}

// Host-measured load of the frame that just ended. budgetMs: the frame time the host aims for (e.g. 16.7).
struct ComputeLoad {
    double cpuFrameMs = 0, gpuFrameMs = 0, budgetMs = 16.7;
    bool thermalThrottled = false;   // platform thermal state serious/critical: GPU costs are weighted up
};

// What a call site knows about this call.
struct ComputeCall {
    uint32_t elements = 0;           // input size (points, cells, agents...), for cost scaling; 0 = typical
    bool safePoint = false;          // a Tolerance/Conservative twin may change path here
    bool feedsSimulation = false;    // result enters simulation state
};

struct ComputeSwitch {
    uint64_t frame = 0;
    float cpuMs = 0, gpuMs = 0;      // estimated per-call costs at the decision (GPU = max of GPU timeline and host wait)
    uint16_t twin = 0;
    ComputePath from = ComputePath::Cpu, to = ComputePath::Cpu;
    SwitchReason reason = SwitchReason::Mode;
};

class ComputePolicy {
public:
    static constexpr uint32_t kConfirmFrames = 8, kDwellFrames = 60, kProbeFrames = 600;   // as in compute_policy.fdg
    static constexpr size_t kLogSize = 64;

    ComputePolicy() {
        for (size_t i = 0; i < kComputeTwinCount; ++i) twins_[i].live = computeTwins()[i].switchableLive();
    }
    ComputePolicy(const ComputePolicy&) = delete;
    ComputePolicy& operator=(const ComputePolicy&) = delete;

    // Host setup. A twin is GPU-capable only after the host confirmed its kernels run on this device.
    void setGpuAvailable(int twin, bool available) {
        if (!valid(twin)) return;
        const TwinInfo& info = computeTwins()[size_t(twin)];
        twins_[size_t(twin)].gpuAvailable = available && info.hasGpu();
        apply(twin);
    }
    void setMode(int twin, ComputeMode mode) {
        if (!valid(twin)) return;
        twins_[size_t(twin)].mode = mode;
        apply(twin);
    }
    void setAllModes(ComputeMode mode) { for (int i = 0; i < int(kComputeTwinCount); ++i) setMode(i, mode); }
    void setDeterministic(bool on) { deterministic_ = on; }

    // Start-up estimate on this device, e.g. from runTwinBench: per-call costs at `elements`.
    void seed(int twin, uint32_t elements, double cpuMs, double gpuMs) {
        if (!valid(twin) || elements == 0) return;
        Twin& t = twins_[size_t(twin)];
        if (cpuMs > 0) t.cpu = cpuMs / elements;
        if (gpuMs > 0) t.gpu = gpuMs / elements;
        uint32_t none = 0;   // until a call reports its size, decide at the seeded size
        calls_[size_t(twin)].elements.compare_exchange_strong(none, elements, std::memory_order_relaxed);
    }

    ComputeMode mode(int twin) const { return valid(twin) ? twins_[size_t(twin)].mode : ComputeMode::Cpu; }
    bool gpuAvailable(int twin) const { return valid(twin) && twins_[size_t(twin)].gpuAvailable; }
    ComputePath current(int twin) const {
        return valid(twin) ? ComputePath(calls_[size_t(twin)].path.load(std::memory_order_relaxed)) : ComputePath::Cpu;
    }
    // Estimated per-element costs (ms), 0 when unknown.
    double cpuCostPerElement(int twin) const { return valid(twin) ? twins_[size_t(twin)].cpu : 0; }
    double gpuCostPerElement(int twin) const { return valid(twin) ? twins_[size_t(twin)].gpu : 0; }
    // Input size of the last call (or the seeded size), 0 when the algorithm was never called nor seeded.
    uint32_t lastElements(int twin) const { return valid(twin) ? calls_[size_t(twin)].elements.load(std::memory_order_relaxed) : 0; }

    // Path for one call (any thread). Applies the switch-safety rules to the path the policy wants.
    ComputePath choose(int twin, const ComputeCall& call = {}) {
        if (!valid(twin)) return ComputePath::Cpu;
        Call& t = calls_[size_t(twin)];
        const TwinInfo& info = computeTwins()[size_t(twin)];
        if (call.feedsSimulation && deterministic_ && info.check != TwinCheck::BitExact) return ComputePath::Cpu;
        if (call.elements) t.elements.store(call.elements, std::memory_order_relaxed);
        const auto want = ComputePath(t.path.load(std::memory_order_relaxed));
        const auto running = ComputePath(t.running.load(std::memory_order_relaxed));
        if (want == running) return running;
        if (info.switchableLive() || call.safePoint || twins_[size_t(twin)].mode != ComputeMode::Auto) {
            t.running.store(uint8_t(want), std::memory_order_relaxed);
            return want;
        }
        return running;   // wait for a safe point
    }
    // The path the last choose() call actually used (differs from current() while a switch waits for a safe point).
    ComputePath running(int twin) const {
        return valid(twin) ? ComputePath(calls_[size_t(twin)].running.load(std::memory_order_relaxed)) : ComputePath::Cpu;
    }

    // Host thread, once per frame, after profiler.endFrame(): learns costs from the profiler's last frame and its
    // resolved GPU samples, then re-decides every Auto algorithm. The profiler must be monitoring (setMonitoring).
    void endFrame(ComputeProfiler& profiler, const ComputeLoad& load);

    // Last switches, oldest first.
    std::vector<ComputeSwitch> switches() const {
        std::vector<ComputeSwitch> out;
        const size_t count = size_t(counts_[1]), n = std::min(count, kLogSize);
        for (size_t k = 0; k < n; ++k) out.push_back(log_[(count - n + k) % kLogSize]);
        return out;
    }
    uint64_t frame() const { return uint64_t(counts_[0]); }

private:
    // ComputeTwin of compute_policy.fdg. Milliseconds are for one element; 0: not known.
    struct Twin {
        double cpu = 0, gpu = 0, gpuHost = 0;
        int64_t switched = 0, probed = 0, elements = 0;   // frames of the last change and probe
        int32_t confirm = 0;
        ComputeMode mode = ComputeMode::Auto;
        ComputePath path = ComputePath::Cpu, probeReturn = ComputePath::Cpu;
        bool gpuAvailable = false, live = false, probing = false;
    };
    // What choose() reads and writes on any thread.
    struct Call {
        std::atomic<uint8_t> path{0}, running{0};
        std::atomic<uint32_t> elements{0};
    };
    static bool valid(int twin) { return twin >= 0 && size_t(twin) < kComputeTwinCount; }
    void apply(int twin);   // a new mode or availability

    std::array<Twin, kComputeTwinCount> twins_{};
    std::array<Call, kComputeTwinCount> calls_{};
    std::array<ComputeSwitch, kLogSize> log_{};
    std::array<int64_t, 2> counts_{};   // frames, switches
    bool deterministic_ = false;
};

// What a host hands to its call sites: both may be null (then every call runs the CPU reference, unmeasured).
struct ComputeContext {
    ComputeProfiler* profiler = nullptr;
    ComputePolicy* policy = nullptr;
    ComputePath choose(int twin, const ComputeCall& call = {}) const {
        return policy ? policy->choose(twin, call) : ComputePath::Cpu;
    }
};

}  // namespace nemi::compute
