// The code of engine/net/Reliable.h and LatestChannel.h is Fledge (net_link.fdg). This keeps the state and the bytes between calls.
#include "Call.h"
#include "engine/net/LatestChannel.h"
#include <algorithm>
#include <utility>

namespace nemi::net {
using namespace nemi::fledge::detail;

namespace {
constexpr size_t kLargest = 131072, kSlice = 1000;   // SNAPSHOT and SLICE in net_link.fdg
constexpr size_t kSpare = 65536;                     // memory that a quiet channel may keep

template <class T> Items one(T& x) { return {&x, 1, sizeof(T)}; }
template <class T> Items all(const T& list) { return items(std::span(list)); }

// Snapshots of bools are kept as bytes; std::vector<bool> has no memory of its own to hand over.
Items flags(std::vector<char>& list) { return {list.data(), list.size(), sizeof(bool)}; }

void clear(Bytes& bytes) {
    if (bytes.capacity() > kSpare) bytes = {};
    else bytes.clear();
}
} // namespace

void writePacketHeader(ByteWriter& w, PacketKind kind, uint32_t token) {
    uint8_t head[kPacketHeader];
    const ThreadMemory memory;
    nemi_fdg_net_head(int32_t(kind), token, all(head));
    w.buf.insert(w.buf.end(), head, head + kPacketHeader);
}

bool readPacketHeader(std::span<const uint8_t> packet, PacketKind& kind, uint32_t& token) {
    uint32_t of = 0;
    const ThreadMemory memory;
    const int found = nemi_fdg_net_kind(items(packet), one(of));
    if (found < 0) return false;
    kind = PacketKind(found);
    token = of;
    return true;
}

void ReliableChannel::queue(const Bytes& msg) {
    if (link_.failed || msg.size() > kMost) return;
    const ThreadMemory memory;
    const size_t at = sent_.size(), start = bytes_.size();
    sent_.resize(at + size_t(nemi_fdg_net_pieces(int32_t(msg.size()))));
    bytes_.insert(bytes_.end(), msg.begin(), msg.end());
    nemi_fdg_net_queue(one(link_), items(std::span(sent_).subspan(at)), link_.base + int64_t(start), int32_t(msg.size()), int32_t(unacked()));
}

bool ReliableChannel::onData(std::span<const uint8_t> body, uint64_t now) {
    lastHeard_ = now;
    waiting_.resize(size_t(link_.waiting) + (body.size() > 4 ? body[4] : 0));
    held_.resize(size_t(link_.held) + body.size());
    int32_t gone = 0;
    const ThreadMemory memory;
    const auto ready = nemi_fdg_net_receive(one(link_), items(std::span(sent_).subspan(first_)), items(body), int64_t(now), all(waiting_), all(held_), one(gone));
    for (int64_t i = 0; i < ready.len; ++i) {
        const auto& part = ready.ptr[i];
        partial_.insert(partial_.end(), held_.begin() + part.start, held_.begin() + part.start + part.size);
        if (!part.more && !(link_.damaged && i + 1 == ready.len)) in_.push_back(std::exchange(partial_, {}));
    }
    if (!link_.waiting) clear(held_);
    first_ += size_t(gone);
    if (first_ == sent_.size()) {
        link_.base += int64_t(bytes_.size());
        sent_.clear();
        clear(bytes_);
        first_ = 0;
    } else if (first_ > 64 && first_ * 2 > sent_.size()) {
        const auto drop = sent_[first_].start - link_.base;
        sent_.erase(sent_.begin(), sent_.begin() + long(first_));
        bytes_.erase(bytes_.begin(), bytes_.begin() + long(drop));
        link_.base += drop;
        first_ = 0;
    }
    return !link_.damaged;
}

bool ReliableChannel::recv(Bytes& msg) {
    if (in_.empty()) return false;
    msg = std::move(in_.front());
    in_.pop_front();
    return true;
}

void ReliableChannel::flush(uint64_t now, uint32_t token, const std::function<void(const Bytes&)>& out) {
    NetRound turn{};
    for (;;) {
        Bytes packet;
        {
            const ThreadMemory memory;
            packet = copiedAs<uint8_t>(nemi_fdg_net_packet(one(link_), items(std::span(sent_).subspan(first_)), all(bytes_), int64_t(now), token, one(turn)));
        }
        if (packet.empty()) return;
        out(packet);
    }
}

void LatestChannel::queue(const Bytes& message) {
    if (message.size() <= kLargest) out_ = message;
}

void LatestChannel::flush(uint32_t token, const std::function<void(const Bytes&)>& send) {
    if (!out_) return;
    const Bytes message = *std::exchange(out_, std::nullopt);
    int32_t count = 0;
    {
        const ThreadMemory memory;
        count = nemi_fdg_net_new_snapshot(one(state_), int32_t(message.size()));
    }
    for (int32_t i = 0; i < count; ++i) {
        Bytes packet;
        {
            const ThreadMemory memory;
            packet = copiedAs<uint8_t>(nemi_fdg_net_slice(one(state_), all(message), i, token));
        }
        send(packet);
    }
}

bool LatestChannel::receive(std::span<const uint8_t> body) {
    const ThreadMemory memory;
    auto news = nemi_fdg_net_news(one(state_), items(body), all(room_), flags(have_));
    if (news == NetNews_NoRoom) {
        room_.resize(size_t(state_.wanted) * kSlice);
        have_.resize(size_t(state_.wanted));
        news = nemi_fdg_net_news(one(state_), items(body), all(room_), flags(have_));
    }
    if (news != NetNews_Whole) return news != NetNews_Damaged;
    const size_t size = size_t(state_.slices - 1) * kSlice + size_t(state_.last);
    in_ = Bytes(room_.begin(), room_.begin() + long(size));
    clear(room_);
    return true;
}

bool LatestChannel::recv(Bytes& out) {
    if (!in_) return false;
    out = std::move(*in_);
    in_.reset();
    return true;
}

} // namespace nemi::net
