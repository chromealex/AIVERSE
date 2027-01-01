// Nemi VOICE · sending side: capture chain -> talk gate -> Opus -> VoicePacket.
//
// The gate decides whether a frame is sent: OpenMic sends while the VAD is open, PushToTalk while the InputFlow
// action Voice.PushToTalk is held (the host sets setTalkHeld from the action, never from raw keys), Muted sends
// nothing. When a talk spurt ends the transmitter sends one empty end-of-talk packet so receivers stop at once.
// The code is Fledge (engine/fledge/voice_ends.fdg).
#pragma once
#include "VoiceCodec.h"
#include "VoiceDsp.h"
#include "VoiceFormat.h"
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace nemi::voice {

enum class TalkMode : uint8_t { OpenMic, PushToTalk, Muted };

struct TransmitterSettings {
    TalkMode mode = TalkMode::PushToTalk;
    uint8_t channel = uint8_t(VoiceChannel::Team);
    CaptureSettings capture;
    EncoderSettings encoder;
};

class VoiceTransmitter {
public:
    explicit VoiceTransmitter(uint32_t speaker, TransmitterSettings s = {}, Codec* codec = opusCodec());
    ~VoiceTransmitter();
    VoiceTransmitter(const VoiceTransmitter&) = delete;
    VoiceTransmitter& operator=(const VoiceTransmitter&) = delete;
    // One 20 ms capture frame (modified in place by the DSP). Appends the datagram to send, if there is one, to `out`: a voice
    // frame or an end-of-talk marker. Returns the number appended.
    int process(std::span<float> frame, std::vector<std::vector<uint8_t>>& out);
    void setTalkHeld(bool held);
    void apply(const TransmitterSettings& s);
private:
    struct Object;
    std::unique_ptr<Object> object_;
};

} // namespace nemi::voice
