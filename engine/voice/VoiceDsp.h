// Nemi VOICE · capture DSP: high-pass, noise suppression, voice activity detection, automatic gain.
//
// Mono float samples at 48 kHz in [-1, 1], processed in 20 ms frames (kVoiceFrameSamples). Presentation only.
// Every object is single-threaded (the capture thread owns one chain).
//
// Noise suppression is a short-time spectral gain: 1024-point FFT, hop 512, sqrt-Hann analysis and synthesis
// windows, noise floor tracked by continuous minimum statistics, a priori SNR by the decision-directed rule and a
// Wiener gain floored at -strengthDb. denoiseHops() is the update of the bins alone, which the GPU twin
// `voice.denoise` mirrors (stage V5). The code is Fledge (engine/fledge/voice_sound.fdg). The chain adds kDenoiseLatencySamples of delay.
#pragma once
#include "VoiceFormat.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::voice {

constexpr int kDenoiseFft = 1024;
constexpr int kDenoiseHop = kDenoiseFft / 2;
constexpr int kDenoiseBins = kDenoiseFft / 2 + 1;
constexpr int kDenoiseLatencySamples = kDenoiseFft;

// State of one frequency bin of the suppressor. Plain data so the GPU twin can keep the same layout.
struct DenoiseBin {
    float noise = 1e-9f;     // tracked noise power
    float smoothed = 1e-9f;  // smoothed observed power (minimum tracking input)
    float prevGain = 1.f;    // gain applied to this bin last hop
    float prevGamma = 1.f;   // a posteriori SNR last hop
};

struct DenoiseParams {
    float strengthDb = 24.f;  // maximum attenuation of noise-only bins
    float alphaDD = 0.96f;    // decision-directed smoothing
    float powerSmooth = 0.7f; // smoothing of the observed power before minimum tracking
    float noiseRise = 1.004f; // how fast the floor may rise per hop when the power stays above it (about 1.6 dB/s)
    float bias = 2.0f;        // minimum statistics underestimate the mean noise power: compensate (+3 dB)
};

// Update of many bins for power.size() / bins.size() hops: |X|^2 of each bin, hop after hop, and the gains in the same
// order. The reference the GPU twin is checked against (Tolerance).
void denoiseHops(std::span<DenoiseBin> bins, std::span<const float> power, std::span<float> gain, const DenoiseParams& p);

// Settings and place in the hop of a suppressor, as Quiet in voice_sound.fdg.
struct DenoiseState {
    DenoiseParams params;
    float floor = 0.f;  // mean noise over speech bins (300 Hz..4 kHz) as power per bin
    int fill = 0;       // new samples gathered towards the next hop
};

class NoiseSuppressor {
public:
    explicit NoiseSuppressor(DenoiseParams params = {});
    // In-place on any number of samples; output is delayed by kDenoiseLatencySamples.
    void process(std::span<float> x);
    void reset();
private:
    friend class CaptureChain;
    DenoiseState state_;
    std::vector<DenoiseBin> bins_;
    std::vector<float> sound_;  // window, input, sums and output of the hops
};

// The whole capture chain in its fixed order: high-pass (80 Hz) -> noise suppression -> VAD -> AGC. Voice activity is the
// frame level against a tracked background, with attack and hangover; the gain goes towards a target level on speech
// frames, slew-limited, with a peak limiter.
struct CaptureSettings {
    bool highPass = true;
    bool denoise = true;
    float denoiseDb = 24.f;
    bool agc = true;
    float vadThresholdDb = 9.f;
};

// Settings and memory of the steps, as Chain in voice_sound.fdg.
struct CaptureState {
    float highPassX = 0.f, highPassY = 0.f;
    float thresholdDb = 9.f;  // speech when the frame is this much above the background (the "sensitivity" setting)
    int attackFrames = 2;     // consecutive speech frames before opening
    int hangoverFrames = 12;  // frames kept open after the last speech frame (240 ms)
    float floorDb = -70.f, levelDb = -120.f;  // background and frame level, dBFS
    int speechRun = 0, hang = 0;
    float targetDb = -20.f, maxGainDb = 24.f, minGainDb = -12.f, slewDbPerFrame = 0.5f, limitDb = -1.f;
    float gainDb = 0.f;
    bool open = false, primed = false;
    bool highPass = true, denoise = true, agc = true;
};

class CaptureChain {
public:
    explicit CaptureChain(CaptureSettings s = {});
    // One 20 ms frame in place. Returns true when the frame is speech (VAD open).
    bool process(std::span<float> frame);
    void apply(const CaptureSettings& s);
    const CaptureSettings& settings() const { return settings_; }
    float levelDb() const { return state_.levelDb; }
    float gainDb() const { return state_.gainDb; }
    void reset();
private:
    CaptureSettings settings_;
    CaptureState state_;
    NoiseSuppressor ns_;
};

// Small radix-2 FFT used by the suppressor (exposed for tests): real and imaginary parts. The length must be a power of two.
void fftInPlace(std::span<float> re, std::span<float> im, bool inverse);

} // namespace nemi::voice
