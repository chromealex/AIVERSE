// Replica client (docs/replica.md): the connection and the callbacks of the game. All that a client keeps and does is Fledge
// (engine/fledge/replica_viewer.fdg), an object in a memory of its own; its lists are read here in place.
#include <algorithm>
#include "engine/fledge/Call.h"
#include "engine/net/replica/ReplicaWire.h"

namespace nemi::net::replica {
using namespace wire;
using namespace nemi::fledge::detail;

namespace {
const Value kEmpty{};
constexpr int kMaxMessagesPerPoll = 4096;
constexpr int kAppeared = -1, kGone = -2, kCalled = -3;

void put(Value& out, const ReplicaValue& v) {
    out.i = v.whole;
    out.f = {v.x, v.y, v.z, v.w};
}
} // namespace

struct Client::Impl {
    struct Seen {
        Value v;
        uint64_t told = 0;
    };

    Schema schema;
    Layout layout;
    std::unique_ptr<Conn> conn;
    Client* self = nullptr;
    bool helloSent = false;
    uint64_t polled = 0;
    void* memory = nullptr;
    fl_fn_ViewOp_long_long_ptr__long object{};
    // of the object, see `tell` in replica_viewer.fdg
    const ReplicaNow* now = nullptr;
    const ReplicaClock* clock = nullptr;
    const ReplicaKnown* known = nullptr;
    const ReplicaHeld* held = nullptr;
    const uint64_t* numbers = nullptr;
    const ReplicaValue* values = nullptr;
    const uint64_t* shownAt = nullptr;
    const uint64_t* born = nullptr;
    const ReplicaNews* news = nullptr;
    const uint8_t* packet = nullptr;
    mutable int hint = 0;                            // who asks for one object mostly asks again, or for the next
    mutable std::vector<std::vector<Seen>> seen;     // what latest() gave, by row and field
    ClientStats stats;

    Impl(const Schema& s, std::unique_ptr<Conn> c, const ClientOptions& o) : schema(s), layout(s), conn(std::move(c)) {
        const double bend = o.maxClockAdjust >= 0 ? double(std::min(o.maxClockAdjust, 0.5f)) : 0;
        const ReplicaView asked{.delay = double(o.interpolationDelayMs), .least = double(o.minDelayMs), .most = double(o.maxDelayMs), .bend = bend,
                                .jump = double(o.clockSnapMs), .further = double(o.extrapolateMs), .hash = schema.hash(), .class_bits = layout.classBits,
                                .repeats = std::clamp(o.inputRedundancy, 1, int(kMaxInputFramesPerPacket)), .adapts = o.adaptiveDelay};
        std::vector<uint8_t> patched;
        for (size_t k = 0; k < schema.size(); ++k)
            for (const FieldDef& f : schema.cls(ClassId(k)).fields) patched.push_back(f.delta);
        memory = nemi_fdg_memory_new(16384);
        const InMemory here(memory);
        object = nemi_fdg_replica_view(asked, items(std::span(layout.rows)), items(std::span(layout.fields)), items(std::span(layout.snaps)),
                                       items(std::span(patched)), {told, this});
    }
    ~Impl() { nemi_fdg_memory_free(static_cast<fl_memory*>(memory)); }

    static void told(void* self, fl_arr_ReplicaNow now, fl_arr_ReplicaClock clock, fl_arr_ReplicaKnown known, fl_arr_ReplicaHeld held, fl_arr_u64 numbers,
                     fl_arr_ReplicaValue values, fl_arr_u64 shownAt, fl_arr_u64 born, fl_arr_ReplicaNews news, fl_arr_u8 packet) {
        Impl& I = *static_cast<Impl*>(self);
        I.now = now.ptr;
        I.clock = clock.ptr;
        I.known = known.ptr;
        I.held = held.ptr;
        I.numbers = numbers.ptr;
        I.values = values.ptr;
        I.shownAt = shownAt.ptr;
        I.born = born.ptr;
        I.news = news.ptr;
        I.packet = packet.ptr;
    }

    int64_t call(ViewOp op, int64_t x, int64_t y, const void* p) const {
        const InMemory here(memory);
        return object.fn(object.ctx, op, x, y, const_cast<void*>(p));
    }

    Bytes made(int64_t size) const { return Bytes(packet, packet + size); }

    // The row of an object, or -1.
    int find(ObjectId id) const {
        const int count = now->known;
        for (int i = hint; i < std::min(hint + 2, count); ++i)
            if (known[i].thing == int32_t(id)) return known[hint = i].row;
        const auto* at = std::lower_bound(known, known + count, id, [](const ReplicaKnown& k, ObjectId x) { return ObjectId(k.thing) < x; });
        if (at == known + count || ObjectId(at->thing) != id) return -1;
        hint = int(at - known);
        return at->row;
    }

    void take(const Bytes& m, uint64_t nowMs) {
        const int64_t count = call(ViewOp_GOT, int64_t(m.size()), int64_t(nowMs), m.data());
        if (now->refused) conn->close();
        if (count == 0) return;
        const std::vector<ReplicaNews> list(news, news + count);   // a callback may ask for things
        for (const ReplicaNews& n : list) {
            const auto id = ObjectId(n.thing);
            if (n.field == kAppeared) { if (self->onCreate) self->onCreate(id); }
            else if (n.field == kGone) { if (self->onDestroy) self->onDestroy(id); }
            else if (n.field == kCalled) { if (self->onMessage) self->onMessage(uint16_t(id), Bytes(m.begin() + 7, m.end())); }
            else if (self->onReliableChange) self->onReliableChange(id, n.field);
        }
    }
};

Client::Client(const Schema& schema, std::unique_ptr<Conn> connection, ClientOptions options)
    : impl_(std::make_unique<Impl>(schema, std::move(connection), options)) { impl_->self = this; }
Client::~Client() { if (impl_->conn) impl_->conn->close(); }

void Client::poll(uint64_t nowMs) {
    auto& I = *impl_;
    if (!I.conn) return;
    I.polled = nowMs;
    I.conn->update(nowMs);
    if (I.conn->state() == ConnState::Closed || I.now->refused) return;
    if (!I.helloSent && I.conn->state() == ConnState::Connected) {
        I.conn->send(I.made(I.call(ViewOp_HELLO, 0, 0, nullptr)));
        I.helloSent = true;
    }
    Bytes m;
    for (int n = 0; n < kMaxMessagesPerPoll && !I.now->refused && I.conn->recv(m); ++n) I.take(m, nowMs);
    if (const int64_t size = I.call(ViewOp_GOES, 0, int64_t(nowMs), nullptr)) I.conn->sendLatest(I.made(size));
    if (!I.now->refused) I.conn->update(nowMs);
}

bool Client::ready() const { return impl_->now->welcomed && impl_->now->has_snapshot && connected(); }
bool Client::connected() const { return impl_->conn && !impl_->now->refused && impl_->conn->state() == ConnState::Connected; }
uint8_t Client::slot() const { return uint8_t(impl_->now->slot); }

uint32_t Client::sendInput(const Bytes& input) { return uint32_t(impl_->call(ViewOp_INPUT, int64_t(input.size()), 0, input.data())); }
uint32_t Client::lastAppliedInput() const { return impl_->now->applied; }

void Client::send(uint16_t channel, const Bytes& payload) {
    impl_->conn->send(impl_->made(impl_->call(ViewOp_SEND, int64_t(payload.size()), channel, payload.data())));
}

std::vector<ObjectId> Client::objects() const {
    std::vector<ObjectId> out(size_t(impl_->now->known));
    for (size_t i = 0; i < out.size(); ++i) out[i] = ObjectId(impl_->known[i].thing);
    return out;
}

uint64_t Client::incarnation(ObjectId id) const { const int row = impl_->find(id); return row < 0 ? 0 : impl_->born[row]; }
bool Client::exists(ObjectId id) const { return impl_->find(id) >= 0; }
ClassId Client::classOf(ObjectId id) const { const int row = impl_->find(id); return row < 0 ? 0 : ClassId(impl_->held[row].kind); }
uint8_t Client::ownerOf(ObjectId id) const {
    const int row = impl_->find(id);
    if (row < 0) return 0;
    const ReplicaHeld& h = impl_->held[row];
    return uint8_t(impl_->numbers[h.at + impl_->layout.rows[size_t(h.kind)].slots - 1]);
}

const Value& Client::latest(ObjectId id, int field) const {
    const auto& I = *impl_;
    const int row = I.find(id);
    if (row < 0) return kEmpty;
    const ReplicaHeld& h = I.held[row];
    const ClassRow& L = I.layout.rows[size_t(h.kind)];
    if (field < 0 || field >= L.fields) return kEmpty;
    if (I.seen.size() <= size_t(row)) I.seen.resize(size_t(row) + 1);
    auto& list = I.seen[size_t(row)];
    if (list.size() < size_t(L.fields)) list.resize(size_t(L.fields));
    Impl::Seen& s = list[size_t(field)];
    if (const int k = I.layout.fields[size_t(L.first + field)].snap; k >= 0) {
        put(s.v, I.values[h.past + (h.moments - 1) * L.snaps + k]);
        if (!s.v.s.empty()) s.v.s.clear();
        s.told = 0;
    } else if (s.told != I.now->told) {
        char text[kMaxStringBytes];
        const int64_t size = I.call(ViewOp_VALUE, row, field, text);
        s.v = {};
        if (size >= 0) {
            put(s.v, I.values[0]);
            s.v.s.assign(text, size_t(size));
        }
        s.told = I.now->told;
    }
    return s.v;
}

Value Client::sample(ObjectId id, int field) const {
    const auto& I = *impl_;
    const int row = I.find(id);
    if (row < 0) return kEmpty;
    const ReplicaHeld& h = I.held[row];
    const ClassRow& L = I.layout.rows[size_t(h.kind)];
    if (field < 0 || field >= L.fields) return kEmpty;
    const int k = I.layout.fields[size_t(L.first + field)].snap;
    if (k < 0) return latest(id, field);
    if (I.shownAt[row] != I.now->turn) I.call(ViewOp_SHOW, int64_t(id), 0, nullptr);
    Value out;
    put(out, I.values[h.past + h.room * L.snaps + k]);
    return out;
}

uint32_t Client::latestTick() const { return impl_->now->tick; }
double Client::serverTimeMs() const {
    const ReplicaClock& c = *impl_->clock;
    return c.runs ? double(impl_->polled) - c.way + rttMs() / 2.0 : 0;
}
double Client::renderTimeMs() const { return impl_->clock->shown; }
double Client::renderTick() const { return impl_->clock->shown * impl_->now->ticks / 1000.0; }
double Client::jitterMs() const { return impl_->clock->jitter; }
double Client::snapshotLoss() const { return impl_->clock->seen > 0 ? impl_->clock->lost / impl_->clock->seen : 0; }
double Client::interpolationDelayMs() const { return impl_->clock->late; }
uint32_t Client::rttMs() const {
    const uint32_t r = impl_->conn ? impl_->conn->rttMs() : 0;
    return r ? r : impl_->now->way_ms;
}
const ClientStats& Client::stats() const {
    const ReplicaNow& n = *impl_->now;
    return impl_->stats = {n.snapshots, n.bytes_in, n.bytes_out, n.dropped, n.underruns, n.underrun_ms, n.clock_snaps};
}

} // namespace nemi::net::replica
