// Nemi VOICE · VoiceLink over the engine's NetClient (lobby/match server with ServerConfig::voice on).
// Header-only so engine/voice does not depend on engine/net; include it where both are linked.
#pragma once
#include "VoiceChat.h"
#include "VoiceWishes.h"
#include "engine/net/NetClient.h"

namespace nemi::voice {

inline VoiceLink voiceLinkFor(net::NetClient& client) {
    VoiceLink l;
    l.send = [&client](const std::vector<uint8_t>& b) { return client.sendVoice(b); };
    l.recv = [&client](std::vector<uint8_t>& b) { return client.recvVoice(b); };
    askRelay(l, [&client](const net::VoiceControlMsg& m) { client.voiceControl(m); });
    return l;
}

} // namespace nemi::voice
