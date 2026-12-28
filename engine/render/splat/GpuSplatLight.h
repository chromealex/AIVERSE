// GPU twin `render.splat_light` (Vulkan, GLES 3.1, Metal from one body) of the splat light probe lanes
// splatLightLane() (SplatLight.h): thread `lane` sums splats lane, lane + lanes, ... exactly like the CPU lane and
// writes 4 vec4; finishSplatLight() adds the lanes on the host. Check: Tolerance (baked data), bound in SplatLight.h.
#pragma once
#include "SplatLight.h"
#include "engine/compute/shaders/generated/splats.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::render::splat {

// src: SplatProxySource per splat; colours: vec4 per splat (packSplatLightColours); lanes: info.y * 64 bytes.
class GpuSplatLight {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::splats::light()}, "GPU splat light probe");
    }
    bool dispatch(gfx::Device& d, gfx::BufferHandle src, gfx::BufferHandle colours, gfx::BufferHandle lanes,
                  const SplatLightUniforms& u) {
        const uint32_t n = u.info[0], l = u.info[1];
        if (!set_.ready(d) || !d.frameSerial() || !n || !l || l > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({src, colours, lanes})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, src, size_t(n) * sizeof(SplatProxySource)) || !bufferFits(d, colours, size_t(n) * 16) ||
            !bufferFits(d, lanes, size_t(l) * 64)) return false;
        return set_.encode(d, 0, {src, colours, lanes}, &u, sizeof u, l);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::render::splat
