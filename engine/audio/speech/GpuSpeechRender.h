// GPU twin of the VOCE speech renderer (renderSample in Speech.h): Vulkan / GLES 3.1 / Metal from one kernel body.
// One invocation per output sample; every sample reads only the control track (frame values, harmonic amplitudes,
// noise kernels), so the GPU evaluates them in parallel exactly as the CPU reference does one by one.
// Check: Tolerance (presentation audio, float mode): max abs error 2e-3 and PSNR >= 70 dB against renderSample over
// whole utterances for every voice preset. Differences come from float sin of the harmonic phase (computed in cycles
// and wrapped per harmonic on the GPU, double radians on the CPU) and float accumulation order; the noise hash is
// integer and identical. Fixture: tests/render/compute_gpu_speech_fixture.h. Switch CPU<->GPU only between lines
// (a new utterance is the safe point), never inside one.
#pragma once
#include "Speech.h"
#include "engine/compute/shaders/generated/speech.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <vector>

namespace nemi::audio::speech {

struct alignas(16) GpuSpeechParams {
    std::array<uint32_t, 4> info{};    // frameSamples, harmonics, taps, seed
    std::array<uint32_t, 4> range{};   // first sample, sample count, frames, total samples
    std::array<float, 4> time{};       // 1 / sampleRate, frame seconds, 0, 0
};

// Per-frame values packed for the GPU: (phase0 / 2pi, f0a, f0b, noiseMod).
inline std::vector<float> gpuPackFrames(const ControlTrack& t) {
    std::vector<float> out(t.frames() * 4);
    for (size_t f = 0; f < t.frames(); ++f) {
        out[f * 4 + 0] = float(double(t.phase0[f]) / 6.283185307179586);
        out[f * 4 + 1] = t.f0a[f];
        out[f * 4 + 2] = t.f0b[f];
        out[f * 4 + 3] = t.noiseMod[f];
    }
    return out;
}

class GpuSpeechRender {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::speech::render()}, "GPU speech render");
    }
    // Renders samples [first, first + count) of `t` into `out` (count floats). frames: gpuPackFrames(t) (frames*4 floats),
    // harm: t.harm, noise: t.noise. False = nothing encoded (use render() on the CPU).
    bool render(gfx::Device& d, const ControlTrack& t, gfx::BufferHandle frames, gfx::BufferHandle harm, gfx::BufferHandle noise,
                gfx::BufferHandle out, size_t first, size_t count) {
        if (!set_.ready(d) || !d.frameSerial() || !count || t.frames() == 0 || !spatial::gpuBuffersDistinct({frames, harm, noise, out}))
            return false;
        if (count > spatial::kMaxGpuQueryEntries || first + count > 0xffffffffull || t.samples > 0xffffffffull) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, frames, t.frames() * 16) || !bufferFits(d, harm, t.harm.size() * 4) || !bufferFits(d, noise, t.noise.size() * 4) ||
            !bufferFits(d, out, count * 4))
            return false;
        GpuSpeechParams p;
        p.info = {uint32_t(t.frameSamples), uint32_t(t.harmonics), uint32_t(t.taps), t.seed};
        p.range = {uint32_t(first), uint32_t(count), uint32_t(t.frames()), uint32_t(t.samples)};
        p.time = {1.0f / float(t.sampleRate), float(t.frameSamples) / float(t.sampleRate), 0, 0};
        return set_.encode(d, 0, {frames, harm, noise, out}, &p, sizeof p, uint32_t(count));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::audio::speech
