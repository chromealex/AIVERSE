// GPU twin of the splat projection (catalog id render.splat_project, CPU reference
// engine/render/splat/SplatProject.h). engine/compute/shaders/splat_view.fdg. Float presentation output, compared with the CPU reference by tolerance:
// centre/conic/radius/depth within a relative 1e-4 (radius may round up one pixel), colour bytes
// within 1, keys within 1 step, visibility identical except at the thresholds.
// The (key, index) pairs feed engine/spatial/GpuRadixSort.h (16 key bits), whose stable order is
// the CPU std::stable_sort order for equal keys.
#pragma once

#include "SplatProject.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/splat_view.h"
#include "engine/gfx/Gfx.h"
#include "engine/spatial/GpuQuery.h"
#include "engine/spatial/GpuRadixSort.h"

namespace nemi::render::splat {
// Caller-owned storage buffers for one cloud and one view.
struct GpuSplatBuffers {
    gfx::BufferHandle records{};     // SplatGpuRecord[count]
    gfx::BufferHandle sh{};          // float[count * SH floats per splat] (>= 1 float)
    gfx::BufferHandle projected{};   // SplatProjected[count]
    gfx::BufferHandle keysA{}, keysB{};   // SplatSortKey[count], radix ping-pong
    gfx::BufferHandle radixScratch{};     // spatial::gpuRadixScratchBytes(count)
};

class GpuSplatProject {
public:
    GpuSplatProject() = default;
    GpuSplatProject(const GpuSplatProject&) = delete;
    GpuSplatProject& operator=(const GpuSplatProject&) = delete;

    static bool supported(const gfx::Device& d) { return spatial::GpuRadixSort::supported(d); }
    bool initialize(gfx::Device& d) {
        if ((owner_ && owner_ != &d) || !supported(d)) return false;
        if (owner_ == &d && kernel_.valid()) return true;
        owner_ = &d;
        kernel_ = compute::createPipeline(d, compute::splat_view::projectSplats(), "Splat projection");
        gather_ = compute::createPipeline(d, compute::splat_view::putInOrder(), "Splat draw-order gather");
        if (!kernel_.valid() || !gather_.valid() || !radix_.initialize(d)) { shutdown(d); return false; }
        return true;
    }
    // Encodes projection then the 16-bit stable radix sort. `sorted` receives keysA or keysB.
    // Encoding only; false means the caller falls back to the CPU path for this frame.
    bool projectAndSort(gfx::Device& d, const GpuSplatBuffers& b, const SplatViewParams& p, gfx::BufferHandle& sorted) {
        sorted = {};
        const uint32_t n = p.info[0];
        using spatial::gpu_query_detail::bufferFits;
        if (owner_ != &d || !kernel_.valid() || !n || !d.frameSerial() ||
            !bufferFits(d, b.records, size_t(n) * sizeof(SplatGpuRecord)) ||
            !bufferFits(d, b.sh, std::max<size_t>(size_t(n) * p.info[2], 1) * sizeof(float)) ||
            !bufferFits(d, b.projected, size_t(n) * sizeof(SplatProjected)) ||
            !bufferFits(d, b.keysA, size_t(n) * sizeof(SplatSortKey)))
            return false;
        if (!d.beginCompute(kernel_)) return false;
        d.setComputeBuffer(0, b.records); d.setComputeBuffer(1, b.sh);
        d.setComputeBuffer(2, b.projected); d.setComputeBuffer(3, b.keysA);
        d.setComputeUniforms(&p, sizeof p);
        const bool ok = d.dispatchChecked(n);
        d.endCompute();
        if (!ok) return false;
        return radix_.sort(d, b.keysA, b.keysB, b.radixScratch, n, kSplatKeyBits, sorted);
    }
    // Encodes the gather of `count` projected records into draw order (back to front). `out` holds
    // count SplatProjected records; rows of the draw texture follow each other without padding.
    bool gather(gfx::Device& d, gfx::BufferHandle projected, gfx::BufferHandle sorted, gfx::BufferHandle out,
                uint32_t count) {
        using spatial::gpu_query_detail::bufferFits;
        if (owner_ != &d || !gather_.valid() || !count || !d.frameSerial() ||
            !bufferFits(d, projected, size_t(count) * sizeof(SplatProjected)) ||
            !bufferFits(d, sorted, size_t(count) * sizeof(SplatSortKey)) ||
            !bufferFits(d, out, size_t(count) * sizeof(SplatProjected)))
            return false;
        const uint32_t info[4] = {count, 0u, 0u, 0u};
        if (!d.beginCompute(gather_)) return false;
        d.setComputeBuffer(0, projected); d.setComputeBuffer(1, sorted); d.setComputeBuffer(2, out);
        d.setComputeUniforms(info, sizeof info);
        const bool ok = d.dispatchChecked(count);
        d.endCompute();
        return ok;
    }
    void shutdown(gfx::Device& d) {
        if (owner_ != &d) return;
        if (kernel_.valid()) d.destroyCompute(kernel_);
        if (gather_.valid()) d.destroyCompute(gather_);
        kernel_ = {}; gather_ = {};
        radix_.shutdown(d);
        owner_ = nullptr;
    }
private:
    gfx::ComputeHandle kernel_{}, gather_{};
    spatial::GpuRadixSort radix_;
    gfx::Device* owner_ = nullptr;
};

} // namespace nemi::render::splat
