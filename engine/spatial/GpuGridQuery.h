#pragma once
#include "GpuGridTypes.h"
#include "GpuQuery.h"

namespace nemi::spatial {

// All GPU buffers are caller-owned, immutable packet buffers must originate
// from buildGpuGrid for the same snapshot. The range checks detect obvious
// malformed packets but cannot prove a partition or conservative cell union.
// Counters: produced, invalidBounds, invalidPacket, testedEntries.
// If invalidPacket != 0 the result must not be used; use flat/CPU fallback.
struct GpuGridBuffers {
    gfx::BufferHandle blocks{},entries{},indices{},counters{};
};

class GpuGridQuery {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d);
    bool dispatch(gfx::Device& d,const GpuGridBuffers& b,const GpuGridParams& p);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
