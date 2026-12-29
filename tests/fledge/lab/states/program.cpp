#include "engine/mechanics/MatchObjectives.h"
#include "engine/mechanics/CombatActions.h"
#include "engine/mechanics/LocomotionModes.h"
#include "engine/mechanics/Persistence.h"
#include "engine/mechanics/Railways.h"
#include "engine/mechanics/UmbraSupport.h"
#include "engine/data/Json.h"
#include <limits>
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
struct Row { const void* data; std::int64_t len; };
extern "C" { Row lab_nemi_fdg_lab_world(Row); Row lab_nemi_fdg_lab_world_float(Row); void lab_nemi_fdg_on_error(void (*)(void*, const char*), void*); }
using namespace nemi;
using namespace nemi::lib::mechanics;
using Bytes = std::string;
static std::uint64_t g = 1;
static std::uint64_t next() { g += 0x9e3779b97f4a7c15ull; auto z = g; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
static int upto(int n) { return int(next() % std::uint64_t(n)); }
static bool one(int n) { return upto(n) == 0; }
static Real num(int lo, int hi) { return Real::fromRatio(std::int64_t(lo) * 1024 + std::int64_t(next() % (std::uint64_t(hi - lo) * 1024 + 1)), 1024); }
static Vec3 spot(int r) { const Real x = num(-r, r), y = num(-r, r), z = num(-r, r); return {x, y, z}; }
template <class T> static void w1(Archive& a, T v) { a(v); }
template <class... A> static void put(Bytes& b, A... v) { Archive a(&b); (w1(a, v), ...); }
static void bytes(Bytes& b, const Bytes& x) { put(b, std::uint32_t(x.size())); b += x; }

struct Host { std::function<void(Simulation&)> make;
    std::string name() const { return "lab"; } void setup(Simulation& s, const Json&, const Json&) { make(s); }
    void applyCommand(Simulation&, const Command&) {} void hashState(Simulation&, Hasher&) {} int result(Simulation&) { return 0; } bool serializeState(Simulation&, Archive& a) { return a.ok(); } };


static World* living; static std::vector<Entity> es; static std::uint32_t nowTick;
static Entity who() { if (one(60)) return kNullEntity; Entity e{}; for (int i = 0; i < 3; ++i) { e = es[std::size_t(upto(int(es.size())))]; if (!living || living->alive(e)) break; } return e; }
template <class T> static T some();
static void out(Bytes& b, const LocomotionParametersComponent& p) { auto& c = p.value; put(b, c.groundSpeed, c.airSpeed, c.acceleration, c.braking, c.gravity, c.jumpSpeed, c.coyoteTicks, c.bufferTicks, c.maxJumps); }
static void out(Bytes& b, const LocomotionStateComponent& p) { auto& c = p.value; put(b, c.velocity, c.lastTick, c.lastGround, c.jumpTick, c.jumps, c.initialized, c.hasGround, c.buffered); }
static void out(Bytes& b, const LocomotionInputComponent& p) { auto& c = p.value; put(b, c.wish.x, c.wish.y, c.grounded, c.jumpPressed, c.ceiling); }
static void out(Bytes& b, const LocomotionOutputComponent& p) { put(b, p.value.velocity, p.tick, p.value.jumped, p.accepted); }
static void out(Bytes& b, const NexusMotionLink& c) { put(b, c.leader); }
template <> LocomotionParametersComponent some() { LocomotionParametersComponent c; if (one(2)) c.value = {num(0, 9), num(0, 9), num(1, 60), num(1, 60), num(0, 40), num(0, 12), std::uint32_t(upto(9)), std::uint32_t(upto(9)), std::uint32_t(one(9) ? upto(20) : 1 + upto(3))}; return c; }
template <> LocomotionStateComponent some() { LocomotionStateComponent c; if (one(2)) c.value = {one(9) ? spot(1100) : spot(9), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(4)), one(2), one(2), one(2)}; return c; }
template <> LocomotionInputComponent some() { return {{{num(-1, 1), num(-1, 1)}, one(2), one(3), one(6)}}; }
template <> LocomotionOutputComponent some() { return {{spot(5), one(2)}, std::uint32_t(upto(9)), one(2)}; }
template <> NexusMotionLink some() { return {who()}; }
static void out(Bytes& b, const umbra::Pin& p) { put(b, p.owner, p.light); }
struct Kind { std::function<void(World&, Entity, Bytes&)> put; std::function<void(World&, Entity)> drop; std::function<void(World&, Bytes&)> tell; const char* name; };
static std::vector<Kind> kinds;
template <class T> static void kind(const char* n) {
    kinds.push_back({[](World& w, Entity e, Bytes& in) { T v = some<T>(); out(in, v); if (auto* p = w.tryGet<T>(e)) *p = v; else w.add<T>(e, v); }, [](World& w, Entity e) { if (w.tryGet<T>(e)) w.remove<T>(e); },
        [](World& w, Bytes& b) { std::uint32_t c = 0; w.eachExistingConst<T>([&](Entity, const T&) { ++c; }); put(b, c); w.eachExistingConst<T>([&](Entity e, const T& v) { put(b, e); out(b, v); }); }, n});
}
struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static std::size_t results[32], sizes[32], ticks, cases[6], total;
static Bytes in, want;
static void mark(std::string s) { marks.push_back({want.size(), std::move(s)}); }
static void tell(World& w, int t) { for (auto& k : kinds) { mark(std::string(k.name) + " @" + std::to_string(t)); k.tell(w, want); } }
static void common(World& w, Bytes& l, int op) {
    Entity e = es[std::size_t(upto(int(es.size())))];
    if (op == 3) { put(l, std::uint8_t(3), e); w.destroy(e); return; }
    const int k = upto(int(kinds.size()));
    if (op == 1 && !w.alive(e)) op = 2;
    put(l, std::uint8_t(op), e, std::uint8_t(k));
    if (op == 1) kinds[std::size_t(k)].put(w, e, l); else kinds[std::size_t(k)].drop(w, e);
}
// every pool exists from the start
static void first(World& w, Bytes& l, int& n) { for (std::size_t k = 0; k < kinds.size(); ++k) { put(l, std::uint8_t(1), es[0], std::uint8_t(k)); kinds[k].put(w, es[0], l); ++n; } }
static Bytes spoiled(Bytes b) { if (one(2)) return b; if (!b.empty()) { if (one(3)) b.resize(b.size() - 1); else if (one(3)) b.push_back('\0'); else if (one(2)) b[std::size_t(upto(int(b.size())))] ^= char(1 << upto(8)); else b[std::size_t(upto(4)) % b.size()] = char(upto(3)); } return b; }


static std::unique_ptr<Simulation> begin(int rate, std::function<void(Simulation&)> f) { SimConfig c; c.tickRate = std::uint32_t(rate); auto s = std::make_unique<Simulation>(c, std::make_unique<Host>(Host{std::move(f)})); s->setup(Json::object(), Json::object()); return s; }
static void people(World& w, int n) { es.clear(); for (int i = 0; i < n; ++i) es.push_back(w.create()); }

template <class S> static bool good(const S& s) { return valid(s); }
template <class S> static void sv(const S& s) { put(want, good(s)); if (good(s)) bytes(want, save(s)); }
// a save, sometimes spoiled, read again; the state goes on with what was read
template <class S> static void again(S& s) { if (!one(9)) { put(in, false); return; } put(in, true); Bytes b = good(s) ? save(s) : save(S{}); b = spoiled(b); bytes(in, b); S c = s; const bool ok = load(b, c); sizes[ok ? 0 : 1]++; put(want, ok); if (ok) { s = c; bytes(want, save(s)); } }

// ---- fights
static CombatShape shape(int r) { CombatShape s; s.kind = ShapeKind(upto(3)); s.a = spot(r); s.b = spot(r); s.half = one(40) ? spot(1) : Vec3{num(0, 1), num(0, 1), num(0, 1)}; s.radius = s.kind == ShapeKind::Box && !one(40) ? Real{} : num(0, 1); s.yaw = num(-1, 1); return s; }
static void out(Bytes& b, const CombatShape& s) { put(b, std::uint8_t(s.kind), s.a, s.b, s.half, s.radius, s.yaw); }
static CombatPose pose(int r) { return {spot(r), num(-1, 1)}; }
static void fight() {
    AttackSet defs; const int nb = one(40) ? 0 : 1 + upto(4); put(in, std::int32_t(nb));
    for (int i = 0; i < nb; ++i) { AttackDef d; d.id = i * 2 + 1; if (one(60)) d.id = 0; d.windup = std::uint32_t(upto(5)); d.active = std::uint32_t(one(60) ? 0 : 2 + upto(9)); d.recovery = std::uint32_t(upto(8)); d.cancelFrom = std::uint32_t(upto(int(d.windup + d.active + d.recovery) + (one(40) ? 3 : 1))); d.bufferTicks = std::uint32_t(upto(6)); for (int k = upto(3); k > 0; --k) d.combos.push_back(one(80) ? 99 : upto(nb) * 2 + 1); defs[d.id] = d; }
    { std::vector<AttackDef> l; for (auto& [k, d] : defs) l.push_back(d); while (int(l.size()) < nb) l.push_back(l.back()); /* same ids were put on top of each other */ if (int(defs.size()) != nb) { in.resize(in.size() - 4); l.clear(); for (auto& [k, d] : defs) l.push_back(d); put(in, std::int32_t(l.size())); } for (auto& d : l) { put(in, d.id, d.windup, d.active, d.recovery, d.cancelFrom, d.bufferTicks, std::int32_t(d.combos.size())); for (auto c : d.combos) put(in, c); } }
    HitboxSet boxes; for (auto& [id, d] : defs) if (!one(6)) { auto& l = boxes[id]; std::int64_t h = 0; for (int k = one(60) ? 0 : 1 + upto(3); k > 0; --k) { h += 1 + upto(3); HitboxDef x; x.id = one(90) ? 1 : h; x.from = d.windup + std::uint32_t(upto(int(d.active) + 1)); x.to = one(90) ? x.from : std::min(x.from + 1 + std::uint32_t(upto(9)), d.windup + d.active); if (!one(60) && x.to <= x.from && d.active) { x.from = d.windup; x.to = d.windup + d.active; } x.shape = shape(1); l.push_back(x); } }
    put(in, std::int32_t(boxes.size())); for (auto& [id, l] : boxes) { put(in, id, std::int32_t(l.size())); for (auto& x : l) { put(in, x.id, x.from, x.to); out(in, x.shape); } }
    mark("sound"); put(want, valid(defs), valid(defs, boxes)); sizes[2] += valid(defs, boxes);
    DodgeConfig dc; if (one(2)) { dc.duration = std::uint32_t(upto(9)); dc.invulnFrom = std::uint32_t(upto(4)); dc.invulnTo = std::uint32_t(upto(9)); dc.cooldown = std::uint32_t(upto(6)); } GuardConfig gc; if (one(2)) { gc.halfArc = num(0, 1) * Real::fromRatio(one(9) ? 3 : 1, 2); gc.parryTicks = std::uint32_t(upto(5)); gc.rearmTicks = std::uint32_t(upto(9)); }
    PoiseConfig pc; if (one(2)) pc = {100 + upto(900), upto(90), upto(one(9) ? 2000 : 1001), std::uint32_t(upto(6)), std::uint32_t(upto(6)), std::uint32_t(upto(6)), std::uint32_t(upto(9)), std::uint32_t(upto(9))}; LockOnConfig lc; if (one(2)) { lc.range = num(1, 9); lc.breakRange = lc.range + num(one(20) ? -1 : 0, 3); lc.halfAngle = num(0, 1) * Real::fromRatio(1, 2); lc.distanceWeight = upto(2000); lc.angleWeight = upto(2000); }
    put(in, dc.duration, dc.invulnFrom, dc.invulnTo, dc.cooldown, gc.halfArc, gc.parryTicks, gc.rearmTicks, pc.maximum, pc.recoveryPerTick, pc.blockScaleMilli, pc.recoveryDelay, pc.hitStunTicks, pc.blockStunTicks, pc.breakStunTicks, pc.parryStunTicks, lc.range, lc.breakRange, lc.halfAngle, lc.distanceWeight, lc.angleWeight);
    MeleeState m; CombatActorState a; RecoilState rc; ProjectileState pr; std::uint32_t t = std::uint32_t(upto(5)); const int n = 60; put(in, std::int32_t(n));
    for (int k = 0; k < n; ++k) { ++ticks; mark("tick " + std::to_string(k)); t += one(15) ? 0 : std::uint32_t(1 + upto(2)); const int mask = one(3) ? upto(16) : 15; const std::int64_t w = one(4) ? 0 : one(60) ? 77 : upto(4) * 2 + 1; put(in, t, w, std::uint8_t(mask));
        put(want, stepMelee(defs, m, t, w, [&](std::int64_t id) { put(want, id); return ((mask >> (id / 2 % 4)) & 1) != 0; })); put(want, std::uint8_t(attackPhase(defs, m, t))); sizes[3] += attackPhase(defs, m, t) == AttackPhase::Active; sv(m); again(m);
        if (one(3)) { const std::int64_t who = upto(6); put(in, true, who); put(want, recordMeleeHit(defs, m, t, who)); } else put(in, false);
        CombatBody me{one(40) ? 0 : 1, upto(3), pose(1), {}}; std::vector<CombatBody> them; const auto hurt = [](std::vector<Hurtbox>& l, int c) { std::int64_t h = 0; for (; c > 0; --c) { h += 1 + upto(2); l.push_back({one(90) ? 1 : h, shape(1)}); } }; hurt(me.hurtboxes, upto(2)); const int c = upto(5); for (int q = 0; q < c; ++q) { CombatBody x{one(60) ? 1 : std::int64_t((q * 3) % 5 + 2), upto(3), pose(2), {}}; hurt(x.hurtboxes, one(60) ? 0 : 1 + upto(2)); them.push_back(x); }
        const auto body = [](const CombatBody& x) { put(in, x.id, x.team, x.pose.position, x.pose.yaw, std::int32_t(x.hurtboxes.size())); for (auto& h : x.hurtboxes) { put(in, h.id); out(in, h.shape); } }; const bool ff = one(3); body(me); put(in, ff, std::int32_t(them.size())); for (auto& x : them) body(x);
        const auto hits = collectMeleeHits(defs, boxes, m, t, me, them, ff); put(want, hits.has_value()); if (hits) { put(want, std::int32_t(hits->size())); for (auto& h : *hits) { ++sizes[4]; put(want, h.target, h.hitbox, h.hurtbox); } }
        const auto live = activeHitboxes(defs, boxes, m, t, me.pose); put(want, std::int32_t(live.size())); for (auto& [id, s] : live) { put(want, id); out(want, s); }
        const bool wd = one(3), hold = !one(3); const std::int64_t harm = one(30) ? -1 : upto(one(9) ? 100000 : 300); const int con = upto(4); const Vec3 from = spot(4); const bool unb = one(9); put(in, wd, hold, harm, std::uint8_t(con), from, unb);
        { const auto r = stepDodge(dc, a.dodge, t, wd, [&] { put(want, std::uint8_t(9)); return (mask & 1) != 0; }); put(want, std::uint8_t(r ? *r : 2)); sizes[5] += r && *r; } put(want, dodgeInvulnerable(dc, a.dodge, t), dodging(dc, a.dodge, t), stepGuard(gc, a.guard, t, hold), parryActive(gc, a.guard, t)); { const auto r = resolveCombatContact(dc, a.dodge, gc, a.guard, me.pose, from, t, unb); put(want, std::uint8_t(r)); sizes[6 + int(r)]++; }
        put(want, stepPoise(pc, a.poise, t)); { const auto r = applyPoiseHit(pc, a.poise, t, harm, MeleeContact(con)); put(want, r.has_value()); if (r) { put(want, r->poiseDamage, r->broke); sizes[10] += r->broke; } } put(want, staggered(a.poise, t)); if (staggered(a.poise, t)) interruptMelee(m);
        std::vector<LockCandidate> cs; for (int q = upto(5); q > 0; --q) cs.push_back({one(90) ? 0 : q * 3 % 7 + 1, spot(6), !one(6)}); const bool tog = one(4); const int way = one(3) ? 1 - 2 * upto(2) : one(60) ? 2 : 0; put(in, std::int32_t(cs.size())); for (auto& x : cs) put(in, x.id, x.position, x.targetable); put(in, tog, std::int32_t(way)); { const auto r = stepLockOn(lc, a.lock, t, me.pose, cs, {tog, way}); put(want, r.has_value()); if (r) { put(want, r->changed, r->broken, a.lock.target); sizes[11] += r->target != 0; } }
        sv(a); sv(a.dodge); sv(a.guard); sv(a.poise); sv(a.lock); put(want, combatHash(a)); again(a); if (one(9)) { put(in, true); again(a.dodge); again(a.guard); again(a.poise); again(a.lock); } else put(in, false);
        rc.yaw = rc.yaw + num(-1, 1) * Real::fromRatio(1, 8); rc.pitch = num(-1, 1) * Real::fromRatio(1, 3); pr.position = spot(one(9) ? 110000 : 9); pr.velocity = spot(one(9) ? 1100 : 9); pr.age = std::uint32_t(one(9) ? 100001 : upto(9)); pr.bounces = std::uint32_t(upto(35)); pr.alive = one(2); put(in, rc.yaw, rc.pitch, pr.position, pr.velocity, pr.age, pr.bounces, pr.alive); sv(rc); sv(pr); again(rc); again(pr);
    }
}

// ---- goals
static void events(const std::optional<ObjectiveEvents>& e) { put(want, e.has_value()); if (!e) return; put(want, std::int32_t(e->size())); for (auto& x : *e) { put(want, std::uint8_t(x.kind), x.team, x.subject, x.value); sizes[12]++; } if (!e->empty()) put(want, objectiveHash(*e)); }
static std::uint32_t few(int n) { return std::uint32_t(upto(n)); }
static void match() {
    MatchConfig mc; if (!one(9)) mc = {few(4), 1 + few(12), few(5), few(3), 1 + few(2), 2 + few(3), 1 + upto(20)}; std::vector<std::int64_t> teams; for (int i = one(20) ? 1 : 2 + upto(3); i > 0; --i) teams.push_back(one(40) ? upto(3) : 5 - i); put(in, mc.warmupTicks, mc.roundTicks, mc.overtimeTicks, mc.intermissionTicks, mc.roundsToWin, mc.maxRounds, mc.scoreToWin, std::int32_t(teams.size())); for (auto x : teams) put(in, x);
    auto made = makeMatch(teams); mark("begin"); put(want, made.has_value()); MatchState ms; if (made) ms = *made; CaptureState cap;
    ZoneConfig zc; if (one(2)) zc = {1 + few(8), few(3), 1 + few(3), ContestRule(upto(2)), one(2), few(4), one(2)}; else if (one(2)) zc = kingOfTheHill(2 + few(3), 1 + few(3)); ZoneState zs; put(in, zc.captureTicks, zc.decayPerTick, zc.maxCapturers, std::uint8_t(zc.contest), zc.neutralizeFirst, zc.holdScoreInterval, zc.holdRequiresPresence);
    std::vector<Vec3> pts; for (int i = one(30) ? 1 : 2 + upto(4); i > 0; --i) pts.push_back(spot(5)); std::vector<Real> marksOn; Real far{}; for (int i = upto(3); i > 0; --i) { far = far + num(0, 2); marksOn.push_back(far); } put(in, std::int32_t(pts.size())); for (auto& p : pts) put(in, p); put(in, std::int32_t(marksOn.size())); for (auto& p : marksOn) put(in, p); const auto track = makePayloadTrack(pts, marksOn); put(want, track.has_value()); if (track) put(want, track->length);
    PayloadConfig cc; if (one(2)) { cc.pushSpeed = num(0, 2); cc.extraPusher = num(0, 1); cc.reverseSpeed = num(0, 1); cc.maxPushers = few(4); cc.reverseDelayTicks = few(4); cc.checkpointBonusTicks = few(9); cc.contestBlocks = one(2); cc.checkpointLock = one(2); } PayloadState cs = makePayload(1 + upto(3)); put(in, cc.pushSpeed, cc.extraPusher, cc.reverseSpeed, cc.maxPushers, cc.reverseDelayTicks, cc.checkpointBonusTicks, cc.contestBlocks, cc.checkpointLock, cs.team);
    EliminationConfig ec{few(4), few(5), few(5), one(2)}; std::vector<std::pair<std::int64_t, std::int64_t>> who; for (int i = one(30) ? 1 : 3 + upto(4); i > 0; --i) who.push_back({one(60) ? 0 : i * 5 % 11, 1 + upto(3)}); put(in, ec.lives, ec.respawnDelayTicks, ec.respawnWaveTicks, ec.wipeEliminates, std::int32_t(who.size())); for (auto& [a, b] : who) put(in, a, b); const auto el = makeElimination(ec, who); put(want, el.has_value()); EliminationState es; if (el) es = *el;
    ExtractionConfig xc{1 + few(5), few(3), few(4), one(2), one(2)}; ExtractionState xs; put(in, xc.holdTicks, xc.requiredItems, xc.opensAtTicks, xc.contestBlocks, xc.resetOnLeave);
    BombConfig bc{1 + few(4), 2 + few(5), 1 + few(3), 1 + few(12), one(2), one(2)}; const std::int64_t car = one(2) ? 0 : 1 + upto(4), at1 = 1 + upto(2), at2 = one(20) ? at1 : 3 - at1; put(in, bc.plantTicks, bc.defuseTicks, bc.kitDefuseTicks, bc.fuseTicks, bc.plantResets, bc.defuseResets, at1, at2, car); const auto bo = makeBomb(at1, at2, car); put(want, bo.has_value()); BombState bs; if (bo) bs = *bo;
    RouteConfig rcf{1 + few(3), 1 + few(3)}; const auto ro = makeRoute(who); put(in, rcf.gates, rcf.laps); put(want, ro.has_value()); RouteState rs; if (ro) rs = *ro;
    ObjectiveClockConfig kc; if (!one(9)) { kc.limitTicks = 1 + few(30); kc.graceTicks = few(5); kc.maxOvertimeTicks = few(12); kc.maxDeadlineTicks = 60; kc.overtime = !one(4); } put(in, kc.limitTicks, kc.graceTicks, kc.maxOvertimeTicks, kc.maxDeadlineTicks, kc.overtime); std::uint32_t t = few(3); const auto kl = startClock(kc, t); put(in, t); put(want, kl.has_value()); ObjectiveClockState ks; if (kl) ks = *kl;
    SpectatorConfig sc{few(6), one(2), one(2)}; const auto sp = makeSpectator(1 + upto(3), one(30) ? 0 : 1 + upto(2)); put(in, sc.killCamTicks, sc.followKiller, sc.allowEnemies, sp ? sp->viewer : 1, sp ? sp->team : 0); put(want, sp.has_value()); SpectatorState ss; if (sp) ss = *sp;
    ObjectiveScoring score; for (int i = upto(5); i > 0; --i) score[ObjectiveEventKind(upto(26))] = one(60) ? -1 : upto(4); put(in, std::int32_t(score.size())); for (auto& [k, v] : score) put(in, std::uint8_t(k), v); std::uint64_t counter = one(60) ? ~0ull - 1 : 0; put(in, counter);
    const int n = 50; put(in, std::int32_t(n));
    for (int k = 0; k < n; ++k) { ++ticks; mark("tick " + std::to_string(k)); t += one(20) ? 0 : 1 + few(2); put(in, t); std::map<std::int64_t, std::uint32_t> occ; for (int i = upto(3); i > 0; --i) occ[one(90) ? 0 : 1 + upto(3)] = few(4); put(in, std::int32_t(occ.size())); for (auto& [a, b] : occ) put(in, a, b); ObjectiveEvents all; const auto add = [&](const std::optional<ObjectiveEvents>& e) { events(e); if (e) all.insert(all.end(), e->begin(), e->end()); };
        mark("zone " + std::to_string(k)); add(stepZone(zc, zs, 7, occ, t)); sv(zs); put(want, objectiveHash(zs)); again(zs);
        { const auto need = 1 + few(4); put(in, need); const auto r = stepCapture(cap, occ, need, t); put(want, std::uint8_t(r ? *r : 2)); sv(cap); again(cap); }
        mark("cart " + std::to_string(k)); { const auto at = few(4), de = one(2) ? 0 : few(3); put(in, at, de); if (track) { add(stepPayload(cc, *track, cs, at, de, t)); const auto p = payloadPoint(*track, cs.progress); put(want, p.has_value()); if (p) put(want, *p); } sv(cs); put(want, objectiveHash(cs)); again(cs); }
        mark("lives " + std::to_string(k)); { std::vector<std::int64_t> dead; for (int i = one(2) ? 0 : upto(4); i > 0; --i) dead.push_back(one(60) ? 99 : who[std::size_t(upto(int(who.size())))].first); put(in, std::int32_t(dead.size())); for (auto x : dead) put(in, x); add(stepElimination(ec, es, t, dead)); sv(es); put(want, objectiveHash(es)); again(es); }
        mark("exit " + std::to_string(k)); { std::vector<Extractor> ins; for (int i = upto(5); i > 0; --i) ins.push_back({one(90) ? 1 : i * 3 % 7 + 1, 1 + upto(2) * upto(2), few(4)}); put(in, std::int32_t(ins.size())); for (auto& x : ins) put(in, x.player, x.team, x.items); add(stepExtraction(xc, xs, t, ins)); sv(xs); put(want, objectiveHash(xs)); again(xs); }
        mark("bomb " + std::to_string(k)); { std::vector<BombActor> d, p; for (int i = upto(3); i > 0; --i) d.push_back({i + 4, one(4) ? at1 : at2, one(2)}); for (int i = upto(3); i > 0; --i) p.push_back({i, one(4) ? at2 : at1, false}); const std::int64_t site = one(3) ? 0 : 1 + upto(2) / 1; const bool down = one(12); put(in, site, down, std::int32_t(d.size())); for (auto& x : d) put(in, x.player, x.team, x.kit); put(in, std::int32_t(p.size())); for (auto& x : p) put(in, x.player, x.team, x.kit); BombInput bi; bi.plantSite = site; bi.defusers = d; bi.pickups = p; bi.carrierDown = down; add(stepBomb(bc, bs, t, bi)); put(want, bombPending(bs)); sizes[13] += bombPending(bs); sv(bs); put(want, objectiveHash(bs)); again(bs); }
        mark("route " + std::to_string(k)); { std::vector<GateCrossing> x; for (int i = upto(5); i > 0; --i) x.push_back({one(60) ? 99 : who[std::size_t(upto(int(who.size())))].first, few(int(rcf.gates) + (one(30) ? 1 : 0))}); put(in, std::int32_t(x.size())); for (auto& y : x) put(in, y.racer, y.gate); add(stepRoute(rcf, rs, t, x)); for (auto id : routeStandings(rs)) put(want, id); sv(rs); put(want, objectiveHash(rs)); again(rs); }
        mark("clock " + std::to_string(k)); { const bool f = one(3); const std::uint32_t more = one(9) ? 1 + few(6) : 0; put(in, f, more); if (more) put(want, extendClock(kc, ks, more)); add(stepClock(kc, ks, t, f)); put(want, clockRemaining(ks, t)); sv(ks); put(want, objectiveHash(ks)); again(ks); }
        mark("watch " + std::to_string(k)); { const int what = upto(8); const std::int64_t killer = upto(6); std::vector<SpectatorCandidate> c; for (int i = upto(5); i > 0; --i) c.push_back({i * 3 % 7, 1 + upto(2), !one(3)}); const int cyc = one(3) ? 1 - 2 * upto(2) : 0; put(in, std::uint8_t(what), killer, std::int32_t(c.size())); for (auto& x : c) put(in, x.id, x.team, x.alive); put(in, std::int32_t(cyc)); if (what == 0) put(want, spectatorRespawned(ss)); if (what < 3 && what) put(want, spectatorDied(sc, ss, killer, t)); add(stepSpectator(sc, ss, t, c, cyc)); sv(ss); put(want, objectiveHash(ss)); again(ss); }
        mark("match " + std::to_string(k)); { put(want, stepMatch(mc, ms, t)); const auto r = awardObjectiveEvents(ms, score, all, counter); put(want, r.has_value()); if (r) { put(want, *r); sizes[14] += *r; } if (one(9)) { const std::int64_t w = 1 + upto(7); put(in, w); put(want, awardObjectiveWin(mc, ms, w, counter)); } else put(in, std::int64_t(0)); put(want, counter); sv(ms); again(ms); }
    }
}

// ---- walks
static void walk() {
    static const char* names[] = {"groundSpeedMilli", "maxSlopeMilliDegrees", "dashSpeedMilli", "dashEndSpeedMilli", "wallRunGravityScaleMilli", "grappleReelSpeedMilli", "glideFallSpeedMilli", "vaultMinSpeedMilli", "dashTicks", "oneWayDropTicks", "wallReattachTicks", "ledgeClimbTicks", "airDashes", "climbStamina", "climbStaminaDrain", "maxJumps", "wallSlideSpeedMilli", "swimSpeedMilli"};
    static const char* flags[] = {"autoLedgeGrab", "climbEnabled", "dashEnabled", "wallSlideEnabled", "wallRunEnabled", "grappleEnabled", "grappleSwing", "glideEnabled"};
    std::string text = "{\"schemaVersion\":1,\"locomotion\":{"; if (!one(4)) { std::map<std::string, std::string> all; for (int i = upto(7); i > 0; --i) { const std::string k = names[upto(18)]; all[k] = std::to_string(k.find("Milli") != std::string::npos ? 300 + upto(6000) : 1 + upto(9)); } for (int i = upto(3); i > 0; --i) all[flags[upto(8)]] = one(3) ? "false" : "true"; bool f = false; for (auto& [k, v] : all) { text += (f ? ",\"" : "\"") + k + "\":" + v; f = true; } } text += "}}";
    put(in, std::uint32_t(text.size())); in += text; mark("settings"); const auto read = nemi::lib::gameplay::readGameplaySettings(Json::parse(text)); put(want, read.errors.empty()); if (!read.errors.empty()) { put(in, false); return; } put(in, true);
    LocomotionModeConfig c = locomotionModeConfig(*read.value); if (one(9)) c = LocomotionModeConfig{}, put(in, true); else put(in, false); if (one(9)) { c.glideForwardSpeed = num(-1, 9); put(in, true, c.glideForwardSpeed); } else put(in, false); put(want, locomotionConfigHash(c)); { const auto e = locomotionModeError(c); put(want, std::uint32_t(e.size())); want += e; }
    LocomotionState s; std::uint32_t t = few(4); const Real dt = one(20) ? num(0, 2) : Real::fromRatio(1, 1 + upto(60)); const bool owned = one(3); const int n = 150; put(in, dt, owned, std::int32_t(n)); const auto side = [] { return one(3) ? Vec3{Real::fromInt(1), {}, {}} : one(2) ? Vec3{{}, {}, Real::fromInt(-1)} : one(30) ? Vec3{} : Vec3{num(-1, 1), num(0, 1), num(-1, 1)}; };
    LocomotionInput i; for (int k = 0; k < n; ++k) { ++ticks; mark("tick " + std::to_string(k)); t += one(40) ? 0 : 1 + few(2) / 1; auto& e = i.env;
        if (one(3)) i.wish = {num(-1, 1), num(-1, 1)}; i.vertical = one(3) ? num(-1, 1) : Real{}; i.facing = {num(-1, 1), num(-1, 1)}; i.jumpPressed = one(6); i.grabPressed = one(5); i.dropPressed = one(12); i.dashPressed = one(9); i.grapplePressed = one(9); i.grappleReleased = one(20); i.jumpHeld = one(3);
        if (one(4)) e.grounded = one(2); e.ceiling = one(20); if (one(6)) e.ledge = one(3); if (one(6)) e.ladder = one(3); e.ladderTop = one(15); e.ladderBottom = one(15); if (one(5)) e.climbable = one(3); if (one(5)) e.obstacle = one(3); if (one(4)) e.wallContact = one(2); e.wallRunnable = !one(9); e.groundOneWay = one(3); if (one(5)) e.grappleAnchor = one(2);
        if (one(5)) { e.groundNormal = one(3) ? Vec3{num(0, 1), Real::fromRatio(1, 2), {}} : Vec3{{}, Real::fromInt(1), {}}; e.ledgeNormal = side(); e.ladderNormal = side(); e.wallNormal = side(); e.obstacleNormal = side(); e.contactNormal = side(); e.grappleOffset = spot(9); e.ledgeHeight = num(1, 3); e.obstacleHeight = num(0, 2); e.obstacleDepth = num(0, 1); e.waterDepth = one(2) ? Real{} : num(0, 3); e.wallId = upto(3); }
        put(in, t, i.wish.x, i.wish.y, i.vertical, i.facing.x, i.facing.y, e.groundNormal, e.ledgeNormal, e.ladderNormal, e.wallNormal, e.obstacleNormal, e.contactNormal, e.grappleOffset, e.ledgeHeight, e.obstacleHeight, e.obstacleDepth, e.waterDepth, e.wallId);
        std::uint32_t bits = 0, b = 1; for (bool v : {i.jumpPressed, i.grabPressed, i.dropPressed, i.dashPressed, i.grapplePressed, i.grappleReleased, i.jumpHeld, e.grounded, e.ceiling, e.ledge, e.ladder, e.ladderTop, e.ladderBottom, e.climbable, e.obstacle, e.wallContact, e.wallRunnable, e.groundOneWay, e.grappleAnchor}) { if (v) bits |= b; b <<= 1; } const bool pays = !one(5); put(in, bits, pays);
        const auto pay = [&](std::int64_t cost) { put(want, cost); return pays; }; const auto r = owned ? stepLocomotionWithStamina(c, s, i, t, dt, pay) : stepLocomotion(c, s, i, t, dt); put(want, r.has_value()); if (r) { put(want, r->velocity, std::uint8_t(r->mode), r->events, r->jumped, r->sliding, r->ignoreOneWay); results[int(r->mode)]++; }
        const Real top = num(0, 1), a = num(0, 1), f = num(0, 1), up = num(-1, 1); const bool thr = one(5); put(in, top, a, f, up, thr); put(want, oneWaySupports(top, a, f, up, thr));
        sv(s); put(want, locomotionHash(s)); again(s); if (one(20)) { put(in, true); Bytes old; Archive w(&old); std::uint32_t v = 1; std::uint16_t kd = 20; w(v, kd); locomotionDetail::ioLegacy(w, s); old = spoiled(old); bytes(in, old); LocomotionState q; const bool ok = load(old, q); sizes[ok ? 15 : 16]++; put(want, ok); if (ok) { bytes(want, save(q)); s = q; } } else put(in, false); sv(s.motion); { auto q = s.motion; again(q); }
    }
}

// ---- trains
static void rail() {
    RailNetwork net; const int ns = 3 + upto(8); for (int i = 1; i <= ns; ++i) { const std::int64_t id = one(2) ? i : i; net.segments[id] = {id, one(80) ? 0 : one(3) ? 1 + upto(ns) : id, one(3) ? 1 + upto(3) : 0, one(80) ? Real{} : num(1, 9), num(1, 9)}; } std::map<std::int64_t, TrainDef> trains; for (int i = 1 + upto(4); i > 0; --i) { TrainDef d; d.id = i * 3 % 5 + 1; for (int k = one(80) ? 0 : 2 + upto(5); k > 0; --k) d.route.push_back(one(120) ? 99 : 1 + upto(ns)); d.maxSpeed = num(1, 12); d.accel = num(1, 9); d.brake = num(1, 9); d.dwellTicks = few(5); trains[d.id] = d; }
    put(in, std::int32_t(net.segments.size())); for (auto& [i, s] : net.segments) put(in, s.id, s.block, s.station, s.length, s.speedLimit); put(in, std::int32_t(trains.size())); for (auto& [i, d] : trains) { put(in, d.id, std::int32_t(d.route.size())); for (auto r : d.route) put(in, r); put(in, d.maxSpeed, d.accel, d.brake, d.dwellTicks); }
    mark("place"); put(want, valid(net, trains)); const auto p = placeTrains(net, trains); put(want, p.has_value()); if (!p) return; RailState s = *p; std::uint32_t t = few(3); const Real dt = one(30) ? num(0, 2) : Real::fromRatio(1, 1 + upto(4)); const int n = 150; put(in, dt, std::int32_t(n));
    for (int k = 0; k < n; ++k) { ++ticks; mark("tick " + std::to_string(k)); t += one(20) ? 0 : 1; put(in, t); const auto r = stepRail(net, trains, s, t, dt); put(want, r.has_value()); if (r) { for (auto& [id, q] : r->positions) put(want, q.first, q.second); put(want, std::int32_t(r->events.size())); for (auto& e : r->events) { sizes[17 + int(e.kind)]++; put(want, std::uint8_t(e.kind), e.train, e.segment, e.station); } } sv(s); put(want, policyHash(s)); again(s); }
}

// ---- stories
static void story() {
    for (int round = 0; round < 12; ++round) { mark("story " + std::to_string(round)); Story g; const int np = 1 + upto(5); for (int i = 1; i <= np; ++i) { StoryNode p; p.id = i; p.textKey = one(90) ? "" : "t"; std::int64_t cid = 0; for (int k = upto(4); k > 0; --k) { StoryChoice c; cid += 1 + upto(3); c.id = cid; c.next = one(4) ? 0 : one(120) ? 9 : 1 + upto(np); c.textKey = one(120) ? "" : "c"; for (int q = upto(3) * upto(2); q > 0; --q) { const std::int64_t lo = upto(4) - 1; c.conditions.push_back({1 + upto(3), lo, lo + upto(4)}); } for (int q = upto(3); q > 0; --q) c.changes.push_back({one(120) ? 0 : 1 + upto(3), one(90) ? std::numeric_limits<std::int64_t>::max() : upto(5) - 1, one(2)}); p.choices.push_back(c); } if (one(2)) std::reverse(p.choices.begin(), p.choices.end()); g[i] = p; }
        put(in, std::int32_t(np)); for (auto& [i, p] : g) { put(in, p.id, !p.textKey.empty(), std::int32_t(p.choices.size())); for (auto& c : p.choices) { put(in, c.id, c.next, !c.textKey.empty(), std::int32_t(c.conditions.size()), std::int32_t(c.changes.size())); for (auto& f : c.conditions) put(in, f.key, f.minimum, f.maximum); for (auto& f : c.changes) put(in, f.key, f.value, f.add); } }
        std::map<std::int64_t, std::int64_t> facts; for (int i = upto(4); i > 0; --i) facts[one(60) ? 0 : 1 + upto(3)] = upto(4); const std::int64_t at = one(20) ? 7 : 1 + upto(np); put(in, at, std::int32_t(facts.size())); for (auto& [a, b] : facts) put(in, a, b); auto b = beginStory(g, at, facts); put(want, b.has_value()); StoryState s; if (b) s = *b; std::uint64_t cmd = 0; put(in, std::int32_t(20));
        for (int k = 0; k < 20; ++k) { ++ticks; const auto can = storyChoices(g, s); put(want, std::int32_t(can.size())); for (auto c : can) put(want, c); const std::int64_t id = can.empty() || one(9) ? 1 + upto(9) : can[std::size_t(upto(int(can.size())))]; cmd += std::uint64_t(one(9) ? 0 : 1); put(in, id, cmd); const bool ok = chooseStory(g, s, id, cmd); sizes[21] += ok; put(want, ok); sv(s); again(s); } }
}

// ---- riders
template <> umbra::Pin some() { return {who(), who()}; }
static umbra::Support foot() { umbra::Support s; const Vec2 mid{num(-1, 1), num(-1, 1)}; const Vec2 go{num(-1, 1) * Real::fromRatio(1, 2), num(-1, 1) * Real::fromRatio(1, 2)}; const Real r = Real::fromInt(4 + upto(6)); const auto tri = [&](Vec2 m, Real k) { std::array<Vec2, 3> v{{{m.x - k, m.y - k}, {m.x + k, m.y - k}, {m.x, m.y + k}}}; if (one(2)) std::swap(v[1], v[2]); return v; }; const auto a = tri(mid, r); auto b = a; for (auto& v : b) v = {v.x + go.x, v.y + go.y}; if (one(9)) std::swap(b[0], b[1]);
    static_assert(sizeof(s) == 15 * sizeof(Real)); Real* n = reinterpret_cast<Real*>(&s); for (int i = 0; i < 3; ++i) { n[2 * i] = a[std::size_t(i)].x; n[2 * i + 1] = a[std::size_t(i)].y; n[6 + 2 * i] = b[std::size_t(i)].x; n[7 + 2 * i] = b[std::size_t(i)].y; } n[12] = num(-1, 1); n[13] = num(-1, 1); n[14] = one(20) ? num(0, 20) : Real::fromRatio(1, 4); return s; }
static void rider() {
    auto sim = begin(10, [](Simulation&) {}); auto& w = sim->world(); living = &w; kind<LocomotionParametersComponent>("rules"); kind<LocomotionStateComponent>("body"); kind<LocomotionInputComponent>("wish"); kind<LocomotionOutputComponent>("moved"); kind<NexusMotionLink>("follow"); kind<umbra::Pin>("pin"); people(w, 6); put(in, std::int32_t(es.size()));
    Bytes l; int c = 0; for (std::size_t e = 0; e < 3; ++e) for (std::size_t k = 0; k < kinds.size(); ++k) if (e == 0 || k != 4) { put(l, std::uint8_t(1), es[e], std::uint8_t(k)); kinds[k].put(w, es[e], l); ++c; } const int n = 80; put(in, std::int32_t(n)); nowTick = 1;
    for (int k = 0; k < n; ++k) { ++ticks; if (k) { l.clear(); c = upto(4); for (int q = 0; q < c; ++q) common(w, l, one(25) ? 2 : one(60) ? 3 : 1); } put(in, std::int32_t(c)); in += l; nowTick += one(20) ? 0 : 1;
        umbra::SupportFrame f; f.tick = one(40) ? nowTick + 1 : nowTick; f.previousFeet = num(0, 2); f.feet = f.previousFeet - num(0, 1); f.dropping = one(9); f.pinPressed = one(3); f.release = one(6); std::vector<umbra::Layer> layers; for (int q = upto(4); q > 0; --q) layers.push_back({who(), who(), foot(), one(2) ? f.feet : one(30) ? Real::fromInt(200) : num(0, 2), !one(9)}); f.layers = layers; const Real dt = one(40) ? num(0, 2) : Real::fromRatio(1, 1 + upto(20)); const bool lets = !one(5); const Entity r = es[std::size_t(upto(3))];
        put(in, nowTick, f.tick, f.previousFeet, f.feet, f.dropping, f.pinPressed, f.release, dt, lets, r, std::int32_t(layers.size())); for (auto& x : layers) { put(in, x.owner, x.light, x.top, x.lit); const Real* m = reinterpret_cast<const Real*>(&x.shape); for (int i = 0; i < 15; ++i) put(in, m[i]); }
        mark("ride " + std::to_string(k)); const bool ok = umbra::stepRider(w, r, nowTick, dt, f, [&](Vec3 way) { put(want, way); sizes[22]++; return lets; }); sizes[23] += ok; put(want, ok); if (ok && w.get<umbra::Pin>(r).owner != kNullEntity) sizes[24]++; tell(w, k); }
}

static bool run(std::uint64_t seed) {
    g = seed * 1000003; living = nullptr; marks.clear(); kinds.clear(); in.clear(); want.clear(); nowTick = 0;
    const int what = int(seed % 6); ++cases[what]; put(in, std::uint8_t(what));
    if (what == 0) fight(); if (what == 1) match(); if (what == 2) walk(); if (what == 3) rail(); if (what == 4) story(); if (what == 5) rider();
    mark("end"); put(want, true);
    const Row data{in.data(), std::int64_t(in.size())};
#if NEMI_NUMERIC_FLOAT
    auto row = lab_nemi_fdg_lab_world_float(data);
#else
    auto row = lab_nemi_fdg_lab_world(data);
#endif
    const char* got = static_cast<const char*>(row.data); const std::size_t n = std::size_t(row.len); total += want.size();
    if (n == want.size() && !std::memcmp(got, want.data(), n)) return true;
    std::size_t i = 0; while (i < n && i < want.size() && got[i] == want[i]) ++i;
    std::string where = "?"; std::size_t base = 0; for (auto& m : marks) if (m.at <= i) { where = m.what; base = m.at; }
    std::printf("seed %llu kind %d differs at %zu (%zu into %s), sizes %zu %zu\n", (unsigned long long)seed, what, i, i - base, where.c_str(), n, want.size());
    for (int s = 0; s < 2; ++s) { std::printf(s ? "  new" : "  old"); for (std::size_t q = i > base + 40 ? i - 40 : base; q < i + 24 && q < (s ? n : want.size()); ++q) std::printf("%s%02x", q == i ? " |" : "", std::uint8_t(s ? got[q] : want[q])); std::printf("\n"); }
    return false;
}
int main(int argc, char** argv) {
    lab_nemi_fdg_on_error([](void*, const char* t) { std::printf("FLEDGE %.600s\n", t); }, nullptr);
    const std::uint64_t from = std::strtoull(argv[1], nullptr, 10), many = std::strtoull(argv[2], nullptr, 10); int wrong = 0;
    for (std::uint64_t s = from; s < from + many; ++s) if (!run(s) && ++wrong >= 6) break;
    std::printf("cases %zu %zu %zu %zu %zu %zu ticks %zu bytes %zu wrong %d\nsizes", cases[0], cases[1], cases[2], cases[3], cases[4], cases[5], ticks, total, wrong); for (auto s : sizes) std::printf(" %zu", s); std::printf("\nresults"); for (auto s : results) std::printf(" %zu", s); std::printf("\n");
    return wrong != 0;
}
