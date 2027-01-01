// Replica server (docs/replica.md): the connections, the callbacks of the game, and the values as the game gave them. All else that a
// server keeps and does is Fledge (engine/fledge/replica_host.fdg, replica_server.fdg), an object in a memory of its own; its lists
// are read here in place.
#include <algorithm>
#include <utility>
#include "engine/fledge/Call.h"
#include "engine/net/replica/ReplicaWire.h"

namespace nemi::net::replica {
using namespace wire;
using namespace nemi::fledge::detail;

namespace {
constexpr int kMaxMessagesPerPoll = 512;
constexpr int kMostValues = 1024;                                                     // MOST_VALUES in replica_host.fdg
[[maybe_unused]] constexpr int kThere = 1, kWelcomed = 2, kClosing = 4, kHasInput = 8, kLate = 16;     // how a client is, see there
[[maybe_unused]] constexpr int kJoined = 1, kCalled = 2, kLimited = 3;                                 // HostNews
constexpr size_t kPayload = 7;
const Value kEmpty{};
} // namespace

struct Server::Impl {
    ServerOptions opt;
    Layout layout;
    Server* self = nullptr;
    std::array<std::unique_ptr<Conn>, 256> conns;
    std::vector<std::vector<Value>> given{1};   // by object: the values as set() got them
    int pending = 0;                            // of `values`: set, but not yet in the numbers of the object
    bool inPoll = false;
    uint64_t polled = 0;
    mutable ServerStats stats;
    void* memory = nullptr;
    fl_fn_HostOp_long_long_ptr__long object{};
    // of the object, see `tell` in replica_host.fdg
    const ReplicaThing* things = nullptr;
    int64_t count = 0;                          // of things
    const ReplicaMore* more = nullptr;
    const int32_t* status = nullptr;
    const ReplicaPeerCounts* peerCounts = nullptr;
    const ReplicaCounts* counts = nullptr;
    ReplicaValue* values = nullptr;
    const uint8_t* packet = nullptr;

    Impl(const Schema& schema, const ServerOptions& o) : opt(o), layout(schema) {
        opt.snapshotRate = std::clamp(opt.snapshotRate, 1, 1000);
        opt.tickRate = std::clamp(opt.tickRate, 1, 10000);
        opt.maxSnapshotBytes = std::clamp(opt.maxSnapshotBytes, 64, 120000);
        opt.maxInputsPerTick = std::max(1, opt.maxInputsPerTick);
        if (!(opt.defaultRadius > 0)) opt.defaultRadius = 64;
        float most = opt.defaultRadius;
        std::vector<float> radius, priority;
        std::vector<int32_t> position;
        std::vector<uint8_t> patched;
        for (size_t k = 0; k < schema.size(); ++k) {
            const ClassDef& c = schema.cls(ClassId(k));
            most = std::max(most, c.radius);
            radius.push_back(c.alwaysRelevant || c.positionField < 0 ? 0 : c.radius > 0 ? c.radius : opt.defaultRadius);
            priority.push_back(c.priority);
            position.push_back(c.positionField);
            for (const FieldDef& f : c.fields) patched.push_back(f.delta);
        }
        const ReplicaHost asked{.hash = schema.hash(), .budget = opt.bytesPerSecond, .class_bits = layout.classBits, .ticks = opt.tickRate,
                                .rate = opt.snapshotRate, .most = opt.maxSnapshotBytes, .history = std::clamp(opt.history, 2, 1024),
                                .gap = std::max(0, opt.inputGapTicks),
                                .most_input = int32_t(std::min<size_t>(opt.maxInputBytes, 65535)),
                                .most_message = int32_t(std::min<size_t>(opt.maxMessageBytes, kMaxMessageSize)), .messages = opt.maxMessagesPerSecond,
                                .hello_ms = int32_t(std::min<uint32_t>(opt.helloTimeoutMs, INT32_MAX)), .usual = opt.defaultRadius,
                                .cell = std::max(opt.cellSize > 0 ? opt.cellSize : 32.0f, most * 1.15f / 64.0f), .deep = opt.interest3d};
        memory = nemi_fdg_memory_new(65536);
        const InMemory here(memory);
        object = nemi_fdg_replica_host(asked, items(std::span(layout.rows)), items(std::span(layout.fields)), items(std::span(layout.snaps)),
                                       items(std::span(patched)), items(std::span(radius)), items(std::span(priority)), items(std::span(position)),
                                       {sent, this}, {told, this});
    }
    ~Impl() { nemi_fdg_memory_free(static_cast<fl_memory*>(memory)); }

    static void told(void* self, fl_arr_ReplicaThing things, fl_arr_ReplicaMore more, fl_arr_int status, fl_arr_ReplicaPeerCounts peerCounts,
                     fl_arr_ReplicaCounts counts, fl_arr_ReplicaValue values, fl_arr_u8 packet) {
        Impl& I = *static_cast<Impl*>(self);
        I.things = things.ptr;
        I.count = things.len;
        I.more = more.ptr;
        I.status = status.ptr;
        I.peerCounts = peerCounts.ptr;
        I.counts = counts.ptr;
        I.values = values.ptr;
        I.packet = packet.ptr;
    }
    static void sent(void* self, int32_t slot, bool newest, fl_arr_u8 packet, int32_t size) {
        const InMemory usual(nullptr);   // a connection may be Fledge too
        Conn& c = *static_cast<Impl*>(self)->conns[size_t(slot)];
        const Bytes b(packet.ptr, packet.ptr + size);
        if (newest) c.sendLatest(b); else c.send(b);
    }

    int64_t call(HostOp op, int64_t x = 0, int64_t y = 0, const void* p = nullptr) const {
        const InMemory here(memory);
        return object.fn(object.ctx, op, x, y, const_cast<void*>(p));
    }
    // Many values go into the numbers at once: before a broadcast, and before anything else that looks at them.
    void settle() {
        if (pending) call(HostOp_CHANGE, std::exchange(pending, 0));
    }

    bool is(ObjectId id) const { return id && int64_t(id) < count && things[id].alive; }
    bool hears(uint8_t slot) const { return (status[slot] & (kWelcomed | kClosing)) == kWelcomed; }

    void drop(uint8_t slot) {
        if (!conns[slot]) return;
        const bool was = status[slot] & kWelcomed;
        conns[slot]->close();
        settle();
        call(HostOp_DROP, slot);
        conns[slot].reset();
        if (was && self->onLeave) self->onLeave(slot);
    }

    void got(uint8_t slot, const Bytes& m) {
        const int64_t news = call(HostOp_GOT, slot, int64_t(m.size()), m.data());
        if (news == 0) return;
        if (news == kJoined) {
            if (self->onJoin) self->onJoin(slot);
            return;
        }
        const auto channel = uint16_t(m[1] | m[2] << 8);
        const auto& hears = news == kCalled ? self->onMessage : self->onRateLimited;
        if (hears) hears(slot, channel, Bytes(m.begin() + kPayload, m.end()));
    }
};

Server::Server(const Schema& schema, ServerOptions options) : impl_(std::make_unique<Impl>(schema, options)) { impl_->self = this; }
Server::~Server() { for (auto& c : impl_->conns) if (c) c->close(); }

ObjectId Server::create(ClassId cls) {
    auto& I = *impl_;
    const auto id = ObjectId(I.call(HostOp_CREATE, cls));
    if (!id) return kNoObject;
    if (I.given.size() <= id) I.given.resize(id + 1);
    I.given[id].assign(size_t(I.layout.rows[cls].fields), Value{});
    return id;
}

void Server::destroy(ObjectId id) {
    auto& I = *impl_;
    if (!I.is(id)) return;
    I.settle();
    I.call(HostOp_DESTROY, id);
    I.given[id].clear();
}

bool Server::exists(ObjectId id) const { return impl_->is(id); }

void Server::set(ObjectId id, int field, const Value& v) {
    const FieldUpdate update{field, v};
    setFields(id, std::span(&update, 1));
}

void Server::setFields(ObjectId id, std::span<const FieldUpdate> updates) {
    auto& I = *impl_;
    if (!I.is(id)) return;
    const auto fields = I.layout.classes[size_t(I.things[id].kind)].fields;
    for (const FieldUpdate& u : updates) {
        if (u.field < 0 || size_t(u.field) >= fields.size()) continue;
        const FieldLayout& f = fields[size_t(u.field)];
        const Value& v = u.value;
        Value& mine = I.given[id][size_t(u.field)];
        if (f.comps == 0) {
            if (mine.s == v.s) continue;
            I.call(HostOp_TEXT, int64_t(id) * 64 + u.field, int64_t(v.s.size()), v.s.data());
            mine = {};
            mine.s = v.s.substr(0, kMaxStringBytes);
            continue;
        }
        I.values[I.pending] = {v.i, v.f[0], v.f[1], v.f[2], v.f[3], u.field, int32_t(id)};
        mine = v;
        if (f.snap < 0) I.call(HostOp_RELIABLE, int64_t(id) * 64 + u.field, I.pending);
        else if (++I.pending == kMostValues) I.settle();
    }
}

const Value& Server::get(ObjectId id, int field) const {
    if (!impl_->is(id) || field < 0 || size_t(field) >= impl_->given[id].size()) return kEmpty;
    return impl_->given[id][size_t(field)];
}

bool Server::setInterest(ObjectId id, float radius, float priority, int positionField) {
    auto& I = *impl_;
    if (I.is(id) && positionField != -1 && positionField != I.things[id].position) I.settle();
    I.values[kMostValues].x = radius;
    I.values[kMostValues].y = priority;
    return I.call(HostOp_INTEREST, id, positionField) != 0;
}

void Server::setOwner(ObjectId id, uint8_t slot) {
    if (ownerOf(id) == slot) return;
    impl_->settle();
    impl_->call(HostOp_OWNER, id, slot);
}

uint8_t Server::ownerOf(ObjectId id) const { return impl_->is(id) ? impl_->things[id].owner : 0; }
uint64_t Server::incarnation(ObjectId id) const { return impl_->is(id) ? impl_->more[id].birth : 0; }
uint64_t Server::ownerLease(ObjectId id) const { return uint64_t(impl_->call(HostOp_LEASE, id)); }

bool Server::sendOwner(ObjectId id, uint16_t channel, const Bytes& payload) {
    return payload.size() <= 4096 && impl_->call(HostOp_PRIVATE, id, int64_t(channel) << 16 | int64_t(payload.size()), payload.data()) != 0;
}

void Server::setVisibleTo(ObjectId id, uint8_t slot, bool on) { impl_->call(HostOp_SEE, id, slot * 2 + on); }
void Server::resetVisibility(ObjectId id, uint8_t slot) { impl_->call(HostOp_SEE_AGAIN, id, slot); }

uint8_t Server::attach(std::unique_ptr<Conn> connection) {
    auto& I = *impl_;
    if (!connection) return 0;
    for (int s = 1; s < 256; ++s) {
        if (I.conns[size_t(s)]) continue;
        I.conns[size_t(s)] = std::move(connection);
        I.call(HostOp_ATTACH, s);
        return uint8_t(s);
    }
    connection->send({uint8_t(Msg::Reject), uint8_t(RejectReason::Full)});
    connection->update(nowMs());
    return 0;
}

void Server::kick(uint8_t slot) {
    auto& I = *impl_;
    if (!I.conns[slot] || I.status[slot] & kClosing) return;
    I.call(HostOp_REFUSE, slot, int(RejectReason::Kicked));
    if (!I.inPoll) { I.conns[slot]->update(I.polled); I.drop(slot); }
}

std::vector<uint8_t> Server::clients() const {
    std::vector<uint8_t> out;
    for (int s = 1; s < 256; ++s) if (impl_->hears(uint8_t(s))) out.push_back(uint8_t(s));
    return out;
}

std::optional<PeerStats> Server::peerStats(uint8_t slot) const {
    if (!impl_->hears(slot)) return std::nullopt;
    const ReplicaPeerCounts& c = impl_->peerCounts[slot];
    return PeerStats{c.snapshots, c.snapshot_bytes, c.reliable_bytes, c.starved, c.relevant, c.budget};
}

bool Server::setPeerBudget(uint8_t slot, int bytesPerSecond) { return impl_->call(HostOp_BUDGET, slot, bytesPerSecond) != 0; }

void Server::setViewers(uint8_t slot, const std::vector<std::array<float, 3>>& points) {
    impl_->call(HostOp_VIEWERS, slot, int64_t(points.size()), points.data());
}
void Server::setViewer(uint8_t slot, std::array<float, 3> point) { impl_->call(HostOp_VIEWERS, slot, 1, point.data()); }

uint32_t Server::rttMs(uint8_t slot) const {
    if (!impl_->conns[slot]) return 0;
    const uint32_t r = impl_->conns[slot]->rttMs();
    return r ? r : uint32_t(impl_->peerCounts[slot].way_ms);
}

void Server::send(uint8_t slot, uint16_t channel, const Bytes& payload) {
    impl_->call(HostOp_SEND, int64_t(slot) << 16 | channel, int64_t(payload.size()), payload.data());
}

void Server::poll(uint64_t now) {
    auto& I = *impl_;
    I.inPoll = true;
    I.polled = now;
    I.call(HostOp_BEGIN, 0, int64_t(now));
    Bytes m;
    for (int s = 1; s < 256; ++s) {
        const auto slot = uint8_t(s);
        auto& conn = I.conns[slot];
        if (!conn) continue;
        conn->update(now);
        if (I.status[slot] & kClosing || conn->state() == ConnState::Closed) { I.drop(slot); continue; }
        for (int n = 0; n < kMaxMessagesPerPoll && conn && !(I.status[slot] & kClosing) && conn->recv(m); ++n) I.got(slot, m);
        if (!conn || I.status[slot] & kClosing) continue;
        if (I.status[slot] & kLate) { I.call(HostOp_REFUSE, slot, int(RejectReason::Timeout)); continue; }
        for (int n = 0; n < I.opt.maxInputsPerTick && I.status[slot] & kHasInput && !(I.status[slot] & kClosing); ++n) {
            const int64_t size = I.call(HostOp_NEXT, slot);
            if (size < 0) break;
            if (onInput) onInput(slot, uint32_t(I.counts->input), Bytes(I.packet, I.packet + size));
        }
    }
    I.inPoll = false;
}

void Server::tick() { impl_->call(HostOp_TICK); }

void Server::broadcast(uint64_t now) {
    auto& I = *impl_;
    I.settle();
    I.call(HostOp_CHANGED);
    for (int s = 1; s < 256; ++s) {
        auto& conn = I.conns[size_t(s)];
        if (!conn || I.status[s] & kClosing) continue;
        I.call(HostOp_SNAPSHOT, s, int64_t(now));
        conn->update(now);   // reliable messages go too
    }
    I.call(HostOp_DONE);
}

uint32_t Server::serverTick() const { return uint32_t(impl_->counts->tick); }
const ServerStats& Server::stats() const {
    const ReplicaCounts& c = *impl_->counts;
    return impl_->stats = {c.snapshots, c.snapshot_bytes, c.reliable_bytes, c.inputs, c.rejected, c.starved, c.entries, c.creates, c.differences,
                           c.evaluated, c.relevant, c.checks};
}

} // namespace nemi::net::replica
