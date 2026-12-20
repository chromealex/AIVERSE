#pragma once
#include "Resonance.h"
#include "engine/compute/GpuReal.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>

namespace aiverse::lib::mechanics::resonance {

namespace detail {
inline std::string source(bool metal, bool exact) {
    return spatial::gpuKernelSource(metal, {{"uint", "samples"}, {"uint", "levels", false}},
        "uvec4 count;", compute::gpuRealFunctions(exact), R"S(
if (i >= p.count.x) return;
uint k = i * 5u;
RT offsetHz = LDR(samples,k);
RT intensity = LDR(samples,k+1u);
RT widthHz = LDR(samples,k+2u);
RT damping = LDR(samples,k+3u);
RT prior = LDR(samples,k+4u);
RT band = rMul(widthHz,widthHz);
RT target = rMul(intensity,rDiv(band,rAdd(band,rMul(offsetHz,offsetHz))));
RT gap = rAbs(rSub(target,prior));
RT change = rMul(gap,damping);
RT least = rDiv(rOne(),rInt(65536));
if (rLt(change,least)) change = least;
RT result = target;
if (rLt(change,gap)) {
    if (rLt(target,prior)) result = rSub(prior,change);
    else result = rAdd(prior,change);
}
STR(levels,i,result);
)S");
}
} // namespace detail

// Device kernel advances the envelope only. Consumers derive threshold edges
// from the committed previous and next levels in their simulation mode.
template<class S = Real> class GpuResonance {
    spatial::GpuKernelSet kernel_;
public:
    static bool appendSample(std::vector<uint32_t>& words, BasicDrive<S> drive, BasicResonator<S> body, S prior) {
        if (!valid(drive, body, prior)) return false;
        // Subtract before float packing so narrow bands retain their small detuning.
        for (auto v : {drive.frequencyHz - body.naturalHz, drive.intensity, body.halfWidthHz, body.damping, prior})
            compute::gpuRealAppend(words, v);
        return true;
    }
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d, 2) && kernel_.initialize(d,
            {{detail::source(true, exact), detail::source(false, exact), 2}}, "RESONANCE envelope");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    bool dispatch(gfx::Device& d, uint32_t count, gfx::BufferHandle samples, gfx::BufferHandle levels) {
        using spatial::gpu_query_detail::bufferFits;
        constexpr size_t bytes = sizeof(uint32_t) * compute::kGpuRealWords<S>;
        if (!count || count > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial()
            || !spatial::gpuBuffersDistinct({samples, levels})
            || !bufferFits(d, samples, count * 5 * bytes) || !bufferFits(d, levels, count * bytes)) return false;
        alignas(16) std::array<uint32_t, 4> params{count};
        return kernel_.encode(d, 0, {samples, levels}, params.data(), sizeof params, count);
    }
};
} // namespace aiverse::lib::mechanics::resonance
