// The settings of a microphone for the Fledge code of voice chat.
#pragma once
#include "engine/voice/VoiceTransmitter.h"
#include <array>

namespace nemi::voice {

// The numbers of `setup_of` in voice_ends.fdg.
inline std::array<float, 12> talkSetup(TalkMode mode, uint8_t channel, const CaptureSettings& c, const EncoderSettings& e) {
    return {c.denoiseDb, c.vadThresholdDb, float(mode), float(channel), float(e.bitrate), float(e.complexity), float(e.expectedLossPct),
            float(c.highPass), float(c.denoise), float(c.agc), float(e.fec), float(e.dtx)};
}

} // namespace nemi::voice
