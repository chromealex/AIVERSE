// Movement lanes: for every pair of garrison buildings an A* path around
// obstacles and buildings is smoothed into a fixed-point Catmull-Rom spline and sampled into a
// polyline; parallel lanes are offset left/right of it (pulled back where they would hit an
// obstacle). Units sent between buildings are spread over the lanes round-robin and follow their
// lane strictly. Lanes regenerate when buildings or obstacles change. On planets there are lanes between buildings of
// the same body. The lines are Fledge: engine/fledge/lanes.fdg.
#include "Internal.h"
#include "engine/fledge/Call.h"
#include "engine/core/HashPrimitives.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
// What engine/fledge/lanes.fdg asks about the map: the answers go into the first three of its numbers.
struct Ways {
    enum { Door, Free, Snap, Up };
    const MapGrid& g;
    const Footprint* building = nullptr;
    Vec3 origin{};             // of the planet
    Real n[10]{};              // place, spacing, target, best

    Vec3 at(int i) const { return {n[i], n[i + 1], n[i + 2]}; }
    void put(int i, Vec3 p) { n[i] = p.x, n[i + 1] = p.y, n[i + 2] = p.z; }
    bool answer(int what, int x, int y) {
        switch (what) {
            case Door: {
                if (!g.surf) {
                    put(0, g.cellCenter(x, y));
                    return g.passable(x, y, kLayerGround);
                }
                // a building is inside one face, the cells around it may be across a seam
                const Footprint& f = *building;
                const int xc = std::clamp(x, f.x, f.x + f.w - 1), yc = std::clamp(y, f.y, f.y + f.h - 1);
                const int c = g.offsetCell(g.index(xc, yc), x - xc, y - yc);
                if (c < 0 || !g.passable(c % g.w, c / g.w, kLayerGround)) return false;
                put(0, g.centerOf(c));
                return true;
            }
            case Free: return g.surf ? g.passableAt(at(0), kLayerGround) : g.passable(g.cellX(n[0]), g.cellY(n[2]), kLayerGround);
            case Snap: put(0, g.surf->project(x ? origin + at(0) : at(0))); return true;
            default: put(0, g.surf->up(at(0))); return true;
        }
    }
    static bool ask(void* own, int32_t what, int32_t x, int32_t y) { return static_cast<Ways*>(own)->answer(what, x, y); }

    Vec3 door(const Footprint& f, Vec3 toward) {
        building = &f;
        put(4, toward);
        put(7, g.surf ? g.centerOf(g.index(f.x + f.w / 2, f.y + f.h / 2)) : g.cellCenter(f.x + f.w / 2, f.y + f.h / 2));
        const fledge::detail::SmallMemory memory;
        fledge::detail::pick<Real>(nemi_fdg_lanes_door, nemi_fdg_lanes_door_float)(fledge::detail::items(std::span(n)), f.x, f.y, f.w, f.h, g.surf != nullptr, {ask, this});
        return at(7);
    }
};
} // namespace

std::vector<int> connectingLanes(const World& w, Entity a, Entity b) {
    std::vector<int> out;
    // SIMD: exempt — endpoint matching selects indices for a stable, offset-ordered list.
    // GPU-TWIN: exempt — existing sparse lookup for an individual route query.
    for (size_t i = 0; i < laneNetwork(w).lanes.size(); ++i) {
        const Lane& l = laneNetwork(w).lanes[i];
        if ((l.a == a && l.b == b) || (l.a == b && l.b == a)) out.push_back(int(i));
    }
    std::stable_sort(out.begin(), out.end(), [&](int x, int y) { return std::abs(laneNetwork(w).lanes[size_t(x)].offset) < std::abs(laneNetwork(w).lanes[size_t(y)].offset); });
    return out;
}

std::vector<int> GameCore::lanesBetween(Simulation& sim, Entity a, Entity b) const {
    return connectingLanes(sim.world(), a, b);
}

void GameCore::rebuildLanes(Simulation& sim) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    laneNetwork(w).lanes.clear();
    std::vector<Entity> nodes;
    w.each<Garrison, Footprint>([&](Entity e, Garrison&, Footprint&) { nodes.push_back(e); });
    const Surface* S = g.surf.get();
    Ways ways{g};
    ways.n[3] = rules_->lanes.spacing;
    std::vector<Vec3> route, way;
    for (size_t i = 0; i < nodes.size(); ++i)
        for (size_t j = i + 1; j < nodes.size(); ++j) {
            const Entity a = nodes[i], b = nodes[j];
            const Vec3 ca = w.get<Transform>(a).pos, cb = w.get<Transform>(b).pos;
            if (S && S->bodyAt(cb) != S->bodyAt(ca)) continue;   // no lanes between bodies
            const Vec3 sa = ways.door(w.get<Footprint>(a), cb), sb = ways.door(w.get<Footprint>(b), ca);
            g.findPath(sa, sb, kLayerGround, route);
            way.assign({ca, sa});
            way.insert(way.end(), route.begin(), route.end());
            way.insert(way.end(), {sb, cb});
            ways.origin = S ? Surface::anchor(S->bodyAt(ca)) : Vec3{};
            for (Vec3& p : way) p = S ? p - ways.origin : flat(p);
            const Vec3 end = S ? cb : flat(cb);
            const auto numbers = [](const Vec3& p, size_t count) { return fledge::detail::items(std::span(&p.x, count * 3)); };
            const int left = rules_->lanes.left, right = rules_->lanes.right;
            const fledge::detail::ThreadMemory memory;
            const auto all = fledge::detail::pick<Real>(nemi_fdg_lanes_make, nemi_fdg_lanes_make_float)(
                fledge::detail::items(std::span(ways.n)), numbers(way[0], way.size()), numbers(end, 1), left, right, S != nullptr, {Ways::ask, &ways});
            const auto* points = reinterpret_cast<const Vec3*>(all.ptr);
            const size_t each = left + right < 0 ? 0 : size_t(all.len) / 3 / size_t(left + right + 1);
            for (int off = -left; off <= right; ++off, points += each) laneNetwork(w).lanes.push_back({a, b, off, {points, points + each}});
        }
    laneNetwork(w).lanesDirty = true;
    sim.emit({kEvLanesChanged, 0, kNullEntity, kNullEntity, int64_t(laneNetwork(w).lanes.size()), {}});
}

void sysLanes(Simulation& sim) {
    GameCore& core = hostOf(sim);
    if (!routesData(sim.world()).defs.empty()) { sysRoutes(sim); return; }   // authored routes (Routes.cpp)
    if (sim.tick() % 20 != 0) return;
    World& w = sim.world();
    GameState& gs = *w.resource<GameState>();
    uint32_t h = kFnv32Offset;
    auto mix = [&](uint64_t v) { h = fnv1a32Le(h, v); };
    w.each<Garrison, Footprint>([&](Entity e, Garrison&, Footprint& f) { mix(e.packed()); mix(uint64_t(uint32_t(f.x)) | uint64_t(uint32_t(f.y)) << 32); });
    for (size_t i = 0; i < gs.grid.blocked.size(); ++i) if (gs.grid.blocked[i] || !(gs.grid.flags[i] & kCellGround)) mix(i);
    if (h == laneNetwork(w).laneSignature && !laneNetwork(w).lanes.empty()) return;
    laneNetwork(w).laneSignature = h;
    core.rebuildLanes(sim);
}

// Follows the lane polyline at the unit's speed; true when the end is reached.
bool GameCore::runLaneWalk(Simulation& sim, Entity e, Order&) {
    World& w = sim.world();
    GameState& gs = state(sim);
    auto* lw = w.tryGet<LaneWalker>(e);
    if (!lw || lw->lane < 0 || size_t(lw->lane) >= laneNetwork(w).lanes.size()) return true;
    const auto& pts = laneNetwork(w).lanes[size_t(lw->lane)].points;
    Transform& tr = w.get<Transform>(e);
    Unit& u = w.get<Unit>(e);
    Real step = stat(sim, e, Stat::Speed) * sim.dt();
    // authored routes: every line is walked at the progress of line 0
    if (size_t(lw->lane) < gs.routes.laneScale.size()) step = step * gs.routes.laneScale[size_t(lw->lane)];
    // route walkers (Routes.cpp): walk from the lane position, then add the random offset faded at the route ends

    struct Offset {
        RouteWalk* rw; Transform& tr; const std::vector<Vec3>& pts; Real fade;
        ~Offset() {
            if (!rw) return;
            rw->base = tr.pos;
            const Real d = fxMin(dist2D(tr.pos, pts.front()), dist2D(tr.pos, pts.back()));
            rw->alpha = fade > Real{} ? fxMin(kOne, d / fade) : kOne;
            tr.pos.x += rw->jitter * rw->alpha;
            tr.pos.z -= rw->jitter * rw->alpha;   // (r, r) with z = -y
        }
    };
    auto wit = gs.routes.walks.find(e.packed());
    RouteWalk* rw = wit == gs.routes.walks.end() ? nullptr : &wit->second;
    if (rw) { tr.pos.x = rw->base.x; tr.pos.z = rw->base.z; }
    const Offset offset{rw, tr, pts, rules_->routes.fade};
    const bool flyRoute = size_t(lw->lane) < gs.routes.laneFlying.size() && gs.routes.laneFlying[size_t(lw->lane)];
    if (rules_->advancedEffects) {
        // flying units leave the lane and go straight for the end of it (not on a flying route: that is their lane)
        if (!flyRoute && (statusFlags(sim, e) & kStFlying)) {
            Vec3 goal = pts[lw->reverse ? 0 : pts.size() - 1];
            Vec3 d = flat(goal - tr.pos);
            Real len = d.length();
            if (len > Real{}) u.facing = d / len;
            if (len <= step) { tr.pos = Surface::onSphere(goal) ? goal : Vec3{goal.x, tr.pos.y, goal.z}; lw->pos = uint16_t(pts.size()); return true; }
            tr.pos = tr.pos + d * (step / len);
            return false;
        }
        // barriers on the lane stop hostile walkers; each walker that runs into one damages it and is spent
        bool blocked = false;
        const uint8_t me = w.get<Owner>(e).player;
        gs.hash.query(tr.pos, Real::fromInt(2), [&](Entity b) {
            if (blocked || !w.has<Unit>(b)) return;
            const Unit& bu = w.get<Unit>(b);
            if (!rules_->types[bu.type].blocksLanes || bu.hp <= Real{} || !hostile(sim, me, w.get<Owner>(b).player)) return;
            if (dist2D(w.get<Transform>(b).pos, tr.pos) <= rules_->types[bu.type].radius + rules_->types[u.type].radius + Real::fromRatio(1, 5)) {
                blocked = true;
                dealDamage(sim, b, rules_->types[u.type].weapons.empty() ? kOne : rules_->types[u.type].weapons[0].damage, 0, e, me);
                u.hp = Real{}; u.flags |= kUnitSilent;
            }
        });
        if (blocked) return false;
    }
    while (step > Real{} && lw->pos < pts.size()) {
        Vec3 wp = pts[lw->reverse ? pts.size() - 1 - lw->pos : lw->pos];
        Vec3 d = flat(wp - tr.pos);
        Real len = d.length();
        if (len > Real{}) u.facing = d / len;
        if (len <= step) { tr.pos = Surface::onSphere(wp) ? wp : Vec3{wp.x, tr.pos.y, wp.z}; step -= len; ++lw->pos; }
        else { tr.pos = tr.pos + d * (step / len); step = Real{}; }
    }
    return lw->pos >= pts.size();
}

} // namespace nemi::game
