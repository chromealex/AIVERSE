// The code of engine/voice/VoiceFormat.h, JitterBuffer.h and VoiceRelay.h is Fledge (voice_net.fdg).
#include "engine/fledge/Call.h"
#include "engine/voice/JitterBuffer.h"
#include "engine/voice/VoiceFormat.h"
#include "engine/voice/VoiceRelay.h"
#include <algorithm>
#include <utility>

namespace nemi::voice {
using namespace nemi::fledge::detail;

namespace {
template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
int64_t pair(uint32_t a, uint32_t b) { return int64_t(uint64_t(a) << 32u | b); }
void put(std::vector<int64_t>& list, int64_t x, bool on) {
    const auto at = std::lower_bound(list.begin(), list.end(), x);
    const bool here = at != list.end() && *at == x;
    if (on && !here) list.insert(at, x);
    if (!on && here) list.erase(at);
}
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

JitterQueue::JitterQueue(JitterSettings s) : payloads_(kSlots * kVoiceMaxPayload) {
    state_.least = s.minFrames;
    state_.most = s.maxFrames;
    clear();
}

void JitterQueue::clear() {
    const ThreadMemory memory;
    nemi_fdg_voice_buffer_start(one(state_), items(std::span(slots_)), one(stats_));
}

void JitterQueue::push(const VoicePacket& p, uint64_t arrivalMs) {
    if (p.payload.size() > kVoiceMaxPayload) return;
    const ThreadMemory memory;
    const int at = nemi_fdg_voice_buffer_arrive(one(state_), items(std::span(slots_)), one(stats_), p.seq, p.flags, int32_t(p.payload.size()), int64_t(arrivalMs));
    if (at >= 0) std::copy(p.payload.begin(), p.payload.end(), payloads_.begin() + ptrdiff_t(size_t(at) * kVoiceMaxPayload));
}

JitterQueue::Next JitterQueue::next() {
    const ThreadMemory memory;
    const auto step = nemi_fdg_voice_buffer_pull(one(state_), items(std::span(slots_)), one(stats_));
    Next out{FrameKind(step.kind), {}};
    if (step.slot >= 0) out.packet = std::span<const uint8_t>(payloads_).subspan(size_t(step.slot) * kVoiceMaxPayload, slots_[size_t(step.slot)].size);
    return out;
}

void JitterQueue::broken() {
    const ThreadMemory memory;
    nemi_fdg_voice_buffer_broken(one(stats_));
}

VoiceRelay::Member* VoiceRelay::find(uint32_t id) {
    const auto at = std::lower_bound(members_.begin(), members_.end(), id, [](const Member& m, uint32_t x) { return m.id < x; });
    return at != members_.end() && at->id == id ? &*at : nullptr;
}

void VoiceRelay::addMember(uint32_t id, uint32_t group, uint8_t team, bool spectator) {
    Member* m = find(id);
    if (!m) {
        const auto at = std::lower_bound(members_.begin(), members_.end(), id, [](const Member& a, uint32_t x) { return a.id < x; });
        m = &*members_.insert(at, Member{});
        m->id = id;
    }
    m->group = group;
    m->team = team;
    m->spectator = spectator;
}

void VoiceRelay::removeMember(uint32_t id) {
    const auto names = [&](int64_t x) { return uint32_t(uint64_t(x) >> 32u) == id || uint32_t(x) == id; };
    std::erase_if(members_, [&](const Member& m) { return m.id == id; });
    std::erase_if(blocks_, names);
    std::erase_if(muted_, names);
    std::erase_if(channels_, [&](int64_t x) { return uint32_t(uint64_t(x) >> 32u) == id; });
    for (auto& m : members_)
        if (m.whisper == id) m.whisper = 0;
}

void VoiceRelay::setPose(uint32_t id, float x, float y, float z) {
    if (Member* m = find(id)) {
        m->x = x;
        m->y = y;
        m->z = z;
        m->hasPose = true;
    }
}
void VoiceRelay::clearPose(uint32_t id) { if (Member* m = find(id)) m->hasPose = false; }
void VoiceRelay::setServerMuted(uint32_t id, bool muted) { if (Member* m = find(id)) m->serverMuted = muted; }
void VoiceRelay::setMuted(uint32_t listener, uint32_t speaker, bool muted) { if (find(listener)) put(muted_, pair(listener, speaker), muted); }
void VoiceRelay::setBlocked(uint32_t a, uint32_t b, bool on) { if (a != b) put(blocks_, pair(std::min(a, b), std::max(a, b)), on); }
void VoiceRelay::setWhisperTarget(uint32_t id, uint32_t target) { if (Member* m = find(id)) m->whisper = target == id ? 0 : target; }
void VoiceRelay::subscribe(uint32_t id, uint8_t channel, bool on) {
    if (channel >= kVoiceCustomChannel && find(id)) put(channels_, pair(id, channel), on);
}

std::vector<uint32_t> VoiceRelay::listeners(uint32_t speaker, uint8_t channel) const {
    RelaySettings rules = settings_;
    const ThreadMemory memory;
    return copiedAs<uint32_t>(nemi_fdg_voice_listeners(one(rules), all(members_), all(muted_), all(blocks_), all(channels_), speaker, channel));
}

int VoiceRelay::route(uint32_t sender, std::span<const uint8_t> datagram, uint64_t nowMs, const Deliver& deliver) {
    std::vector<uint32_t> to;
    {
        const ThreadMemory memory;
        const auto packet = datagram.size() > kMost ? std::span<const uint8_t>() : datagram;
        to = copiedAs<uint32_t>(nemi_fdg_voice_route(one(settings_), all(members_), all(muted_), all(blocks_), all(channels_), one(stats_), sender, items(packet), int64_t(nowMs)));
    }
    if (to.empty()) return 0;
    scratch_.assign(datagram.begin(), datagram.end());
    for (int i = 0; i < 4; ++i) scratch_[2 + size_t(i)] = uint8_t(sender >> (8 * i));
    for (const uint32_t id : to) deliver(id, scratch_);
    return int(to.size());
}

} // namespace nemi::voice
