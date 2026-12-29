#include "engine/fledge/Call.h"
#include "engine/gfx/GpuPreference.h"
#include "engine/gfx/GpuTier.h"
#include <memory>

namespace nemi::gfx {
using namespace fledge::detail;

bool isWeakMobileGpu(const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_gpu_weak(given(name));
}

bool isMobileGpu(const std::string& name) {
    const SmallMemory memory;
    return nemi_fdg_gpu_mobile(given(name));
}

RayTracingTier rayTracingTierFor(const std::string& name, bool rayTracing, bool bindlessTables) {
    const SmallMemory memory;
    return RayTracingTier(nemi_fdg_gpu_ray_tier(given(name), rayTracing, bindlessTables));
}

int chooseGpu(const std::vector<GpuCandidate>& gpus, GpuPreference pref) {
    std::vector<int32_t> kinds;
    std::vector<int64_t> bytes;
    const auto usable = std::make_unique<bool[]>(gpus.size());
    for (const GpuCandidate& g : gpus) {
        usable[kinds.size()] = g.usable;
        kinds.push_back(int32_t(g.kind));
        bytes.push_back(int64_t(g.memoryBytes));
    }
    const SmallMemory memory;
    return nemi_fdg_gpu_choose(items(std::span(kinds)), items(std::span(bytes)), items(std::span(usable.get(), gpus.size())), int(pref));
}

} // namespace nemi::gfx
