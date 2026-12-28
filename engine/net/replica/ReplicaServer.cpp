// Replica server: authoritative objects, per-client delta snapshots, interest, budget, input (docs/replica.md).
// The grid, interest, choice and writing of snapshots are Fledge (replica_server.fdg) on rows that are kept here; reliable fields,
// messages, input frames and callbacks are in this file.
//
// Delta model: per client and object the server remembers what it last sent of every snapshot field and in
// which snapshot (seq). Acks (newest seq + 32 previous bits, on input packets) resolve those sends to
// confirmed or lost. A field goes out when its quantized value differs from the last send or that send was
// lost; values are absolute, so the client simply overwrites in seq order (it drops older snapshots).
// An object goes out as a full "create" until a snapshot carrying its create is confirmed; a removal repeats
// until confirmed, and only then the client is told to forget the object's reliable fields and the
// object's id may return to the free list (once no client tracks it any more).
//
// Change versions: every quantized change stamps the object (and the field) with the current broadcast epoch.
// A track remembers the epoch at which the client's copy was last in sync (syncVer) and whether everything it
// was sent is confirmed (settled); a settled track whose object has not changed since costs one compare.
// Numbers of 8+ bits whose last send is confirmed may go as a small difference to that value (delta flag).
#include <algorithm>
#include <bit>
#include <cmath>
#include <map>
#include <set>
#include "engine/fledge/Call.h"
#include "engine/net/replica/ReplicaWire.h"

namespace nemi::net::replica {
using namespace wire;
using namespace nemi::fledge::detail;

namespace {
constexpr uint32_t kInputWindow = 64;       // input frames ahead of the next expected one
constexpr size_t kMaxPendingInputs = 64;
constexpr int kMaxMessagesPerPoll = 512;
const Value kEmpty{};

template <class T> Items all(const std::vector<T>& list) { return items(std::span(list)); }
template <class T> Items one(const T& x) { return items(std::span(&x, 1)); }
template <class T> void grow(std::vector<T>& list, size_t size) { if (list.size() < size) list.resize(size); }
} // namespace

struct Server::Impl {
    // What the snapshots need of an object is in its ReplicaThing; this is the rest.
    struct Obj {
        uint64_t birth = 0, lease = 0;
        uint16_t privateChannel = 0;
        bool sentPrivate = false;
        uint32_t refs = 0;                       // clients tracking it (id reuse waits for 0)
        std::vector<Value> values;
        std::vector<std::pair<uint8_t, bool>> vis;
        uint64_t relDirty = 0;                   // reliable fields changed since the last broadcast
    };
    struct Peer {
        std::unique_ptr<Conn> conn;
        PeerStats stats;
        uint8_t slot = 0;
        bool welcomed = false, closing = false;
        uint64_t attachedAt = 0, lastPoll = 0, lastTokenAt = 0;
        double nextSnap = 0, tokens = 0, msgTokens = 0;
        ReplicaPeer row{};                       // counts of the lists below, snapshot numbers
        std::vector<ReplicaTrack> tracks;        // by object id
        std::vector<int32_t> tracked, work, leaving;
        std::vector<uint64_t> data;              // numbers the client has
        std::vector<int32_t> freeData;           // by class
        std::vector<ReplicaSent> ring;           // power-of-two size >= history (index = seq & mask)
        // Incremental relevance: a full grid pass when a viewer moved more than `slack` since the last one,
        // else only the objects in the change log since logPos are re-tested.
        bool full = true;
        std::vector<float> viewers, fullViewers; // three numbers each
        uint64_t logPos = 0;
        uint32_t srtt = 0;
        uint32_t nextInput = 1, lastApplied = 0;
        int gapWait = 0;
        std::map<uint32_t, Bytes> inputs;
    };

    Schema schema;
    ServerOptions opt;
    Layout layout;
    Server* self = nullptr;
    uint64_t nextToken = 0;
    std::vector<Obj> objs{1};                    // index = id; 0 unused
    std::vector<ReplicaThing> things{1};         // the same
    std::vector<uint64_t> numbers;               // quantized values of all objects, and when each field changed last
    std::vector<std::vector<int32_t>> freeNumbers;   // by class
    std::set<ObjectId> ruled;                    // objects with visibility overrides
    std::vector<ReplicaSight> sights;            // these overrides, in order of the objects
    bool ruledChanged = false;
    // Change log: ids created / destroyed / moved / changed / re-owned / re-visibility'd, once per epoch each.
    std::vector<int32_t> changeLog;
    uint64_t logStart = 0;                       // absolute index of changeLog[0]
    std::vector<uint64_t> logged{0};             // by id: epoch it was last logged
    float slack = 0;                             // viewer movement that does not need a full relevance pass
    std::vector<ObjectId> freeIds;               // FIFO: oldest freed first
    size_t freeHead = 0;
    std::array<std::unique_ptr<Peer>, 256> peers;
    uint32_t tick = 0;
    uint64_t epoch = 1;                          // ++ after every broadcast; set() stamps changes with it
    ServerStats stats;
    std::vector<ObjectId> relDirty;
    // The ordered stream guarantees one shared base for continuously eligible
    // peers. Only retain pre-change values until this broadcast.
    std::map<std::pair<ObjectId, int>, std::string> deltaBases;
    bool inPoll = false;
    float cell = 32;
    ReplicaCells cells{};
    std::vector<int32_t> cellStart, everywhere, owned, found;
    std::vector<ReplicaSpot> spots;
    std::vector<ReplicaPick> picks;
    std::vector<ReplicaRank> ranks;
    std::vector<ReplicaEvent> events;
    std::vector<ReplicaValue> values;            // set, but not yet in `numbers` (see settle)

    Impl(const Schema& s, ServerOptions o) : schema(s), opt(o), layout(s), freeNumbers(s.size()) {
        opt.snapshotRate = std::clamp(opt.snapshotRate, 1, 1000);
        opt.tickRate = std::clamp(opt.tickRate, 1, 10000);
        opt.history = std::clamp(opt.history, 2, 1024);
        opt.maxSnapshotBytes = std::clamp(opt.maxSnapshotBytes, 64, 120000);
        opt.maxInputsPerTick = std::max(1, opt.maxInputsPerTick);
        opt.inputGapTicks = std::max(0, opt.inputGapTicks);
        if (!(opt.defaultRadius > 0)) opt.defaultRadius = 64;
        float maxRadius = opt.defaultRadius;
        for (size_t c = 0; c < schema.size(); ++c) maxRadius = std::max(maxRadius, schema.cls(ClassId(c)).radius);
        cell = std::max(opt.cellSize > 0 ? opt.cellSize : 32.0f, maxRadius * 1.15f / 64.0f);
    }

    void logChange(ObjectId id) {
        if (logged[id] == epoch) return;
        logged[id] = epoch;
        changeLog.push_back(int32_t(id));
    }
    // Many changes go into the numbers at once: before a broadcast, and before anything else that looks at them.
    static constexpr size_t kMostValues = 1024;
    void settle() {
        if (values.empty()) return;
        const size_t end = changeLog.size();
        changeLog.resize(end + values.size());
        const SmallMemory memory;
        const int count = nemi_fdg_replica_change(all(things), classes(), all(layout.fields), all(numbers), all(values), epoch, all(logged),
                                                  items(std::span(changeLog).subspan(end)));
        changeLog.resize(end + size_t(count));
        values.clear();
    }
    uint64_t logEnd() const { return logStart + changeLog.size(); }

    Obj* obj(ObjectId id) { return id && id < objs.size() && things[id].alive ? &objs[id] : nullptr; }
    const Obj* obj(ObjectId id) const { return id && id < objs.size() && things[id].alive ? &objs[id] : nullptr; }
    float radiusOf(ClassId c) const { float r = schema.cls(c).radius; return r > 0 ? r : opt.defaultRadius; }

    void release(ObjectId id) {
        Obj& o = objs[id];
        if (o.refs) --o.refs;
        if (!things[id].alive && o.refs == 0) freeIds.push_back(id);
    }

    Items classes() const { return all(layout.rows); }
    ReplicaClass row(ClassId c) const {
        const ClassRow& r = layout.rows[c];
        return {r.reliable, r.first, r.fields, r.sent, r.snaps, r.slots, r.full};
    }
    size_t block(ClassId c) const { return size_t(layout.rows[c].slots + layout.rows[c].snaps + 1); }

    // ---------------------------------------------------------------- sending helpers
    void sendReliable(Peer& p, const Bytes& b) {
        p.conn->send(b);
        p.stats.reliableBytes += b.size();
        stats.reliableBytes += b.size();
    }
    void sendField(Peer& p, ObjectId id, const Obj& o, int f) {
        ByteWriter w;
        w.u8(uint8_t(Msg::Field)); w.u32(id); w.u16(uint16_t(things[id].kind)); w.u8(things[id].age); w.u8(uint8_t(f));
        writeValue(w, layout.classes[size_t(things[id].kind)].fields[size_t(f)], o.values[size_t(f)]);
        sendReliable(p, w.buf);
    }
    void sendReject(Peer& p, RejectReason why) {
        ByteWriter w; w.u8(uint8_t(Msg::Reject)); w.u8(uint8_t(why));
        sendReliable(p, w.buf);
        p.closing = true;
    }

    void invalidateOwner(ObjectId id, Obj& o) {
        const uint8_t owner = things[id].owner;
        if (o.sentPrivate && owner) {
            ByteWriter w;
            w.u32(id); w.u64(o.lease); w.u8(0); // ordered revocation on the same reliable stream
            self->send(owner, o.privateChannel, w.buf);
        }
        o.sentPrivate = false;
        o.lease = ++nextToken;
    }

    // ---------------------------------------------------------------- peers
    void drop(uint8_t slot) {
        auto& pp = peers[slot];
        if (!pp) return;
        bool was = pp->welcomed;
        for (int i = 0; i < pp->row.listed; ++i) release(ObjectId(pp->tracked[size_t(i)]));
        pp->conn->close();
        pp.reset();
        // A newly authenticated peer may immediately reuse this numeric slot.
        for (ObjectId id = 1; id < objs.size(); ++id) {
            Obj& o = objs[id];
            if (!things[id].alive) continue;
            if (things[id].owner == slot) self->setOwner(id, 0);
            if (!o.vis.empty() && visOf(o, slot) >= 0) self->resetVisibility(id, slot);
        }
        if (was && self->onLeave) self->onLeave(slot);
    }

    void handleAck(Peer& p, uint32_t newest, uint32_t bits, uint64_t now) {
        const SmallMemory memory;
        const int64_t took = nemi_fdg_replica_arrived(one(p.row), all(p.ring), newest, bits, now);
        if (took == -2) ++stats.rejected;
        if (took >= 0) p.srtt = p.srtt ? (p.srtt * 7 + uint32_t(took)) / 8 : uint32_t(took);
    }

    void handleInput(Peer& p, const Bytes& m, uint64_t now) {
        ByteReader r(m.data() + 1, m.size() - 1);
        uint32_t newest = r.u32(), bits = r.u32();
        uint8_t count = r.u8();
        uint32_t first = r.u32();
        if (!r.ok() || count > kMaxInputFramesPerPacket) { ++stats.rejected; return; }
        std::vector<Bytes> frames(count);
        for (auto& f : frames) {
            uint16_t n = r.u16();
            if (!r.ok() || n > opt.maxInputBytes) { ++stats.rejected; return; }
            f.resize(n);
            for (auto& b : f) b = r.u8();
        }
        if (!r.ok() || !r.atEnd()) { ++stats.rejected; return; }
        handleAck(p, newest, bits, now);
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t s = first + i;
            if (s == 0 || s < p.nextInput) continue;                       // already applied or skipped
            if (s - p.nextInput >= kInputWindow) {
                // far ahead: the start of a stream we never saw (lost join packets) resyncs; else hostile
                if (p.inputs.empty() && i == 0) p.nextInput = s;
                else { ++stats.rejected; continue; }
            }
            if (p.inputs.size() >= kMaxPendingInputs) { ++stats.rejected; continue; }
            p.inputs.emplace(s, std::move(frames[i]));
        }
    }

    void handleMessage(Peer& p, const Bytes& m) {
        ByteReader r(m.data() + 1, m.size() - 1);
        uint16_t channel = r.u16();
        Bytes payload;
        if (!readBytes(r, payload, opt.maxMessageBytes) || !r.atEnd()) { ++stats.rejected; return; }
        if (p.msgTokens < 1) {
            ++stats.rejected;
            if (self->onRateLimited) self->onRateLimited(p.slot, channel, payload);
            return;
        }
        p.msgTokens -= 1;
        if (self->onMessage) self->onMessage(p.slot, channel, payload);
    }

    void handleHello(Peer& p, const Bytes& m, uint64_t now) {
        if (p.welcomed) return;
        ByteReader r(m.data() + 1, m.size() - 1);
        uint32_t magic = r.u32(), protocol = r.u32();
        uint64_t hash = r.u64();
        if (!r.ok() || magic != kMagic || protocol != kProtocol) { sendReject(p, RejectReason::Protocol); return; }
        if (hash != schema.hash()) { sendReject(p, RejectReason::Schema); return; }
        p.welcomed = true;
        ByteWriter w;
        w.u8(uint8_t(Msg::Welcome)); w.u32(kProtocol); w.u8(p.slot); w.u16(uint16_t(std::min(opt.tickRate, 65535)));
        w.u16(uint16_t(std::min(opt.snapshotRate, 65535)));
        sendReliable(p, w.buf);
        const double interval = 1000.0 / opt.snapshotRate;
        p.nextSnap = double(now) + std::fmod(p.slot * 7.0, interval);   // spread clients over the interval
        p.lastTokenAt = now;
        p.stats.bytesPerSecond = opt.bytesPerSecond;
        p.tokens = double(p.stats.bytesPerSecond) / opt.snapshotRate;
        p.msgTokens = opt.maxMessagesPerSecond;
        p.full = true;
        p.logPos = logEnd();
        if (self->onJoin) self->onJoin(p.slot);
    }

    void deliverInputs(Peer& p) {
        int n = 0;
        while (n < opt.maxInputsPerTick && !p.closing) {
            auto it = p.inputs.begin();
            if (it == p.inputs.end()) break;
            if (it->first < p.nextInput) { p.inputs.erase(it); continue; }
            if (it->first != p.nextInput) {
                if (p.gapWait >= opt.inputGapTicks) { p.nextInput = it->first; p.gapWait = 0; continue; }
                ++p.gapWait;
                break;
            }
            uint32_t s = it->first;
            Bytes frame = std::move(it->second);
            p.inputs.erase(it);
            p.nextInput = s + 1;
            p.lastApplied = s;
            p.gapWait = 0;
            ++n;
            ++stats.inputs;
            if (self->onInput) self->onInput(p.slot, s, frame);
        }
    }

    // ---------------------------------------------------------------- interest
    static int visOf(const Obj& o, uint8_t slot) {
        for (auto& [s, on] : o.vis) if (s == slot) return on ? 1 : 0;
        return -1;
    }

    void listSights() {
        if (!ruledChanged) return;
        ruledChanged = false;
        sights.clear();
        for (const ObjectId id : ruled) {
            things[id].sight = int32_t(sights.size());
            for (auto& [slot, on] : objs[id].vis) sights.push_back({int32_t(id), slot, on});
        }
    }
    void visibilityChanged(ObjectId id) {
        ruledChanged = true;
        if (objs[id].vis.empty()) { ruled.erase(id); things[id].sight = -1; }
        else ruled.insert(id);
    }

    void buildGrid() {
        cellStart.resize(std::bit_ceil(std::max<size_t>(things.size(), 16)) + 1);
        grow(spots, things.size());
        grow(everywhere, things.size() * 2);
        grow(owned, things.size() + 256);
        grow(found, things.size() + 2);
        const SmallMemory memory;
        cells = nemi_fdg_replica_cells(all(things), cell, opt.interest3d, opt.defaultRadius, all(cellStart), all(spots), all(everywhere), all(owned));
    }

    void snapshot(Peer& p, uint64_t now) {
        const double perSnap = double(p.stats.bytesPerSecond) / opt.snapshotRate;
        p.tokens = std::min(p.tokens + double(p.stats.bytesPerSecond) * double(now - std::min(now, p.lastTokenAt)) / 1000.0,
                            2 * perSnap);
        p.lastTokenAt = now;
        const size_t n = things.size();
        grow(p.tracks, n);
        grow(p.tracked, n);
        grow(p.work, n);
        grow(p.leaving, n);
        grow(picks, n + 1);
        grow(ranks, n + 1);
        grow(events, 2 * n);

        const SmallMemory memory;
        const uint64_t pending = logEnd() - std::min(p.logPos, logEnd());
        std::span<const int32_t> changes;
        size_t room = 0;
        const bool full = p.full || p.logPos < logStart || pending > size_t(p.row.listed) + 64 ||
                          nemi_fdg_replica_moved(all(p.viewers), all(p.fullViewers), cells.slack);
        if (full) {
            stats.interestChecks += uint64_t(nemi_fdg_replica_look(all(things), all(sights), classes(), all(p.tracks), one(p.row), cells, cell, opt.interest3d,
                                                                   all(cellStart), all(spots), all(everywhere), all(owned), all(p.viewers), all(found)));
            room = size_t(found[1]);
            p.fullViewers = p.viewers;
            p.full = false;
        } else {
            changes = std::span<const int32_t>(changeLog).subspan(size_t(p.logPos - logStart));
            for (const int32_t id : changes)
                if (things[size_t(id)].alive && !p.tracks[size_t(id)].on) room += block(ClassId(things[size_t(id)].kind));
        }
        p.logPos = logEnd();
        if (p.data.size() < size_t(p.row.used) + room) p.data.resize(std::max(size_t(p.row.used) + room, p.data.size() * 3 / 2));

        const ReplicaTurn turn{now, epoch, uint64_t(std::max(0.0, p.tokens) * 8), tick, p.lastApplied, opt.history, opt.maxSnapshotBytes, layout.classBits, full};
        ReplicaMade made{};
        Bytes out(size_t(opt.maxSnapshotBytes) + 32);
        nemi_fdg_replica_snapshot(all(things), all(sights), classes(), all(layout.snaps), all(numbers), all(p.tracks), one(p.row), all(p.tracked),
                                  all(p.work), all(p.leaving), all(p.data), all(p.freeData), all(p.ring), all(found), items(changes), all(p.viewers),
                                  one(turn), all(picks), all(ranks), all(events), all(out), one(made));
        out.resize(size_t(made.bytes));
        for (int i = 0; i < made.events; ++i) {
            const ReplicaEvent& e = events[size_t(i)];
            const auto id = ObjectId(e.thing);
            if (e.kind == 2) {
                ByteWriter w; w.u8(uint8_t(Msg::Forget)); w.u32(id); w.u8(things[id].age);
                sendReliable(p, w.buf);
                release(id);
                continue;
            }
            if (e.kind == 0) ++objs[id].refs;
            for (uint64_t rest = e.fields; rest; rest &= rest - 1) {
                const int f = std::countr_zero(rest);
                if (e.kind == 1 || !(objs[id].values[size_t(f)] == kEmpty)) sendField(p, id, objs[id], f);
            }
        }
        p.tokens -= double(out.size());
        p.conn->sendLatest(out);
        p.stats.relevant = uint64_t(made.relevant);
        ++p.stats.snapshots;
        p.stats.snapshotBytes += out.size();
        p.stats.starved += uint64_t(made.starved);
        stats.relevant += uint64_t(made.relevant);
        stats.starved += uint64_t(made.starved);
        stats.evaluated += uint64_t(made.looked);
        stats.interestChecks += uint64_t(made.checks);
        stats.deltaFields += uint64_t(made.differences);
        stats.creates += uint64_t(made.whole);
        stats.entries += uint64_t(made.entries);
        ++stats.snapshots;
        stats.snapshotBytes += out.size();
    }

    // Drops the change-log prefix every client has read; a client far behind falls back to a full pass.
    void trimLog() {
        uint64_t minPos = logEnd();
        for (auto& pp : peers) if (pp && pp->welcomed) minPos = std::min(minPos, pp->logPos);
        if (changeLog.size() > 8 * objs.size() + 4096) {
            for (auto& pp : peers) if (pp) { pp->full = true; pp->logPos = logEnd(); }
            minPos = logEnd();
        }
        if (minPos > logStart && (minPos - logStart) * 2 >= changeLog.size()) {
            changeLog.erase(changeLog.begin(), changeLog.begin() + long(minPos - logStart));
            logStart = minPos;
        }
    }

    void flushReliable() {
        listSights();
        const SmallMemory memory;
        for (ObjectId id : relDirty) {
            Obj* o = obj(id);
            if (!o || !o->relDirty) continue;
            std::map<int, Bytes> patches;
            for (auto it = deltaBases.lower_bound({id, 0}); it != deltaBases.end() && it->first.first == id; ++it) {
                int f = it->first.second;
                if (!(o->relDirty & (uint64_t(1) << f))) continue;
                ByteWriter w;
                w.u8(uint8_t(Msg::FieldDelta)); w.u32(id); w.u16(uint16_t(things[id].kind)); w.u8(things[id].age); w.u8(uint8_t(f));
                if (writeFieldDelta(w, it->second, o->values[size_t(f)].s)) patches.emplace(f, std::move(w.buf));
            }
            for (auto& pp : peers) {
                if (!pp || !pp->welcomed || pp->closing || id >= pp->tracks.size() || !pp->tracks[id].on) continue;
                ReplicaTrack& t = pp->tracks[id];
                if (!t.seen || nemi_fdg_replica_distance(all(things), all(sights), all(pp->tracks), int32_t(id), pp->slot, all(pp->viewers)) < 0) {
                    t.late |= o->relDirty;
                    continue;
                }
                for (uint64_t rest = o->relDirty; rest; rest &= rest - 1) {
                    const int f = std::countr_zero(rest);
                    const uint64_t bit = uint64_t(1) << f;
                    auto patch = patches.find(f);
                    // Never leak the hidden baseline, even via its checksum.
                    if (patch != patches.end() && !(t.late & bit)) sendReliable(*pp, patch->second);
                    else sendField(*pp, id, *o, f);
                }
                t.late &= ~o->relDirty;
            }
            o->relDirty = 0;
        }
        relDirty.clear();
        deltaBases.clear();
    }
};

// ---------------------------------------------------------------- public API
Server::Server(const Schema& schema, ServerOptions options) : impl_(std::make_unique<Impl>(schema, options)) { impl_->self = this; }
Server::~Server() { for (auto& p : impl_->peers) if (p) p->conn->close(); }

ObjectId Server::create(ClassId cls) {
    auto& I = *impl_;
    if (cls >= I.schema.size()) return kNoObject;
    ObjectId id;
    if (I.freeHead < I.freeIds.size()) {
        id = I.freeIds[I.freeHead++];
        if (I.freeHead > 1024 && I.freeHead * 2 > I.freeIds.size()) {
            I.freeIds.erase(I.freeIds.begin(), I.freeIds.begin() + long(I.freeHead));
            I.freeHead = 0;
        }
    } else {
        if (I.objs.size() >= kMaxObjectId) return kNoObject;
        id = ObjectId(I.objs.size());
        I.objs.emplace_back();
        I.things.push_back({});
        I.logged.push_back(0);
    }
    auto& o = I.objs[id];
    o = Impl::Obj{};
    o.birth = ++I.nextToken;
    const auto& L = I.layout.rows[cls];
    o.values.assign(size_t(L.fields), Value{});
    const ClassDef& c = I.schema.cls(cls);
    int32_t at;
    if (auto& spare = I.freeNumbers[cls]; !spare.empty()) {
        at = spare.back();
        spare.pop_back();
    } else {
        at = int32_t(I.numbers.size());
        I.numbers.resize(I.numbers.size() + I.block(cls));
    }
    I.things[id] = {.changed = I.epoch, .x = 0, .y = 0, .z = 0, .radius = !c.alwaysRelevant && c.positionField >= 0 ? I.radiusOf(cls) : 0,
                    .priority = c.priority, .at = at,
                    .kind = cls, .position = c.positionField, .sight = -1, .owner = 0, .age = uint8_t(I.things[id].age + 1), .alive = true};
    const SmallMemory memory;
    nemi_fdg_replica_begin(I.row(cls), all(I.layout.fields), all(I.numbers), one(I.things[id]), I.epoch);
    I.logChange(id);
    return id;
}

void Server::destroy(ObjectId id) {
    auto& I = *impl_;
    auto* o = I.obj(id);
    if (!o) return;
    I.settle();
    I.invalidateOwner(id, *o);
    if (o->relDirty)
        I.deltaBases.erase(I.deltaBases.lower_bound({id, 0}), I.deltaBases.upper_bound({id, 63}));
    const uint32_t refs = o->refs;
    if (!o->vis.empty()) { o->vis.clear(); I.visibilityChanged(id); }
    *o = Impl::Obj{};
    o->refs = refs;
    // Its class and generation stay until every client has forgotten it.
    ReplicaThing& t = I.things[id];
    t.alive = false;
    t.owner = 0;
    I.freeNumbers[size_t(t.kind)].push_back(t.at);
    I.logChange(id);
    if (refs == 0) I.freeIds.push_back(id);
}

bool Server::exists(ObjectId id) const { return impl_->obj(id) != nullptr; }

// A field of the reliable path.
static void setReliable(Server::Impl& I, Server::Impl::Obj& o, ObjectId id, int field, const Value& v) {
    const FieldLayout& f = I.layout.classes[size_t(I.things[id].kind)].fields[size_t(field)];
    Value& cur = o.values[size_t(field)];
    Value n = normalize(f, v);
    if (normalize(f, cur) == n) { cur = v; return; }
    if (!(o.relDirty & (uint64_t(1) << field)) && I.schema.cls(ClassId(I.things[id].kind)).fields[size_t(field)].delta && !cur.s.empty())
        I.deltaBases.emplace(std::make_pair(id, field), std::move(cur.s));
    cur = f.comps == 0 ? n : v;
    if (!o.relDirty) I.relDirty.push_back(id);
    o.relDirty |= uint64_t(1) << field;
}

void Server::set(ObjectId id, int field, const Value& v) {
    const FieldUpdate update{field, v};
    setFields(id, std::span(&update, 1));
}

void Server::setFields(ObjectId id, std::span<const FieldUpdate> updates) {
    auto& I = *impl_;
    auto* o = I.obj(id);
    if (!o) return;
    const auto fields = I.layout.classes[size_t(I.things[id].kind)].fields;
    for (const FieldUpdate& u : updates) {
        if (u.field < 0 || size_t(u.field) >= fields.size()) continue;
        if (fields[size_t(u.field)].snap < 0) { setReliable(I, *o, id, u.field, u.value); continue; }
        const Value& v = u.value;
        I.values.push_back({v.i, v.f[0], v.f[1], v.f[2], v.f[3], u.field, int32_t(id)});
        o->values[size_t(u.field)] = v;
    }
    if (I.values.size() >= Impl::kMostValues) I.settle();
}

const Value& Server::get(ObjectId id, int field) const {
    auto* o = impl_->obj(id);
    if (!o || field < 0 || size_t(field) >= o->values.size()) return kEmpty;
    return o->values[size_t(field)];
}

bool Server::setInterest(ObjectId id, float radius, float priority, int positionField) {
    auto& I = *impl_;
    auto* o = I.obj(id);
    if (!o || !std::isfinite(radius) || !std::isfinite(priority) ||
        (radius != 0 && (radius < 0.1f || radius > 1024)) || priority < 0.1f || priority > 10 ||
        positionField < -1) return false;
    if (positionField == -1) positionField = I.things[id].position;
    if (positionField < 0 && radius > 0) return false;
    if (positionField != I.things[id].position) {
        const auto& fields = I.schema.cls(ClassId(I.things[id].kind)).fields;
        const size_t index = size_t(positionField);
        if (index >= fields.size() || fields[index].kind != FieldKind::Vec3 || fields[index].reliable) return false;
        I.settle();
        I.things[id].position = positionField;
        const SmallMemory memory;
        nemi_fdg_replica_place(I.row(ClassId(I.things[id].kind)), all(I.layout.fields), all(I.numbers), one(I.things[id]));
    } else if (I.things[id].radius == radius && I.things[id].priority == priority) return true;
    I.things[id].radius = radius;
    I.things[id].priority = priority;
    I.logChange(id);
    return true;
}

void Server::setOwner(ObjectId id, uint8_t slot) {
    auto& I = *impl_;
    auto* o = I.obj(id);
    if (!o || I.things[id].owner == slot) return;
    I.settle();
    ReplicaThing& t = I.things[id];
    const ClassRow& L = I.layout.rows[size_t(t.kind)];
    I.invalidateOwner(id, *o);
    t.owner = slot;
    t.changed = I.epoch;
    I.numbers[size_t(t.at + L.slots - 1)] = slot;
    I.numbers[size_t(t.at + L.slots + L.snaps)] = I.epoch;
    I.logChange(id);
}

uint8_t Server::ownerOf(ObjectId id) const { return impl_->obj(id) ? impl_->things[id].owner : 0; }

uint64_t Server::incarnation(ObjectId id) const {
    auto* o = impl_->obj(id);
    return o ? o->birth : 0;
}

uint64_t Server::ownerLease(ObjectId id) const {
    auto* o = impl_->obj(id);
    const uint8_t owner = ownerOf(id);
    if (!o || !owner || Impl::visOf(*o, owner) == 0) return 0;
    const auto& peer = impl_->peers[owner];
    return peer && peer->welcomed && !peer->closing ? o->lease : 0;
}

bool Server::sendOwner(ObjectId id, uint16_t channel, const Bytes& payload) {
    auto* o = impl_->obj(id);
    if (!ownerLease(id) || payload.size() > 4096 || (o->sentPrivate && o->privateChannel != channel)) return false;
    ByteWriter w;
    w.u32(id); w.u64(o->lease); w.u8(1);
    writeBytes(w, payload);
    send(impl_->things[id].owner, channel, w.buf);
    o->sentPrivate = true;
    o->privateChannel = channel;
    return true;
}

void Server::setVisibleTo(ObjectId id, uint8_t slot, bool on) {
    auto* o = impl_->obj(id);
    if (!o || slot == 0) return;
    if (!on && impl_->things[id].owner == slot && Impl::visOf(*o, slot) != 0) impl_->invalidateOwner(id, *o);
    impl_->logChange(id);
    for (auto& [s, v] : o->vis) if (s == slot) { v = on; impl_->ruledChanged = true; return; }
    o->vis.push_back({slot, on});
    impl_->visibilityChanged(id);
}

void Server::resetVisibility(ObjectId id, uint8_t slot) {
    auto* o = impl_->obj(id);
    if (!o) return;
    impl_->logChange(id);
    if (slot == 0) o->vis.clear();
    else o->vis.erase(std::remove_if(o->vis.begin(), o->vis.end(), [&](auto& e) { return e.first == slot; }), o->vis.end());
    impl_->visibilityChanged(id);
}

uint8_t Server::attach(std::unique_ptr<Conn> connection) {
    auto& I = *impl_;
    if (!connection) return 0;
    for (int s = 1; s < 256; ++s) {
        if (I.peers[size_t(s)]) continue;
        auto p = std::make_unique<Impl::Peer>();
        p->conn = std::move(connection);
        p->slot = uint8_t(s);
        size_t ring = 1;
        while (ring < size_t(I.opt.history)) ring <<= 1;
        p->ring.resize(ring);
        p->freeData.resize(I.schema.size());
        p->row.slot = s;
        I.peers[size_t(s)] = std::move(p);
        return uint8_t(s);
    }
    ByteWriter w; w.u8(uint8_t(Msg::Reject)); w.u8(uint8_t(RejectReason::Full));
    connection->send(w.buf);
    connection->update(nowMs());
    return 0;
}

void Server::kick(uint8_t slot) {
    auto& I = *impl_;
    auto& p = I.peers[slot];
    if (!p || p->closing) return;
    I.sendReject(*p, RejectReason::Kicked);
    if (!I.inPoll) { p->conn->update(p->lastPoll); I.drop(slot); }
}

std::vector<uint8_t> Server::clients() const {
    std::vector<uint8_t> out;
    for (auto& p : impl_->peers) if (p && p->welcomed && !p->closing) out.push_back(p->slot);
    return out;
}

std::optional<PeerStats> Server::peerStats(uint8_t slot) const {
    const auto& p = impl_->peers[slot];
    if (!p || !p->welcomed || p->closing) return std::nullopt;
    return p->stats;
}

bool Server::setPeerBudget(uint8_t slot, int bytesPerSecond) {
    auto& p = impl_->peers[slot];
    if (!p || !p->welcomed || p->closing) return false;
    if (bytesPerSecond != 0 && (bytesPerSecond < 4096 || bytesPerSecond > 10000000)) return false;
    p->stats.bytesPerSecond = bytesPerSecond ? bytesPerSecond : impl_->opt.bytesPerSecond;
    // Preserve debt, and never grant fresh credit just for changing a setting.
    p->tokens = std::min(p->tokens, 2.0 * p->stats.bytesPerSecond / impl_->opt.snapshotRate);
    return true;
}

void Server::setViewers(uint8_t slot, const std::vector<std::array<float, 3>>& points) {
    auto& p = impl_->peers[slot];
    if (!p) return;
    p->viewers.clear();
    for (auto& v : points)
        if (std::isfinite(v[0]) && std::isfinite(v[1]) && std::isfinite(v[2]) && p->viewers.size() < 48)
            p->viewers.insert(p->viewers.end(), v.begin(), v.end());
}

void Server::setViewer(uint8_t slot, std::array<float, 3> point) {
    auto& p = impl_->peers[slot];
    if (!p) return;
    p->viewers.clear();
    if (std::isfinite(point[0]) && std::isfinite(point[1]) &&
        std::isfinite(point[2]))
        p->viewers.assign(point.begin(), point.end());
}

uint32_t Server::rttMs(uint8_t slot) const {
    auto& p = impl_->peers[slot];
    if (!p) return 0;
    uint32_t r = p->conn->rttMs();
    return r ? r : p->srtt;
}

void Server::send(uint8_t slot, uint16_t channel, const Bytes& payload) {
    auto& I = *impl_;
    ByteWriter w;
    w.u8(uint8_t(Msg::Remote)); w.u16(channel); writeBytes(w, payload);
    for (auto& p : I.peers)
        if (p && p->welcomed && !p->closing && (slot == 0 || p->slot == slot)) I.sendReliable(*p, w.buf);
}

void Server::poll(uint64_t now) {
    auto& I = *impl_;
    I.inPoll = true;
    for (int s = 1; s < 256; ++s) {
        auto* p = I.peers[size_t(s)].get();
        if (!p) continue;
        if (p->closing) { p->conn->update(now); I.drop(uint8_t(s)); continue; }
        p->conn->update(now);
        if (!p->attachedAt) p->attachedAt = now ? now : 1;
        double dt = double(now - std::min(now, p->lastPoll ? p->lastPoll : now)) / 1000.0;
        p->lastPoll = now;
        p->msgTokens = std::min(p->msgTokens + dt * I.opt.maxMessagesPerSecond, 2.0 * I.opt.maxMessagesPerSecond);
        if (p->conn->state() == ConnState::Closed) { I.drop(uint8_t(s)); continue; }
        Bytes m;
        for (int n = 0; n < kMaxMessagesPerPoll && !p->closing && p->conn->recv(m); ++n) {
            if (m.empty()) { ++I.stats.rejected; continue; }
            switch (Msg(m[0])) {
            case Msg::Hello: I.handleHello(*p, m, now); break;
            case Msg::Input: if (p->welcomed) I.handleInput(*p, m, now); break;
            case Msg::Message: if (p->welcomed) I.handleMessage(*p, m); break;
            default: ++I.stats.rejected; break;
            }
            if (!I.peers[size_t(s)]) break;   // dropped from a callback
        }
        if (!I.peers[size_t(s)] || p->closing) continue;
        if (!p->welcomed && now - p->attachedAt > I.opt.helloTimeoutMs) { I.sendReject(*p, RejectReason::Timeout); continue; }
        if (p->welcomed) I.deliverInputs(*p);
    }
    I.inPoll = false;
}

void Server::tick() { ++impl_->tick; }

void Server::broadcast(uint64_t now) {
    auto& I = *impl_;
    I.settle();
    I.flushReliable();
    bool grid = false;
    const double interval = 1000.0 / I.opt.snapshotRate;
    for (auto& pp : I.peers) {
        if (!pp || !pp->welcomed || pp->closing || double(now) < pp->nextSnap) {
            if (pp && !pp->closing) pp->conn->update(now);   // flush reliable traffic
            continue;
        }
        if (!grid) { I.listSights(); I.buildGrid(); grid = true; }
        I.snapshot(*pp, now);
        pp->nextSnap += interval;
        if (pp->nextSnap <= double(now)) pp->nextSnap = double(now) + interval;
        pp->conn->update(now);
    }
    I.trimLog();
    ++I.epoch;
}

uint32_t Server::serverTick() const { return impl_->tick; }
const ServerStats& Server::stats() const { return impl_->stats; }

} // namespace nemi::net::replica
