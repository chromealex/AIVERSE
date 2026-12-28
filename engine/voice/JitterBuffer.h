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
// next talk spurt. The decoder is Opus. Control code: no GPU twin (out of scope of the twin rule).
#pragma once
#include "VoiceCodec.h"
#include "VoiceFormat.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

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

// The packets that wait and the choice of the next frame. The code is Fledge (engine/fledge/voice_net.fdg).
class JitterQueue {
public:
    static constexpr int kSlots = 64;
    struct Next { FrameKind kind; std::span<const uint8_t> packet; };   // the packet to decode; for Fec the one after the frame

    explicit JitterQueue(JitterSettings s);
    void clear();
    void push(const VoicePacket& p, uint64_t arrivalMs);
    Next next();
    void broken();   // the packet of a Decoded frame could not be decoded
    bool playing() const { return state_.playing; }
    const JitterStats& stats() const { return stats_; }
private:
    // Laid out as in voice_net.fdg, which reads and changes them in place.
    struct State {
        int64_t lastMs = 0;
        float jitter = 0;
        int least = 0, most = 0, missing = 0, boost = 0, calm = 0, next = 0, first = 0, last = 0;
        bool playing = false, hasFirst = false, hasLast = false;
    };
    struct Slot { uint16_t seq = 0, size = 0; uint8_t flags = 0; bool full = false; };

    State state_;
    std::array<Slot, kSlots> slots_{};
    std::vector<uint8_t> payloads_;   // kVoiceMaxPayload bytes of each slot
    JitterStats stats_;
};

class JitterBuffer {
public:
    explicit JitterBuffer(JitterSettings s = {}) : queue_(s) {}
    void push(const VoicePacket& p, uint64_t arrivalMs) { queue_.push(p, arrivalMs); }
    FrameKind pull(std::span<float> out);
    bool playing() const { return queue_.playing(); }
    const JitterStats& stats() const { return queue_.stats(); }
    void reset() { queue_.clear(); decoder_.reset(); }
private:
    JitterQueue queue_;
    VoiceDecoder decoder_;
};

} // namespace nemi::voice
