#include "WorldShard.h"
#include "engine/core/HashPrimitives.h"
#include "engine/core/NumericMode.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <bit>
#include <set>

namespace nemi::net::shard {
namespace {
using namespace fledge::detail;
constexpr uint8_t kPart = 1, kAck = 2;
constexpr uint64_t kResendMs = 200;
constexpr size_t kAudits = 64, kPacketHead = 31, kPacketEnd = 8;   // bytes around those of a packet

template <class Regions> std::vector<ShardRegion> rows(const Regions& list) {
    std::vector<ShardRegion> out;
    out.reserve(list.size());
    for (const auto& [cell, n] : list) out.push_back({cell.x, cell.y, cell.z, int32_t(n)});
    return out;
}

// The region of each place with its server, and a bit for every server that owns something within `around` of it.
struct Reach {
    std::vector<ShardStand> stands;
    std::vector<ShardRegion> at;
    std::vector<uint64_t> hear;
    void add(Vec3 p, Real around) {
        const auto whole = [](Real v) { return int32_t(v.floorInt()); };
        stands.push_back({whole(p.x), whole(p.z), whole(p.x - around), whole(p.z - around), whole(p.x + around), whole(p.z + around)});
    }
    void find(const RegionMap& map, int cellSize) {
        const auto owners = rows(map.cells());
        at.resize(stands.size());
        hear.resize(stands.size());
        nemi_fdg_shard_reach(items(std::span(stands)), items(std::span(owners)), cellSize, items(std::span(at)), items(std::span(hear)));
    }
};
template <class T> std::string packed(T value) { std::string out; Archive a(&out); io(a, value); return out; }
} // namespace

void io(Archive& a, Cell& c) { a(c.x, c.y, c.z); }
void io(Archive& a, Effect& e) { a(e.target, e.source, e.order, e.kind, e.value); }
void io(Archive& a, RegionMove& m) { io(a, m.cell); io(a, m.to); }
void io(Archive& a, WorldAudit& w) { a(w.tick, w.checksum, w.entities); }

struct WorldShard::Message {
    std::vector<RegionMove> moves;
    std::vector<Effect> effects;
    uint64_t checksum = 0, held = 0, spawned = 0, removed = 0, first = 0;
    std::map<Cell, uint32_t> load;
    std::vector<EntityState> arrivals, copies;
};

struct ShardCodec {
    using S = WorldShard;
    static void io(Archive& a, S::EntityState& s) { nemi::io(a, s.id); nemi::io(a, s.parts); }
    static void io(Archive& a, S::Orders& o) { list(a, o.effects); list(a, o.moves); }
    static void io(Archive& a, S::Waiting& w) { nemi::io(a, w.to); nemi::io(a, w.tick); nemi::io(a, w.bytes); }
    static void io(Archive& a, S::Message& m) {
        list(a, m.moves); list(a, m.effects);
        a(m.checksum, m.held, m.spawned, m.removed, m.first);
        uint32_t n = a.count(m.load.size(), 16);
        auto it = m.load.begin();
        for (uint32_t i = 0; i < n && a.ok(); ++i) {
            Cell c; uint32_t v = 0;
            if (a.writing()) { c = it->first; v = it->second; ++it; }
            shard::io(a, c); nemi::io(a, v);
            if (!a.writing()) m.load[c] = v;
        }
        list(a, m.arrivals); list(a, m.copies);
    }
    static void io(Archive& a, Effect& e) { shard::io(a, e); }
    static void io(Archive& a, RegionMove& m) { shard::io(a, m); }
    template <class T> static void list(Archive& a, std::vector<T>& v) {
        const uint32_t n = a.count(v.size());
        if (!a.writing()) v.assign(n, T{});
        for (uint32_t i = 0; i < n && a.ok(); ++i) io(a, v[i]);
    }
    template <class T> static std::string write(T value) { std::string out; Archive a(&out); io(a, value); return out; }
    template <class T> static bool read(const std::string& in, T& value) { Archive a(in); io(a, value); return a.ok() && !a.remaining(); }
};

RegionMap RegionMap::split(int servers, int reach) {
    RegionMap m;
    std::vector<ShardRegion> all(reach > 0 ? size_t(reach) * size_t(reach) * 4 : 0);
    nemi_fdg_shard_split(servers, reach, items(std::span(all)));
    for (const auto& r : all) m.owners_.emplace_hint(m.owners_.end(), Cell{r.x, r.y, r.z}, uint16_t(r.server));
    return m;
}

std::optional<RegionMove> balanceMove(const RegionMap& map, int servers, const std::map<Cell, uint32_t>& load) {
    const ThreadMemory memory;
    const auto owners = rows(map.cells()), many = rows(load);
    const ShardRegion r = nemi_fdg_shard_balance(items(std::span(owners)), items(std::span(many)), servers);
    return r.server < 0 ? std::optional<RegionMove>() : RegionMove{{r.x, r.y, r.z}, uint16_t(r.server)};
}

// ---- One tick as the game sees it ----

const Neighbour* ShardTick::find(EntityId id) const {
    const auto it = std::lower_bound(list_->begin(), list_->end(), id, [](const Neighbour& n, EntityId v) { return n.id < v; });
    return it != list_->end() && it->id == id ? &*it : nullptr;
}
void ShardTick::near(Vec3 at, Real radius, std::vector<Neighbour>& out) const {
    out.clear();
    if (radius > halo_) fault_ = "a step looked farther than the halo";
    const auto find = pick<Real>(nemi_fdg_shard_near, nemi_fdg_shard_near_float);
    const int n = find(items(std::span(places_)), items(std::span(squares_)), items(std::span(next_)), value(at), value(halo_), value(radius), items(std::span(found_)));
    out.reserve(size_t(n));
    for (int i = 0; i < n; ++i) out.push_back((*list_)[size_t(found_[size_t(i)])]);
}
void ShardTick::emit(EntityId source, EntityId target, uint32_t kind, std::string value) {
    effects_.push_back({target, source, emitted_[source]++, kind, std::move(value)});
}
Entity ShardTick::spawn(EntityId parent) {
    // The top bit keeps these apart from the numbers a game gives its first world.
    const EntityId id = splitMix64(fnvMix64(fnvMix64(splitMix64(parent), tick_), born_[parent]++)) | 1ull << 63;
    const Entity e = world_->create();
    world_->add<ShardId>(e, ShardId{id});
    if (owned_->contains(id) || !fresh_.emplace(id, e).second) fault_ = "two new entities got one number";
    return e;
}
void ShardTick::remove(EntityId id) { if (owned_->contains(id)) removed_.push_back(id); }

// ---- Start and restart ----

WorldShard::WorldShard(const WorldShardRules& rules, int index, int servers, ShardJournal& journal, size_t partBytes)
    : rules_(rules), index_(index), servers_(servers), journal_(journal), partBytes_(std::max<size_t>(partBytes, 64)) {
    uint64_t h = fnv1a64(rules_.name);
    for (const uint64_t v : {uint64_t(rules_.version), uint64_t(rules_.cellSize), rules_.halo.bits(), uint64_t(servers), uint64_t(rules_.checksumEvery),
                             uint64_t(rules_.balanceEvery), uint64_t(kNumericMode)}) h = fnv1a64Le(h, v);
    for (const auto& c : rules_.components.list_) h = fnv1a64Le(fnv1a64Le(fnv1a64(c.id, h), c.version), c.visible);
    contract_ = h;
}

std::unique_ptr<WorldShard> WorldShard::open(const WorldShardRules& rules, int index, int servers, const RegionMap& map,
                                             ShardJournal& journal, std::string* why, size_t partBytes) {
    std::string reason;
    const auto refuse = [&](std::string text) { if (why) *why = std::move(text); return nullptr; };
    if (servers < 1 || servers > kMaxServers || index < 0 || index >= servers) return refuse("a world has 1 to 64 servers");
    if (rules.cellSize < 1 || rules.halo <= 0_fx || !rules.position || !rules.populate || !rules.step || rules.components.list_.empty())
        return refuse("the rules are not complete");
    for (const auto& [cell, owner] : map.cells()) if (owner >= servers || cell.y) return refuse("a region belongs to a server that does not exist");
    std::unique_ptr<WorldShard> s(new WorldShard(rules, index, servers, journal, partBytes));
    if (!s->start(map, reason)) return refuse(reason);
    return s;
}

bool WorldShard::start(const RegionMap& map, std::string& why) {
    std::string saved;
    std::vector<std::string> records;
    lease_ = journal_.take(saved, records, why);
    if (!lease_) return false;
    if (!saved.empty()) {
        if (!restore(saved, records, why)) return false;
        ++incarnation_;
        pending_.push_back(std::string(1, char(Record::Start)) + packed(incarnation_));
        if (!flush()) { why = fault_; return false; }
        return true;
    }
    incarnation_ = 1;
    map_ = map;
    bool twice = false;
    std::map<EntityId, Entity> all;
    rules_.populate(world_, [&](EntityId id) {
        const Entity e = world_.create();
        world_.add<ShardId>(e, ShardId{id});
        twice |= !id || id >> 63 || !all.emplace(id, e).second;
        return e;
    });
    if (twice) { why = "the first world has an entity number that is zero, too large or used twice"; return false; }
    first_ = all.size();
    Reach reach;
    for (const auto& [id, e] : all) reach.add(rules_.position(world_, e), Real{});
    reach.find(map_, rules_.cellSize);
    size_t i = 0;
    for (const auto& [id, e] : all) {
        if (reach.at[i++].server == index_) owned_.emplace(id, e);
        else world_.destroy(e);
    }
    if (!journal_.replace(lease_, snapshot())) { why = "the journal cannot be written"; return false; }
    return true;
}

std::string WorldShard::snapshot() const {
    std::string out;
    Archive a(&out);
    const auto put = [&](auto value) { io(a, value); };
    uint64_t contract = contract_, tick = tick_, first = first_, spawned = spawned_, removed = removed_;
    uint32_t incarnation = incarnation_;
    uint64_t closed = std::max(closed_, tick_);
    a(contract, incarnation, tick, closed, first, spawned, removed);
    uint32_t n = a.count(map_.cells().size());
    for (const auto& [cell, owner] : map_.cells()) { put(Cell(cell)); put(uint16_t(owner)); }
    auto effects = effects_;
    ShardCodec::list(a, effects);
    n = a.count(orders_.size());
    for (const auto& [at, orders] : orders_) { put(uint64_t(at)); auto o = orders; ShardCodec::io(a, o); }
    n = a.count(owned_.size());
    for (const auto& [id, e] : owned_) { auto s = capture(id, e, false); ShardCodec::io(a, s); }
    n = a.count(outbox_.size());
    for (auto w : outbox_) ShardCodec::io(a, w);
    n = a.count(inbox_.size());
    for (const auto& [at, from] : inbox_) { put(uint64_t(at)); put(from); }
    (void)n;
    return out;
}

bool WorldShard::restore(const std::string& saved, const std::vector<std::string>& records, std::string& why) {
    Archive a(saved);
    uint64_t contract = 0;
    a(contract, incarnation_, tick_, closed_, first_, spawned_, removed_);
    if (contract != contract_) { why = "the journal belongs to a world with other rules"; return false; }
    for (uint32_t i = 0, n = a.count(0, 14); i < n && a.ok(); ++i) { Cell c; uint16_t s = 0; io(a, c); io(a, s); map_.set(c, s); }
    ShardCodec::list(a, effects_);
    for (uint32_t i = 0, n = a.count(0); i < n && a.ok(); ++i) { uint64_t at = 0; io(a, at); ShardCodec::io(a, orders_[at]); }
    for (uint32_t i = 0, n = a.count(0); i < n && a.ok(); ++i) {
        EntityState s;
        ShardCodec::io(a, s);
        const Entity e = a.ok() ? install(world_, s, false) : Entity{};
        if (!e.valid() || !owned_.emplace(s.id, e).second) a.fail();
    }
    for (uint32_t i = 0, n = a.count(0); i < n && a.ok(); ++i) ShardCodec::io(a, outbox_.emplace_back());
    for (uint32_t i = 0, n = a.count(0); i < n && a.ok(); ++i) { uint64_t at = 0; io(a, at); io(a, inbox_[at]); }
    if (!a.ok() || a.remaining()) { why = "the snapshot is damaged"; return false; }
    for (const auto& r : records) {
        const std::string body = r.empty() ? r : r.substr(1);
        Archive in(body);
        switch (r.empty() ? Record{} : Record(r[0])) {
        case Record::Start: io(in, incarnation_); break;
        case Record::Closed: io(in, closed_); break;
        case Record::Input: {
            uint16_t from = 0; uint64_t at = 0; std::string bytes;
            io(in, from); io(in, at); io(in, bytes);
            if (at >= tick_) inbox_[at][from] = std::move(bytes);
            break;
        }
        case Record::Order: {
            uint64_t at = 0; Orders o;
            io(in, at); ShardCodec::io(in, o);
            auto& to = orders_[at];
            to.effects.insert(to.effects.end(), o.effects.begin(), o.effects.end());
            to.moves.insert(to.moves.end(), o.moves.begin(), o.moves.end());
            break;
        }
        default: in.fail();
        }
        if (!in.ok() || in.remaining()) { why = "the journal is damaged"; return false; }
    }
    return true;
}

void WorldShard::fail(std::string why) {
    if (fault_.empty()) fault_ = std::move(why);
    packets_.clear(); acks_.clear();
}
bool WorldShard::flush() {
    if (!fault_.empty()) return false;
    if (!pending_.empty() && !journal_.append(lease_, pending_)) { fail("the journal cannot be written"); return false; }
    pending_.clear();
    return true;
}

// ---- Entities ----

WorldShard::EntityState WorldShard::capture(EntityId id, Entity e, bool visibleOnly) const {
    EntityState s{id, {}};
    const auto& list = rules_.components.list_;
    std::string bytes;
    for (size_t i = 0; i < list.size(); ++i) {
        if (visibleOnly && !list[i].visible) continue;
        bytes.clear();
        if (list[i].write(world_, e, bytes)) s.parts.emplace_back(uint16_t(i), bytes);
    }
    return s;
}
Entity WorldShard::install(World& to, const EntityState& s, bool visibleOnly) const {
    const auto& list = rules_.components.list_;
    const Entity e = to.create();
    to.add<ShardId>(e, ShardId{s.id});
    int last = -1;
    for (const auto& [i, bytes] : s.parts) {
        if (i >= list.size() || int(i) <= last) return {};
        last = i;
        if (visibleOnly && !list[i].visible) continue;
        if (!list[i].read(to, e, bytes)) return {};
    }
    return e;
}
WorldAudit WorldShard::own() const {
    WorldAudit w{tick_, 0, owned_.size()};
    for (const auto& [id, e] : owned_) w.checksum += splitMix64(fnv1a64(ShardCodec::write(capture(id, e, false))));
    return w;
}

// ---- A tick ----

void WorldShard::compose() {
    Message common;
    if (const auto o = orders_.find(tick_); o != orders_.end()) {
        common.effects = std::move(o->second.effects);
        common.moves = std::move(o->second.moves);
        orders_.erase(o);
    }
    common.effects.insert(common.effects.end(), effects_.begin(), effects_.end());
    effects_.clear();
    common.held = owned_.size(); common.spawned = spawned_; common.removed = removed_; common.first = first_;
    if (rules_.checksumEvery && tick_ % rules_.checksumEvery == 0) common.checksum = own().checksum;
    const bool balance = rules_.balanceEvery && tick_ && tick_ % rules_.balanceEvery == 0;
    const auto servers = static_cast<size_t>(servers_);
    std::vector<std::vector<EntityState>> arrivals(servers), copies(servers);
    std::vector<EntityId> leaving;
    views_.clear();
    Reach reach;
    reach.stands.reserve(owned_.size());
    for (const auto& [id, e] : owned_) reach.add(rules_.position(world_, e), rules_.halo);
    reach.find(map_, rules_.cellSize);
    size_t i = 0;
    for (const auto& [id, e] : owned_) {
        const ShardRegion& at = reach.at[i];
        const uint64_t hear = reach.hear[i++];
        if (balance) ++common.load[{at.x, at.y, at.z}];
        if (at.server != index_) { arrivals[size_t(at.server)].push_back(capture(id, e, false)); leaving.push_back(id); }
        if (at.server != index_ && std::has_single_bit(hear)) continue;
        const auto visible = capture(id, e, true);
        for (uint64_t left = hear; left; left &= left - 1) {
            const int s = std::countr_zero(left);
            if (s == index_) views_.push_back(visible);
            else if (s != at.server) { copies[size_t(s)].push_back(visible); ++stats_.copies; }
        }
    }
    for (const EntityId id : leaving) { world_.destroy(owned_.at(id)); owned_.erase(id); }
    stats_.left += leaving.size();
    self_ = ShardCodec::write(common);
    for (int s = 0; s < servers_; ++s) {
        if (s == index_) continue;
        common.arrivals = std::move(arrivals[size_t(s)]);
        common.copies = std::move(copies[size_t(s)]);
        outbox_.push_back({uint16_t(s), tick_, ShardCodec::write(common)});
    }
    composed_ = true;
}

bool WorldShard::step() {
    std::vector<Message> messages(static_cast<size_t>(servers_));
    auto& in = inbox_[tick_];
    for (int s = 0; s < servers_; ++s)
        if (!ShardCodec::read(s == index_ ? self_ : in.at(uint16_t(s)), messages[size_t(s)])) { fail("a message of server " + std::to_string(s) + " is damaged"); return false; }

    WorldAudit audit{tick_, 0, 0};
    uint64_t spawned = 0, removed = 0;
    std::vector<Effect> effects;
    std::vector<RegionMove> moves;
    std::map<Cell, uint32_t> load;
    World seen;
    std::vector<Neighbour> list;
    const auto look = [&](const EntityState& s) {
        const Entity e = install(seen, s, true);
        if (e.valid()) list.push_back({s.id, rules_.position(seen, e), e});
        return e.valid();
    };
    bool good = true;
    for (const auto& v : views_) good &= look(v);
    for (auto& m : messages) {
        audit.checksum += m.checksum; audit.entities += m.held; spawned += m.spawned; removed += m.removed;
        good &= m.first == first_;
        effects.insert(effects.end(), std::make_move_iterator(m.effects.begin()), std::make_move_iterator(m.effects.end()));
        moves.insert(moves.end(), m.moves.begin(), m.moves.end());
        for (const auto& [cell, n] : m.load) load[cell] += n;
        for (const auto& s : m.arrivals) {
            const Entity e = install(world_, s, false);
            good &= e.valid() && owned_.emplace(s.id, e).second && look(s);
        }
        for (const auto& s : m.copies) good &= look(s);
        stats_.arrived += m.arrivals.size();
    }
    std::sort(list.begin(), list.end(), [](const Neighbour& a, const Neighbour& b) { return a.id < b.id; });
    for (size_t i = 1; i < list.size(); ++i) good &= list[i - 1].id != list[i].id;
    if (!good) { fail("an entity has two owners or cannot be read"); return false; }
    if (audit.entities != first_ + spawned - removed) { fail("entities of the world were lost"); return false; }

    ShardTick t;
    t.tick_ = tick_; t.world_ = &world_; t.seen_ = &seen; t.owned_ = &owned_; t.list_ = &list; t.halo_ = rules_.halo;
    static_assert(sizeof(t.squares_[0]) == sizeof(ShardSquare));
    t.places_.reserve(list.size());
    for (const auto& n : list) t.places_.push_back(n.at);
    t.squares_.resize(std::bit_ceil(list.size() * 2 + 8));
    t.next_.resize(list.size());
    t.found_.resize(list.size());
    pick<Real>(nemi_fdg_shard_squares, nemi_fdg_shard_squares_float)(items(std::span(t.places_)), value(rules_.halo), items(std::span(t.squares_)), items(std::span(t.next_)));
    std::sort(effects.begin(), effects.end(), [](const Effect& a, const Effect& b) {
        return std::tie(a.target, a.source, a.order, a.kind, a.value) < std::tie(b.target, b.source, b.order, b.kind, b.value);
    });
    if (rules_.apply) for (const auto& e : effects) if (const auto it = owned_.find(e.target); it != owned_.end()) rules_.apply(t, e.target, it->second, e);
    rules_.step(t);
    if (!t.fault_.empty()) { fail(t.fault_); return false; }
    for (const EntityId id : t.removed_) if (const auto it = owned_.find(id); it != owned_.end()) { world_.destroy(it->second); owned_.erase(it); ++removed_; }
    spawned_ += t.fresh_.size();
    owned_.merge(t.fresh_);
    effects_ = std::move(t.effects_);

    if (moves.empty() && !load.empty()) if (const auto m = balanceMove(map_, servers_, load)) moves.push_back(*m);
    for (const auto& m : moves) if (m.to < servers_ && map_.ownerOf(m.cell) != m.to) { map_.set(m.cell, m.to); ++stats_.regionsMoved; }
    if (rules_.checksumEvery && tick_ % rules_.checksumEvery == 0) { audits_.push_back(audit); if (audits_.size() > kAudits) audits_.pop_front(); }
    inbox_.erase(tick_);
    ++tick_;
    composed_ = false;
    return true;
}

void WorldShard::update(uint64_t nowMs, uint64_t goal) {
    if (!fault_.empty()) return;
    while (tick_ < goal) {
        if (!composed_) compose();
        if (const auto in = inbox_.find(tick_); servers_ > 1 && (in == inbox_.end() || int(in->second.size()) < servers_ - 1)) break;
        if (!step()) return;
        if (rules_.snapshotEvery && tick_ % rules_.snapshotEvery == 0) {
            if (!journal_.replace(lease_, snapshot())) return fail("the journal cannot be written");
            pending_.clear();
        }
    }
    if (const uint64_t open = tick_ + composed_; open > closed_) {
        closed_ = open;
        pending_.push_back(std::string(1, char(Record::Closed)) + packed(closed_));
    }
    if (!flush()) return;
    // Only now, with everything on disk, may others hear of it.
    for (const auto& [to, tick] : acks_) send(to, kAck, tick, nullptr, 0, 0, 1);
    acks_.clear();
    for (auto& w : outbox_) {
        if (w.sent && nowMs - w.sentAt < kResendMs) continue;
        if (w.sent) ++stats_.resent;
        w.sent = true; w.sentAt = nowMs;
        const size_t parts = std::max<size_t>(1, (w.bytes.size() + partBytes_ - 1) / partBytes_);
        if (parts > 0xffff) return fail("a message is too large");
        for (size_t i = 0; i < parts; ++i) {
            const size_t at = i * partBytes_;
            send(w.to, kPart, w.tick, w.bytes.data() + at, std::min(partBytes_, w.bytes.size() - at), uint16_t(i), uint16_t(parts));
        }
    }
}

// ---- Messages ----

void WorldShard::send(uint16_t to, uint8_t kind, uint64_t tick, const char* data, size_t n, uint16_t part, uint16_t parts) {
    std::vector<uint8_t> out(kPacketHead + n + kPacketEnd);
    if (n) std::memcpy(out.data() + kPacketHead, data, n);
    nemi_fdg_shard_seal({contract_, tick, index_, kind, part, parts, int32_t(n)}, items(std::span(out)));
    stats_.sentBytes += out.size();
    packets_.push_back({to, std::move(out)});
}
bool WorldShard::poll(ShardPacket& out) {
    if (packets_.empty()) return false;
    out = std::move(packets_.front());
    packets_.pop_front();
    return true;
}
void WorldShard::receive(const uint8_t* data, size_t n) {
    if (!fault_.empty()) return;
    const ShardWord w = nemi_fdg_shard_open(items(std::span(data, n)));
    if (w.kind < 0) return;
    const auto from = uint16_t(w.from), part = uint16_t(w.part), parts = uint16_t(w.parts);
    const uint64_t tick = w.tick;
    switch (nemi_fdg_shard_heard(w, contract_, tick_, servers_, index_)) {
    case 1: ++stats_.refused; return;
    case 2: std::erase_if(outbox_, [&](const Waiting& o) { return o.to == from && o.tick == tick; }); return;
    case 3: acks_.emplace_back(from, tick); return;
    case 4: break;
    default: return;
    }
    auto& p = parts_[{from, tick}];
    if (p.count != parts) p = {parts, 0, std::vector<std::string>(parts)};
    if (p.bytes[part].empty()) { p.bytes[part].assign(reinterpret_cast<const char*>(data) + kPacketHead, size_t(w.size)); ++p.have; }
    if (p.have < p.count) return;
    std::string whole;
    for (const auto& b : p.bytes) whole += b;
    parts_.erase({from, tick});
    accept(from, tick, std::move(whole));
}
void WorldShard::accept(uint16_t from, uint64_t tick, std::string bytes) {
    auto& slot = inbox_[tick];
    if (const auto it = slot.find(from); it != slot.end()) {
        if (it->second != bytes) return fail("server " + std::to_string(from) + " sent two different messages for one tick");
    } else {
        std::string r(1, char(Record::Input));
        Archive a(&r);
        io(a, from); io(a, tick); io(a, bytes);
        pending_.push_back(std::move(r));
        slot.emplace(from, std::move(bytes));
    }
    acks_.emplace_back(from, tick);
}

bool WorldShard::take(uint64_t at, Orders o) {
    if (!fault_.empty()) return false;
    std::string r(1, char(Record::Order));
    Archive a(&r);
    io(a, at); ShardCodec::io(a, o);
    pending_.push_back(std::move(r));
    if (!flush()) return false;
    auto& to = orders_[at];
    to.effects.insert(to.effects.end(), o.effects.begin(), o.effects.end());
    to.moves.insert(to.moves.end(), o.moves.begin(), o.moves.end());
    return true;
}
// The message of the current tick may be out already, also before a restart; then the order goes with the next one.
bool WorldShard::order(Effect e) { return take(std::max(closed_, tick_ + composed_), {{std::move(e)}, {}}); }
bool WorldShard::moveRegion(Cell cell, uint16_t to) { return to < servers_ && !cell.y && take(std::max(closed_, tick_ + composed_), {{}, {{cell, to}}}); }

std::vector<uint16_t> WorldShard::waitingFor() const {
    std::vector<uint16_t> out;
    const auto in = inbox_.find(tick_);
    for (int s = 0; s < servers_; ++s) if (s != index_ && (in == inbox_.end() || !in->second.contains(uint16_t(s)))) out.push_back(uint16_t(s));
    return out;
}
} // namespace nemi::net::shard
