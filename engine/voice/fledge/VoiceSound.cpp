// The code of engine/voice/VoiceDsp.h is Fledge (voice_sound.fdg).
#include "engine/fledge/Call.h"
#include "engine/voice/VoiceDsp.h"

namespace nemi::voice {
using namespace nemi::fledge::detail;

namespace {
constexpr size_t kSound = 4 * kDenoiseFft;  // SOUND in voice_sound.fdg
template <class T> Items one(T& value) { return items(std::span(&value, 1)); }
}

void fftInPlace(std::span<float> re, std::span<float> im, bool inverse) {
    if (re.size() != im.size() || re.empty() || (re.size() & (re.size() - 1))) return;
    const ThreadMemory memory;
    nemi_fdg_voice_fourier(view(re), view(im), inverse);
}

void denoiseHops(std::span<DenoiseBin> bins, std::span<const float> power, std::span<float> gain, const DenoiseParams& p) {
    if (gain.size() < power.size()) return;
    DenoiseState state{.params = p};
    const ThreadMemory memory;
    nemi_fdg_voice_gains(items(bins), one(state), view(power), view(gain));
}

NoiseSuppressor::NoiseSuppressor(DenoiseParams params) : state_{.params = params}, bins_(kDenoiseBins), sound_(kSound) { reset(); }

void NoiseSuppressor::reset() {
    state_.fill = 0;
    state_.floor = 0.f;
    const ThreadMemory memory;
    nemi_fdg_voice_quiet_start(items(std::span(bins_)), view(sound_));
}

void NoiseSuppressor::process(std::span<float> x) {
    const ThreadMemory memory;
    nemi_fdg_voice_quiet(view(x), one(state_), items(std::span(bins_)), view(sound_));
}

CaptureChain::CaptureChain(CaptureSettings s) { apply(s); }

void CaptureChain::apply(const CaptureSettings& s) {
    settings_ = s;
    ns_.state_.params.strengthDb = s.denoiseDb;
    state_.thresholdDb = s.vadThresholdDb;
    state_.highPass = s.highPass;
    state_.denoise = s.denoise;
    state_.agc = s.agc;
}

void CaptureChain::reset() {
    state_ = {};
    ns_.reset();
    apply(settings_);
}

bool CaptureChain::process(std::span<float> frame) {
    const ThreadMemory memory;
    return nemi_fdg_voice_frame(view(frame), one(state_), one(ns_.state_), items(std::span(ns_.bins_)), view(ns_.sound_));
}

} // namespace nemi::voice
