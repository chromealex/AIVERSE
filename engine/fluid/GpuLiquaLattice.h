#pragma once
// LIQUA D3Q19 twin. Bind three distinct storage buffers per tick and swap src/dst after dispatch.
#include "LiquaLattice.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/liqua_lattice.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::fluid {

template<class S>
inline std::vector<uint32_t> latticePack(const std::vector<LatticeCell<S>>& cells) {
    std::vector<uint32_t> words;
    words.reserve(cells.size() * 19 * compute::kGpuRealWords<S>);
    for (const auto& cell : cells)
        for (auto v : cell) compute::gpuRealAppend(words, v);
    return words;
}

namespace lattice_detail {
struct alignas(16) Params {
    std::array<uint32_t, 4> shape{};
    std::array<std::array<int32_t, 4>, 19> dirs = kLatticeDirections;
    std::array<std::array<uint32_t, 4>, 3> c{};
};
static_assert(sizeof(Params) == 23 * 16);
} // namespace lattice_detail

template<class S> class GpuLiquaLattice {
    spatial::GpuKernelSet kernel_;
    std::vector<uint32_t> constants_;
public:
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d, 3) && kernel_.initialize(d,
            {compute::liqua_lattice::flow(exact)}, "LIQUA D3Q19");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    bool step(gfx::Device& d, LatticeSize size, S omega,
              gfx::BufferHandle src, gfx::BufferHandle solid, gfx::BufferHandle dst) {
        const uint32_t n = latticeCells(size);
        const size_t bytes = size_t(n) * 19 * compute::kGpuRealWords<S> * sizeof(uint32_t);
        using spatial::gpu_query_detail::bufferFits;
        if (!n || !kernel_.ready(d) || !d.frameSerial() || !(omega > S{} && omega <= S::fromInt(1)) ||
            !spatial::gpuBuffersDistinct({src, solid, dst}) || !bufferFits(d, src, bytes) ||
            !bufferFits(d, dst, bytes) || !bufferFits(d, solid, n * sizeof(uint32_t))) return false;
        lattice_detail::Params p;
        p.shape = {size[0], size[1], size[2], n};
        auto& words = constants_;
        words.clear();
        words.reserve(10);
        for (S v : {omega, S::fromRatio(1,18), S::fromRatio(1,36), S::fromRatio(3,2), S::fromRatio(9,2)})
            compute::gpuRealAppend(words, v);
        for (uint32_t k = 0; k < words.size(); ++k) p.c[k / 4][k % 4] = words[k];
        return kernel_.encode(d, 0, {src, solid, dst}, &p, sizeof p, n);
    }
};

// Optional tracer reads the same pre-step populations as GpuLiquaLattice.
template<class S> class GpuLiquaSmoke {
    spatial::GpuKernelSet kernel_;
public:
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d,4) && kernel_.initialize(d,
            {compute::liqua_lattice::smoke(exact)},"LIQUA tracer");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    bool step(gfx::Device& d, LatticeSize size, gfx::BufferHandle populations,
              gfx::BufferHandle solid, gfx::BufferHandle src, gfx::BufferHandle dst) {
        const uint32_t n = latticeCells(size);
        const size_t bytes = size_t(n)*compute::kGpuRealWords<S>*sizeof(uint32_t);
        using spatial::gpu_query_detail::bufferFits;
        if (!n || !kernel_.ready(d) || !d.frameSerial() ||
            !spatial::gpuBuffersDistinct({populations,solid,src,dst}) ||
            !bufferFits(d,populations,bytes*19) || !bufferFits(d,solid,n*sizeof(uint32_t)) ||
            !bufferFits(d,src,bytes) || !bufferFits(d,dst,bytes)) return false;
        lattice_detail::Params p;
        p.shape = {size[0],size[1],size[2],n};
        return kernel_.encode(d,0,{populations,solid,src,dst},&p,sizeof p,n);
    }
};

} // namespace nemi::fluid
