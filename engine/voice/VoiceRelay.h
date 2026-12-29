// Nemi VOICE · server-side routing of voice packets. Transport-agnostic, no codec, never decodes or records.
//
// A host server (the lobby/match server, the replica server, a standalone relay) registers members in groups (a room,
// a match, a party) and hands every received voice datagram to route(). The relay:
//   * validates the header (VoiceFormat.h) and drops anything malformed or oversized;
//   * rewrites the speaker field to the sender's member id, so nobody can speak as somebody else;
//   * applies a per-speaker token-bucket rate limit;
//   * refuses senders that may not talk (server-muted, spectators when spectators may not talk to players);
//   * picks listeners by channel: All (whole group), Team (same team), Proximity (listener pose within radius of the
//     speaker pose; members without a pose hear nothing on this channel), Direct (the speaker's whisper target);
//     custom channels (>= kVoiceCustomChannel) reach members subscribed to that channel id;
//   * skips listeners who muted the speaker and pairs where either side blocked the other (blocks are two-way).
// Spectators hear players unless spectatorsHearPlayers is false; players never hear spectators unless
// spectatorsTalkToPlayers is true.
//
// The routing is Fledge (engine/fledge/voice_relay.fdg).
// Control code (no GPU twin): a few hundred members per group, one header per packet.
#pragma once
#include "VoiceFormat.h"
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <vector>

namespace nemi::voice {

struct RelaySettings {
    float proximityRadius = 30.f;        // metres (world units) for the Proximity channel
    uint32_t maxPacketsPerSec = 60;      // 50 frames/s + end markers and slack
    uint32_t burstPackets = 20;
    bool spectatorsTalkToPlayers = false;
    bool spectatorsHearPlayers = true;
};

struct RelayStats { uint64_t received = 0, forwarded = 0, malformed = 0, rateLimited = 0, refused = 0, unknownSender = 0; };

class VoiceRelay {
public:
    using Deliver = std::function<void(uint32_t listener, std::span<const uint8_t> packet)>;

    explicit VoiceRelay(RelaySettings s = {});
    ~VoiceRelay();
    VoiceRelay(const VoiceRelay&) = delete;
    VoiceRelay& operator=(const VoiceRelay&) = delete;
    void setSettings(const RelaySettings& s);

    // Members. Adding an existing id updates group/team/spectator and keeps mutes, blocks and pose.
    void addMember(uint32_t id, uint32_t group, uint8_t team, bool spectator = false);
    void removeMember(uint32_t id);
    bool hasMember(uint32_t id) const;
    void setPose(uint32_t id, float x, float y, float z);
    void clearPose(uint32_t id);
    void setServerMuted(uint32_t id, bool muted);     // moderation: this member's voice is dropped
    void setMuted(uint32_t listener, uint32_t speaker, bool muted);  // listener-side mute (saves the bandwidth too)
    void setBlocked(uint32_t a, uint32_t b, bool blocked);           // two-way
    void setWhisperTarget(uint32_t id, uint32_t target);             // 0 = none
    void subscribe(uint32_t id, uint8_t channel, bool on);           // custom channels
    // What a member asks for: the bytes of a VoiceControlMsg after its type (Protocol.h). Only who `rules` may mute others for all.
    // False if it is no such message.
    bool obey(uint32_t from, std::span<const uint8_t> wish, bool rules);

    // Routes one datagram received from `sender` at nowMs. deliver() is called once per listener with the packet
    // whose speaker field was rewritten. Returns the number of listeners.
    int route(uint32_t sender, std::span<const uint8_t> datagram, uint64_t nowMs, const Deliver& deliver);

    // Who would hear `speaker` on `channel` now (tests, Studio, MCP).
    std::vector<uint32_t> listeners(uint32_t speaker, uint8_t channel) const;
    const RelayStats& stats() const { return stats_; }
    std::vector<uint32_t> memberIds() const;
    size_t members() const { return memberIds().size(); }

private:
    struct Object;
    std::unique_ptr<Object> object_;
    RelayStats stats_;   // the object writes it
};

} // namespace nemi::voice
