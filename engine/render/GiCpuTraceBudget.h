// CPU dynamic GI update governor for GLES3/WebGL2 and Vulkan devices without
// compute-storage support. Keeps the ray tracer bounded by BOTH the host's
// configured maximum probe batch and the observed CPU cost. The caller can
// still supply an explicit budget via GiDynamicRuntime::update().
// This is presentation scheduling, never authoritative world/game state. The code is Fledge: engine/fledge/gi_lattice.fdg.
#pragma once
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace nemi::render {

class GiCpuTraceBudget {
public:
    // A small default suitable for an opt-in mobile fallback. Quality is not
    // implicitly enabled; users must explicitly bind a dynamic GI overlay.
    static constexpr double kDefaultTargetMs=1.25;
    static constexpr size_t kDefaultMaxProbes=4;

    void configure(double targetMilliseconds=kDefaultTargetMs,
                   size_t maxProbes=kDefaultMaxProbes) {
        if (!std::isfinite(targetMilliseconds) || targetMilliseconds<=0 ||
            targetMilliseconds>1000 || maxProbes==0 || maxProbes>1024)
            throw std::invalid_argument("invalid CPU GI trace budget");
        targetMs_=targetMilliseconds;
        maxProbes_=maxProbes;
        costPerProbeMs_=0; // fresh device/scene; do not inherit stale performance data
    }

    double targetMs() const { return targetMs_; }
    size_t maxProbes() const { return maxProbes_; }
    double estimatedProbeMs() const { return costPerProbeMs_; }

    // One probe at least, even if it costs more than the frame has.
    size_t choose(size_t pending) const;

    // Wall time includes CPU ray tracing and RHI atlas upload. Never infer
    // Vulkan/Metal GPU time from these CPU timings.
    void observe(size_t claimed,double elapsedMilliseconds);

private:
    double targetMs_=kDefaultTargetMs;
    size_t maxProbes_=kDefaultMaxProbes;
    double costPerProbeMs_=0;
};

} // namespace nemi::render
