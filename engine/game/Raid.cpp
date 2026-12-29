// Extraction raids: match phases, extraction points, channels, interactables, loot, objectives, receipts
// (Raid.h, docs/raid.md).
#include "Systems.h"
#include "engine/game/fledge/MatchSession.h"
#include <algorithm>
#include <cstdio>

namespace nemi::game {

using namespace detail;

namespace {
const char* statusName(uint8_t s) {
    static const char* n[] = {"waiting", "in_raid", "extracted", "dead", "timeout", "abandoned", "failed"};
    return s < 7 ? n[s] : "?";
}
std::string hex(uint64_t v) { char b[20]; std::snprintf(b, sizeof b, "%016llx", (unsigned long long)v); return b; }
bool resolved(uint8_t s) { return s >= uint8_t(RaidStatus::Extracted); }
// defend objectives whose units (own / allied, alive) are all there: done (the player gets out with them)
template <class Count> void completeDefend(Simulation& sim, const RaidRules& R, RaidPlayer& p, Count&& alive) {
    for (size_t k = 0; k < R.objectives.size(); ++k) {
        const RaidObjectiveDef& o = R.objectives[k];
        if (o.kind != RaidObjKind::Defend || p.objDone[k] || alive(o.type) < o.count) continue;
        p.objDone[k] = 1;
        p.objProgress[k] = o.count;
        sim.emit({kEvRaidObjective, p.slot, kNullEntity, kNullEntity, int64_t(k) | int64_t(1) << 16, {}});
    }
}
} // namespace

namespace {
const RaidRules kNoRaid{};
const RaidRules& rulesOf(const World& w) { const RaidRules* r = raidRules(w); return r ? *r : kNoRaid; }
} // namespace
static int defenders(Simulation& sim, GameCore& m, uint8_t player, uint16_t type);
static void addSorted(std::vector<std::pair<uint16_t, int>>& v, uint16_t item, int n);

RaidStore* raidStore(Simulation& sim) { return sim.world().resource<RaidStore>(); }

void setupRaid(Simulation& sim, GameCore& m, const Json& map) {
    const RaidRules& RD = sim.world().setResource<RaidRules>(raidRulesForMap(m.rules(), map));   // kept without the block too (isRaider)
    for (const auto& pi : sim.players())
        if (sim.world().tryGet<RaidPlayer>(sim.playerEntity(pi.slot))) sim.world().remove<RaidPlayer>(sim.playerEntity(pi.slot));
    if (!RD.enabled) return;
    RaidStore& st = sim.world().setResource<RaidStore>();
    Hasher h;
    h.u64(sim.config().seed);
    h.str(map.dump(-1));
    st.matchId = h.value();
    for (auto& d : RD.points) {
        RaidPointState ps;
        ps.x = d.x; ps.z = d.z;
        st.points.push_back(ps);
    }
    const size_t nres = m.rules().resources.size();
    for (auto& pi : sim.players()) {
        if (raidersOf(sim, m, pi.slot).empty()) continue;   // enemies / AI armies are not raiders
        RaidPlayer p;
        p.slot = pi.slot;
        p.team = pi.team;
        p.hadRaider = true;
        p.carriedRes.assign(nres, Real{});
        p.securedRes.assign(nres, Real{});
        p.objProgress.assign(RD.objectives.size(), 0);
        p.objDone.assign(RD.objectives.size(), 0);
        const Entity seat = sim.playerEntity(pi.slot);
        if (auto* had = sim.world().tryGet<RaidPlayer>(seat)) *had = std::move(p);
        else sim.world().add<RaidPlayer>(seat, std::move(p));
    }
}

bool raidCanUsePoint(Simulation& sim, GameCore& m, uint8_t player, int point) {
    const RaidRules& RD = rulesOf(sim.world());
    RaidStore* st = raidStore(sim);
    if (!st || point < 0 || size_t(point) >= RD.points.size()) return false;
    const RaidPointDef& d = RD.points[size_t(point)];
    if (d.team > 0 && m.teamOf(sim, player) != d.team) return false;
    if (d.follow && st->points[size_t(point)].caller && st->points[size_t(point)].caller != player) return false;
    for (auto& q : d.requires_) if (!raidObjectiveDone(sim, player, RD.findObjective(q))) return false;
    return true;
}

bool raidExtract(Simulation& sim, GameCore& m, uint8_t player, int point) { return callMatch(sim, MatchCall::RaidExtract, MatchArgs().add(int64_t(player)).add(int64_t(point))) != 0; }

bool raidResolve(Simulation& sim, GameCore& m, uint8_t player, RaidStatus s) {
    const RaidRules& RD = rulesOf(sim.world());
    RaidStore* st = raidStore(sim);
    RaidPlayer* p = st ? sideIf<RaidPlayer>(sim.world(), player) : nullptr;
    if (!p || resolved(p->status)) return false;
    if (s != RaidStatus::Extracted) {
        World& w = sim.world();
        // what was still carried is lost (dead raiders' bags were recorded in tickDeaths)
        w.each<Unit, Owner>([&](Entity e, Unit& u, Owner& o) {
            if (o.player != player || u.hp <= Real{}) return;
            if (auto* bag = w.tryGet<ItemBag>(e))
                for (size_t i = 0; i < bag->items.size(); ++i)
                    if (bag->items[i] >= 0) {
                        addSorted(p->lost, uint16_t(bag->items[i]), 1);
                        if (s == RaidStatus::Abandoned) bag->items[i] = -1;
                    }
            if (s == RaidStatus::Abandoned) { u.hp = Real{}; u.flags |= kUnitSilent; }
        });
        for (auto& r : p->carriedRes) r = Real{};
    }
    if (s == RaidStatus::Extracted) completeDefend(sim, RD, *p, [&](uint16_t t) { return defenders(sim, m, player, t); });
    st->channels.erase(std::remove_if(st->channels.begin(), st->channels.end(), [&](const RaidChannel& c) { return c.player == player; }), st->channels.end());
    p->status = uint8_t(s);
    p->endTick = sim.tick();
    sim.emit({kEvRaidPlayer, player, kNullEntity, kNullEntity, p->status, {}});
    return true;
}

int raidSpawnLoot(Simulation& sim, GameCore& m, int table, Vec3 at, uint8_t player) {
    const RaidRules& RD = rulesOf(sim.world());
    if (table < 0 || size_t(table) >= RD.loot.size()) return 0;
    const RaidLootTable& t = RD.loot[size_t(table)];
    MechState& ms = m.state(sim).mech;
    RaidPlayer* p = raidStore(sim) ? sideIf<RaidPlayer>(sim.world(), player) : nullptr;
    const int rolls = t.rollsMin == t.rollsMax ? t.rollsMin : sim.rng().range(t.rollsMin, t.rollsMax);
    int placed = 0;
    // ground spots around the container: a fixed ring, so the layout is part of the rules, not of the rng
    static const int kRing[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
    for (int r = 0; r < rolls; ++r) {
        if (t.total == 0) break;
        uint32_t pick = sim.rng().below(t.total);
        const RaidLootEntry* e = nullptr;
        for (auto& x : t.entries) { if (pick < x.weight) { e = &x; break; } pick -= x.weight; }
        if (!e) continue;
        const int count = e->countMin == e->countMax ? e->countMin : sim.rng().range(e->countMin, e->countMax);
        if (e->res >= 0) {
            if (p && p->status == uint8_t(RaidStatus::InRaid)) p->carriedRes[size_t(e->res)] += e->amount * int64_t(count);
            sim.emit({kEvRaidLoot, player, kNullEntity, kNullEntity, int64_t(e->res) | int64_t(count) << 16 | int64_t(1) << 40, at});
            continue;
        }
        if (e->item < 0) continue;
        for (int c = 0; c < count; ++c) {
            const int k = int(ms.groundItems.size()) % 8;
            Vec3 pos = at;
            pos.x += Real::fromRatio(kRing[k][0] * 3, 4);
            pos.z += Real::fromRatio(kRing[k][1] * 3, 4);
            ms.groundItems.push_back({pos, uint16_t(e->item), m.rules().mech.items[size_t(e->item)].charges});
            ++placed;
        }
        sim.emit({kEvRaidLoot, player, kNullEntity, kNullEntity, int64_t(e->item) | int64_t(count) << 16, at});
    }
    return placed;
}

bool raidGive(Simulation& sim, GameCore& m, uint8_t player, int item, int count, bool secured) {
    RaidPlayer* p = raidStore(sim) ? sideIf<RaidPlayer>(sim.world(), player) : nullptr;
    if (!p || item < 0 || size_t(item) >= m.rules().mech.items.size() || count <= 0) return false;
    if (secured) { addSorted(p->secured, uint16_t(item), count); return true; }
    int given = 0;
    for (Entity e : raidersOf(sim, m, player)) {
        auto* bag = sim.world().tryGet<ItemBag>(e);
        if (!bag) continue;
        for (size_t i = 0; i < bag->items.size() && given < count; ++i)
            if (bag->items[i] < 0) { bag->items[i] = int16_t(item); bag->charges[i] = m.rules().mech.items[size_t(item)].charges; ++given; }
    }
    return given == count;
}

// ---------------------------------------------------------------- objectives
bool raidObjectiveDone(Simulation& sim, uint8_t player, int k) {
    RaidStore* st = raidStore(sim);
    const RaidPlayer* p = st ? sideIf<RaidPlayer>(sim.world(), player) : nullptr;
    return p && k >= 0 && size_t(k) < p->objDone.size() && p->objDone[size_t(k)] == 1;
}

void raidProgress(Simulation& sim, uint8_t player, int k, int amount) {
    const RaidRules& RD = rulesOf(sim.world());
    RaidStore* st = raidStore(sim);
    RaidPlayer* p = st ? sideIf<RaidPlayer>(sim.world(), player) : nullptr;
    if (!p || k < 0 || size_t(k) >= RD.objectives.size() || p->objDone[size_t(k)] || resolved(p->status)) return;
    const RaidObjectiveDef& o = RD.objectives[size_t(k)];
    p->objProgress[size_t(k)] = std::max(0, std::min(o.count, p->objProgress[size_t(k)] + amount));
    if (p->objProgress[size_t(k)] < o.count) return;
    const uint8_t team = p->team;
    for (auto& q : sidesWith<RaidPlayer>(sim.world())) {
        if (q.slot != player && !(o.shared && q.team == team && !resolved(q.status))) continue;
        if (q.objDone[size_t(k)]) continue;
        q.objDone[size_t(k)] = 1;
        q.objProgress[size_t(k)] = o.count;
        sim.emit({kEvRaidObjective, q.slot, kNullEntity, kNullEntity, int64_t(k) | int64_t(1) << 16, {}});
    }
}

// Defend objectives: progress = the most defended units (own or allied, alive) seen at once; once `count` were there,
// fewer than `count` fails the raid for that player (status "failed", objective "lost"). Extracting with them alive
// completes it (raidResolve).
static int defenders(Simulation& sim, GameCore& m, uint8_t player, uint16_t type) {
    int n = 0;
    sim.world().each<Unit, Owner>([&](Entity, Unit& u, Owner& o) {
        if (u.type == type && u.hp > Real{} && !(u.flags & kUnitOffMap) && !m.hostile(sim, player, o.player)) ++n;
    });
    return n;
}

// ---------------------------------------------------------------- end of the raid, receipts
int64_t raidSecuredValue(const World& w, const RaidPlayer& p) {
    const RaidRules& RD = rulesOf(w);
    int64_t v = 0;
    for (auto& [it, n] : p.secured) v += RD.itemValue[it] * n;
    for (size_t r = 0; r < p.securedRes.size(); ++r) v += p.securedRes[r].toInt();
    return v;
}

std::string raidReceiptJson(Simulation& sim, GameCore& m, const RaidPlayer& p) {
    const RaidRules& RD = rulesOf(sim.world());
    const Rules& rules = m.rules();
    const RaidStore& st = *raidStore(sim);
    const std::string id = "raid-" + hex(st.matchId) + "-p" + std::to_string(p.slot);
    const bool out = p.status == uint8_t(RaidStatus::Extracted);
    Json j = Json::object();
    j.set("schema", Json::number(int64_t(1)));
    j.set("id", Json::string(id));                 // the meta operation id: consume once
    j.set("match", Json::string(hex(st.matchId)));
    j.set("mode", Json::string(RD.pvp ? "pvp" : "pve"));
    j.set("player", Json::number(int64_t(p.slot)));
    j.set("team", Json::number(int64_t(p.team)));
    j.set("outcome", Json::string(statusName(p.status)));
    j.set("final", Json::fromBool(st.phase == uint8_t(RaidPhase::Over)));
    if (out && p.point >= 0 && size_t(p.point) < RD.points.size()) j.set("point", Json::string(RD.points[size_t(p.point)].id));
    const uint32_t end = p.endTick ? p.endTick : sim.tick();
    j.set("ms", Json::number(int64_t(end >= st.phaseTick ? end - st.phaseTick : 0) * 1000 / int64_t(sim.tickRate())));   // raid time
    j.set("winner", Json::fromBool(st.phase == uint8_t(RaidPhase::Over) && st.winnerTeam > 0 && st.winnerTeam == p.team));
    bool req = out;
    for (size_t k = 0; k < RD.objectives.size(); ++k) if (RD.objectives[k].required && p.objDone[k] != 1) req = false;
    j.set("completed", Json::fromBool(req));
    j.set("value", Json::number(raidSecuredValue(sim.world(), p)));
    auto items = [&](const std::vector<std::pair<uint16_t, int>>& v) {
        Json o = Json::object();
        for (auto& [it, n] : v) o.set(rules.mech.items[it].id, Json::number(int64_t(n)));
        return o;
    };
    j.set("secured", items(p.secured));
    j.set("lost", items(p.lost));
    Json res = Json::object();
    for (size_t r = 0; r < p.securedRes.size(); ++r) if (q16(p.securedRes[r])) res.set(rules.resources[r].id, Json::number(p.securedRes[r]));
    j.set("resources", res);
    Json objs = Json::object();
    for (size_t k = 0; k < RD.objectives.size(); ++k) {
        Json o = Json::object();
        o.set("done", Json::fromBool(p.objDone[k] == 1));
        if (p.objDone[k] == 2) o.set("lost", Json::fromBool(true));
        o.set("progress", Json::number(int64_t(p.objProgress[k])));
        o.set("count", Json::number(int64_t(RD.objectives[k].count)));
        objs.set(RD.objectives[k].id, o);
    }
    j.set("objectives", objs);
    j.set("kills", Json::number(int64_t(p.kills)));
    if (p.status == uint8_t(RaidStatus::Dead)) j.set("killer", Json::number(int64_t(p.killer)));
    if (p.status == uint8_t(RaidStatus::Failed))   // why: the first lost defend objective
        for (size_t k = 0; k < RD.objectives.size(); ++k)
            if (p.objDone[k] == 2) { j.set("reason", Json::string(RD.objectives[k].id)); break; }
    // reward bundle for the meta (asset id -> amount): only what was brought out
    std::vector<std::pair<std::string, int64_t>> bundle;
    auto add = [&](const std::string& a, int64_t n) {
        if (n <= 0) return;
        auto it = std::find_if(bundle.begin(), bundle.end(), [&](auto& x) { return x.first == a; });
        if (it == bundle.end()) bundle.push_back({a, n}); else it->second += n;
    };
    if (out) {
        for (auto& [it, n] : p.secured) add(RD.itemAsset[it], n);
        for (size_t r = 0; r < p.securedRes.size(); ++r) add(rules.resources[r].id, p.securedRes[r].toInt());
        for (size_t k = 0; k < RD.objectives.size(); ++k)
            if (p.objDone[k] == 1) for (auto& [a, n] : RD.objectives[k].reward) add(a, n);
    }
    std::sort(bundle.begin(), bundle.end());
    Json rw = Json::object();
    for (auto& [a, n] : bundle) rw.set(a, Json::number(n));
    j.set("reward", rw);
    return j.dump(-1);
}

static void addSorted(std::vector<std::pair<uint16_t, int>>& v, uint16_t item, int n) {
    auto it = std::lower_bound(v.begin(), v.end(), item, [](const std::pair<uint16_t, int>& a, uint16_t k) { return a.first < k; });
    if (it != v.end() && it->first == item) it->second += n;
    else v.insert(it, {item, n});
}

// ---------------------------------------------------------------- hashing and saves
void hashRaid(Simulation& sim, Hasher& h) {
    const RaidStore* st = raidStore(sim);
    if (!st) return;
    h.u32(0x8A1D);
    h.u32(st->phase); h.u32(st->phaseTick); h.u32(st->endTick); h.i32(st->winnerTeam);
    for (auto& p : st->points) { h.u32(p.phase); h.u32(p.until); h.fx(p.fill); h.i32(p.used); h.u32(p.caller); h.fx(p.x); h.fx(p.z); }
    h.u32(uint32_t(st->channels.size()));
    for (auto& c : st->channels) { h.u32(c.player); h.u32(c.point); h.fx(c.progress); }
    const World& cw = sim.world();
    const auto uses = entitiesByPacked<RaidUse>(cw);
    h.u32(uint32_t(uses.size()));
    for (Entity e : uses) { const RaidUse& u = *cw.tryGetConst<RaidUse>(e); h.u64(e.packed()); h.u32(u.user); h.fx(u.progress); h.i32(u.done); h.u32(u.readyAt); }
    for (auto& p : sidesWith<RaidPlayer>(static_cast<const World&>(sim.world()))) {
        h.u32(p.slot); h.u32(p.status); h.u32(p.endTick); h.i32(p.point); h.i32(p.kills); h.fx(p.hpSum);
        for (auto& [it, n] : p.secured) { h.u32(it); h.i32(n); }
        h.u32(0xFFFF);
        for (auto& [it, n] : p.lost) { h.u32(it); h.i32(n); }
        for (auto& r : p.carriedRes) h.fx(r);
        for (auto& r : p.securedRes) h.fx(r);
        for (size_t k = 0; k < p.objProgress.size(); ++k) { h.i32(p.objProgress[k]); h.u32(p.objDone[k]); }
    }
    for (auto& p : sidesWith<RaidPlayer>(static_cast<const World&>(sim.world()))) h.str(p.receipt);
}

namespace {
void ioPlayer(Archive& a, RaidPlayer& p) {
    a(p.slot, p.team, p.status, p.endTick, p.point, p.killer, p.kills, p.hadRaider, p.secured, p.lost, p.carriedRes, p.securedRes,
      p.objProgress, p.objDone, p.hpSum, p.hit);
}
} // namespace

void ioRaid(Simulation& sim, Archive& a) {
    RaidStore* st = raidStore(sim);
    if (!st) return;
    World& w = sim.world();
    // The stream keeps the former layout: receipts (one per raid player, empty before the end), then the raid players in slot order.
    std::vector<std::string> receipts;
    if (a.writing()) for (auto& p : sidesWith<RaidPlayer>(w)) receipts.push_back(p.receipt);
    a(st->phase, st->phaseTick, st->endTick, st->winnerTeam, st->matchId, receipts);
    uint32_t np = a.count(st->points.size(), 4);
    if (!a.writing() && np != st->points.size()) { a.fail(); return; }
    for (auto& p : st->points) a(p.phase, p.until, p.fill, p.used, p.caller, p.x, p.z);
    uint32_t nc = a.count(st->channels.size(), 4);
    if (!a.writing()) st->channels.assign(nc, {});
    for (auto& c : st->channels) a(c.player, c.point, c.progress);
    {   // interactables touched: RaidUse components (ECS-only E2.3), packed-handle order as the former sorted list
        const auto uses = entitiesByPacked<RaidUse>(w);
        const uint32_t nu = a.count(uses.size(), 8);
        if (a.writing()) {
            for (Entity e : uses) { uint64_t key = e.packed(); RaidUse& u = w.get<RaidUse>(e); a(key, u.user, u.progress, u.done, u.readyAt); }
        } else {
            for (Entity e : uses) w.remove<RaidUse>(e);
            for (uint32_t i = 0; i < nu && a.ok(); ++i) {
                uint64_t key = 0; RaidUse u;
                a(key, u.user, u.progress, u.done, u.readyAt);
                const Entity e = Entity::fromPacked(key);
                if (!a.ok() || !w.alive(e) || w.has<RaidUse>(e)) { a.fail(); return; }
                w.add<RaidUse>(e, u);
            }
        }
    }
    const size_t raiders = sidesWith<RaidPlayer>(w).size();
    uint32_t nl = a.count(raiders, 4);
    if (!a.writing() && (nl != raiders || (!receipts.empty() && receipts.size() != raiders))) { a.fail(); return; }
    size_t i = 0;
    for (auto& p : sidesWith<RaidPlayer>(w)) {
        const uint8_t slot = p.slot;
        ioPlayer(a, p);
        if (!a.writing() && p.slot != slot) { a.fail(); return; }
        if (!a.writing()) p.receipt = receipts.empty() ? std::string() : std::move(receipts[i]);
        ++i;
    }
}

} // namespace nemi::game
