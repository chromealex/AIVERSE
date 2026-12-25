#include "Renderer3D.h"

namespace aiverse::render {

Renderer3D::CpuMdiPageStats CpuModelBatches::pageStats() const {
    auto stats = cpuMdiPageStats_;
    stats.live = cpuMdiPages_.size();
    for (const auto& [key, entry] : cpuMdiPages_) {
        (void)key;
        if (entry.lifetime.expired()) continue;
        for (size_t phase = 0; phase < 2; ++phase) {
            const auto& feedback = entry.byPass[phase];
            if (feedback.samples >= 8 &&
                feedback.avgUsPerCommand > cpuMdiAdaptiveBudgetUs_) {
                if (phase == 0) ++stats.slowShadow;
                else ++stats.slowOpaque;
            }
        }
    }
    return stats;
}

} // namespace aiverse::render
