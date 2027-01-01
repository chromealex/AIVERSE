#pragma once
#include "GpuCandidateMaskTypes.h"
#include "GpuQuery.h"

namespace nemi::spatial {

class GpuCandidateMask {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d);
    // Same-frame ordered compute; all inputs and output borrowed until
    // last consumer completes. False may leave partial GPU work queued.
    bool dispatch(gfx::Device& d,gfx::BufferHandle indices,gfx::BufferHandle counters,
                  gfx::BufferHandle mask,uint32_t count);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
