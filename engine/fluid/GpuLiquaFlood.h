#pragma once
#include "LiquaFlood.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/liqua_flood.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::fluid {
namespace flood_detail {
struct alignas(16) Params {
    std::array<uint32_t, 4> count{};
    std::array<std::array<uint32_t, 4>, 3> c{};
};

} // namespace flood_detail

template<class S> class GpuLiquaFlood {
    spatial::GpuKernelSet kernel_;
public:
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d, 2) && kernel_.initialize(d,
            {compute::liqua_flood::inside(exact)}, "LIQUA flood");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    // Packed world-coordinate triples. The output is one uint per particle.
    bool classify(gfx::Device& d, uint32_t n, BasicVec3<S> lo, BasicVec3<S> hi,
                  gfx::BufferHandle xyz, gfx::BufferHandle dst) {
        using spatial::gpu_query_detail::bufferFits;
        if (!n || n > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial() ||
            !spatial::gpuBuffersDistinct({xyz, dst}) || !bufferFits(d, xyz, size_t(n)*12*compute::kGpuRealWords<S>) ||
            !bufferFits(d, dst, size_t(n)*4)) return false;
        flood_detail::Params p;
        p.count[0] = n;
        std::vector<uint32_t> words;
        for (auto v : {lo.x,lo.y,lo.z,hi.x,hi.y,hi.z}) compute::gpuRealAppend(words, v);
        for (size_t j = 0; j < words.size(); ++j) p.c[j/4][j%4] = words[j];
        return kernel_.encode(d, 0, {xyz,dst}, &p, sizeof p, n);
    }
};
} // namespace nemi::fluid
