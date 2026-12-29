// Nemi VOICE · per-speaker adaptive jitter buffer with Opus FEC and concealment.
//
// push() takes packets as they arrive (any order, duplicates and late packets are dropped); pull() is called once per
// 20 ms of played audio and always yields exactly one frame. The playout delay adapts to the measured interarrival
// jitter (RFC 3550 estimator): target = 2 x jitter + one frame + late boost, clamped to [minFrames, maxFrames]. Each
// late packet adds one frame of boost (the mean-deviation estimate underrates wide jitter); the boost decays one frame
// per 10 seconds without late packets. When the frame due is missing and less playout time than the target is queued,
// playout holds (one concealed frame, the sequence does not advance), which is how the delay grows to a raised target
// mid-spurt. Otherwise a missing frame is
// rebuilt from the next packet's in-band FEC when that packet is already here, otherwise concealed; after
// five missing frames in a row, or an end-of-talk packet, the buffer goes quiet and rebuffers on the
// next talk spurt. The decoder is Opus. The code is Fledge (engine/fledge/voice_ends.fdg and
// voice_net.fdg). Control code: no GPU twin (out of scope of the twin rule).
#pragma once
#include "VoiceCodec.h"
#include "VoiceFormat.h"
#include <cstdint>
#include <memory>
#include <span>

namespace nemi::voice {

enum class FrameKind : uint8_t { Silence, Decoded, Fec, Concealed };

struct JitterSettings { int minFrames = 2, maxFrames = 10; };

struct JitterStats {
    uint32_t received = 0, decoded = 0, fec = 0, concealed = 0, late = 0, duplicates = 0, dropped = 0, talkSpurts = 0;
    uint32_t held = 0; // concealed frames inserted to grow the playout delay
    float jitterMs = 0.f;
    int targetFrames = 0;
    int bufferedFrames = 0;
};

class JitterBuffer {
public:
    explicit JitterBuffer(JitterSettings s = {}, Codec* codec = opusCodec());
    ~JitterBuffer();
    JitterBuffer(const JitterBuffer&) = delete;
    JitterBuffer& operator=(const JitterBuffer&) = delete;
    void push(const VoicePacket& p, uint64_t arrivalMs);
    FrameKind pull(std::span<float> out);
    bool playing() const { return playing_; }
    const JitterStats& stats() const { return stats_; }
    void reset();
private:
    struct Object;
    std::unique_ptr<Object> object_;
    JitterStats stats_;   // the object writes it
    bool playing_ = false;
};

} // namespace nemi::voice
