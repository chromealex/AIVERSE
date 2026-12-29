// Environment runtime (Environment.h): setup, weather, wind, zones, trample fields, per-unit state, auto skills on
// splines, speed hook, hash and saves, fog options.
#include "Environment.h"
#include "engine/core/CurveKernels.h"
#include "Systems.h"
#include "../core/FixedMath.h"
#include <algorithm>
#include <stdexcept>

namespace nemi::game {

using namespace detail;

void loadEnvironment(EnvDef& d, const Rules& r, const Json& rulesJ, const Json& mapJ);   // EnvironmentData.cpp

// ================================================================= geometry

void EnvSpline::build(const std::vector<Vec3>& pts, bool lp, int smooth) {
    points = pts; loop = lp;
    nodes.clear(); cum.clear(); length = Real{};
    const size_t n = pts.size();
    if (n == 0) return;
    if (n == 1) { nodes = pts; cum = {Real{}}; return; }
    // uniform Catmull-Rom through every control point; open splines clamp the end tangents
    auto P = [&](long i) -> Vec3 {
        if (loop) return pts[size_t(((i % long(n)) + long(n)) % long(n))];
        return pts[size_t(std::clamp<long>(i, 0, long(n) - 1))];
    };
    const long segs = loop ? long(n) : long(n) - 1;
    const Real half = Real::fromRatio(1, 2);
    for (long sgm = 0; sgm < segs; ++sgm) {
        Vec3 p0 = P(sgm - 1), p1 = P(sgm), p2 = P(sgm + 1), p3 = P(sgm + 2);
        for (int k = 0; k < smooth; ++k) {
            Real t = Real::fromInt(k) / smooth, t2 = t * t, t3 = t2 * t;
            auto f = [&](Real a, Real b, Real c, Real dd) {
                return half * curveCatmullRomPoly2(a, b, c, dd, t, t2, t3);
            };
            nodes.push_back({f(p0.x, p1.x, p2.x, p3.x), Real{}, f(p0.z, p1.z, p2.z, p3.z)});
        }
    }
    nodes.push_back(loop ? pts[0] : pts[n - 1]);
    cum.assign(nodes.size(), Real{});
    for (size_t i = 1; i < nodes.size(); ++i) cum[i] = cum[i - 1] + (nodes[i] - nodes[i - 1]).xz().length();
    length = cum.back();
}

bool EnvZone::contains(Vec3 p) const {
    if (radius > Real{}) return (p - center).xz().lengthSq() <= radius * radius;
    bool in = false;
    for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++) {
        const Vec3& a = poly[i]; const Vec3& b = poly[j];
        if ((a.z > p.z) != (b.z > p.z)) {
            Real x = a.x + (b.x - a.x) * ((p.z - a.z) / (b.z - a.z));
            if (p.x < x) in = !in;
        }
    }
    return in;
}

// ================================================================= setup

namespace {
const EnvDef& rulesOf(const World& w) {
    static const EnvDef kNone{};
    const EnvDef* d = environmentDef(w);
    return d ? *d : kNone;
}
} // namespace

static Real envRange(Simulation& sim, Real lo, Real hi);

const EnvironmentConfig* environmentConfig(const World& w) { return w.resourceConst<EnvironmentConfig>(); }
const EnvDef* environmentDef(const World& w) {
    const EnvironmentConfig* c = environmentConfig(w);
    return c && c->def ? c->def.get() : nullptr;
}

EnvState* envState(Simulation& sim) { return sim.world().resource<EnvState>(); }

void setupEnvironment(Simulation& sim, GameCore& m, const Json& rules, const Json& map) {
    sim.world().eraseResource<EnvironmentConfig>();
    auto def = std::make_shared<EnvDef>();
    EnvDef& D = *def;
    loadEnvironment(D, m.rules(), rules, map);
    if (!D.active) return;
    // grid field references (trample, lightning burn)
    const GridFieldsData* gf = gridFieldsData(sim.world());
    auto fieldRef = [&](const std::string& id, const char* where) -> int16_t {
        if (id.empty()) return -1;
        int f = gf ? gridFieldFind(*gf, id) : -1;
        if (f < 0) throw std::runtime_error(std::string("environment.") + where + ": unknown grid field '" + id + "' (rules \"fields\")");
        return int16_t(f);
    };
    D.weather.burnField = fieldRef(D.weather.burnId, "weatherParams.lightningBurn");
    for (auto& t : D.trample) {
        t.field = fieldRef(t.fieldId, "trample"); t.killField = fieldRef(t.killId, "trample.killField");
        // in rain a burning tile lights a neighbour only with the rain factor
        if (D.weather.rain && t.killField >= 0) gridFieldSetSpreadScale(sim.world(), t.killField, D.weather.rainSpread);
    }
    sim.world().setResource<EnvironmentConfig>(EnvironmentConfig{std::move(def)});   // shared: snapshots copy the pointer
    EnvState& st = sim.world().setResource<EnvState>();
    // the puddle cycle starts at 0 filling; no rain = dry ground (puddles 1 = full water slowdown)
    st.puddles = D.weather.rain ? Real{} : Real::fromInt(1);
    st.blizzardState = D.weather.blizzard ? 0 : 1;
    if (D.wind.enabled) { st.windIdle = envRange(sim, D.wind.idleMin, D.wind.idleMax); st.windVisual = -1; }
    assignSides<SideFogSeen>(sim.world(), SideFogSeen{});
    st.autos.assign(D.splines.size(), {});
    for (size_t i = 0; i < D.splines.size(); ++i) {
        const EnvSpline& sp = D.splines[i];
        st.autos[i].timer = sp.firstEmission > Real{} ? sp.firstEmission : sp.emitPeriod;
    }
}

// ================================================================= helpers

static Real envRange(Simulation& sim, Real lo, Real hi) {
    if (hi <= lo) return lo;
    return lo + (hi - lo) * sim.rng().unit();
}

// ================================================================= tick

// ================================================================= weather

// ================================================================= wind

Real envWindMultiplier(Simulation& sim, Vec3 dir) {
    const EnvDef& D = rulesOf(sim.world());
    EnvState* st = envState(sim);
    if (!st || !D.wind.enabled || st->windBlow <= Real{}) return {};
    Real len = dir.xz().length();
    if (len <= Real{}) return {};
    return (dir.x * st->windForce.x + dir.z * st->windForce.z) / len;
}

// ================================================================= per-unit state (blizzard), trample

// ================================================================= auto skills on splines

// ================================================================= speed hook

void envSpeed(Simulation& sim, const GameCore& m, Entity e, Real& add, Real& mul) {
    const EnvDef& D = rulesOf(sim.world());
    EnvState* st = envState(sim);
    if (!st) return;
    World& w = sim.world();
    const Unit& u = w.get<Unit>(e);
    const UnitType& t = m.rules().types[u.type];
    if (t.structure) return;
    const Vec3 p = w.get<Transform>(e).pos;
    const bool air = t.layer & kLayerAir;
    const Real one = Real::fromInt(1);
    // blizzard health: lerp(blizzardSpeed * speed, speed, health)
    const EnvBlizzard* bz = D.weather.blizzard ? w.tryGetConst<EnvBlizzard>(e) : nullptr;
    if (bz) {
        const Real hb = fxClamp(bz->blizzard, Real{}, one);
        mul *= D.weather.blizzardSpeed + (one - D.weather.blizzardSpeed) * hb;
    }
    // zones (ground only): speed / slowdown; water zones dry out with the puddles (summer rain)
    bool road = false;
    if (!air)
        for (auto& z : D.zones) {
            if (!z.contains(p)) continue;
            if (z.kind == EnvZoneKind::Road) road = true;
            Real slow = z.slowdown;
            if (z.kind == EnvZoneKind::Water && !D.weather.winter) slow = slow + (one - slow) * (one - st->puddles);
            if (slow > Real{}) mul = mul / slow;
            break;   // the first zone containing the point
        }
    // trample fields: winter speed table / grass lerp
    if (!air && !D.trample.empty()) {
        const GridFieldsData* gf = gridFieldsData(sim.world());
        for (auto& tr : D.trample) {
            int cx, cz;
            if (tr.field < 0 || !gridFieldCellOf(*gf, tr.field, p.x, p.z, cx, cz)) continue;
            const Real v = gf->defs[size_t(tr.field)].toFixed(gridFieldGet(sim, tr.field, cx, cz));
            if (!tr.speed.empty() && !(road && tr.skipRoads)) {
                Real m = one;
                for (auto& row : tr.speed) if (v <= row.first) m = row.second;
                mul *= m;
            }
            if (tr.lerpSpeed >= Real{} && v > Real{}) mul *= one + (tr.lerpSpeed - one) * fxClamp(v, Real{}, one);
        }
    }
    // wind: distance per second along the movement direction
    if (D.wind.enabled && st->windBlow > Real{}) add += envWindMultiplier(sim, u.facing);
}

// ================================================================= hash / saves

void hashEnvironment(Simulation& sim, Hasher& h) {
    EnvState* st = envState(sim);
    if (!st) return;
    h.u32(st->puddlesState | st->snowState << 8 | st->blizzardState << 16 | st->lightningState << 24);
    h.fx(st->puddles); h.fx(st->rainTimer); h.fx(st->snowTimer); h.fx(st->blizzardTimer); h.fx(st->lightningTimer); h.fx(st->lightningKill);
    h.v3(st->windForce); h.fx(st->windBlow); h.fx(st->windIdle); h.i32(st->windDir);
    for (auto& a : st->autos) { h.fx(a.timer); h.u32(uint32_t(a.moving.size())); for (auto& mv : a.moving) h.fx(mv.dist); }
    const World& cw = sim.world();
    for (Entity e : entitiesByIndex<EnvBlizzard>(cw)) { const EnvBlizzard& u = *cw.tryGetConst<EnvBlizzard>(e); h.u32(e.index); h.fx(u.blizzard); }
}

// save io of the environment state (found by ADL from Archive)
static void io(Archive& a, EnvAuto::Moving& x) { a(x.area, x.dist); }
static void io(Archive& a, EnvAuto& x) { a(x.timer, x.late, x.moving); }
void ioEnvironment(Simulation& sim, Archive& a) {
    EnvState* st = envState(sim);
    if (!st) return;
    a(st->puddlesState, st->snowState, st->blizzardState, st->lightningState, st->puddles, st->rainTimer, st->snowTimer, st->snowFill, st->blizzardTimer,
      st->lightningTimer, st->lightningKill, st->lightningPos, st->windForce, st->windBlow, st->windIdle, st->windDir, st->windVisual);
    // fog-seen cells are SideFogSeen components (ECS-only E1.5); the stream keeps the former slot-ordered list
    auto fogSeen = gatherSides(sim.world(), &SideFogSeen::cells);
    a(st->autos, st->weatherKilled, fogSeen);
    if (!a.writing() && a.ok() && !scatterSides(sim.world(), std::move(fogSeen), &SideFogSeen::cells)) a.fail();
    // blizzard health: EnvBlizzard components (ECS-only E2.3), ascending entity index
    if (a.ok()) ioByIndex<EnvBlizzard>(a, sim.world(), [&](EnvBlizzard& b) { a(b.blizzard, b.resist); });
}

// ================================================================= fog of war

} // namespace nemi::game
