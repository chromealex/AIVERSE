#pragma once
#include "Polaris.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/polaris.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>

namespace nemi::lib::mechanics::polaris {

// Caller owns storage and CPU fallback. Upload via appendPair only. Each result
// occupies three gpuReal values. Keep both buffers alive until the consumer fence.
template<class S = Real> class GpuPolaris {
    spatial::GpuKernelSet kernel_;
public:
    static void appendPair(std::vector<uint32_t>& words, const BasicMagnet<S>& a,
                           const BasicMagnet<S>& b, BasicVec3<S> delta) {
        const auto p = detail::prepare(a, b, delta);
        for (auto v : {p.delta.x, p.delta.y, p.delta.z, p.radius, p.signedLimit, p.responseA, p.responseB})
            compute::gpuRealAppend(words, v);
    }

    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d, 2) && kernel_.initialize(d,
            {compute::polaris::pairForces(exact)}, "POLARIS pairs");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }

    bool dispatch(gfx::Device& d, uint32_t count, gfx::BufferHandle pairs, gfx::BufferHandle forces) {
        using spatial::gpu_query_detail::bufferFits;
        constexpr size_t bytes = sizeof(uint32_t) * compute::kGpuRealWords<S>;
        if (!count || count > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial()
            || !spatial::gpuBuffersDistinct({pairs, forces})
            || !bufferFits(d, pairs, count * 7 * bytes) || !bufferFits(d, forces, count * 3 * bytes)) return false;
        alignas(16) std::array<uint32_t, 4> params{count};
        return kernel_.encode(d, 0, {pairs, forces}, params.data(), sizeof params, count);
    }
};
} // namespace nemi::lib::mechanics::polaris
