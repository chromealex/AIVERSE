#pragma once
#include "GpuComputeKernel.h"
#include "GpuQueryTypes.h"
#include "engine/gfx/Gfx.h"

namespace nemi::spatial {

// Caller-owned RHI buffers: no extra scene authority or GPU-to-CPU readback.
// All handles must be live storage buffers, nonaliasing, retained until the
// last consumer fence. Use distinct outputs/counters per in-flight query.
struct GpuQueryBuffers {
    gfx::BufferHandle bounds{}, indices{}, counters{};
};

class GpuFlatQuery {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d);
    // Record reset then query in the current ordered frame, outside render
    // encoders. True means encoding accepted, NOT GPU completion. False
    // invalidates this submission: use CPU fallback and do not consume output.
    bool dispatch(gfx::Device& d,const GpuQueryBuffers& b,const GpuQueryParams& p);
    // Caller settles submitted work before shutdown, as with other RHI owners.
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
