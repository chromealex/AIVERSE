// The code of engine/voice/VoiceTransmitter.h and JitterBuffer.h is Fledge (voice_ends.fdg).
#include "engine/fledge/Call.h"
#include "engine/voice/JitterBuffer.h"
#include "engine/voice/VoiceTransmitter.h"
#include "engine/fledge/HeldObject.h"
#include "engine/voice/fledge/VoiceSetup.h"
#include <algorithm>

namespace nemi::voice {
using fledge::HeldObject;
using fledge::sameLayout;
using namespace nemi::fledge::detail;

struct VoiceTransmitter::Object : HeldObject<fl_fn_TalkOp_long_ptr__long> {
    using HeldObject::HeldObject;
};

VoiceTransmitter::VoiceTransmitter(uint32_t speaker, TransmitterSettings s, Codec* codec)
    : object_(std::make_unique<Object>(32768, [&] { return nemi_fdg_voice_talk({codec, nullptr}, speaker, view(talkSetup(s.mode, s.channel, s.capture, s.encoder))); })) {}

VoiceTransmitter::~VoiceTransmitter() { object_->call(TalkOp_CLOSE_TALK, 0, nullptr); }

int VoiceTransmitter::process(std::span<float> frame, std::vector<std::vector<uint8_t>>& out) {
    if (frame.size() != size_t(kVoiceFrameSamples)) return 0;
    const int64_t size = object_->call(TalkOp_SAY, 0, frame.data());
    if (!size) return 0;
    object_->call(TalkOp_PACKET, size, out.emplace_back(size_t(size)).data());
    return 1;
}

void VoiceTransmitter::setTalkHeld(bool held) { object_->call(TalkOp_HOLD, held, nullptr); }

void VoiceTransmitter::apply(const TransmitterSettings& s) {
    auto setup = talkSetup(s.mode, s.channel, s.capture, s.encoder);
    object_->call(TalkOp_SET_UP, 0, setup.data());
}

struct JitterBuffer::Object : HeldObject<fl_fn_EarOp_long_long_ptr__long> {
    using HeldObject::HeldObject;
};

JitterBuffer::JitterBuffer(JitterSettings s, Codec* codec)
    : object_(std::make_unique<Object>(32768, [&] { return nemi_fdg_voice_ear({codec, nullptr}, s.minFrames, s.maxFrames, sameLayout<fl_arr_JitterCounts>(stats_)); })) {}

JitterBuffer::~JitterBuffer() { object_->call(EarOp_CLOSE_EAR, 0, 0, nullptr); }

void JitterBuffer::push(const VoicePacket& p, uint64_t arrivalMs) {
    const int64_t what = int64_t(p.seq) | int64_t(p.flags) << 16 | int64_t(p.payload.size()) << 24;
    playing_ = object_->call(EarOp_ARRIVE, what, int64_t(arrivalMs), const_cast<uint8_t*>(p.payload.data())) & 16;
}

FrameKind JitterBuffer::pull(std::span<float> out) {
    if (out.size() != size_t(kVoiceFrameSamples)) {
        std::fill(out.begin(), out.end(), 0.f);
        return FrameKind::Silence;
    }
    const int64_t r = object_->call(EarOp_HEAR, 0, 0, out.data());
    playing_ = r & 16;
    return FrameKind(r & 15);
}

void JitterBuffer::reset() { playing_ = object_->call(EarOp_EMPTY, 0, 0, nullptr) & 16; }

} // namespace nemi::voice
