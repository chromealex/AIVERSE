// The code of engine/net/Reliable.h is Fledge (net_channel.fdg, net_link.fdg).
#include "engine/fledge/Call.h"
#include "engine/net/Reliable.h"

namespace nemi::net {
using namespace nemi::fledge::detail;

void writePacketHeader(ByteWriter& w, PacketKind kind, uint32_t token) {
    uint8_t head[kPacketHeader];
    const SmallMemory memory;
    nemi_fdg_net_head(int32_t(kind), token, items(std::span(head)));
    w.buf.insert(w.buf.end(), head, head + kPacketHeader);
}

bool readPacketHeader(std::span<const uint8_t> packet, PacketKind& kind, uint32_t& token) {
    uint32_t of = 0;
    const SmallMemory memory;
    const int found = nemi_fdg_net_kind(items(packet), items(std::span(&of, 1)));
    if (found < 0) return false;
    kind = PacketKind(found);
    token = of;
    return true;
}

Channel::Channel() {
    memory_ = nemi_fdg_memory_new(4096);
    const InMemory here(memory_);
    const auto made = nemi_fdg_net_open({[](void* to, void* bytes, int32_t size) {
        const auto* first = static_cast<const uint8_t*>(bytes);
        (*static_cast<Channel*>(to)->out_)(Bytes(first, first + size));
    }, this}, facts_);
    call_ = made.fn;
    self_ = made.ctx;
}

Channel::~Channel() { nemi_fdg_memory_free(static_cast<fl_memory*>(memory_)); }

int64_t Channel::call(int op, int64_t x, int64_t y, const void* bytes) {
    const InMemory here(memory_);
    return call_(self_, NetOp(op), x, y, const_cast<void*>(bytes));
}

void Channel::queue(const Bytes& msg) {
    if (msg.size() <= kMost) call(NetOp_QUEUE, int64_t(msg.size()), 0, msg.data());
}

void Channel::queueLatest(const Bytes& snapshot) {
    if (snapshot.size() <= kMost) call(NetOp_LATEST, int64_t(snapshot.size()), 0, snapshot.data());
}

bool Channel::onData(std::span<const uint8_t> body, uint64_t now) {
    lastHeard_ = now;
    return call(NetOp_DATA, int64_t(body.size()), int64_t(now), body.data()) != 0;
}

bool Channel::onLatest(std::span<const uint8_t> body) { return call(NetOp_NEWS, int64_t(body.size()), 0, body.data()) != 0; }

bool Channel::recv(Bytes& msg) {
    if (!facts_[0]) return false;
    msg.resize(size_t(facts_[1]));
    call(NetOp_TAKE, 0, 0, msg.data());
    return true;
}

void Channel::flush(uint64_t now, uint32_t token, const std::function<void(const Bytes&)>& out) {
    out_ = &out;
    call(NetOp_FLUSH, int64_t(now), token, nullptr);
}

void Channel::setRedundancy(uint32_t ms) { call(NetOp_REPEAT, ms, 0, nullptr); }

} // namespace nemi::net
