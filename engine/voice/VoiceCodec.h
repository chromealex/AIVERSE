// Nemi VOICE · the codec: Opus (libopus, third_party/opus, BSD-3).
//
// Mono 48 kHz, 20 ms frames, OPUS_APPLICATION_VOIP. In-band FEC is sized from the loss the receivers report; DTX
// sends nothing during silence. The Fledge code of voice chat (engine/fledge/voice_ends.fdg) asks for it through one function, because only
// games with voice chat link the library (NEMI::voice).
//
// GPU-TWIN: exempt — third-party bitstream codec with sequential range coding on 20 ms frames; the result must be
// the exact Opus bitstream and the work is latency-bound (one frame per speaker every 20 ms). Reason in
// docs/voice-chat.md.
#pragma once
#include <cstdint>

namespace nemi::voice {

struct EncoderSettings {
    int bitrate = 24000;       // bit/s; 16000..64000 is sensible for speech
    int complexity = 5;        // 0..10; 5 keeps phones cool
    int expectedLossPct = 10;  // drives in-band FEC
    bool fec = true;
    bool dtx = true;
};

// VoiceCodecAsk in voice_ends.fdg says what is asked and what the numbers are.
using Codec = int64_t(void*, uint8_t what, int64_t codec, void* from, int32_t size, void* to, int32_t room);
Codec* opusCodec();

} // namespace nemi::voice
