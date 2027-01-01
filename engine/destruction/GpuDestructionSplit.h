#pragma once
// SHATTER D5: GPU twin of the runtime Voronoi split (engine/destruction/Split.h) on Metal, Vulkan and GLES 3.1 compute
// (engine/compute/shaders/fracture_cells.fdg). Pass 1 labels every grid sample with its nearest site; pass 2 accumulates the cell
// statistics with integer atomics (count, min/max sample index, bottom flag, shared faces). Integer arithmetic and
// order independent atomics, so labels, cells and contacts are bit-identical to splitReference (catalog BitExact).
#include "engine/destruction/Split.h"
#include "engine/compute/shaders/generated/fracture_cells.h"
#include "engine/spatial/GpuQuery.h"
#include <array>

namespace nemi::destruction {

struct alignas(16) GpuSplitParams {
    std::array<std::uint32_t, 4> info{};   // grid, site count, 0, 0
    std::array<std::int32_t, 4> weight{};  // x, y, z weights (1..256), 0
};
static_assert(sizeof(GpuSplitParams) == 32);

// Caller-owned storage buffers, nonaliasing. `cells` must start as the reference's initial value (count 0, lo
// 0xffffffff, hi 0, bottom 0 per cell) and `contacts` as zeros; split() does not clear them.
struct GpuSplitBuffers {
    gfx::BufferHandle sites;     // int4 per site
    gfx::BufferHandle labels;    // uint per sample
    gfx::BufferHandle cells;     // kSplitCellWords uint per site
    gfx::BufferHandle contacts;  // sites^2 uint
};

class GpuDestructionSplit {
    std::array<gfx::ComputeHandle, 2> kernels_{};
    gfx::Device* owner_ = nullptr;

public:
    GpuDestructionSplit() = default;
    GpuDestructionSplit(const GpuDestructionSplit&) = delete;
    GpuDestructionSplit& operator=(const GpuDestructionSplit&) = delete;
    static bool supported(const gfx::Device& d) {
        return spatial::GpuFlatQuery::supported(d) &&
               (d.info().backend != gfx::Backend::GLES3 || d.supportsGlesComputeResources(3, 0));
    }
    bool initialize(gfx::Device& d) {
        if ((owner_ && owner_ != &d) || !supported(d)) return false;
        if (owner_ == &d && kernels_[1].valid()) return true;
        owner_ = &d;
        const compute::Kernel kernels[] = {compute::fracture_cells::label(), compute::fracture_cells::measure()};
        for (int k = 0; k < 2; ++k) {
            kernels_[k] = spatial::gpu_query_detail::createKernel(d, kernels[k], "SHATTER split");
            if (!kernels_[k].valid()) {
                shutdown(d);
                return false;
            }
        }
        return true;
    }
    bool split(gfx::Device& d, const GpuSplitBuffers& b, const SplitInput& in) {
        using spatial::gpu_query_detail::bufferFits;
        if (owner_ != &d || !d.frameSerial() || !kernels_[1].valid() || !validSplitInput(in)) return false;
        const gfx::BufferHandle all[] = {b.sites, b.labels, b.cells, b.contacts};
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < i; ++j)
                if (all[i] == all[j]) return false;
        const std::uint32_t n = in.grid * in.grid * in.grid, sc = static_cast<std::uint32_t>(in.sites.size());
        if (!bufferFits(d, b.sites, std::size_t(sc) * 16) || !bufferFits(d, b.labels, std::size_t(n) * 4) ||
            !bufferFits(d, b.cells, std::size_t(sc) * kSplitCellWords * 4) || !bufferFits(d, b.contacts, std::size_t(sc) * sc * 4))
            return false;
        GpuSplitParams p{};
        p.info = {in.grid, sc, 0, 0};
        p.weight = {in.weight[0], in.weight[1], in.weight[2], 0};
        for (int k = 0; k < 2; ++k) {
            if (!d.beginCompute(kernels_[k])) return false;
            if (k == 0) {
                d.setComputeBuffer(0, b.sites);
                d.setComputeBuffer(1, b.labels);
            } else {
                d.setComputeBuffer(0, b.labels);
                d.setComputeBuffer(1, b.cells);
                d.setComputeBuffer(2, b.contacts);
            }
            d.setComputeUniforms(&p, sizeof p);
            const bool ok = d.dispatchChecked(n);
            d.endCompute();
            if (!ok) return false;
        }
        return true;
    }
    void shutdown(gfx::Device& d) {
        if (owner_ != &d) return;
        for (auto& k : kernels_) {
            if (k.valid()) d.destroyCompute(k);
            k = {};
        }
        owner_ = nullptr;
    }
};

}  // namespace nemi::destruction
