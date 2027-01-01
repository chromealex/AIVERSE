#pragma once
#include "Resonance.h"
#include "engine/compute/GpuReal.h"
#include "engine/compute/shaders/generated/resonance.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>

namespace nemi::lib::mechanics::resonance {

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
    static bool appendLink(std::vector<uint32_t>& words, BasicLink<S> link) {
        if (!valid(link)) return false;
        for (auto v : {link.incoming,link.retention,link.integrity,S::fromInt(1+link.children)})
            compute::gpuRealAppend(words,v);
        return true;
    }
    bool initialize(gfx::Device& d) {
        constexpr bool exact = compute::kGpuRealDeterministic<S>;
        return spatial::gpuKernelSupported(d, 2) && kernel_.initialize(d,
            {compute::resonance::levels(exact)}, "RESONANCE envelope");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    bool dispatch(gfx::Device& d, uint32_t count, gfx::BufferHandle samples, gfx::BufferHandle levels) {
        return encode(d,count,samples,levels,false);
    }
    bool dispatchLinks(gfx::Device& d, uint32_t count, gfx::BufferHandle links, gfx::BufferHandle energies) {
        return encode(d,count,links,energies,true);
    }
private:
    bool encode(gfx::Device& d, uint32_t count, gfx::BufferHandle samples, gfx::BufferHandle levels, bool links) {
        using spatial::gpu_query_detail::bufferFits;
        constexpr size_t bytes = sizeof(uint32_t) * compute::kGpuRealWords<S>;
        if (!count || count > spatial::kMaxGpuQueryEntries || !kernel_.ready(d) || !d.frameSerial()
            || !spatial::gpuBuffersDistinct({samples, levels})
            || !bufferFits(d, samples, count * (links ? 4 : 5) * bytes) || !bufferFits(d, levels, count * bytes)) return false;
        alignas(16) std::array<uint32_t, 4> params{count,uint32_t(links)};
        return kernel_.encode(d, 0, {samples, levels}, params.data(), sizeof params, count);
    }
};
} // namespace nemi::lib::mechanics::resonance
