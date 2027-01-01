// What a player wants from the relay (mutes, blocks, whispers, the place of the listener) as messages to a server.
#pragma once
#include "VoiceLink.h"
#include "engine/net/Protocol.h"

namespace nemi::voice {

// `send` takes a net::VoiceControlMsg.
template <class Send> void askRelay(VoiceLink& link, Send send) {
    const auto wish = [send](net::VoiceOp op, uint32_t target, bool on) {
        net::VoiceControlMsg m;
        m.op = op;
        m.target = target;
        m.on = on;
        send(m);
    };
    link.control.mute = [wish](uint32_t speaker, bool muted) { wish(net::VoiceOp::Mute, speaker, muted); };
    link.control.block = [wish](uint32_t target, bool blocked) { wish(net::VoiceOp::Block, target, blocked); };
    link.control.whisper = [wish](uint32_t target) { wish(net::VoiceOp::Whisper, target, target != 0); };
    link.control.pose = [send](float x, float y, float z) {
        net::VoiceControlMsg m;
        m.op = net::VoiceOp::Pose;
        m.xCm = int32_t(x * 100.f);
        m.yCm = int32_t(y * 100.f);
        m.zCm = int32_t(z * 100.f);
        send(m);
    };
}

} // namespace nemi::voice
