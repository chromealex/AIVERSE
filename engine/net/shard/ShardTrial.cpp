#include "ShardTrial.h"
#include "engine/core/HashPrimitives.h"
#include <algorithm>

namespace aiverse::net::shard {
namespace {
constexpr int kTicksPerSecond = 20;
uint64_t draw(EntityId id, uint64_t salt) { return splitMix64(fnvMix64(splitMix64(id), salt)); }
Vec3 place(uint64_t r, const CrowdOptions& o) {
    if (o.gather) return {Real::fromInt(int64_t(r % 9)) - 4_fx + Real::fromInt(o.reach * o.cellSize / 2), 0_fx, Real::fromInt(int64_t(r >> 8) % 9) - 4_fx + Real::fromInt(o.reach * o.cellSize / 2)};
    const int64_t side = int64_t(o.reach) * o.cellSize * 2 - 2;
    return {Real::fromRatio(int64_t(r % 1000) * side, 1000) - Real::fromInt(side / 2), 0_fx, Real::fromRatio(int64_t((r >> 20) % 1000) * side, 1000) - Real::fromInt(side / 2)};
}
std::string coinValue(uint32_t n) { std::string out; Archive a(&out); io(a, n); return out; }
uint32_t coinsOf(const Effect& e) { uint32_t n = 0; Archive a(e.value); io(a, n); return n; }
} // namespace

WorldShardRules crowdRules(const CrowdOptions& o) {
    WorldShardRules r;
    r.name = "crowd"; r.cellSize = o.cellSize; r.halo = 3_fx;
    r.snapshotEvery = 32; r.checksumEvery = 1; r.balanceEvery = o.balanceEvery;
    r.components.add<Walker>("walker", true);
    r.components.add<Purse>("purse");
    r.position = [](const World& w, Entity e) { return w.tryGetConst<Walker>(e)->at; };
    r.populate = [o](World& w, const std::function<Entity(EntityId)>& create) {
        for (int i = 1; i <= o.people; ++i) {
            const Entity e = create(EntityId(i));
            Walker walker;
            CrowdOptions spread = o; spread.gather = false;
            walker.at = place(draw(EntityId(i), o.seed), spread);
            walker.goal = place(draw(EntityId(i), o.seed + 1), o);
            w.add<Walker>(e, std::move(walker));
            w.add<Purse>(e, Purse{10, 0, 0});
        }
    };
    r.apply = [](ShardTick& t, EntityId, Entity e, const Effect& effect) {
        if (effect.kind == kCoinEffect) { auto& p = t.world().get<Purse>(e); const auto n = coinsOf(effect); p.coins += n; p.got += n; }
        if (effect.kind == kCallEffect) { Archive a(effect.value); io(a, t.world().get<Walker>(e).goal); }
    };
    r.step = [o](ShardTick& t) {
        std::vector<Neighbour> near;
        const Real dt = Real::fromRatio(1, kTicksPerSecond);
        for (const auto& [id, e] : t.owned()) {
            Walker w = *t.seen().tryGetConst<Walker>(t.find(id)->entity); // everyone moves from the same moment
            w.goal = t.world().get<Walker>(e).goal;
            auto& purse = t.world().get<Purse>(e);
            Vec3 way = w.goal - w.at;
            const Real far = way.length();
            if (far < 1_fx) { w.goal = place(draw(id, o.seed + 2 + ++w.stage), o); way = {}; }
            else way = way * (3_fx / far);
            t.near(w.at, 2_fx, near);
            const Neighbour* friendly = nullptr;
            for (const auto& n : near) {
                if (n.id == id) continue;
                const Vec3 off = w.at - n.at;
                const Real d2 = off.lengthSq();
                if (d2 > Real::fromRatio(1, 100)) way += off * (Real::fromRatio(3, 2) / (d2 + Real::fromRatio(1, 4)));
                else way.x += id < n.id ? 1_fx : -1_fx;
                if (!friendly && !t.seen().tryGetConst<Walker>(n.entity)->leaving) friendly = &n;
            }
            w.speed = w.speed + (way - w.speed) * Real::fromRatio(1, 5);
            w.at += w.speed * dt;
            const uint64_t luck = draw(id, t.tick() * 4 + 1000);
            if (friendly && purse.coins && luck % 40 == 0) { --purse.coins; ++purse.given; t.emit(id, friendly->id, kCoinEffect, coinValue(1)); }
            if (luck % 6000 == 77) { // a child starts with half of the coins
                const Entity child = t.spawn(id);
                auto& own = t.world().get<Purse>(e); // adding an entity may move the components
                Walker young = w;
                young.at.x += 1_fx; young.stage = young.leaving = 0;
                const Purse half{own.coins / 2, 0, 0};
                own.coins -= half.coins;
                t.world().add<Walker>(child, std::move(young));
                t.world().add<Purse>(child, Purse{half});
            }
            if (w.leaving || luck % 6000 == 99) ++w.leaving;
            t.world().get<Walker>(e) = w;
            if (w.leaving > 3 && friendly) { t.emit(id, friendly->id, kCoinEffect, coinValue(t.world().get<Purse>(e).coins)); t.remove(id); }
        }
    };
    return r;
}

ShardCluster::ShardCluster(WorldShardRules rules, int servers, const RegionMap& map, ShardNetwork network, uint64_t seed, size_t partBytes)
    : rules_(std::move(rules)), map_(map), network_(network), partBytes_(partBytes), random_(seed) {
    for (int i = 0; i < servers; ++i) {
        nodes_.push_back({std::make_unique<MemoryJournal>(), nullptr});
        nodes_.back().shard = WorldShard::open(rules_, i, servers, map_, *nodes_.back().journal, &trouble_, partBytes_);
    }
}
void ShardCluster::kill(int i) { if (nodes_[size_t(i)].shard) ++stops; nodes_[size_t(i)].shard.reset(); }
bool ShardCluster::revive(int i) {
    auto& n = nodes_[size_t(i)];
    if (!n.shard) n.shard = WorldShard::open(rules_, i, servers(), map_, *n.journal, &trouble_, partBytes_);
    return n.shard != nullptr;
}
void ShardCluster::round(uint64_t goal, uint32_t ms) {
    now_ += ms;
    std::sort(air_.begin(), air_.end(), [](const Flying& a, const Flying& b) { return std::tie(a.at, a.order) < std::tie(b.at, b.order); });
    size_t landed = 0;
    for (; landed < air_.size() && air_[landed].at <= now_; ++landed)
        if (auto* s = server(air_[landed].packet.to)) s->receive(air_[landed].packet.bytes.data(), air_[landed].packet.bytes.size());
    air_.erase(air_.begin(), air_.begin() + std::ptrdiff_t(landed));
    for (int i = 0; i < servers(); ++i) {
        if (!server(i) && (!reviveAtOnce || !revive(i))) continue;
        auto& s = *server(i);
        s.update(now_, goal);
        for (ShardPacket p; s.poll(p);) {
            for (uint32_t copies = 1 + (random_.below(100) < network_.repeatPercent); copies; --copies)
                if (random_.below(100) >= network_.lossPercent) air_.push_back({now_ + random_.below(network_.delayMs + 1), ++order_, p});
        }
        if (!s.fault().empty()) { trouble_ = s.fault(); kill(i); }
    }
}
bool ShardCluster::run(uint64_t goal, uint64_t rounds) {
    for (; rounds; --rounds) {
        bool done = true;
        for (int i = 0; i < servers(); ++i) done &= server(i) && server(i)->tick() >= goal;
        if (done) return true;
        round(goal);
    }
    return false;
}
bool ShardCluster::whole(WorldAudit& out, std::string& why) const {
    out = {};
    std::map<EntityId, int> owners;
    for (int i = 0; i < servers(); ++i) {
        const auto* s = server(i);
        if (!s) { why = "a server is down"; return false; }
        const auto part = s->own();
        if (i && part.tick != out.tick) { why = "the servers are at different ticks"; return false; }
        out.tick = part.tick; out.checksum += part.checksum; out.entities += part.entities;
        for (const auto& [id, e] : s->owned()) if (!owners.emplace(id, i).second) { why = "an entity has two owners"; return false; }
    }
    return true;
}
uint64_t ShardCluster::coins() const {
    uint64_t n = 0;
    for (int i = 0; i < servers(); ++i) if (const auto* s = server(i)) {
        for (const auto& [id, e] : s->owned()) n += s->world().tryGetConst<Purse>(e)->coins;
        for (const auto& e : s->effects()) if (e.kind == kCoinEffect) n += coinsOf(e);
    }
    return n;
}

TrialResult shardTrial(const TrialOptions& o) {
    TrialResult r;
    const auto rules = crowdRules(o.crowd);
    const auto map = RegionMap::split(o.servers, o.crowd.reach);
    ShardCluster one(rules, 1, RegionMap::split(1, o.crowd.reach)), many(rules, o.servers, map, o.network, o.crowd.seed);
    many.reviveAtOnce = true;
    Random random(o.crowd.seed + 7);
    std::vector<WorldAudit> expected;
    uint32_t left = o.stops;
    const auto fail = [&](std::string why) { r.why = std::move(why); return r; };
    for (uint64_t t = 0; t < o.ticks; ++t) {
        if (!one.run(t + 1) || !one.server(0)->audits().size()) return fail("one server: " + one.trouble());
        expected.push_back(one.server(0)->audits().back());
        // The next server stops during one of its next writes, before or after the bytes are safe.
        if (left && t * (o.stops + 1) / o.ticks > o.stops - left) {
            auto& j = many.journal(int(random.below(uint32_t(o.servers))));
            j.stopAt(j.writes() + 1 + random.below(6), random.below(2) != 0);
            --left;
        }
        if (!many.run(t + 1, 20000)) return fail("the servers did not continue: " + many.trouble());
        for (int i = 0; i < o.servers; ++i) if (many.server(i)->audits().empty() || many.server(i)->audits().back() != expected.back())
            return fail("tick " + std::to_string(t) + " differs from one server");
    }
    WorldAudit a, b;
    if (!one.whole(a, r.why) || !many.whole(b, r.why)) return r;
    if (a != b) return fail("the worlds differ at the end");
    if (one.coins() != uint64_t(o.crowd.people) * 10 || many.coins() != one.coins()) return fail("coins were lost or made");
    r.same = true;
    r.ticks = b.tick; r.checksum = b.checksum; r.entities = b.entities; r.stops = many.stops;
    for (int i = 0; i < o.servers; ++i) {
        const auto& s = many.server(i)->stats();
        r.moved += s.arrived; r.copies += s.copies; r.resent += s.resent; r.bytes += s.sentBytes;
        r.regionsMoved = std::max(r.regionsMoved, s.regionsMoved);
    }
    return r;
}
} // namespace aiverse::net::shard
