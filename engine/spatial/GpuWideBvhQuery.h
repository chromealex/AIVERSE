#pragma once
#include "GpuGridQuery.h"
#include "GpuQuantizedBvhTypes.h"

namespace nemi::spatial {
// Trusted immutable CPU- or GPU-built packet. The kernel checks visited ranges and
// escape links; it does not certify partition completeness or containment.
// Caller owns buffers and leases through the last consumer fence.
// Output/counter ABI is identical to GpuGridQuery. invalidPacket != 0
// means the consumer must ignore the compacted list and take a safe fallback.
struct GpuWideBuffers {
    gfx::BufferHandle nodes{},entries{},indices{},counters{};
};
template<bool Quantized=false>
class BasicGpuWideBvhQuery {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d);
    bool dispatch(gfx::Device& d,const GpuWideBuffers& b,const GpuWideParams& p);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

using GpuWideBvhQuery=BasicGpuWideBvhQuery<false>;
using GpuQuantizedBvhQuery=BasicGpuWideBvhQuery<true>;

} // namespace nemi::spatial
