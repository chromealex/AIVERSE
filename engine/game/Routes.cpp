// Authored routes, row groups and the multiscreen view of the unit module (docs/game-format.md § Routes):
// - map "routes" replace the generated lanes: each route becomes `lanes.routes.lines` lanes between
//   its two garrisons; pairs without a route cannot send; blockers close a route.
// - rules "lanes.groups": sends become row groups: rows spawn as the row in front walks
//   rowSpacing, the garrison pays per row, a second send on the same route merges, an owner change closes it.
// - map "screen": garrisons off the screen do not grow, scripts move the screen.
#include "Internal.h"
#include "engine/core/HashPrimitives.h"
#include "Environment.h"
#include <algorithm>
#include <cstdlib>
#include <stdexcept>

namespace nemi::game {
using namespace detail;

void io(Archive& a, RouteWalk& r) { a(r.base, r.jitter, r.alpha); }
void io(Archive& a, SendGroup& g) { a(g.id, g.from, g.to, g.owner, g.need, g.spawned, g.rowDist, g.flying, g.payer); }

namespace {
std::vector<int> intList(const Json& j) {
    std::vector<int> out;
    for (auto& v : j.items()) out.push_back(int(v.integer()));
    return out;
}
} // namespace

void GameCore::setupRoutes(Simulation& sim, const Json& map, const std::vector<Entity>& placed) {
    World& w = sim.world();
    GameState& gs = state(sim);
    RouteState& rs = gs.routes;
    auto D = std::make_shared<RoutesData>();   // read-only once set below (RoutesConfig)
    RoutesData& RD = *D;
    RD.screen = parseScreen(map["screen"], gs.grid.w, gs.grid.h);
    const Json& ents = map["entities"];
    auto find = [&](const std::string& id, int route) -> int {
        if (!id.empty() && id[0] == '#') {
            const int i = std::atoi(id.c_str() + 1);
            if (i >= 0 && size_t(i) < placed.size()) return i;
        } else
            for (size_t i = 0; i < ents.size() && i < placed.size(); ++i) if (ents[i].getStr("id") == id) return int(i);
        throw std::runtime_error("map route " + std::to_string(route) + ": unknown entity '" + id + "'");
    };
    const Json& routes = map["routes"];
    if (!routes.isNull() && !routes.isArray()) throw std::runtime_error("map routes: expected an array");
    for (size_t i = 0; i < routes.size(); ++i) {
        RouteDef r = parseRoute(routes[i], int(i));
        const int a = find(r.from, int(i)), b = find(r.to, int(i));
        if (!w.has<Garrison>(placed[size_t(a)]) || !w.has<Garrison>(placed[size_t(b)]))
            throw std::runtime_error("map route " + std::to_string(i) + ": '" + r.from + "' and '" + r.to + "' must both be garrison structures");
        // a route between points of different screen groups does not exist
        if (!screenGroupsMatch(intList(ents[size_t(a)]["screenGroups"]), intList(ents[size_t(b)]["screenGroups"]))) continue;
        for (auto& d : RD.defs)
            if ((d.from == r.from && d.to == r.to) || (d.from == r.to && d.to == r.from))
                throw std::runtime_error("map route " + std::to_string(i) + ": a second route between '" + r.from + "' and '" + r.to + "'");
        std::vector<Entity> blockers;
        for (auto& id : r.blockers) blockers.push_back(placed[size_t(find(id, int(i)))]);
        // coverage table: value k = range k x coverageStep; the last given value holds for longer ranges
        std::vector<std::pair<Entity, std::array<Real, 21>>> cov;
        for (auto& [id, d] : r.coverage) {
            std::array<Real, 21> v{};
            for (size_t k = 0; k < 21 && !d.empty(); ++k) v[k] = d[std::min(k, d.size() - 1)];
            cov.push_back({placed[size_t(find(id, int(i)))], v});
        }
        RD.lines.push_back(buildRouteLines(r, rules_->routes));
        RD.anchors.push_back(w.get<Transform>(placed[size_t(a)]).pos);
        RD.anchors.push_back(w.get<Transform>(placed[size_t(b)]).pos);
        rs.ends.push_back(placed[size_t(a)]);
        rs.ends.push_back(placed[size_t(b)]);
        RD.blockers.push_back(std::move(blockers));
        RD.coverage.push_back(std::move(cov));
        RD.defs.push_back(std::move(r));
    }
    if (!RD.defs.empty() || RD.screen.enabled) w.setResource<RoutesConfig>(RoutesConfig{D});
    else w.eraseResource<RoutesConfig>();
    if (!RD.defs.empty()) rules_->lanes.enabled = true;   // routes are lanes: walkers, skills along lanes, the view
    rs.active = !routes.isNull() || RD.screen.enabled || rules_->routes.groups;
    rs.screenCenter = {RD.screen.center.x, Real{}, RD.screen.center.y};
    if (RD.defs.empty()) return;
    // every route keeps its lanes for the whole match (stable lane indices for walkers); closed routes only refuse sends
    laneNetwork(w).lanes.clear(); rs.laneRoute.clear(); rs.laneScale.clear(); rs.laneFlying.clear();
    for (size_t r = 0; r < RD.defs.size(); ++r) {
        const auto& lines = RD.lines[r];
        const Real len0 = polylineLength(lines[0]);
        for (size_t k = 0; k < lines.size(); ++k) {
            Lane lane{rs.ends[2 * r], rs.ends[2 * r + 1], routeLineOffset(int(k)), {}};
            for (Vec2 p : lines[k]) lane.points.push_back({p.x, Real{}, p.y});
            laneNetwork(w).lanes.push_back(std::move(lane));
            rs.laneRoute.push_back(int32_t(r));
            rs.laneScale.push_back(len0 > Real{} ? polylineLength(lines[k]) / len0 : kOne);
            rs.laneFlying.push_back(0);
        }
    }
    rs.routeOpen.assign(RD.defs.size(), 1);
    rebuildRoutes(sim);
}

// Route ends (a garrison replaced in place keeps its routes) and open flags; lane geometry never changes.
void GameCore::rebuildRoutes(Simulation& sim) {
    const RoutesData& RD = routesData(sim.world());
    World& w = sim.world();
    GameState& gs = state(sim);
    RouteState& rs = gs.routes;
    uint32_t h = kFnv32Offset;
    auto mix = [&](uint64_t v) { h = fnv1a32Le(h, v); };
    for (size_t i = 0; i < rs.ends.size(); ++i) {
        Entity& e = rs.ends[i];
        if (!(w.alive(e) && w.has<Garrison>(e))) {
            Entity best = kNullEntity;
            int cx, cy; gs.grid.cellXY(RD.anchors[i], cx, cy);
            w.each<Garrison, Footprint>([&](Entity g, Garrison&, Footprint& f) {
                if (!best.valid() && cx >= f.x && cy >= f.y && cx < f.x + f.w && cy < f.y + f.h) best = g;
            });
            e = best;
        }
        mix(e.packed());
    }
    for (size_t r = 0; r < RD.defs.size(); ++r) {
        bool open = w.alive(rs.ends[2 * r]) && w.alive(rs.ends[2 * r + 1]);
        for (Entity bl : RD.blockers[r]) if (w.alive(bl)) open = false;
        rs.routeOpen[r] = open ? 1 : 0;
        mix(open);
    }
    for (size_t l = 0; l < laneNetwork(w).lanes.size(); ++l) {
        if (rs.laneFlying[l]) continue;
        const size_t r = size_t(rs.laneRoute[l]);
        laneNetwork(w).lanes[l].a = rs.ends[2 * r]; laneNetwork(w).lanes[l].b = rs.ends[2 * r + 1];
    }
    if (h == rs.signature) return;
    rs.signature = h;
    laneNetwork(w).laneSignature = h ^ 0x9e3779b9u ^ uint32_t(laneNetwork(w).lanes.size());
    laneNetwork(w).lanesDirty = true;
    sim.emit({kEvLanesChanged, 0, kNullEntity, kNullEntity, int64_t(laneNetwork(w).lanes.size()), {}});
}

static int routeBetween(const World& w, Entity a, Entity b) {
    const RoutesData& RD = routesData(w);
    const RouteState& rs = w.resourceConst<GameState>()->routes;
    for (size_t r = 0; r < RD.defs.size(); ++r)
        if ((rs.ends[2 * r] == a && rs.ends[2 * r + 1] == b) || (rs.ends[2 * r] == b && rs.ends[2 * r + 1] == a)) return int(r);
    return -1;
}

int GameCore::routeIndex(Simulation& sim, Entity a, Entity b) const {
    return routeBetween(sim.world(), a, b);
}

static std::vector<int> matchingLanes(const World& w, Entity from, Entity to, bool flying) {
    const RoutesData& RD = routesData(w);
    if (RD.defs.empty() && !flying) return connectingLanes(w, from, to);
    const GameState& gs = *w.resourceConst<GameState>();
    const RouteState& rs = gs.routes;
    std::vector<int> out;
    if (!flying) {
        const int r = routeBetween(w, from, to);
        if (r < 0 || !rs.routeOpen[size_t(r)]) return out;
    }
    for (int l : connectingLanes(w, from, to))
        if (size_t(l) < rs.laneFlying.size() ? bool(rs.laneFlying[size_t(l)]) == flying : !flying) out.push_back(l);
    return out;
}

static bool flyingSend(const World& w, Entity from) {
    const Rules& rules = *gameRules(w);
    const auto* status = rules.advancedEffects ? w.tryGetConst<Statuses>(from) : nullptr;
    if (!status || !(status->flags & kStFlying)) return false;
    if (!rules.routes.flySingle) return true;
    for (const auto& g : w.resourceConst<GameState>()->routes.groups) if (g.from == from && g.flying) return false;
    return true;
}

bool GameCore::sendsFlying(Simulation& sim, Entity from) const {
    return flyingSend(sim.world(), from);
}

bool maySend(const World& w, Entity from, Entity to) {
    const RoutesData& RD = routesData(w);
    if (const auto* g = w.tryGetConst<SendGate>(from); g && g->refuseOutgoing) return false;
    if (const auto* g = w.tryGetConst<SendGate>(to); g && g->refuseIncoming) return false;
    if (flyingSend(w, from)) return true;   // flying sends ignore ground routes and locks
    if (RD.defs.empty()) return true;
    return !matchingLanes(w, from, to, false).empty();
}

bool GameCore::canSend(Simulation& sim, Entity from, Entity to) const {
    return maySend(sim.world(), from, to);
}

Real laneLength(const World& w, Entity from, Entity to) {
    auto lanes = matchingLanes(w, from, to, false);
    if (lanes.empty()) return Real::fromInt(-1);
    // SIMD: exempt — preserve the exact ordered Real sum over one selected polyline.
    // GPU-TWIN: exempt — synchronous single-route lookup for an individual command or callback.
    Real l{};
    const auto& pts = laneNetwork(w).lanes[size_t(lanes[0])].points;
    for (size_t i = 1; i < pts.size(); ++i) l += dist2D(pts[i], pts[i - 1]);
    return l;
}

Real GameCore::routeLength(Simulation& sim, Entity from, Entity to) const {
    return laneLength(sim.world(), from, to);
}

Real GameCore::routeAiLength(Simulation& sim, Entity from, Entity to) const {
    const RoutesData& RD = routesData(sim.world());
    const int r = routeIndex(sim, from, to);
    return r < 0 ? Real::fromInt(-1) : game::routeAiLength(RD.defs[size_t(r)]);
}

Real GameCore::towerCoverage(Simulation& sim, Entity from, Entity to, Entity tower, Real range) const {
    const RoutesData& RD = routesData(sim.world());
    const int r = routeIndex(sim, from, to);
    if (r < 0) return Real{};
    for (auto& [t, v] : RD.coverage[size_t(r)]) {
        if (t != tower) continue;
        const Real step = rules_->routes.coverageStep;
        if (range <= Real{}) return v[0];
        if (range >= step * 20) return v[20];
        const int idx = std::clamp(int((range / step).floorInt()), 0, 19);
        const Real k = (range - step * idx) / step;
        return v[size_t(idx)] + (v[size_t(idx + 1)] - v[size_t(idx)]) * k;   // Mathf.Lerp
    }
    return Real{};
}

int GameCore::towerUnitsDamage(Simulation& sim, Entity from, Entity to, Entity tower, Real range, Real firePerSecond, int count, Real rowDistance, Real unitSpeed) const {
    Real covered = towerCoverage(sim, from, to, tower, range);
    if (covered <= Real{} || firePerSecond <= Real{} || unitSpeed <= Real{}) return 0;
    const Real cooldown = kOne / firePerSecond;
    covered += rowDistance * std::max(0, (count - 1) / 8);
    const Real duration = covered / unitSpeed;
    return int(-((Real{} - duration / cooldown).floorInt()));   // Mathf.CeilToInt
}

// ---------------------------------------------------------------- walkers: random offset + end fade

Real GameCore::routeAlpha(Simulation& sim, Entity unit) const {
    const auto& walks = sim.world().resource<GameState>()->routes.walks;
    auto it = walks.find(unit.packed());
    return it == walks.end() ? kOne : it->second.alpha;
}

bool GameCore::routeWalkerDistances(Simulation& sim, Entity e, Real& walked, Real& left) const {
    World& w = sim.world();
    const GameState& gs = *w.resource<GameState>();
    if (!w.alive(e)) return false;
    const auto* lw = w.tryGet<LaneWalker>(e);
    if (!lw || lw->lane < 0 || size_t(lw->lane) >= laneNetwork(w).lanes.size()) return false;
    const auto& pts = laneNetwork(w).lanes[size_t(lw->lane)].points;
    if (pts.size() < 2) return false;
    auto at = [&](size_t i) { return pts[lw->reverse ? pts.size() - 1 - i : i]; };
    Vec3 cur = w.get<Transform>(e).pos;
    if (auto it = gs.routes.walks.find(e.packed()); it != gs.routes.walks.end()) cur = it->second.base;
    Real total{}, done{};
    const size_t reached = std::min<size_t>(lw->pos, pts.size());   // points already passed
    for (size_t i = 1; i < pts.size(); ++i) {
        const Real d = dist2D(at(i), at(i - 1));
        total += d;
        if (i < reached) done += d;
    }
    if (reached > 0) done += dist2D(cur, at(reached - 1));
    walked = fxMin(done, total);
    left = total - walked;
    return true;
}

std::vector<Entity> GameCore::routeWalkerTargets(Simulation& sim, const WalkerQuery& q) const {
    World& w = sim.world();
    std::vector<std::pair<Real, Entity>> found;
    const Real fl = flat(q.facing).length();
    w.each<LaneWalker, Unit, Owner, Transform>([&](Entity e, LaneWalker&, Unit& u, Owner& o, Transform& tr) {
        if (u.hp <= Real{} || (u.flags & kUnitOffMap) || !hostile(sim, q.owner, o.player)) return;
        if (!inRangeEllipse(q.pos, tr.pos, q.range, q.aspect)) return;
        const Vec3 d = flat(tr.pos - q.pos);
        const Real dl = d.length();
        if (q.sectorCos > Real::fromInt(-1) && fl > Real{} && dl > Real{} && flat(q.facing).dot(d) < q.sectorCos * fl * dl) return;
        if (q.minFromEnds > Real{}) {
            Real walked{}, left{};
            if (routeWalkerDistances(sim, e, walked, left) && (walked <= q.minFromEnds || left <= q.minFromEnds)) return;
        }
        found.push_back({dl, e});
    });
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second.index < b.second.index; });
    std::vector<Entity> out;
    for (auto& f : found) out.push_back(f.second);
    return out;
}

// ---------------------------------------------------------------- multiscreen

Vec3 GameCore::screenCenter(Simulation& sim) const { return sim.world().resource<GameState>()->routes.screenCenter; }

bool withinScreen(const World& w, Vec3 p) {
    const RoutesData& RD = routesData(w);
    if (!RD.screen.enabled) return true;
    const Vec3 c = w.resourceConst<GameState>()->routes.screenCenter;
    return fxAbs(p.x - c.x) <= RD.screen.size.x / 2 && fxAbs(p.z - c.z) <= RD.screen.size.y / 2;
}

bool GameCore::onScreen(Simulation& sim, Vec3 p) const {
    return withinScreen(sim.world(), p);
}

bool matchScreen(const World& w, Vec3& center, Vec2& size) {
    const RoutesData& RD = routesData(w);
    if (RD.screen.enabled) { center = w.resourceConst<GameState>()->routes.screenCenter; size = RD.screen.size; return true; }
    return false;
}

bool GameCore::screenView(Simulation& sim, Vec3& center, Vec2& size) const {
    return matchScreen(sim.world(), center, size);
}

void GameCore::setScreenCenter(Simulation& sim, Vec3 c) {
    const RoutesData& RD = routesData(sim.world());
    if (!RD.screen.enabled) return;
    Vec3& sc = state(sim).routes.screenCenter;
    sc.x = fxClamp(c.x, RD.screen.center.x - RD.screen.left, RD.screen.center.x + RD.screen.right);
    sc.z = fxClamp(c.z, RD.screen.center.y - RD.screen.top, RD.screen.center.y + RD.screen.bottom);
    sc.y = Real{};
}

// ---------------------------------------------------------------- save / hash

void GameCore::ioRoutes(Archive& a, GameState& gs) {
    RouteState& rs = gs.routes;
    if (!rs.active) return;
    a(rs.ends, rs.laneRoute, rs.laneScale, rs.laneFlying, rs.routeOpen, rs.groups, rs.signature, rs.screenCenter, rs.walks);
}

void GameCore::hashRoutes(Simulation& sim, Hasher& h) {
    const RouteState& rs = state(sim).routes;
    if (!rs.active) return;
    h.u32(rs.signature);
    for (Entity e : rs.ends) h.u64(e.packed());
    for (const auto& g : rs.groups) { h.u32(g.id); h.u64(g.from.packed()); h.u64(g.to.packed()); h.i32(g.need); h.i32(g.spawned); h.fx(g.rowDist); if (g.payer) h.u32(uint32_t(g.payer) | uint32_t(g.owner) << 8); }
    h.v3(rs.screenCenter);
    for (uint8_t o : rs.routeOpen) h.u32(o);
    h.u32(uint32_t(rs.laneFlying.size()));
    for (const auto& [k, v] : rs.walks) { h.u64(k); h.v3(v.base); h.fx(v.jitter); }
}

} // namespace nemi::game
