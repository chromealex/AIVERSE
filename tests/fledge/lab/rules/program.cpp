#include "engine/mechanics/EcsTransmuteHost.h"
#include "engine/mechanics/TransmuteDocument.h"
#include "engine/mechanics/StatusEffects.h"
#include "engine/mechanics/StructureDestruction.h"
#include "engine/mechanics/AiTreatyPolicy.h"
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


namespace tr = transmute;
using MassA = tr::TransferAccess<tr::Mass>; using BounceA = tr::TransferAccess<tr::Restitution>; using MassL = tr::Lease<tr::Mass>; using BounceL = tr::Lease<tr::Restitution>;
static World* living; static std::vector<Entity> es; static std::uint32_t nowTick;
static Entity who() { if (one(60)) return kNullEntity; Entity e{}; for (int i = 0; i < 3; ++i) { e = es[std::size_t(upto(int(es.size())))]; if (!living || living->alive(e)) break; } return e; }
static void out(Bytes& b, const tr::BodyProperties& c) { put(b, c.massKg, c.restitution); }
static void out(Bytes& b, const tr::Mass& c) { put(b, c.minimum, c.maximum, c.enabled); }
static void out(Bytes& b, const tr::Restitution& c) { put(b, c.minimum, c.maximum, c.enabled); }
template <class P> static void out(Bytes& b, const tr::TransferAccess<P>& c) { put(b, c.send, c.receive, c.lastSent, c.allowCopy); }
template <class P> static void out(Bytes& b, const tr::Lease<P>& c) { put(b, c.source, c.target, c.sequence, c.started, c.expires, c.original); }
static void out(Bytes& b, const tr::ActionBudget& c) { put(b, c.credits, c.cost, c.maxDurationTicks); }
template <class T> static T some();
template <> tr::BodyProperties some() { return {one(9) ? num(-1, 2) : num(1, 9), one(9) ? num(0, 2) : num(0, 1)}; }
template <> tr::Mass some() { return {one(9) ? num(5, 9) : one(9) ? Real{} : num(0, 2) + Real::fromRatio(1, 500), one(20) ? num(9999, 10001) : num(6, 20), !one(9)}; }
template <> tr::Restitution some() { return {one(9) ? num(0, 1) : Real{}, one(9) ? num(0, 2) : Real::fromInt(1), !one(9)}; }
template <class P> static tr::TransferAccess<P> access() { return {!one(9), !one(9), std::uint64_t(upto(9)), !one(3)}; }
template <> MassA some() { return access<tr::Mass>(); } template <> BounceA some() { return access<tr::Restitution>(); }
template <class P> static tr::Lease<P> lease() { tr::Lease<P> l; if (one(2)) return l; const auto t = nowTick + std::uint32_t(upto(5)); return {who(), who(), std::uint64_t(upto(20)), t, t + std::uint32_t(upto(6)), num(0, 5)}; }
template <> MassL some() { return lease<tr::Mass>(); } template <> BounceL some() { return lease<tr::Restitution>(); }
template <> tr::ActionBudget some() { return {std::uint64_t(upto(60)), std::uint64_t(upto(5)), std::uint32_t(one(2) ? 0 : upto(9))}; }

struct Kind { std::function<void(World&, Entity, Bytes&)> put; std::function<void(World&, Entity)> drop; std::function<void(World&, Bytes&)> tell; const char* name; };
static std::vector<Kind> kinds;
template <class T> static void kind(const char* n) {
    kinds.push_back({[](World& w, Entity e, Bytes& in) { T v = some<T>(); out(in, v); if (auto* p = w.tryGet<T>(e)) *p = v; else w.add<T>(e, v); }, [](World& w, Entity e) { if (w.tryGet<T>(e)) w.remove<T>(e); },
        [](World& w, Bytes& b) { std::uint32_t c = 0; w.eachExistingConst<T>([&](Entity, const T&) { ++c; }); put(b, c); w.eachExistingConst<T>([&](Entity e, const T& v) { put(b, e); out(b, v); }); }, n});
}
struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static std::size_t sizes[32], ticks, cases[5], total;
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
static world::Bounds someBox(int r) { Vec3 a = spot(r); return {a, a + Vec3{num(0, 4) + Real::fromRatio(1, 8), num(0, 4) + Real::fromRatio(1, 8), num(0, 4) + Real::fromRatio(1, 8)}}; }

static tr::BodyConfig someConfig() {
    tr::BodyConfig c; const auto f = [](double lo, double hi) { return lo + (hi - lo) * double(next() >> 11) * 0x1p-53; };
    c.minMassKg = one(3) ? .001 : f(.001, 2); c.massKg = one(12) ? f(0, 3) : c.minMassKg + f(0, 9); c.maxMassKg = one(12) ? f(0, 12000) : c.massKg + f(0, 30); c.minRestitution = one(2) ? 0 : f(0, .4); c.restitution = one(12) ? f(0, 1.1) : c.minRestitution + f(0, .3); c.maxRestitution = one(12) ? f(0, 1.1) : one(2) ? 1 : c.restitution + f(0, .3);
    c.credits = one(9) ? std::uint32_t(next()) : std::uint32_t(upto(50)); c.cost = std::uint32_t(upto(4)); c.maxDurationTicks = std::uint32_t(upto(9)); c.massEnabled = !one(9); c.restitutionEnabled = !one(9); c.send = !one(9); c.receive = !one(9); c.allowCopy = !one(3); return c; }
static std::uint64_t dbits(double v) { return std::bit_cast<std::uint64_t>(v); }
static void out(Bytes& b, const tr::BodyConfig& c) { put(b, dbits(c.massKg), dbits(c.minMassKg), dbits(c.maxMassKg), dbits(c.restitution), dbits(c.minRestitution), dbits(c.maxRestitution), c.credits, c.cost, c.maxDurationTicks, c.massEnabled, c.restitutionEnabled, c.send, c.receive, c.allowCopy); }
static std::uint64_t steps[3]; static std::size_t results[32];
template <class C> static void ioTest(Bytes& l, int code) { C v = some<C>(); Bytes b; { Archive a(&b); io(a, v); put(want, a.ok()); } b = spoiled(b); put(l, std::uint8_t(9), std::uint8_t(code)); Bytes raw; out(raw, v); l += raw; bytes(l, b); C r = some<C>(); Archive a(static_cast<const Bytes&>(b)); io(a, r); sizes[a.ok() ? 0 : 1]++; put(want, a.ok()); if (a.ok()) out(want, r); }
template <class P> static void act(World& w, Bytes& l, int op, int prop) {
    tr::Transfer t; t.source = who(); t.target = who(); const int what = upto(4); t.amount = what == 1 || one(9) ? (one(9) ? num(-1, 1) : num(0, 3)) : Real{}; auto& s = steps[prop]; s += std::uint64_t(upto(3)); t.sequence = one(12) ? std::uint64_t(upto(5)) : s;
    const std::uint32_t ticks = one(2) ? 0 : one(20) ? 0xffffffffu - std::uint32_t(upto(3)) : 1 + std::uint32_t(upto(8));
    put(l, std::uint8_t(op), std::uint8_t(prop), std::uint8_t(what), t.source, t.target, t.amount, t.sequence, nowTick, ticks); tr::Result r{};
    if (op == 4) r = tr::previewAction<P>(w, tr::Operation(what), t, nowTick, ticks);
    if (op == 5) r = what == 0 ? tr::exchange<P>(w, t) : what == 1 ? tr::transfer<P>(w, t) : what == 2 ? tr::copy<P>(w, t) : tr::exchange<P>(w, t.source, t.target);
    if (op == 6) r = what == 0 ? tr::leaseExchange<P>(w, t, nowTick, ticks) : what == 1 ? tr::leaseTransfer<P>(w, t, nowTick, ticks) : what == 2 ? tr::leaseCopy<P>(w, t, nowTick, ticks) : tr::cancel<P>(w, t.source, t.sequence);
    ++sizes[op == 4 ? 2 : r == tr::Result::Allowed ? op : 7]; ++results[int(r)]; put(want, std::uint8_t(r)); }
static void swaps() {
    auto sim = begin(20, [&](Simulation& s) { s.addSystem(SystemAccess::named("lab.tick"), [](Simulation& c) { nowTick = c.tick(); }); tr::registerBodies(s); tr::registerActionBudget(s); });
    auto& w = sim->world(); living = &w; kind<tr::BodyProperties>("body"); kind<tr::Mass>("mass"); kind<tr::Restitution>("bounce"); kind<MassA>("massA"); kind<BounceA>("bounceA"); kind<MassL>("massL"); kind<BounceL>("bounceL"); kind<tr::ActionBudget>("budget");
    people(w, 4 + upto(8)); put(in, std::int32_t(es.size())); const int many = 12 + upto(40); put(in, std::int32_t(many)); steps[0] = steps[1] = 0;
    for (int t = 0; t < many; ++t) {
        int n = 0; Bytes l;
        const auto install = [&](Entity e) { const auto c = someConfig(); put(l, std::uint8_t(7), e); out(l, c); const bool ok = tr::installBody(w, e, c); sizes[8] += ok; put(want, ok); ++n; };
        for (auto e : es) if (!t || (w.alive(e) && !w.tryGetConst<tr::BodyProperties>(e) && one(2))) install(e); if (t && one(5)) for (auto& e : es) if (!w.alive(e)) { put(l, std::uint8_t(12)); ++n; e = w.create(); install(e); }
        for (int k = 4 + upto(12); k > 0; --k) { ++n; const int op = one(40) ? 1 + upto(2) : one(60) ? 3 : 4 + upto(8);
            if (op <= 3) common(w, l, op);
            else if (op <= 6) { if (one(2)) act<tr::Mass>(w, l, op, 0); else act<tr::Restitution>(w, l, op, 1); }
            else if (op == 7) { --n; if (one(3)) { put(l, std::uint8_t(12)); ++n; w.create();  } }
            else if (op == 9) switch (upto(6)) { case 0: ioTest<tr::BodyProperties>(l, 0); break; case 1: ioTest<tr::Mass>(l, 1); break; case 2: ioTest<MassA>(l, 2); break; case 3: ioTest<BounceA>(l, 3); break; case 4: ioTest<MassL>(l, 4); break; default: ioTest<tr::ActionBudget>(l, 5); }
            else { tr::Transfer q{who(), who(), one(2) ? num(0, 3) : Real{}, one(9) ? 0 : (steps[2] = std::max(steps[2], std::max(steps[0], steps[1])) + std::uint64_t(upto(2)))}; const int f = upto(2); const auto a = tr::BodyAction(upto(4)); if (a != tr::BodyAction::Transfer && !one(5)) q.amount = Real{}; steps[f] = std::max(steps[f], q.sequence);
                auto c = tr::bodyCommand(std::uint16_t(one(30) ? 0x7ffe : 77), std::uint8_t(one(30) ? 0 : 1 + upto(4)), tr::BodyField(f), a, q, a == tr::BodyAction::Cancel && !one(9) ? 0 : std::uint32_t(upto(6))); c.tick = sim->tick() + (one(30) ? 1 : 0); if (one(30)) c.flags = 1; if (one(40)) c.units.push_back(who()); if (one(40)) c.args.pop_back(); if (one(40)) c.param += 9; if (one(40) && !c.args.empty()) c.args[std::size_t(upto(int(c.args.size())))] = one(2) ? -1 : std::int64_t(1) << 33;
                const std::uint16_t type = std::uint16_t(one(30) ? c.type : 77);
                put(l, std::uint8_t(8), std::int32_t(c.type), std::int32_t(c.player), std::int32_t(c.flags), c.tick, std::int32_t(c.units.size())); for (auto e : c.units) put(l, e); put(l, c.target, c.param, std::int32_t(c.args.size())); for (auto x : c.args) put(l, x); put(l, std::int32_t(type), sim->tick());
                const auto r = tr::applyBodyCommand(*sim, c, type, [](const World&, const Command& x) { return x.player != 3; }); ++sizes[r == tr::Result::Allowed ? 9 : 10]; put(want, std::uint8_t(r)); } }
        std::string error; put(in, std::int32_t(n)); in += l; const bool good = tr::detail::validateBodies(w, error); sizes[11] += good; put(want, good); mark("tick " + std::to_string(t)); sim->step(); ++ticks; put(in, nowTick); tell(w, t); put(want, tr::detail::validateBodies(w, error));
    }
}
static void out(Bytes& b, const StatusEffectDef& d) { put(b, d.id, std::uint8_t(d.kind), d.duration, d.tickInterval, d.maxStacks, d.speedMilli, d.damagePerTick, std::uint8_t(d.stacking), std::uint8_t(d.anchor)); }
static void view(const StatusViewEvent& e) { put(want, std::uint8_t(e.kind), e.serial, e.def, std::uint8_t(e.status), std::uint8_t(e.anchor), e.expires); }
static void words(const std::string& s) { put(want, std::uint32_t(s.size())); want += s; }
static void statuses() {
    StatusSet defs; for (int i = 1 + upto(8); i > 0; --i) { StatusEffectDef d; d.id = 1 + upto(20); if (one(60)) d.id = -1; d.kind = StatusKind(upto(4)); d.duration = std::uint32_t(one(60) ? 0 : 1 + upto(50)); d.tickInterval = std::uint32_t(one(60) ? 0 : 1 + upto(12)); d.maxStacks = std::uint32_t(one(60) ? 65 : 1 + upto(5)); d.speedMilli = upto(1001); d.damagePerTick = d.kind == StatusKind::Burn || one(90) ? upto(30) : 0; d.stacking = StatusStacking(upto(3)); d.anchor = StatusAnchor(upto(2)); defs[d.id] = d; }
    put(in, std::int32_t(defs.size())); for (auto& [id, d] : defs) { out(in, d); put(want, valid(d)); }
    put(want, valid(defs)); StatusActorState s; std::uint32_t tick = std::uint32_t(upto(5)); const int many = 20 + upto(80); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) { const int op = upto(9); put(in, std::uint8_t(op)); mark("op " + std::to_string(t) + " " + std::to_string(op)); ++ticks;
        if (op <= 3) { const std::uint32_t at = tick + std::uint32_t(upto(3)) - (one(9) ? 1 : 0); const std::int64_t def = 1 + upto(20), from = upto(9) - (one(30) ? 9 : 0); auto id = defs.empty() || one(9) ? def : std::next(defs.begin(), upto(int(defs.size())))->first; put(in, at, id, from); const auto r = applyStatus(defs, s, at, id, from); ++sizes[12 + int(r.result)]; put(want, std::uint8_t(r.result), r.serial, r.view.has_value()); if (r.view) view(*r.view); }
        else if (op <= 6) { tick += std::uint32_t(upto(12)); put(in, tick); const auto r = stepStatuses(defs, s, tick); put(want, r.has_value()); if (r) { ++sizes[17]; put(want, r->speedMilli, r->stunned, r->rooted, std::uint32_t(r->damage.size())); for (auto& d : r->damage) { ++sizes[18]; put(want, d.serial, d.def, d.source, d.amount); } put(want, std::uint32_t(r->events.size())); for (auto& e : r->events) view(e); } }
        else if (op == 7) { if (one(3)) { put(in, true); const auto r = clearStatuses(defs, s); put(want, std::uint32_t(r.size())); for (auto& e : r) view(e); } else { put(in, false); std::vector<std::int64_t> ids; for (int i = upto(4); i > 0; --i) ids.push_back(upto(20)); const std::uint32_t k = std::uint32_t(one(3) ? upto(20) : 0); put(in, k, std::int32_t(ids.size())); for (auto i : ids) put(in, i); put(want, setStatusImmunity(s, k, ids)); } }
        else { const auto r = defs.empty() ? GameStatusRules{} : gameStatusRules(defs.begin()->second, 20); const auto& d = defs.begin()->second; const auto a = Real::fromRatio(d.speedMilli, 1000).toString(), b = Real::fromRatio(d.tickInterval, 20).toString(); put(in, std::uint32_t(a.size())); in += a; put(in, std::uint32_t(b.size())); in += b; words(r.status); }
        put(want, std::uint32_t(s.active.size()), s.nextSerial, s.lastTick, s.initialized); for (auto& x : s.active) put(want, x.serial, x.def, x.source, x.applied, x.expires, x.nextTick);
    }
}
static void box(Bytes& b, const world::Bounds& x) { put(b, x.min, x.max); }
static void out(Bytes& b, const StructurePiece& p) { put(b, p.id); box(b, p.box); put(b, p.health, p.armor, p.anchored, p.fractureX, p.fractureY, p.fractureZ, p.fractureThreshold); }
static void out(Bytes& b, const DebrisBody& d) { put(b, d.id, d.piece); box(b, d.box); put(b, d.velocity, d.spawnTick, d.resting); }
static void marksOf(const StructureState& s, const std::set<std::int64_t>& on) { for (auto& [id, p] : s.pieces) put(want, on.contains(id)); }
static void houses() {
    StructureState s; StructureConfig c; if (one(2)) { c.gravity = num(0, 20); c.groundY = num(-1, 1); c.contactTolerance = num(0, 1) / std::int64_t(4); c.debrisRestSpeed = num(0, 2) + Real::fromRatio(1, 99); c.bounce = one(12) ? num(0, 2) : num(0, 1) / std::int64_t(2); c.debrisLifetime = std::uint32_t(upto(40)); c.maxPieces = one(20) ? 0 : 20 + upto(200); c.maxDebris = 1 + upto(60); c.collapseUnsupported = !one(4); }
    put(in, c.gravity, c.groundY, c.contactTolerance, c.debrisRestSpeed, c.bounce, c.debrisLifetime, std::int64_t(c.maxPieces), std::int64_t(c.maxDebris), c.collapseUnsupported); put(want, valid(c));
    const int nx = 1 + upto(4), ny = 1 + upto(4), nz = 1 + upto(3); put(in, std::int32_t(nx * ny * nz));
    for (int i = 0; i < nx * ny * nz; ++i) { const int x = i % nx, y = i / nx % ny, z = i / (nx * ny); StructurePiece p; p.id = one(6) ? 1 + upto(70) : 0; const Vec3 a{Real::fromInt(x * 2), Real::fromInt(y * 2), Real::fromInt(z * 2)}; const auto w = [] { return one(9) ? num(1, 2) : one(60) ? num(-1, 1) : Real::fromInt(2); }; p.box = {a, a + Vec3{w(), w(), w()}}; p.health = one(60) ? 0 : 1 + upto(120); p.armor = one(3) ? upto(20) : 0; p.anchored = y == 0 && !one(5); p.fractureX = one(60) ? 0 : 1 + upto(3); p.fractureY = 1 + upto(3); p.fractureZ = 1 + upto(3); p.fractureThreshold = one(3) ? 0 : upto(80);
        out(in, p); const bool ok = addPiece(s, p); put(want, ok); }
    std::uint32_t tick = 0; const int many = 4 + upto(30); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) { mark("step " + std::to_string(t)); ++ticks; const int how = upto(3); tick += std::uint32_t(one(12) ? 0 : 1 + upto(3)); const Real dt = one(30) ? num(-1, 2) : Real::fromRatio(1 + upto(9), 60); std::vector<StructureDamage> hits; if (!one(3)) for (int i = 1 + upto(4); i > 0; --i) hits.push_back({one(30) ? 0 : std::int64_t(i * 3 % 7 + 1), {num(-1, 9), num(-1, 9), num(-1, 7)}, one(30) ? Real{} : num(0, 5) + Real::fromRatio(1, 8), one(30) ? -1 : upto(200), {num(-9, 9), num(-9, 9), num(-9, 9)}});
        put(in, std::uint8_t(how), tick, dt, std::int32_t(hits.size())); for (auto& h : hits) put(in, h.id, h.center, h.radius, h.amount, h.impulse);
        const auto passes = [](const StructurePiece& p) { return p.id % 4 != 0; }; const auto meets = [](const StructurePiece& a, const StructurePiece& b, Real tol) { return (a.id + b.id) % 5 != 0 && touching(a.box, b.box, tol); };
        const auto r = how == 0 ? stepStructureWithSupport(c, s, tick, dt, hits, [&](const StructureState& x, Real tol, const StructureReport&) { return supportedPieces(x, tol, passes, meets); }) : stepStructure(c, s, tick, dt, hits);
        put(want, r.has_value()); if (r) { sizes[19] += r->removed.size(); sizes[20] += r->fractureChildren.size(); sizes[21] += r->spawned.size(); put(want, std::uint32_t(r->removed.size())); for (auto& b : r->removed) box(want, b); put(want, std::uint32_t(r->added.size())); for (auto& b : r->added) box(want, b); put(want, r->dirty.has_value()); if (r->dirty) box(want, *r->dirty);
            put(want, std::uint32_t(r->events.size())); for (auto& e : r->events) put(want, std::uint8_t(e.kind), e.piece, e.value); put(want, std::uint32_t(r->spawned.size())); for (auto& d : r->spawned) out(want, d); put(want, std::uint32_t(r->fractureChildren.size())); for (auto& [a, b] : r->fractureChildren) put(want, a, b); }
        put(want, valid(s)); const auto saved = save(s); bytes(want, saved); marksOf(s, supportedPieces(s, c.contactTolerance)); marksOf(s, supportedPieces(s, c.contactTolerance, passes, meets));
        if (one(3)) { put(in, true); const auto b = spoiled(saved); bytes(in, b); StructureState o; const bool ok = load(b, o); sizes[ok ? 22 : 23]++; put(want, ok); if (ok) bytes(want, save(o)); } else put(in, false);
        const world::Bounds x = someBox(6), y = someBox(6); const Vec3 p = spot(9); box(in, x); box(in, y); put(in, p); put(want, touching(x, y, c.contactTolerance), boxDistance(x, p));
    }
}
static void deal(Bytes& b, const Deal& d) { put(b, d.from, d.to, std::int32_t(d.items.size())); for (auto& i : d.items) put(b, i.giver, i.resource, i.amount, i.perTurn); put(b, std::int32_t(d.treaties.size())); for (auto t : d.treaties) put(b, std::uint8_t(t)); }
static void lands() {
    DiplomacyState s; DiplomacyConfig c; if (one(2)) { c.truceTurns = std::uint32_t(upto(6)); c.sharedEnemyBonus = one(4) ? 0 : upto(200); c.warRelation = -upto(400); for (auto& [t, r] : c.rules) { r.minRelation = upto(900) - 500; r.breakPenalty = one(4) ? 0 : upto(400); } if (one(4)) c.rules.erase(Treaty(1 + upto(6))); }
    put(in, std::int32_t(c.rules.size())); for (auto& [t, r] : c.rules) put(in, std::uint8_t(t), r.minRelation, r.breakPenalty); put(in, c.truceTurns, c.sharedEnemyBonus, c.warRelation);
    const int n = 2 + upto(6), many = 6 + upto(30); put(in, std::int32_t(many)); std::uint32_t turn = 0;
    const auto id = [&] { return std::int64_t(1 + upto(n)) * 3; }; const auto treaty = [] { return Treaty(upto(7)); }; const auto some = [&] { Deal d; d.from = id(); d.to = id(); for (int i = upto(3); i > 0; --i) d.items.push_back({one(2) ? d.from : d.to, std::int64_t(upto(4)), std::int64_t(upto(90)), std::int64_t(upto(9))}); for (int i = one(4) ? upto(3) : 1; i > 0; --i) d.treaties.push_back(treaty()); return d; };
    for (int t = 0; t < many; ++t) { mark("turn " + std::to_string(t)); ++ticks; if (!one(12)) turn += 1 + std::uint32_t(upto(4)); put(in, turn);
        std::map<std::int64_t, FactionFacts> facts; for (int i = 1; i <= n; ++i) if (!one(20)) { const std::int64_t k = i * 3; facts[k] = {k, upto(300), upto(300), upto(40), !one(5)}; } put(in, std::int32_t(facts.size())); for (auto& [k, f] : facts) put(in, k, f.military, f.economy, f.territory, f.ai);
        std::map<std::int64_t, std::map<std::int64_t, std::int64_t>> values; Bytes l; std::int32_t m = 0; for (int i = upto(6); i > 0; --i) { const auto a = id(); const std::int64_t r = upto(4), v = upto(9) - 2; if (values[a].contains(r)) continue; values[a][r] = v; put(l, a, r, v); ++m; } put(in, m); in += l;
        std::vector<DiploCommand> orders; if (!t) for (int i = 1; i <= n; ++i) if (!one(9)) { DiploCommand o; o.kind = DiploCommand::AddFaction; o.a = i * 3; orders.push_back(o); }
        const auto known = [&](std::int64_t k) { return s.factions.contains(k); };
        if (t) for (int i = upto(4); i > 0; --i) { DiploCommand o; o.kind = DiploCommand::Kind(one(20) ? 0 : 1 + upto(4)); o.a = id(); o.b = id(); if (!one(30)) { if (!known(o.a) || !known(o.b) || o.a == o.b) if (o.kind != DiploCommand::AddFaction) continue; } o.treaty = treaty(); o.modifier = {upto(3), std::int64_t(upto(600)) - 200, std::uint32_t(one(2) ? 0 : turn + std::uint32_t(upto(9))), std::int64_t(one(3) ? 0 : upto(60))}; o.deal = some(); if (!one(30) && (!known(o.deal.from) || !known(o.deal.to) || o.deal.from == o.deal.to)) { o.deal.from = o.a; o.deal.to = o.b; } o.forceAccept = one(3); orders.push_back(o); }
        put(in, std::int32_t(orders.size())); for (auto& o : orders) { put(in, std::uint8_t(o.kind), o.a, o.b, std::uint8_t(o.treaty), o.modifier.key, o.modifier.value, o.modifier.expires, o.modifier.decayPerTurn, o.forceAccept); deal(in, o.deal); }
        const auto r = stepDiplomacy(c, s, turn, orders, facts, values); put(want, r.has_value()); if (r) { put(want, std::uint32_t(r->size())); for (auto& e : *r) { ++sizes[24]; put(want, std::uint8_t(e.kind), e.a, e.b, std::uint8_t(e.treaty), e.value); } }
        put(want, valid(s)); const auto saved = save(s); bytes(want, saved);
        if (one(3)) { put(in, true); const auto b = spoiled(saved); bytes(in, b); DiplomacyState o; const bool ok = load(b, o); sizes[ok ? 25 : 26]++; put(want, ok); if (ok) bytes(want, save(o)); } else put(in, false);
        { const auto a = id(), b = id(); const Modifier q{upto(3), upto(99), 0, 1}; const auto d = some(); put(in, a, b); put(want, relation(s, c, a, b), atWar(s, a, b)); deal(in, d); const std::uint32_t h = std::uint32_t(upto(20)); put(in, h); const auto v = values.find(d.to); put(want, dealUtility(s, c, d, facts, v == values.end() ? std::map<std::int64_t, std::int64_t>{} : v->second, h));
          put(in, q.key, q.value, q.decayPerTurn); put(want, addModifier(s, a, b, q));
          const auto x = adviseStrategy(s, c, facts, a); put(want, x.faction, std::uint8_t(x.stance), x.target, std::uint32_t(x.proposals.size())); for (auto& p : x.proposals) deal(want, p); }
        { const std::int64_t a = id(); std::int64_t b = id(); std::vector<nemi::lib::AiTreatyOffer> offers; if (!one(9)) while (b == a) b = id(); for (int i = 1 + upto(5); i > 0; --i) offers.push_back({std::uint64_t(one(30) ? 0 : i * 5 % 7 + 1), one(30) ? b : a, b, one(9) ? treaty() : Treaty(1 + upto(5))}); const std::int32_t la = one(2) ? 0 : upto(60) - (one(20) ? 80 : 0), lb = one(2) ? 0 : upto(60); const std::size_t budget = one(20) ? upto(9) : 100;
          put(in, a, b, la, lb, std::int64_t(budget), std::int32_t(offers.size())); for (auto& o : offers) put(in, o.id, o.from, o.to, std::uint8_t(o.treaty)); const auto may = [](const nemi::lib::AiTreatyOffer& o) { return o.id % 4 != 3; };
          const auto r = nemi::lib::quoteAiTreaties(s, c, facts, a, b, la, lb, offers, budget, may); put(want, r.has_value()); if (r) { ++sizes[27]; put(want, std::uint32_t(r->offers.size())); for (auto& o : r->offers) { ++sizes[28]; put(want, o.id, o.utilities[0].value, o.utilities[1].value); } }
          if (!offers.empty()) { auto live = offers[0]; if (one(9)) live.id++; const std::uint64_t v = std::uint64_t(upto(9)), v2 = one(9) ? v + 1 : v; const std::uint32_t at = turn + std::uint32_t(upto(2)); put(in, live.id, v, v2, at); const auto o = nemi::lib::prepareAiTreatyCommand(s, c, facts, offers[0], live, v, v2, at, la, lb, may); put(want, o.has_value()); if (o) { ++sizes[29]; deal(want, o->deal); } } }
        { std::vector<nemi::lib::AiSocialOption> o; for (int i = upto(6); i > 0; --i) o.push_back({std::uint64_t(one(30) ? 0 : i * 5 % 7 + 1), std::uint64_t(upto(8)), upto(1000), one(30) ? -1 : upto(900), upto(9), !one(5)}); const std::uint64_t k = std::uint64_t(upto(16)); const std::int64_t budget = one(20) ? upto(4) : 50; put(in, k, budget, std::int32_t(o.size())); for (auto& x : o) put(in, x.id, x.requiredTopics, x.observedTrust, x.minimumTrust, x.priority, x.eligible); const auto r = nemi::lib::chooseSocialAction(k, o, std::size_t(budget)); put(want, r.valid, r.action); }
        { std::vector<nemi::lib::AiNegotiatingParty> p; const int k = one(20) ? 1 : 2 + upto(4); for (int i = 0; i < k; ++i) p.push_back({std::uint64_t(one(40) ? 1 : 1 + (i * 3) % 7), upto(20)}); std::vector<nemi::lib::AiNegotiationOffer> o; for (int i = upto(7); i > 0; --i) { nemi::lib::AiNegotiationOffer q; q.id = std::uint64_t(i * 5 % 11 + 1); for (auto& x : p) q.utilities.push_back({x.id, upto(40)}); if (one(30)) q.utilities.pop_back(); if (one(2) && q.utilities.size() > 1) std::swap(q.utilities[0], q.utilities[1]); o.push_back(q); } const std::int64_t budget = one(20) ? upto(9) : 500;
          put(in, budget, std::int32_t(p.size())); for (auto& x : p) put(in, x.id, x.minimumUtility); put(in, std::int32_t(o.size())); for (auto& x : o) { put(in, x.id, std::int32_t(x.utilities.size())); for (auto& u : x.utilities) put(in, u.party, u.value); } const auto r = nemi::lib::chooseNegotiation(p, o, std::size_t(budget)); put(want, r.valid, r.offer, r.minimumSurplus, r.totalSurplus); }
    }
}
static void papers() {
    const int many = 200; put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) { mark("paper " + std::to_string(t)); ++ticks; Json j; try { j = tr::writeBodyConfig(someConfig()); } catch (const JsonError&) { j = Json::object(); }
        if (one(3)) { const char* keys[] = {"massKg", "restitution", "credits", "cost", "send", "maxDurationTicks", "other", "minMassKg"}; const char* texts[] = {"1", "0.5", "1e2", "-1", "4294967295", "4294967296", "0.12345678901234567", "0.123456789012345678", "2.50", "007"}; for (int i = 1 + upto(3); i > 0; --i) { const auto* k = keys[upto(8)]; if (one(6)) j.set(k, Json::fromBool(one(2))); else if (one(9)) j.set(k, Json::string("x")); else if (one(4)) j.erase(k); else j.set(k, Json::numberText(texts[upto(9)])); } }
        const auto base = someConfig(); const auto text = j.dump(-1); put(in, std::uint32_t(text.size())); in += text; out(in, base); Json k = Json::parse(text); tr::BodyConfig c = base; const bool ok = tr::patchBodyConfig(k, c); sizes[ok ? 30 : 31]++; put(want, ok); if (ok) { out(want, c); words(tr::writeBodyConfig(c).dump(-1)); } tr::BodyConfig d; const bool ok2 = tr::readBodyConfig(k, d); put(want, ok2); if (ok2) out(want, d); }
}

static bool run(std::uint64_t seed) {
    g = seed * 1000003; living = nullptr; marks.clear(); kinds.clear(); in.clear(); want.clear(); nowTick = 0;
    const int what = int(seed % 5); ++cases[what]; put(in, std::uint8_t(what));
    if (what == 0) swaps(); if (what == 1) statuses(); if (what == 2) houses(); if (what == 3) lands(); if (what == 4) papers();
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
    std::printf("cases %zu %zu %zu %zu %zu ticks %zu bytes %zu wrong %d\nsizes", cases[0], cases[1], cases[2], cases[3], cases[4], ticks, total, wrong); for (auto s : sizes) std::printf(" %zu", s); std::printf("\nresults"); for (auto s : results) std::printf(" %zu", s); std::printf("\n");
    return wrong != 0;
}
