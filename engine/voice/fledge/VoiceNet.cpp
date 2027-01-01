// The code of engine/voice/VoiceFormat.h and VoiceRelay.h is Fledge (voice_net.fdg, voice_relay.fdg).
#include "engine/fledge/Call.h"
#include "engine/voice/VoiceFormat.h"
#include "engine/voice/VoiceRelay.h"
#include "engine/fledge/HeldObject.h"
#include <algorithm>

namespace nemi::voice {
using fledge::HeldObject;
using fledge::sameLayout;
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
}

bool encodeVoicePacket(const VoicePacket& p, std::vector<uint8_t>& out) {
    if (p.payload.size() > kVoiceMaxPayload) return false;
    PacketHead head{p.speaker, p.seq, uint16_t(p.payload.size()), p.channel, p.flags};
    const size_t at = out.size();
    out.resize(at + kVoiceHeaderSize + p.payload.size());
    const ThreadMemory memory;
    nemi_fdg_voice_write(one(head), all(p.payload), items(std::span(out).subspan(at)));
    return true;
}

std::optional<VoicePacketHeader> peekVoicePacket(const uint8_t* d, size_t n) {
    PacketHead h{};
    const ThreadMemory memory;
    if (!d || n > kMost || !nemi_fdg_voice_read(items(std::span(d, n)), one(h))) return std::nullopt;
    return VoicePacketHeader{h.speaker, h.channel, h.seq, h.flags, h.size};
}

std::optional<VoicePacket> decodeVoicePacket(const uint8_t* d, size_t n) {
    const auto h = peekVoicePacket(d, n);
    if (!h) return std::nullopt;
    return VoicePacket{h->speaker, h->channel, h->seq, h->flags, {d + kVoiceHeaderSize, d + n}};
}

struct VoiceRelay::Object : HeldObject<fl_fn_RelayOp_long_long_ptr__long> {
    explicit Object(RelayStats& stats) : HeldObject(8192, [&] {
        const auto give = [](void* self, int64_t to, void* packet, int32_t size) {
            const InMemory outside(nullptr);
            (*static_cast<const Object*>(self)->to)(uint32_t(to), {static_cast<const uint8_t*>(packet), size_t(size)});
        };
        return nemi_fdg_voice_relay({give, this}, sameLayout<fl_arr_RelayTraffic>(stats));
    }) {}
    const Deliver* to = nullptr;
};

VoiceRelay::VoiceRelay(RelaySettings s) : object_(std::make_unique<Object>(stats_)) { setSettings(s); }
VoiceRelay::~VoiceRelay() = default;

void VoiceRelay::setSettings(const RelaySettings& s) {
    float numbers[] = {s.proximityRadius, float(s.maxPacketsPerSec), float(s.burstPackets)};
    object_->call(RelayOp_RULES, 0, int(s.spectatorsTalkToPlayers) | int(s.spectatorsHearPlayers) << 1, numbers);
}

void VoiceRelay::addMember(uint32_t id, uint32_t group, uint8_t team, bool spectator) {
    object_->call(RelayOp_JOIN, id, int64_t(group) << 9 | int64_t(team) << 1 | int64_t(spectator), nullptr);
}
void VoiceRelay::removeMember(uint32_t id) { object_->call(RelayOp_LEAVE, id, 0, nullptr); }
bool VoiceRelay::hasMember(uint32_t id) const { return object_->call(RelayOp_IS_THERE, id, 0, nullptr) != 0; }

void VoiceRelay::setPose(uint32_t id, float x, float y, float z) {
    float at[] = {x, y, z};
    object_->call(RelayOp_PLACED, id, 0, at);
}
void VoiceRelay::clearPose(uint32_t id) { object_->call(RelayOp_UNPLACED, id, 0, nullptr); }
void VoiceRelay::setServerMuted(uint32_t id, bool muted) { object_->call(RelayOp_SILENCE, id, muted, nullptr); }
void VoiceRelay::setMuted(uint32_t listener, uint32_t speaker, bool muted) { object_->call(RelayOp_MUTED, listener, int64_t(speaker) << 1 | int64_t(muted), nullptr); }
void VoiceRelay::setBlocked(uint32_t a, uint32_t b, bool blocked) { object_->call(RelayOp_PARTED, a, int64_t(b) << 1 | int64_t(blocked), nullptr); }
void VoiceRelay::setWhisperTarget(uint32_t id, uint32_t target) { object_->call(RelayOp_WHISPER, id, target, nullptr); }
void VoiceRelay::subscribe(uint32_t id, uint8_t channel, bool on) { object_->call(RelayOp_LISTENING, id, int64_t(channel) << 1 | int64_t(on), nullptr); }

bool VoiceRelay::obey(uint32_t from, std::span<const uint8_t> wish, bool rules) {
    return object_->call(RelayOp_WISHED, int64_t(wish.size()) << 32 | from, rules, const_cast<uint8_t*>(wish.data())) != 0;
}

int VoiceRelay::route(uint32_t sender, std::span<const uint8_t> datagram, uint64_t nowMs, const Deliver& deliver) {
    object_->to = &deliver;
    return int(object_->call(RelayOp_ROUTE, int64_t(std::min(datagram.size(), size_t(1) << 20)) << 32 | sender, int64_t(nowMs), const_cast<uint8_t*>(datagram.data())));
}

std::vector<uint32_t> VoiceRelay::listeners(uint32_t speaker, uint8_t channel) const {
    std::vector<uint32_t> ids;
    const Deliver add = [&](uint32_t id, std::span<const uint8_t>) { ids.push_back(id); };
    object_->to = &add;
    object_->call(RelayOp_WHO_HEARS, speaker, channel, nullptr);
    return ids;
}

std::vector<uint32_t> VoiceRelay::memberIds() const {
    std::vector<uint32_t> ids;
    const Deliver add = [&](uint32_t id, std::span<const uint8_t>) { ids.push_back(id); };
    object_->to = &add;
    object_->call(RelayOp_WHO_IS, 0, 0, nullptr);
    return ids;
}

} // namespace nemi::voice
