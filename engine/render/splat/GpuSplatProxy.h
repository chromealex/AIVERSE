// GPU twin `render.splat_proxy` (Vulkan, GLES 3.1, Metal from one body) of the splat proxy scatter
// buildSplatProxyCpu() (SplatProxy.h): one thread per splat computes its cell and top exactly like splatProxyCell()
// and scatters with atomic_max (top) and atomic_add (count). Check: Tolerance (baked data; see SplatProxy.h for the
// stated bound). Use it for big scans (millions of splats) when baking the proxy at import or in Studio;
// finishSplatProxy() then runs on the read-back grid.
#pragma once
#include "SplatProxy.h"
#include "engine/compute/shaders/generated/splats.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::render::splat {

// src: SplatProxySource per splat; top / count: nx*nz uints, zeroed by the caller before the first dispatch.
class GpuSplatProxy {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::splats::cells()}, "GPU splat proxy");
    }
    bool dispatch(gfx::Device& d, gfx::BufferHandle src, gfx::BufferHandle top, gfx::BufferHandle count,
                  const SplatProxyUniforms& u) {
        const uint32_t n = u.info[0];
        const size_t cells = size_t(u.info[1]) * u.info[2];
        if (!set_.ready(d) || !d.frameSerial() || !n || n > spatial::kMaxGpuQueryEntries || !cells ||
            !spatial::gpuBuffersDistinct({src, top, count})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, src, size_t(n) * sizeof(SplatProxySource)) || !bufferFits(d, top, cells * 4) ||
            !bufferFits(d, count, cells * 4)) return false;
        return set_.encode(d, 0, {src, top, count}, &u, sizeof u, n);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::render::splat
