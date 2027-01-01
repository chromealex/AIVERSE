// FUR undercoat compute twin. One vec4 per texel, max absolute error 0.002
// per component vs furTexel. This kernel is for baking only.
#pragma once
#include "Fur.h"
#include "engine/compute/shaders/generated/fur.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::modeling {
class GpuFur {
    spatial::GpuKernelSet kernels_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 1); }
    bool initialize(gfx::Device& d) {
        return supported(d) && kernels_.initialize(d, {compute::fur::undercoat()}, "FUR undercoat");
    }
    bool bake(gfx::Device& d, gfx::BufferHandle output, const FurTile& tile) {
        if (!kernels_.ready(d) || !d.frameSerial() || !validFurTile(tile)) return false;
        const uint32_t count = tile.size * tile.size;
        return spatial::gpu_query_detail::bufferFits(d, output, count * sizeof(FurSample)) &&
               kernels_.encode(d, 0, {output}, &tile, sizeof tile, count);
    }
    void shutdown(gfx::Device& d) { kernels_.shutdown(d); }
};
} // namespace nemi::modeling
