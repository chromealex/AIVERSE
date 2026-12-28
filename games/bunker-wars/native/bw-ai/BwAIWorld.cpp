// Bunker Wars computer player: the battle as BW sees it (points, players, groups in transit), the routes, what of it goes to
// the Fledge code (fledge/*.fdg), commands. Everything here only reads the simulation.
#include "BwAIInternal.h"
#include "games/bunker-wars/fledge/Call.h"

#include <algorithm>
#include <map>

namespace nemi::game {

namespace {
Real len2(Vec3 a, Vec3 b) { return (a - b).xz().length(); }
}


int BwWorld::pointOf(Entity e) const {
    for (size_t i = 0; i < pts.size(); ++i) if (pts[i].e == e) return int(i);
    return -1;
}

BwWorld& BwAI::Ctx::world() {
    if (!built) { built = true; BwImpl::buildWorld(*this, store); }   // (built first: the builder asks for routes)
    return store;
}

bool BwAI::Ctx::ally(uint8_t a, uint8_t b) {
    if (a == b) return true;
    if (a == 0 || b == 0 || a == kHostileNeutral || b == kHostileNeutral) return false;
    return sim.allied(a, b);
}

void BwImpl::refreshRoutes(Ctx& c) {
    BwRoutes& rt = c.ai.routes_;
    GameState& gs = c.m.state(c.sim);
    const LaneNetwork& laneSet = laneNetwork(std::as_const(c.sim.world()));   // ECS-only E5 resource
    std::vector<Entity> nodes;
    c.sim.world().each<Garrison, Unit>([&](Entity e, Garrison&, Unit&) { nodes.push_back(e); });
    std::sort(nodes.begin(), nodes.end(), [](Entity a, Entity b) { return a.index < b.index; });
    const bool lanes = c.R.lanes.enabled;
    if (!rt.len.empty() && nodes == rt.nodes && rt.lanes == lanes && rt.lanesCount == laneSet.lanes.size() &&
        (!lanes || rt.signature == laneSet.laneSignature)) return;
    rt = BwRoutes{};
    rt.nodes = nodes; rt.lanes = lanes; rt.signature = laneSet.laneSignature; rt.lanesCount = laneSet.lanes.size();
    const size_t n = nodes.size();
    rt.len.assign(n * n, Real::fromInt(-1));
    rt.geo.assign(n * n, Real::fromInt(-1));
    rt.at.assign(n * n + 1, 0);
    rt.cover.assign(n * n * n, -1);
    rt.roadsInRange.assign(n, -1);
    rt.ranges.assign(n, Real{});
    rt.laneCum.resize(laneSet.lanes.size());
    for (size_t l = 0; l < laneSet.lanes.size(); ++l) {
        auto& cum = rt.laneCum[l];
        const auto& pts = laneSet.lanes[l].points;
        cum.assign(pts.size(), Real{});
        for (size_t k = 1; k < pts.size(); ++k) cum[k] = cum[k - 1] + len2(pts[k - 1], pts[k]);
    }
    World& w = c.sim.world();
    // first lane per pair = GameCore::lanesBetween()[0] (smallest |offset|, then lane order), in one pass over the
    // lanes: per pair calls are O(pairs x lanes), minutes on the 99-point / 2615-route BW 8-player map
    std::map<std::pair<uint32_t, uint32_t>, int> first;
    if (lanes)
        for (size_t li = 0; li < laneSet.lanes.size(); ++li) {
            const Lane& l = laneSet.lanes[li];
            const auto key = std::minmax(l.a.index, l.b.index);
            auto it = first.find(key);
            if (it == first.end()) first.emplace(key, int(li));
            else if (std::abs(l.offset) < std::abs(laneSet.lanes[size_t(it->second)].offset)) it->second = int(li);
        }
    const auto& defs = game::routesData(c.sim.world()).defs;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) {
            std::vector<Vec3> pl;
            Real ai = Real::fromInt(-1);
            if (lanes) {
                const auto it = first.find(std::minmax(nodes[i].index, nodes[j].index));
                if (it == first.end()) continue;   // no lane: no route (BW Routes.Find == null)
                const Lane& l = laneSet.lanes[size_t(it->second)];
                if (!((l.a == nodes[i] && l.b == nodes[j]) || (l.a == nodes[j] && l.b == nodes[i]))) continue;   // stale generation
                pl = l.points;
                // authored routes: BW Route.GetAILength (control points, slowdown segments stretched)
                if (!defs.empty() && size_t(it->second) < gs.routes.laneRoute.size()) {
                    const int r = gs.routes.laneRoute[size_t(it->second)];
                    if (r >= 0 && size_t(r) < defs.size()) ai = routeAiLength(defs[size_t(r)]);
                }
            } else {
                pl = {w.get<Transform>(nodes[i]).pos, w.get<Transform>(nodes[j]).pos};
            }
            Real L{};
            for (size_t k = 1; k < pl.size(); ++k) L += len2(pl[k - 1], pl[k]);
            rt.geo[i * n + j] = rt.geo[j * n + i] = L;
            rt.len[i * n + j] = rt.len[j * n + i] = ai >= Real{} ? ai : L;
            for (const Vec3& p : pl) rt.corners.push_back({p.x, p.z});
            rt.at[i * n + j + 1] = int32_t(pl.size());
        }
    for (size_t way = 0; way < n * n; ++way) rt.at[way + 1] += rt.at[way];
}

void BwImpl::buildWorld(Ctx& c, BwWorld& W) {
    refreshRoutes(c);
    World& w = c.sim.world();
    const Rules& R = c.R;
    GameState& gs = c.m.state(c.sim);
    const bool adv = R.advancedEffects, statDef = R.advancedEffects || R.originals;
    W = BwWorld{};
    W.tick = c.sim.tick();
    W.time = Real::fromInt(int64_t(c.sim.tick())) / int64_t(c.sim.tickRate());
    W.releaseRate = Real::fromInt(2 * int64_t(c.sim.tickRate()));   // sysGarrison streams 2 units per tick out of a garrison
    W.rows = R.routes.groups;                                          // BW groups: rows walk rowSpacing apart
    W.rowDistance = W.rows ? R.routes.rowSpacing : c.px(70);           // BW BattleParameters units.rowsOffset
    W.mapW = Real::fromInt(std::max(1, gs.grid.w)); W.mapH = Real::fromInt(std::max(1, gs.grid.h));
    const size_t nPlayers = std::max<size_t>(sideEconomySlots(w), 2);
    W.players.assign(std::max<size_t>(nPlayers, 256), BwPlayer{});
    uint16_t anyUnit = kNoType;
    for (size_t t = 0; t < R.types.size() && anyUnit == kNoType; ++t) if (R.types[t].entersGarrison) anyUnit = uint16_t(t);
    for (auto& p : c.sim.players()) {
        BwPlayer& bp = W.players[p.slot];
        bp.alive = p.alive; bp.neutral = false; bp.team = p.team; bp.unitType = anyUnit;
    }
    // points in entity order (= map order: the n-th garrison structure of the map is BW point n)
    for (Entity e : c.ai.routes_.nodes) {
        if (!w.alive(e) || !w.has<Garrison>(e)) continue;
        const Unit& u = w.get<Unit>(e);
        const UnitType& t = R.types[u.type];
        const Garrison& g = w.get<Garrison>(e);
        BwPoint p;
        p.e = e; p.type = u.type; p.owner = w.get<Owner>(e).player; p.level = t.level;
        p.role = bwRoleOf(R, c.cfg, u.type);
        p.value = g.count; p.pendingOut = g.pendingOut;
        p.pos = w.get<Transform>(e).pos;
        p.onScreen = c.m.onScreen(c.sim, p.pos);
        {   // inScreenBattleTime: seconds since the point came onto the screen (multiscreen maps scroll)
            auto& since = c.ai.screenSince_;
            auto it = std::find_if(since.begin(), since.end(), [&](auto& s) { return s.first == e; });
            if (!p.onScreen) { if (it != since.end()) since.erase(it); }
            else {
                if (it == since.end()) { since.push_back({e, c.sim.tick() == 0 || !game::routesData(c.sim.world()).screen.enabled ? 0u : c.sim.tick()}); it = since.end() - 1; }
                p.screenTime = Real::fromInt(int64_t(c.sim.tick() - it->second)) / int64_t(c.sim.tickRate());
            }
        }
        if (const auto* ps = w.tryGetConst<ModePointStats>(e)) { p.produced = int(ps->produced); p.kills = int(ps->kills); }
        p.max = adv ? int(c.m.stat(c.sim, e, Stat::GarrisonCap).floorInt()) : t.garrisonMax;
        p.def = t.garrisonDefense * (statDef ? c.m.stat(c.sim, e, Stat::Defense) : Real::fromInt(1));
        p.defNext = p.def;
        if (R.originals && p.owner != 0) {
            const Real now = c.m.typeStatWithMorale(c.sim, p.owner, u.type, Stat::Defense, 0);
            if (now > Real{}) p.defNext = p.def * c.m.typeStatWithMorale(c.sim, p.owner, u.type, Stat::Defense, 1) / now;
        }
        if (t.spawnInterval > Real{} && p.owner != 0)
            p.prod = (adv ? c.m.stat(c.sim, e, Stat::ProductionSpeed) : Real::fromInt(1)) / t.spawnInterval;
        p.dom = c.cfg.dominationTags && (t.tags & c.cfg.dominationTags);
        p.koth = c.cfg.kothTags && (t.tags & c.cfg.kothTags);
        for (auto& mp : gs.modes.points) if (mp.e == e) { p.dom = p.dom || mp.kind == 1; p.koth = p.koth || mp.kind == 2; }   // match modes
        if (!t.weapons.empty()) {
            p.tower = true;
            const WeaponDef& wd = t.weapons[0];
            p.towerRange = wd.range + c.m.stat(c.sim, e, Stat::Range);
            const Real as = c.m.stat(c.sim, e, Stat::AttackSpeed);
            p.towerCooldown = as > Real{} ? wd.cooldown / as : wd.cooldown;
            const Real hp = anyUnit != kNoType ? fxMax(R.types[anyUnit].maxHp, Real::fromRatio(1, 100)) : Real::fromInt(1);
            p.towerKills = fxMax(Real::fromRatio(1, 100), wd.damage * c.m.stat(c.sim, e, Stat::Damage) / hp);
            if (p.towerCooldown <= Real{}) p.towerCooldown = Real::fromRatio(1, 10);
        }
        if (auto* pr = w.tryGet<Production>(e)) for (auto& it : pr->queue) if (it.upgrade) p.upgrading = true;
        // upgrade chain: next level of the same role, conversions into the other roles (lowest level)
        for (uint16_t up : t.upgrades) {
            const UnitType& ut = R.types[up];
            const BwRole r = bwRoleOf(R, c.cfg, up);
            if (r == p.role && ut.level == t.level + 1) { p.nextLevel = up; p.upgradeCost = ut.upgradeGarrison; }
            else if (r != p.role) {
                const int cur = p.convertTo[int(r)];
                if (cur < 0 || ut.level < R.types[size_t(cur)].level) { p.convertTo[int(r)] = up; p.convertCost[int(r)] = ut.upgradeGarrison; }
            }
        }
        if (p.owner < W.players.size() && p.owner != 0) {
            BwPlayer& bp = W.players[p.owner];
            bp.units += g.count + g.pendingOut;
            bp.maxUnits += p.max;
            if (t.spawnUnit != kNoType && (bp.unitType == anyUnit || bp.unitType == kNoType)) bp.unitType = t.spawnUnit;
        }
        W.pts.push_back(p);
    }
    // what a tower reaches is known only for its range of then
    BwRoutes& rt = c.ai.routes_;
    for (size_t k = 0; k < W.pts.size(); ++k) {
        if (rt.ranges[k] == W.pts[k].towerRange) continue;
        rt.ranges[k] = W.pts[k].towerRange;
        rt.roadsInRange[k] = -1;
        for (size_t at = k; at < rt.cover.size(); at += rt.ranges.size()) rt.cover[at] = -1;
    }
    // own commands the simulation has not executed yet
    for (auto& pd : c.ai.pending_) {
        if (pd.until < c.sim.tick()) continue;
        const int i = W.pointOf(pd.e);
        if (i < 0) continue;
        W.pts[size_t(i)].value = std::max(0, W.pts[size_t(i)].value - pd.units);
        if (pd.upgrade) W.pts[size_t(i)].upgrading = true;
    }
    // players: coefficients
    for (size_t s = 1; s < W.players.size(); ++s) {
        BwPlayer& bp = W.players[s];
        if (bp.neutral || bp.unitType == kNoType) continue;
        bp.damage = R.originals ? c.m.typeStatWithMorale(c.sim, uint8_t(s), bp.unitType, Stat::Damage, 0) : Real::fromInt(1);
        bp.speed = c.m.typeStatWithMorale(c.sim, uint8_t(s), bp.unitType, Stat::Speed, 0);
        if (bp.speed <= Real{}) bp.speed = Real::fromInt(1);
        for (uint16_t src : R.playerModTypes) {
            int n = src < sideEconomy(w, s).typeCount.size() && s < sideEconomySlots(w) ? sideEconomy(w, s).typeCount[src] : 0;
            if (R.types[src].playerModsMax > 0) n = std::min(n, R.types[src].playerModsMax);
            bp.smithy += n;
        }
        for (uint16_t r : R.perUnitResources) if (s < sideEconomySlots(w)) { bp.morale += sideEconomy(w, s).stock[r]; bp.moraleLevel += int(fxMax(Real{}, sideEconomy(w, s).stock[r]).floorInt()); }
    }
    // groups in transit: units walking into a garrison
    std::map<uint64_t, size_t> byKey;
    w.each<Unit, Owner, Orders, Transform>([&](Entity e, Unit& u, Owner& o, Orders& ord, Transform& tr) {
        if (ord.queue.empty() || ord.queue.front().type != OrderType::Enter || u.hp <= Real{} || !R.types[u.type].entersGarrison) return;
        const int to = W.pointOf(ord.queue.front().target);
        if (to < 0) return;
        uint64_t key; int from = -1; uint32_t id = 0;
        if (auto* gt = w.tryGet<GroupTag>(e)) { key = gt->id; id = gt->id; from = W.pointOf(gt->from); }
        else key = (uint64_t(1) << 40) | (uint64_t(o.player) << 16) | uint64_t(to);
        auto it = byKey.find(key);
        if (it == byKey.end()) {
            BwGroup g; g.id = id; g.owner = o.player; g.from = from; g.to = to;
            it = byKey.emplace(key, W.groups.size()).first;
            W.groups.push_back(g);
        }
        BwGroup& g = W.groups[it->second];
        if (auto* f = w.tryGet<Statuses>(e); f && R.advancedEffects && (c.m.statusFlags(c.sim, e) & kStFake)) g.fake = true;
        // distance left along the lane (BW Unit.distanceToPoint walks the spline), else straight
        Real d = len2(tr.pos, W.pts[size_t(to)].pos);
        if (auto* lw = w.tryGet<LaneWalker>(e); lw && lw->lane >= 0 && size_t(lw->lane) < c.ai.routes_.laneCum.size()) {
            const auto& cum = c.ai.routes_.laneCum[size_t(lw->lane)];
            if (!cum.empty()) { const size_t k = std::min<size_t>(lw->pos, cum.size() - 1); d = lw->reverse ? cum[k] : cum.back() - cum[k]; }
        }
        if (g.count == 0 || d < g.minDist) g.minDist = d;
        if (g.count == 0 || d > g.maxDist) g.maxDist = d;
        ++g.count;
        g.units.push_back(tr.pos);
        g.ents.push_back(e);
        if (o.player < W.players.size() && o.player != 0) W.players[o.player].units++;
    });
    // BW groups still spawning rows (routes.groups): the rest is still inside the source
    for (auto& sg : gs.routes.groups) {
        const int from = W.pointOf(sg.from), to = W.pointOf(sg.to);
        if (from < 0 || to < 0) continue;
        auto it = byKey.find(sg.id);
        if (it == byKey.end()) {
            BwGroup ng; ng.id = sg.id; ng.owner = sg.owner; ng.from = from; ng.to = to;
            it = byKey.emplace(uint64_t(sg.id), W.groups.size()).first;
            W.groups.push_back(ng);
        }
        BwGroup& g = W.groups[it->second];
        g.pending += std::max(0, sg.need - sg.spawned);
        if (g.from < 0) g.from = from;
    }
    // units still inside their source (sent, not out yet)
    for (size_t i = 0; i < W.pts.size(); ++i) {
        const BwPoint& p = W.pts[i];
        if (p.pendingOut <= 0) continue;
        const Garrison& g = w.get<Garrison>(p.e);
        const int to = W.pointOf(g.pendingTarget);
        if (to < 0) continue;
        const uint64_t key = g.pendingGroup ? uint64_t(g.pendingGroup) : (uint64_t(1) << 40) | (uint64_t(p.owner) << 16) | uint64_t(to);
        auto it = byKey.find(key);
        if (it == byKey.end()) {
            BwGroup ng; ng.id = g.pendingGroup; ng.owner = p.owner; ng.from = int(i); ng.to = to;
            ng.minDist = ng.maxDist = len2(p.pos, W.pts[size_t(to)].pos);
            it = byKey.emplace(key, W.groups.size()).first;
            W.groups.push_back(ng);
        }
        W.groups[it->second].pending += p.pendingOut;
        if (W.groups[it->second].from < 0) W.groups[it->second].from = int(i);
    }
    const size_t nn = c.ai.routes_.nodes.size();
    for (auto& g : W.groups) {
        g.routeLen = g.from >= 0 && size_t(g.from) < nn ? c.ai.routes_.geo[size_t(g.from) * nn + size_t(g.to)] : Real::fromInt(-1);
        if (g.routeLen < Real{}) g.routeLen = g.maxDist;
        if (g.count == 0) g.minDist = g.maxDist = g.routeLen;   // nothing out yet: the whole road ahead
        // still inside: the rows / the stream behind the last unit
        if (g.pending > 0) g.maxDist += W.rows ? W.rowDistance * ((g.pending + c.R.routes.lines - 1) / std::max(1, c.R.routes.lines))
                                                : W.players[g.owner].speed * Real::fromInt(g.pending) / W.releaseRate;
    }
    // open routes now (RoutesModule.FindUnlocked: blockers close them)
    W.open.assign(nn * nn, 0);
    for (size_t i = 0; i < W.pts.size() && i < nn; ++i)
        for (size_t j = 0; j < W.pts.size() && j < nn; ++j)
            if (i != j && c.ai.routes_.len[i * nn + j] >= Real{}) W.open[i * nn + j] = c.m.canSend(c.sim, W.pts[i].e, W.pts[j].e) ? 1 : 0;
}

Real BwAI::Ctx::dist(int i, int j) {
    BwWorld& W = world();
    if (i < 0 || j < 0 || size_t(i) >= W.pts.size() || size_t(j) >= W.pts.size()) return Real::fromInt(-1);
    if (i == j) return Real{};
    const BwRoutes& rt = ai.routes_;
    const size_t n = rt.nodes.size();
    // points index the same node list (both built from the garrison entities in index order)
    return rt.len[size_t(i) * n + size_t(j)];
}

bool BwAI::Ctx::route(int i, int j) {
    BwWorld& W = world();
    const size_t n = ai.routes_.nodes.size();
    if (i == j || i < 0 || j < 0 || size_t(i) >= n || size_t(j) >= n || W.open.size() < n * n) return false;
    return W.open[size_t(i) * n + size_t(j)] != 0;
}

// ---- what the Fledge code reads (fledge/battle.fdg)
namespace {
using namespace fledge::detail;
#define CALL(name) pick<Real>(nemi_bunker_wars_c::nemi_bw_##name, nemi_bunker_wars_c::nemi_bw_##name##_float)

struct Spot { Real defense, nextDefense, production, screenTime; int32_t kind, owner, role, level, units, room, leaving, onScreen; };
struct Plan { int32_t upgrading, dominates, hill, nextLevel, toHouse, toTower, toSmithy, upgradeCost, houseCost, towerCost, smithyCost, smithies; };
struct Gun { Real x, z, range, cooldown; int32_t shoots, spare; };
struct Side { Real damage, speed, morale; int32_t alive, neutral, team, units, room, smithies, moraleLevel, unit; };
struct March { Real nearest, farthest, length; int32_t id, owner, from, to, outside, inside, fake, spare; };
struct Scene { Real time, rowDistance, release; int32_t rows, slots, me, spare; };
static_assert(sizeof(Spot) == 32 + 4 * sizeof(Real) && sizeof(Real) == 8);

template <class T> std::span<const T> rowsOf(const std::vector<T>& list) { return list; }

std::vector<Spot> spotsOf(const BwWorld& W) {
    std::vector<Spot> out;
    out.reserve(W.pts.size());
    for (const BwPoint& p : W.pts)
        out.push_back({p.def, p.defNext, p.prod, p.screenTime, p.type, p.owner, int32_t(p.role), p.level, p.value, p.max, p.pendingOut, p.onScreen});
    return out;
}

std::vector<Plan> plansOf(const Rules& R, const BwWorld& W) {
    std::vector<Plan> out;
    out.reserve(W.pts.size());
    constexpr size_t house = size_t(BwRole::House), tower = size_t(BwRole::Tower), smithy = size_t(BwRole::Smithy);
    for (const BwPoint& p : W.pts)
        out.push_back({p.upgrading, p.dom, p.koth, p.nextLevel, p.convertTo[house], p.convertTo[tower], p.convertTo[smithy], p.upgradeCost,
                       p.convertCost[house], p.convertCost[tower], p.convertCost[smithy],
                       p.convertTo[smithy] >= 0 ? R.types[size_t(p.convertTo[smithy])].playerModsMax : 0});
    return out;
}

std::vector<March> marchesOf(const BwWorld& W) {
    std::vector<March> out;
    out.reserve(W.groups.size());
    for (const BwGroup& g : W.groups)
        out.push_back({g.minDist, g.maxDist, g.routeLen, int32_t(g.id), g.owner, g.from, g.to, g.count, g.pending, g.fake, 0});
    return out;
}
} // namespace

// The parts that stay as they are for the whole think
struct BwAI::Ctx::Rows {
    Scene scene{};
    std::vector<Spot> spots;
    std::vector<Gun> guns;
    std::vector<Side> sides;
    std::vector<uint8_t> allied;
};

BwAI::Ctx::Ctx(Simulation& s, GameCore& mod, BwAI& bot, const BwAIConfig& c, const BwProfile& p, Real d)
    : sim(s), m(mod), R(mod.rules()), ai(bot), cfg(c), prof(p), dt(d) {}
BwAI::Ctx::~Ctx() = default;

BwAI::Ctx::Rows& BwAI::Ctx::rows() {
    if (rows_) return *rows_;
    const BwWorld& W = world();
    rows_ = std::make_unique<Rows>();
    size_t slots = 1;
    for (auto& p : sim.players()) slots = std::max<size_t>(slots, size_t(p.slot) + 1);
    rows_->scene = {W.time, W.rowDistance, W.releaseRate, W.rows, int32_t(slots), me(), 0};
    rows_->spots = spotsOf(W);
    for (const BwPoint& p : W.pts) rows_->guns.push_back({p.pos.x, p.pos.z, p.towerRange, p.towerCooldown, p.tower, 0});
    rows_->sides.reserve(W.players.size());
    for (const BwPlayer& p : W.players)
        rows_->sides.push_back({p.damage, p.speed, p.morale, p.alive, p.neutral, p.team, p.units, p.maxUnits, p.smithy, p.moraleLevel, p.unitType});
    rows_->allied.resize(slots * slots);
    for (size_t a = 0; a < slots; ++a)
        for (size_t b = 0; b < slots; ++b) rows_->allied[a * slots + b] = ally(uint8_t(a), uint8_t(b));
    return *rows_;
}

#define BW_WAYS(rt, W) \
    items(rowsOf((rt).len)), items(rowsOf((W).open)), items(rowsOf((rt).at)), items(rowsOf((rt).corners)), items(rowsOf((rt).cover)), items(rowsOf((rt).roadsInRange))

int BwAI::Ctx::towerKillsOnRoute(int from, int to, int count, uint8_t owner, std::vector<std::pair<int, int>>* byTower) {
    const BunkerWarsMemory memory;
    const Rows& r = rows();
    const auto found = CALL(losses)(value(r.scene), items(rowsOf(r.spots)), items(rowsOf(r.guns)), items(rowsOf(r.sides)), items(rowsOf(r.allied)),
                                    BW_WAYS(ai.routes_, world()), from, to, count, owner);
    if (byTower) {
        byTower->clear();
        for (int64_t i = 1; i + 1 < found.len; i += 2) byTower->push_back({found.ptr[i], found.ptr[i + 1]});
    }
    return found.len > 0 ? found.ptr[0] : 0;
}

// ---- AI6MapState.Update
void BwImpl::updateMapState(Ctx& c) {
    const BunkerWarsMemory memory;
    BwWorld& W = c.world();
    BwAI& ai = c.ai;
    const size_t n = W.pts.size();
    if (ai.reserved_.size() != n) ai.reserved_.assign(n, 0);
    const Ctx::Rows& r = c.rows();
    ai.msUnits_.assign(n * size_t(r.scene.slots), 0);
    ai.msTimes_.assign(n, {});
    ai.ms_ = copiedAs<BwAI::PS>(CALL(look)(value(r.scene), items(rowsOf(spotsOf(W))), items(rowsOf(plansOf(c.R, W))), items(rowsOf(r.guns)),
        items(rowsOf(r.sides)), items(rowsOf(marchesOf(W))), items(rowsOf(r.allied)), BW_WAYS(ai.routes_, W), items(rowsOf(ai.reserved_)),
        value(c.px(200)), items(rowsOf(ai.msUnits_)), items(rowsOf(ai.msTimes_))));
    ai.ownPoints_ = int(std::count_if(W.pts.begin(), W.pts.end(), [&](const BwPoint& p) { return p.owner == c.me(); }));
}

std::vector<BwOrder> BwImpl::think(Ctx& c, const BwMind& mind, const std::vector<int32_t>& side) {
    const BunkerWarsMemory memory;
    BwWorld& W = c.world();
    const BwAI& ai = c.ai;
    const Ctx::Rows& r = c.rows();
    std::vector<Real> after, factor, hill;
    for (size_t i = 0; i < W.pts.size(); ++i) {
        after.push_back(c.prof.attackTimeout(int(i)));
        factor.push_back(c.prof.rankFactor(int(i), W.time));
    }
    std::vector<int32_t> slots;
    for (auto& p : c.sim.players()) {
        slots.push_back(p.slot);
        hill.push_back(mind.mode == int32_t(BwMode::KingOfTheHill) ? c.kothScore(p.slot) : Real{});
    }
    return copiedAs<BwOrder>(CALL(think)(value(r.scene), items(rowsOf(spotsOf(W))), items(rowsOf(plansOf(c.R, W))), items(rowsOf(r.guns)),
        items(rowsOf(r.sides)), items(rowsOf(marchesOf(W))), items(rowsOf(r.allied)), BW_WAYS(ai.routes_, W), value(mind), items(rowsOf(ai.ms_)),
        items(rowsOf(ai.msUnits_)), items(rowsOf(after)), items(rowsOf(factor)), items(rowsOf(slots)), items(rowsOf(hill)), items(rowsOf(side))));
}

int BwAI::Ctx::countRole(int player, BwRole r) {
    int n = 0;
    for (auto& p : world().pts) if (p.role == r && (player < 0 || p.owner == player)) ++n;
    return n;
}

namespace {
std::string fill(std::string s, int player) {
    const std::string k = "{player}";
    for (size_t at; (at = s.find(k)) != std::string::npos;) s.replace(at, k.size(), std::to_string(player));
    return s;
}
}
// King of the Hill score (match modes, BW Player.kingOfTheHillScore): the team's score; trigger variable vars.kothScore
// for games scripting their own mode.
Real BwAI::Ctx::kothScore(uint8_t player) {
    GameState& gs = m.state(sim);
    const uint8_t team = world().players[player].team;
    if (nemi::game::modesRules(sim.world()).koh && team < gs.modes.kohScore.size()) return gs.modes.kohScore[team];
    auto it = game::triggerState(sim.world()).vars.find(fill(cfg.kothScoreVar, player));
    if (it != game::triggerState(sim.world()).vars.end()) return it->second;
    return team < gs.score.size() ? gs.score[team] : Real{};
}
Real BwAI::Ctx::kothMax() {   // MapHeader.kingOfTheHillFFAScore
    if (nemi::game::modesRules(sim.world()).koh) return nemi::game::modesRules(sim.world()).kohScore;
    auto it = game::triggerState(sim.world()).vars.find(cfg.kothMaxVar);
    return it != game::triggerState(sim.world()).vars.end() ? it->second : Real::fromInt(300);
}
// Environment.IsBlizzard (map environment weather), else the trigger variable vars.blizzard != 0.
bool BwAI::Ctx::blizzard() {
    if (const EnvDef* env = environmentDef(sim.world())) { const EnvState* st = envState(sim); return st && env->weather.blizzard && st->blizzardState == 0; }
    auto it = game::triggerState(sim.world()).vars.find(cfg.blizzardVar);
    return it != game::triggerState(sim.world()).vars.end() && it->second != Real{};
}

// ---- commands
uint32_t BwAI::Ctx::submit(Command cmd) {
    cmd.player = me();
    return sim.submit(cmd);
}

void BwAI::Ctx::send(int from, int to, int units) {
    BwWorld& W = world();
    if (units <= 0 || from == to || from < 0 || to < 0) return;
    if (!prof.canMoveInBlizzard && blizzard()) return;
    BwImpl::prepareToSend(*this, from, to, units);
    BwPoint& s = W.pts[size_t(from)];
    Command cmd; cmd.type = kCmdSend; cmd.units = {s.e}; cmd.target = W.pts[size_t(to)].e; cmd.param = -int64_t(units);
    const uint32_t at = submit(cmd);
    ai.pending_.push_back({s.e, units, at, false});
    s.value = std::max(0, s.value - units);
}

void BwAI::Ctx::sendPercent(int from, int to, Real percent) {
    BwWorld& W = world();
    if (from < 0 || to < 0 || from == to) return;
    BwPoint& s = W.pts[size_t(from)];
    int n = int((Real::fromInt(s.value) * percent).floorInt());
    if (n == 0 && s.value > 0) n = 1;
    if (n <= 0) return;
    Command cmd; cmd.type = kCmdSend; cmd.units = {s.e}; cmd.target = W.pts[size_t(to)].e; cmd.param = -int64_t(n);
    const uint32_t at = submit(cmd);
    ai.pending_.push_back({s.e, n, at, false});
    s.value = std::max(0, s.value - n);
}

void BwAI::Ctx::upgrade(int point, int type) {
    BwWorld& W = world();
    if (point < 0 || type < 0) return;
    BwPoint& p = W.pts[size_t(point)];
    Command cmd; cmd.type = kCmdUpgrade; cmd.units = {p.e}; cmd.param = type;
    const uint32_t at = submit(cmd);
    const int cost = R.types[size_t(type)].upgradeGarrison;
    ai.pending_.push_back({p.e, cost, at, true});
    p.value = std::max(0, p.value - cost);
    p.upgrading = true;
}

bool BwAI::Ctx::cast(int ability, Vec3 point, Entity target) {
    if (!m.canUsePlayerAbility(sim, me(), ability)) return false;
    Command cmd; cmd.type = kCmdPlayerAbility; cmd.param = ability; cmd.point = point; cmd.target = target;
    submit(cmd);
    return true;
}

} // namespace nemi::game
