// GPU twin `voice.denoise` (Vulkan, GLES 3.1, Metal from one body) of the noise suppressor's per-bin update
// denoiseHops() (VoiceDsp.h): minimum-statistics noise tracking plus the decision-directed Wiener gain.
//
// One thread owns one (stream, bin) pair and runs `hops` consecutive hops of it in order, so the recursive state
// (noise floor, smoothed power, previous gain and a posteriori SNR) stays on the thread exactly as on the CPU. The
// FFTs stay outside: the caller supplies |X|^2 per hop (scaled as NoiseSuppressor does) and applies the returned gains.
// Use: batches of many streams at once (a server-side or offline cleanup of recordings, Studio previews of the
// suppressor on clips, a relay that denoises for listeners). The client's own microphone stays on the CPU path:
// one speaker is 513 bins per 32 ms hop, far below the cost of a GPU round trip.
//
// Check: Tolerance (float, presentation only, never in the simulation). The floor gain 10^(-strengthDb/20) is computed
// on the host with the same float pow as the CPU, the kernel uses only + * / min max. Stated bound, checked by
// tests/render/compute_gpu_voice_fixture.h after 64 hops on mixed noise/speech powers: max |gain error| <= 1e-4 and
// max relative state error <= 1e-3 (division is correctly rounded on lavapipe; Metal/mobile may differ by ulps).
#pragma once
#include "VoiceDsp.h"
#include "engine/compute/shaders/generated/voice_noise.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <cmath>
#include <optional>
#include <span>
#include <vector>

namespace nemi::voice {

// State of one bin as a vec4: noise, smoothed, prevGain, prevGamma (same order as DenoiseBin).
struct GpuDenoiseState {
    float noise = 1.f, smoothed = 1.f, prevGain = 1.f, prevGamma = 1.f;
};
static_assert(sizeof(GpuDenoiseState) == 16);

struct alignas(16) GpuDenoiseParams {
    std::array<float, 4> shape{};    // floorGain, alphaDD, powerSmooth, noiseRise
    std::array<float, 4> shape2{};   // bias
    std::array<uint32_t, 4> info{};  // count (stream*bins), hops
};

inline std::optional<GpuDenoiseParams> gpuDenoiseParams(const DenoiseParams& p, uint32_t count, uint32_t hops) {
    if (!count || !hops || count > spatial::kMaxGpuQueryEntries || uint64_t(count) * hops > (uint64_t(1) << 28))
        return std::nullopt;
    if (!(p.strengthDb >= 0.f) || !(p.alphaDD >= 0.f && p.alphaDD <= 1.f) ||
        !(p.powerSmooth >= 0.f && p.powerSmooth <= 1.f) || !(p.noiseRise >= 1.f) || !(p.bias > 0.f))
        return std::nullopt;
    GpuDenoiseParams g{};
    g.shape = {std::pow(10.f, -p.strengthDb / 20.f), p.alphaDD, p.powerSmooth, p.noiseRise};
    g.shape2 = {p.bias, 0.f, 0.f, 0.f};
    g.info = {count, hops, 0u, 0u};
    return g;
}

inline GpuDenoiseState toGpuState(const DenoiseBin& b) { return {b.noise, b.smoothed, b.prevGain, b.prevGamma}; }
inline DenoiseBin fromGpuState(const GpuDenoiseState& s) { return {s.noise, s.smoothed, s.prevGain, s.prevGamma}; }

// CPU reference with the GPU layout: power[h*count+i], gains written the same way, state updated in place.
inline void denoiseBatchReference(std::vector<GpuDenoiseState>& state, const std::vector<float>& power,
                                  std::vector<float>& gain, uint32_t hops, const DenoiseParams& p) {
    std::vector<DenoiseBin> bins;
    for (const auto& one : state) bins.push_back(fromGpuState(one));
    gain.assign(state.size() * hops, 0.f);
    denoiseHops(bins, std::span(power).first(gain.size()), gain, p);
    for (size_t i = 0; i < state.size(); ++i) state[i] = toGpuState(bins[i]);
}

// state: GpuDenoiseState per (stream, bin), read and written; power: count*hops floats; gain: count*hops floats.
class GpuDenoise {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::voice_noise::gains()}, "GPU voice denoise");
    }
    bool dispatch(gfx::Device& d, gfx::BufferHandle state, gfx::BufferHandle power, gfx::BufferHandle gain,
                  const GpuDenoiseParams& p) {
        const uint32_t n = p.info[0], hops = p.info[1];
        if (!set_.ready(d) || !d.frameSerial() || !n || !hops || n > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({state, power, gain})) return false;
        using spatial::gpu_query_detail::bufferFits;
        const size_t cells = size_t(n) * hops * 4;
        if (!bufferFits(d, state, size_t(n) * 16) || !bufferFits(d, power, cells) || !bufferFits(d, gain, cells))
            return false;
        return set_.encode(d, 0, {state, power, gain}, &p, sizeof p, n);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::voice
