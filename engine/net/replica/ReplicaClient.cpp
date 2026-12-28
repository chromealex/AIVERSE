// Replica client: hello, reliable values, input frames and callbacks (docs/replica.md). Reading snapshots, the moments that
// are kept of each object, what is shown between them and the clock are Fledge (replica_client.fdg).
#include <algorithm>
#include <map>
#include <unordered_map>
#include "engine/fledge/Call.h"
#include "engine/net/replica/ReplicaWire.h"

namespace nemi::net::replica {
using namespace wire;
using namespace nemi::fledge::detail;

namespace {
const Value kEmpty{};
constexpr size_t kKeepFrames = 64;
constexpr int kRoom = 8, kMostRoom = 34;        // moments that are kept of an object: as a rule, and at most
constexpr int kMaxMessagesPerPoll = 4096;
constexpr uint32_t kAckKeepaliveMs = 50;

template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
template <class T> Items one(const T& x) { return items(std::span(&x, 1)); }
void put(Value& out, const ReplicaValue& v) {
    out.i = v.whole;
    out.f = {v.x, v.y, v.z, v.w};
}
} // namespace

struct Client::Impl {
    uint64_t nextIncarnation = 0;
    struct Obj {
        uint64_t incarnation = 0;
        int32_t row = 0;                                 // in `held`
        mutable std::vector<Value> v;                    // every field; those of snapshots are put here when somebody asks (latest)
    };
    struct Kept { int32_t times, past; };
    struct Reliable { ClassId cls = 0; uint8_t gen = 0; std::map<int, Value> v; };

    Schema schema;
    Layout layout;
    ClientOptions opt;
    std::unique_ptr<Conn> conn;
    Client* self = nullptr;
    bool helloSent = false, welcomed = false, rejected = false, haveSnapshot = false;
    uint8_t slot = 0;
    uint16_t tickRate = 60, snapRate = 20;
    uint32_t inputSeq = 0, lastApplied = 0, latestTick = 0;
    std::deque<std::pair<uint32_t, Bytes>> frames;
    size_t unsent = 0;
    uint32_t newest = 0, ackBits = 0;
    bool ackDirty = false;
    uint64_t lastPacketAt = 0, now = 0;
    std::unordered_map<ObjectId, Obj> objs;
    std::unordered_map<ObjectId, Reliable> reliable;
    // clock
    ReplicaClock clock{};
    uint64_t turn = 1;                               // goes up when what sample() shows may change
    std::deque<std::pair<uint32_t, uint64_t>> inputSentAt;   // first send time of recent input frames
    uint32_t rttSample = 0;
    ClientStats stats;
    std::vector<ReplicaKnown> known;                 // the same objects by number
    std::vector<ReplicaHeld> held;
    std::vector<int32_t> freeHeld;
    mutable std::vector<uint64_t> shownAt;           // by row of `held`: the turn whose values are there
    mutable size_t nextKnown = 0, ahead = 1;         // see show()
    std::vector<uint64_t> numbers;                   // quantized values of all objects (delta baselines)
    std::vector<double> times;                       // of the moments of all objects
    mutable std::vector<ReplicaValue> past;          // their values, and behind them those that are shown
    std::vector<std::array<std::vector<Kept>, 2>> freeKept;   // by class: with the usual room and with the most
    std::vector<std::vector<int32_t>> freeNumbers;   // by class
    std::vector<ReplicaEntry> entries = std::vector<ReplicaEntry>(64);
    std::vector<uint64_t> came = std::vector<uint64_t>(512);
    std::vector<int32_t> removed = std::vector<int32_t>(64);

    Impl(const Schema& s, std::unique_ptr<Conn> c, ClientOptions o) : schema(s), layout(s), opt(o), conn(std::move(c)), freeKept(s.size()), freeNumbers(s.size()) {
        opt.inputRedundancy = std::clamp(opt.inputRedundancy, 1, int(kMaxInputFramesPerPacket));
        if (!(opt.maxClockAdjust >= 0)) opt.maxClockAdjust = 0;
        opt.maxClockAdjust = std::min(opt.maxClockAdjust, 0.5f);
        clock.late = double(opt.interpolationDelayMs);
    }

    double interval() const { return 1000.0 / std::max<uint16_t>(snapRate, 1); }
    double newestServerTime() const { return clock.runs ? double(now) - clock.way : 0; }
    uint32_t rtt() const { uint32_t r = conn ? conn->rttMs() : 0; return r ? r : rttSample; }

    ReplicaPace pace() const {
        return {double(opt.interpolationDelayMs), double(opt.minDelayMs), double(opt.maxDelayMs), interval(), double(opt.maxClockAdjust),
                double(opt.clockSnapMs), opt.adaptiveDelay};
    }

    // Advances render time to `now`: rate 1 +- maxClockAdjust towards newest server time - delay.
    void advanceClock() {
        ++turn;
        const uint64_t passed = now - std::min(now, clock.at);
        const SmallMemory memory;
        const int said = nemi_fdg_replica_clock_goes(one(clock), pace(), now, haveSnapshot);
        if (said & 1) ++stats.clockSnaps;
        if (said & 2) stats.underrunMs += passed;
        if (said & 4) ++stats.underruns;
    }

    void sendRaw(const Bytes& b, bool latest) {
        if (latest) conn->sendLatest(b); else conn->send(b);
        stats.bytesOut += b.size();
    }

    void handleWelcome(const Bytes& m) {
        ByteReader r(m.data() + 1, m.size() - 1);
        uint32_t protocol = r.u32();
        uint8_t s = r.u8();
        uint16_t tr = r.u16(), sr = r.u16();
        if (!r.ok() || protocol != kProtocol || s == 0 || tr == 0 || sr == 0 || welcomed) { ++stats.dropped; return; }
        welcomed = true; slot = s; tickRate = tr; snapRate = sr;
    }

    void handleField(const Bytes& m, bool delta = false) {
        ByteReader r(m.data() + 1, m.size() - 1);
        ObjectId id = r.u32();
        ClassId cls = r.u16();
        uint8_t gen = r.u8();
        uint8_t f = r.u8();
        if (!r.ok() || id == 0 || id >= kMaxObjectId || cls >= layout.classes.size() || f >= layout.classes[cls].fields.size() ||
            layout.classes[cls].fields[f].snap >= 0) { ++stats.dropped; return; }
        Value v;
        if (delta) {
            auto base = reliable.find(id);
            if (!schema.cls(cls).fields[f].delta || base == reliable.end() ||
                base->second.cls != cls || base->second.gen != gen) { ++stats.dropped; return; }
            auto value = base->second.v.find(f);
            if (value == base->second.v.end() || !readFieldDelta(r, value->second.s, v)) {
                ++stats.dropped;
                return;
            }
        } else if (!readValue(r, layout.classes[cls].fields[f], v) || !r.atEnd()) { ++stats.dropped; return; }
        auto& rs = reliable[id];
        if (rs.cls != cls || rs.gen != gen) { rs.v.clear(); rs.cls = cls; rs.gen = gen; }
        rs.v[f] = v;
        auto it = objs.find(id);
        if (it != objs.end() && held[size_t(it->second.row)].kind == cls && held[size_t(it->second.row)].age == gen) it->second.v[f] = v;
        if (self->onReliableChange) self->onReliableChange(id, f);
    }

    void handleForget(const Bytes& m) {
        ByteReader r(m.data() + 1, m.size() - 1);
        ObjectId id = r.u32();
        uint8_t gen = r.u8();
        if (!r.ok() || !r.atEnd()) { ++stats.dropped; return; }
        auto it = reliable.find(id);
        if (it != reliable.end() && it->second.gen == gen) reliable.erase(it);   // a newer generation keeps its values
    }

    void handleRemote(const Bytes& m) {
        ByteReader r(m.data() + 1, m.size() - 1);
        uint16_t channel = r.u16();
        Bytes payload;
        if (!readBytes(r, payload, kMaxMessageSize) || !r.atEnd()) { ++stats.dropped; return; }
        if (self->onMessage) self->onMessage(channel, payload);
    }

    // Nothing of a snapshot is applied unless all of it is well formed.
    void handleSnapshot(const Bytes& m) {
        if (!welcomed) { ++stats.dropped; return; }
        const SmallMemory memory;
        ReplicaHead head;
        while ((head = nemi_fdg_replica_read(all(m), newest, all(known), all(held), all(numbers), all(layout.rows), all(layout.snaps), layout.classBits, all(removed),
                                             all(entries), all(came))).fate == 3) {
            removed.resize(removed.size() * 2);
            entries.resize(entries.size() * 2);
            came.resize(came.size() * 2);
        }
        if (head.fate == 2) return;                                    // older than what we have
        if (head.fate != 0) { ++stats.dropped; return; }

        const auto seq = uint32_t(head.seq), applied = uint32_t(head.input);
        const uint32_t gap = newest ? seq - newest : 0;
        ackBits = gap && gap <= 32 ? uint32_t((uint64_t(ackBits) << gap) | (uint64_t(1) << (gap - 1))) : 0;
        newest = seq;
        ackDirty = true;
        lastApplied = applied;
        latestTick = uint32_t(head.tick);
        ++stats.snapshots;
        const double t = double(latestTick) * 1000.0 / tickRate;
        nemi_fdg_replica_clock_snapshot(one(clock), pace(), now, t, gap);
        while (!inputSentAt.empty() && int32_t(inputSentAt.front().first - applied) < 0) inputSentAt.pop_front();
        if (!inputSentAt.empty() && inputSentAt.front().first == applied) {
            rttSample = uint32_t(std::min<uint64_t>(now - std::min(now, inputSentAt.front().second), 60000));
            inputSentAt.pop_front();
        }

        std::vector<std::pair<ObjectId, bool>> events;   // id, created (false: destroyed)
        for (int i = 0; i < head.removed; ++i) {
            const auto it = objs.find(ObjectId(removed[size_t(i)]));
            if (it != objs.end()) { drop(it); events.push_back({ObjectId(removed[size_t(i)]), false}); }
        }
        for (int i = 0; i < head.entries; ++i) {
            ReplicaEntry& e = entries[size_t(i)];
            if (e.row < 0) {
                const auto id = ObjectId(e.thing);
                auto it = objs.find(id);
                if (it != objs.end() && (held[size_t(it->second.row)].kind != e.kind || held[size_t(it->second.row)].age != e.age)) {
                    drop(it); events.push_back({id, false}); it = objs.end();
                }
                if (it == objs.end()) { it = objs.emplace(id, appear(id, e)).first; events.push_back({id, true}); }
                e.row = it->second.row;
            }
            makeRoom(held[size_t(e.row)]);
        }
        nemi_fdg_replica_apply(all(layout.rows), all(layout.snaps), items(std::span(entries).first(size_t(head.entries))), all(came), all(held),
                               all(numbers), all(times), all(past), t, interval(), clock.shown);
        ++turn;
        haveSnapshot = true;
        if (!events.empty()) listKnown(events);
        for (auto& [id, created] : events) {
            if (created) { if (self->onCreate && objs.count(id)) self->onCreate(id); }
            else if (self->onDestroy) self->onDestroy(id);
        }
    }

    template <class T> static int32_t taken(std::vector<int32_t>& spare, std::vector<T>& pool, size_t count) {
        if (spare.empty()) {
            pool.resize(pool.size() + count);
            return int32_t(pool.size() - count);
        }
        const int32_t at = spare.back();
        spare.pop_back();
        return at;
    }

    Kept keep(size_t cls, int room) {
        auto& spare = freeKept[cls][room != kRoom];
        if (spare.empty()) {
            times.resize(times.size() + size_t(room));
            const int more = (room + 1) * layout.rows[cls].snaps;     // and one for what is shown
            past.resize(past.size() + size_t(more));
            return {int32_t(times.size()) - room, int32_t(past.size()) - more};
        }
        const Kept k = spare.back();
        spare.pop_back();
        return k;
    }

    // A snapshot adds at most two moments.
    void makeRoom(ReplicaHeld& h) {
        if (h.moments + 2 <= h.room) return;
        const Kept k = keep(size_t(h.kind), kMostRoom);
        std::copy_n(times.begin() + h.times, h.moments, times.begin() + k.times);
        std::copy_n(past.begin() + h.past, h.moments * layout.rows[size_t(h.kind)].snaps, past.begin() + k.past);
        freeKept[size_t(h.kind)][0].push_back({h.times, h.past});
        h.room = kMostRoom;
        h.times = k.times;
        h.past = k.past;
    }

    Obj appear(ObjectId id, const ReplicaEntry& e) {
        const ClassRow& L = layout.rows[size_t(e.kind)];
        Obj o;
        o.incarnation = ++nextIncarnation;
        o.v.assign(size_t(L.fields), Value{});
        const int32_t at = taken(freeNumbers[size_t(e.kind)], numbers, size_t(L.slots));
        std::fill_n(numbers.begin() + at, L.slots, 0);
        const Kept k = keep(size_t(e.kind), kRoom);
        o.row = taken(freeHeld, held, 1);
        shownAt.resize(held.size());
        held[size_t(o.row)] = {e.kind, e.age, at, 0, kRoom, k.times, k.past};
        const auto rs = reliable.find(id);
        if (rs != reliable.end()) {
            // values of the previous object behind this id (its Forget is late) are never shown
            if (rs->second.cls == e.kind && rs->second.gen == e.age) for (auto& [f, v] : rs->second.v) o.v[size_t(f)] = v;
            else reliable.erase(rs);
        }
        return o;
    }

    void drop(std::unordered_map<ObjectId, Obj>::iterator it) {
        const ReplicaHeld& h = held[size_t(it->second.row)];
        freeNumbers[size_t(h.kind)].push_back(h.at);
        freeKept[size_t(h.kind)][h.room != kRoom].push_back({h.times, h.past});
        freeHeld.push_back(it->second.row);
        objs.erase(it);
    }

    // Finds what is shown of an object now. Who looks at one field mostly looks at more, and who goes from object to object in
    // their order goes on so: then twice as many as before are done at once.
    void show(ObjectId id) const {
        if (nextKnown >= known.size() || known[nextKnown].thing != int32_t(id)) {
            nextKnown = size_t(std::lower_bound(known.begin(), known.end(), int32_t(id), [](const ReplicaKnown& k, int32_t x) { return k.thing < x; }) -
                               known.begin());
            ahead = 1;
        }
        const auto some = std::span(known).subspan(nextKnown, std::min(ahead, known.size() - nextKnown));
        const SmallMemory memory;
        nemi_fdg_replica_values(all(layout.rows), all(layout.snaps), items(some), all(held), all(times), all(past), clock.shown, clock.newest,
                                double(opt.extrapolateMs));
        for (const ReplicaKnown& k : some) shownAt[size_t(k.row)] = turn;
        nextKnown += some.size();
        ahead = std::min<size_t>(ahead * 2, 64);
    }

    const ReplicaHeld* find(ObjectId id) const {
        const auto it = objs.find(id);
        return it == objs.end() ? nullptr : &held[size_t(it->second.row)];
    }

    void listKnown(const std::vector<std::pair<ObjectId, bool>>& events) {
        std::vector<ObjectId> changed;
        for (auto& [id, created] : events) changed.push_back(id);
        std::sort(changed.begin(), changed.end());
        changed.erase(std::unique(changed.begin(), changed.end()), changed.end());
        std::erase_if(known, [&](const ReplicaKnown& k) { return std::binary_search(changed.begin(), changed.end(), ObjectId(k.thing)); });
        const auto stay = std::ptrdiff_t(known.size());
        for (const ObjectId id : changed)
            if (const auto it = objs.find(id); it != objs.end()) known.push_back({int32_t(id), it->second.row});
        std::inplace_merge(known.begin(), known.begin() + stay, known.end(), [](const ReplicaKnown& a, const ReplicaKnown& b) { return a.thing < b.thing; });
    }

    void sendInputPacket() {
        while (!frames.empty() && int32_t(frames.front().first - lastApplied) <= 0) frames.pop_front();
        size_t n = std::min<size_t>({frames.size(), kMaxInputFramesPerPacket, std::max<size_t>(size_t(opt.inputRedundancy), unsent)});
        ByteWriter w;
        w.u8(uint8_t(Msg::Input));
        w.u32(newest); w.u32(ackBits);
        w.u8(uint8_t(n));
        w.u32(n ? frames[frames.size() - n].first : 0);
        for (size_t i = frames.size() - n; i < frames.size(); ++i) {
            const Bytes& f = frames[i].second;
            size_t len = std::min<size_t>(f.size(), 65535);
            w.u16(uint16_t(len));
            w.buf.insert(w.buf.end(), f.begin(), f.begin() + long(len));
        }
        sendRaw(w.buf, true);
        unsent = 0; ackDirty = false; lastPacketAt = now;
    }
};

Client::Client(const Schema& schema, std::unique_ptr<Conn> connection, ClientOptions options)
    : impl_(std::make_unique<Impl>(schema, std::move(connection), options)) { impl_->self = this; }
Client::~Client() { if (impl_->conn) impl_->conn->close(); }

void Client::poll(uint64_t nowMs) {
    auto& I = *impl_;
    if (!I.conn) return;
    I.now = nowMs;
    I.conn->update(nowMs);
    if (I.conn->state() == ConnState::Closed || I.rejected) return;
    if (!I.helloSent && I.conn->state() == ConnState::Connected) {
        ByteWriter w;
        w.u8(uint8_t(Msg::Hello)); w.u32(kMagic); w.u32(kProtocol); w.u64(I.schema.hash());
        I.sendRaw(w.buf, false);
        I.helloSent = true;
    }
    Bytes m;
    for (int n = 0; n < kMaxMessagesPerPoll && !I.rejected && I.conn->recv(m); ++n) {
        I.stats.bytesIn += m.size();
        if (m.empty()) { ++I.stats.dropped; continue; }
        switch (Msg(m[0])) {
        case Msg::Welcome: I.handleWelcome(m); break;
        case Msg::Reject: I.rejected = true; I.conn->close(); break;
        case Msg::Snapshot: I.handleSnapshot(m); break;
        case Msg::Field: I.handleField(m); break;
        case Msg::FieldDelta: I.handleField(m, true); break;
        case Msg::Forget: I.handleForget(m); break;
        case Msg::Remote: I.handleRemote(m); break;
        default: ++I.stats.dropped; break;
        }
    }
    I.advanceClock();
    if (I.welcomed && !I.rejected && (I.unsent || I.ackDirty || nowMs - std::min(nowMs, I.lastPacketAt) >= kAckKeepaliveMs))
        I.sendInputPacket();
    if (!I.rejected) I.conn->update(nowMs);
}

bool Client::ready() const { return impl_->welcomed && impl_->haveSnapshot && connected(); }
bool Client::connected() const { return impl_->conn && !impl_->rejected && impl_->conn->state() == ConnState::Connected; }
uint8_t Client::slot() const { return impl_->slot; }

uint32_t Client::sendInput(const Bytes& input) {
    auto& I = *impl_;
    uint32_t s = ++I.inputSeq;
    I.frames.push_back({s, input});
    I.inputSentAt.push_back({s, I.now});
    while (I.inputSentAt.size() > kKeepFrames) I.inputSentAt.pop_front();
    while (I.frames.size() > kKeepFrames) I.frames.pop_front();
    I.unsent = std::min(I.unsent + 1, I.frames.size());
    return s;
}

uint32_t Client::lastAppliedInput() const { return impl_->lastApplied; }

void Client::send(uint16_t channel, const Bytes& payload) {
    ByteWriter w;
    w.u8(uint8_t(Msg::Message)); w.u16(channel); writeBytes(w, payload);
    impl_->sendRaw(w.buf, false);
}

std::vector<ObjectId> Client::objects() const {
    std::vector<ObjectId> out;
    out.reserve(impl_->objs.size());
    for (auto& [id, o] : impl_->objs) out.push_back(id);
    std::sort(out.begin(), out.end());
    return out;
}

uint64_t Client::incarnation(ObjectId id) const {
    auto it = impl_->objs.find(id);
    return it == impl_->objs.end() ? 0 : it->second.incarnation;
}
bool Client::exists(ObjectId id) const { return impl_->objs.count(id) != 0; }
ClassId Client::classOf(ObjectId id) const { const ReplicaHeld* h = impl_->find(id); return h ? ClassId(h->kind) : 0; }
uint8_t Client::ownerOf(ObjectId id) const {
    const ReplicaHeld* h = impl_->find(id);
    return h ? uint8_t(impl_->numbers[size_t(h->at + impl_->layout.rows[size_t(h->kind)].slots - 1)]) : 0;
}

const Value& Client::latest(ObjectId id, int field) const {
    const auto& I = *impl_;
    const auto it = I.objs.find(id);
    if (it == I.objs.end() || field < 0 || size_t(field) >= it->second.v.size()) return kEmpty;
    const ReplicaHeld& h = I.held[size_t(it->second.row)];
    const ClassRow& L = I.layout.rows[size_t(h.kind)];
    Value& v = it->second.v[size_t(field)];
    if (const int k = I.layout.fields[size_t(L.first + field)].snap; k >= 0) put(v, I.past[size_t(h.past + (h.moments - 1) * L.snaps + k)]);
    return v;
}

Value Client::sample(ObjectId id, int field) const {
    const auto& I = *impl_;
    const auto it = I.objs.find(id);
    if (it == I.objs.end() || field < 0 || size_t(field) >= it->second.v.size()) return kEmpty;
    const Impl::Obj& o = it->second;
    const ReplicaHeld& h = I.held[size_t(o.row)];
    const ClassRow& L = I.layout.rows[size_t(h.kind)];
    const int k = I.layout.fields[size_t(L.first + field)].snap;
    if (k < 0) return o.v[size_t(field)];
    if (I.shownAt[size_t(o.row)] != I.turn) I.show(id);
    Value out;
    put(out, I.past[size_t(h.past + h.room * L.snaps + k)]);
    return out;
}

uint32_t Client::latestTick() const { return impl_->latestTick; }
double Client::serverTimeMs() const { return impl_->clock.runs ? impl_->newestServerTime() + impl_->rtt() / 2.0 : 0; }
double Client::renderTimeMs() const { return impl_->clock.shown; }
double Client::renderTick() const { return impl_->clock.shown * impl_->tickRate / 1000.0; }
double Client::jitterMs() const { return impl_->clock.jitter; }
double Client::snapshotLoss() const { return impl_->clock.seen > 0 ? impl_->clock.lost / impl_->clock.seen : 0; }
double Client::interpolationDelayMs() const { return impl_->clock.late; }
uint32_t Client::rttMs() const { return impl_->rtt(); }
const ClientStats& Client::stats() const { return impl_->stats; }

} // namespace nemi::net::replica
