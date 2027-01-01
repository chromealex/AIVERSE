// Weapons and the bots that use them (engine/fledge/shots.fdg, feeds.fdg,
// duels.fdg) through the headers that call them. Where the C++ before the move
// never came back, for a target so close that it is there in less than 1/256 s
// without gravity, the digest is that of the C++ with that mended. The digests
// are those of the C++ before the move.
#include "nemilib/bots/MeleeBot.h"
#include "nemilib/bots/RangedBot.h"
#include "nemilib/mechanics/Ballistics.h"
#include "nemilib/mechanics/WeaponMods.h"
#include <cstdio>
#include <string>
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::bots;
namespace {
struct Rng {
  uint64_t x;
  uint32_t next() {
    x = x * 6364136223846793005ull + 1442695040888963407ull;
    return uint32_t(x >> 33);
  }
  int64_t below(int64_t n) {
    return n > 0 ? int64_t((uint64_t(next()) << 31 | next()) % uint64_t(n)) : 0;
  }
  bool one(int n) { return below(n) == 0; }
  Real real(int64_t low, int64_t high) {
    return Real::fromRatio(low + below(high - low + 1), 1000);
  }
  Vec3 place(int64_t w) {
    const Real a = real(-w, w), b = real(-w, w), c = real(-w, w);
    return {a, b, c};
  }
};
struct Dig {
  uint64_t h = 1469598103934665603ull;
  void n(int64_t v) {
    h = (h ^ uint64_t(v)) * 1099511628211ull;
    h ^= h >> 29;
  }
  template <class T> void put(const T &x) {
    if constexpr (std::is_same_v<T, Vec3>) {
      n(q16(x.x));
      n(q16(x.y));
      n(q16(x.z));
    } else if constexpr (std::is_same_v<T, Real>)
      n(q16(x));
    else if constexpr (std::is_same_v<T, Vec2>) {
      n(q16(x.x));
      n(q16(x.y));
    } else
      n(int64_t(x));
  }
  template <class... T> void operator()(const T &...x) { (put(x), ...); }
  template <class A, class B> void m(const std::map<A, B> &v) {
    n(int64_t(v.size()));
    for (auto &[a, b] : v)
      (*this)(a, b);
  }
};
uint64_t sum = 0;
void out(const Dig &d) { sum = (sum ^ d.h) * 1099511628211ull; }
// A fault that the C++ met by an exception of a map.
template <class F> auto run(F f) {
  decltype(f()) r{};
  try {
    r = f();
  } catch (const std::exception &) {
  }
  return r;
}

void put(Dig &e, const LaunchSolution &l) {
  e(l.velocity, l.elevation, l.time);
}
void shots(Rng &r, int size) {
  MaterialTable t;
  const int n = 1 + int(r.below(size * 2));
  for (int64_t i = 1; i <= n; i++) {
    PenetrationMaterial m;
    m.id = i * 2;
    m.resistance = r.real(0, 3000);
    m.damageFalloff = r.real(0, 900);
    m.velocityFalloff = r.real(0, 900);
    m.minThickness = r.real(0, 200);
    m.impenetrable = r.one(12);
    t[m.id] = m;
  }
  if (r.one(4)) {
    auto q = t;
    auto &m = q.begin()->second;
    switch (r.below(6)) {
    case 0:
      m.id = 7;
      break;
    case 1:
      m.resistance = r.real(-5, -1);
      break;
    case 2:
      m.damageFalloff = 1001_fx;
      break;
    case 3:
      m.velocityFalloff = -1_fx;
      break;
    case 4:
      m.minThickness = 1001_fx;
      break;
    case 5:
      q[-4] = m;
      q[-4].id = -4;
    }
    Dig e;
    e(valid(q), valid(m));
    out(e);
  }
  for (int k = 0; k < 20; k++) {
    PenetrationConfig c;
    c.power = r.real(0, 9000);
    c.minDamage = r.real(0, 20000);
    c.minSpeed = r.real(0, 20000);
    c.maxLayers = uint32_t(r.below(8));
    if (r.one(20))
      c.minSpeed = -1_fx;
    std::vector<PenetrationLayer> l;
    Real at{};
    const Real top = r.one(8) ? 1_fx : Real::fromRatio(9, 10);
    for (int i = int(r.below(size + 2)); i > 0; i--) {
      PenetrationLayer x;
      x.collider = uint32_t(r.next());
      x.material = r.one(9) ? 1 + 2 * r.below(9) : 2 * (1 + r.below(n));
      at = fxMin(at + r.real(0, 300), top);
      x.entry = at;
      x.thickness = r.real(0, 1500);
      l.push_back(x);
    }
    if (l.size() && r.one(15)) {
      auto &x = l[size_t(r.below(int64_t(l.size())))];
      switch (r.below(3)) {
      case 0:
        x.entry = r.real(0, 1100);
        break;
      case 1:
        x.thickness = -1_fx;
        break;
      case 2:
        x.entry = -1_fx;
      }
    }
    const Real damage = r.one(30) ? -1_fx : r.real(0, 100000),
               speed = r.real(0, 900000);
    auto o = run([&] { return resolvePenetration(t, c, l, damage, speed); });
    Dig e;
    e(valid(c), o.has_value());
    if (o) {
      e(o->damage, o->speed, o->power, o->stop, o->layers.size());
      for (auto &x : o->layers)
        e(x.collider, x.material, x.thickness, x.damageIn, x.damageOut,
          x.speedOut, x.powerOut, x.passed);
    }
    out(e);
  }
  for (int k = 0; k < 8; k++) {
    ExplosionConfig c;
    c.innerRadius = r.real(0, 5000);
    c.outerRadius = c.innerRadius + r.real(r.one(20) ? -9 : 0, 15000);
    c.damage = r.real(0, 500000);
    c.edgeScale = r.real(0, 1000);
    c.impulse = r.real(0, 90000);
    c.maxTargets = uint32_t(r.below(r.one(3) ? 4 : size * 4 + 2));
    std::vector<ExplosionTarget> v;
    const Vec3 at = r.place(8000);
    for (int i = int(r.below(size * 4 + 1)); i > 0; i--) {
      ExplosionTarget x;
      x.id =
          r.one(200) ? r.below(3) : int64_t(i) * 7 % 64 + 1 + 64 * r.below(9);
      x.position = r.one(9) ? at : r.place(20000);
      x.radius = r.real(0, r.one(3) ? 0 : 2000);
      v.push_back(x);
    }
    if (v.size() && r.one(20))
      v[0].radius = -1_fx;
    std::vector<int64_t> asked;
    const int64_t salt = r.below(100);
    auto o = run([&] {
      return resolveExplosion(c, at, v, [&](const ExplosionTarget &x) {
        if (asked.size() < 9)
          asked.push_back(x.id);
        return Real::fromRatio((x.id * 37 + salt) % 130 - 20, 100);
      });
    });
    Dig e;
    e(valid(c), o.has_value());
    for (auto x : asked)
      e(x);
    if (o)
      for (auto &h : *o)
        e(h.id, h.distance, h.falloff, h.exposure, h.damage, h.impulse,
          h.direction);
    const Real f = r.real(0, 20000);
    if (valid(c) && c.innerRadius < c.outerRadius)
      e(run([&] { return explosionFalloff(c, f); }));
    out(e);
  }
  for (int k = 0; k < 20; k++) {
    const int64_t w = r.one(3) ? 3000 : r.one(4) ? 9000000 : 200000;
    Vec3 d = r.place(w);
    if (r.one(20))
      d = {};
    if (r.one(12))
      d.x = d.z = Real{};
    if (r.one(40))
      d.x = 100001_fx;
    const Real speed = r.one(9)   ? r.real(0, 1000)
                       : r.one(3) ? r.real(900000, 1000100)
                                  : r.real(1000, 90000),
               g = r.one(5)   ? Real{}
                   : r.one(9) ? r.real(0, 1000100)
                              : r.real(0, 20000);
    auto o = run([&] { return solveLaunch(d, speed, g); });
    Dig e;
    e(o.has_value());
    if (o) {
      e(o->count);
      put(e, o->low);
      put(e, o->high);
    }
    const Real u = r.real(1, 90000);
    const auto one = launchFrom(d, g, u);
    put(e, one);
    out(e);
    AimConfig c;
    c.maxIterations = uint32_t(r.below(r.one(4) ? 66 : 12));
    c.tolerance = r.real(0, 100);
    c.preferHigh = r.one(2);
    const Vec3 from = r.place(9000), to = from + d,
               by = r.one(6) ? Vec3{} : r.place(r.one(9) ? 999000 : 15000);
    auto i = run([&] { return solveIntercept(c, from, to, by, speed, g); });
    Dig e2;
    e2(valid(c), i.has_value());
    if (i) {
      e2(i->found, i->converged, i->iterations, i->aimPoint);
      put(e2, i->launch);
    }
    out(e2);
  }
}
FeedConfig rules(Rng &r) {
  FeedConfig c;
  c.kind = FeedKind(r.below(4));
  c.capacity = uint32_t(1 + r.below(12));
  c.ammoPerShot = uint32_t(1 + r.below(3));
  c.intervalTicks = uint32_t(r.below(5));
  c.reloadTicks = uint32_t(r.below(12));
  c.emptyReloadTicks = uint32_t(r.below(16));
  c.reloadStartTicks = uint32_t(r.below(6));
  c.shellTicks = uint32_t(r.below(5));
  c.spinupTicks = uint32_t(r.below(3));
  c.heatPerShot = uint32_t(r.one(2) ? 0 : 1 + r.below(300));
  c.heatCapacity = uint32_t(r.below(1200));
  c.coolPerTick = uint32_t(r.below(60));
  c.overheatTicks = uint32_t(r.below(15));
  c.recoverHeat = uint32_t(r.below(500));
  c.autoReload = !r.one(3);
  c.interruptible = !r.one(3);
  if (r.one(30))
    c.capacity = uint32_t(r.next());
  return c;
}
void put(Dig &e, const FeedState &s) {
  e(s.loaded, s.heat, s.lastTick, s.lastShot, s.phaseStart, s.nextInsert,
    s.spin, s.phase, s.initialized, s.fired);
}
void feeds(Rng &r, int size) {
  const auto c = rules(r);
  FeedState s = makeFeed(c);
  if (r.one(12)) {
    s.phase = FeedPhase(r.below(4));
    s.initialized = r.one(2);
    s.heat = uint32_t(r.below(900));
    s.spin = uint32_t(r.below(4));
    s.fired = r.one(2);
    s.lastShot = uint32_t(r.below(2));
  }
  {
    Dig e;
    e(valid(c), valid(s), compatible(c, s));
    put(e, s);
    out(e);
  }
  uint32_t tick = uint32_t(r.one(9) ? 0xFFFFFFC0u : r.below(5)),
           store = uint32_t(r.below(80));
  const auto generous = r.one(9);
  for (int k = 0; k < 60; k++) {
    tick += uint32_t(r.one(30) ? 0 : r.one(6) ? r.below(9) : 1);
    FeedInput in{!r.one(3), r.one(9), r.one(15)};
    uint32_t asked = 0;
    auto o = run([&] {
      return stepFeed(c, s, tick, in, [&](uint32_t n) {
        asked += n;
        const auto g = generous ? n + 5 : std::min(n, store);
        store -= std::min(g, store);
        return g;
      });
    });
    Dig e;
    e(o.has_value(), asked, store);
    if (o)
      e(o->fired, o->dry, o->reloadStarted, o->reloadCompleted,
        o->reloadInterrupted, o->overheated, o->recovered, o->consumed,
        o->loadedAdded);
    put(e, s);
    out(e);
  }
  ChargeConfig h;
  h.minTicks = uint32_t(r.below(8));
  h.maxTicks = h.minTicks + uint32_t(r.below(12));
  h.autoReleaseTicks = uint32_t(r.one(2) ? 0 : r.below(25));
  h.fireBelowMin = r.one(3);
  h.baseScale = r.real(0, 3000);
  h.tiers.clear();
  uint32_t at = 0;
  for (int i = int(r.below(size + 1)); i > 0; i--) {
    at += uint32_t(r.one(20) ? 0 : 1 + r.below(4));
    if (at <= h.maxTicks || r.one(20))
      h.tiers.push_back({at, r.real(r.one(40) ? -10 : 0, 5000)});
  }
  ChargeState u;
  if (r.one(12)) {
    u.latched = r.one(2);
    u.charging = r.one(2);
    u.started = uint32_t(r.below(3));
  }
  {
    Dig e;
    e(valid(h), valid(u));
    out(e);
  }
  bool held = false;
  for (int k = 0; k < 60; k++) {
    tick += uint32_t(r.one(30) ? 0 : 1 + r.below(2));
    if (r.one(6))
      held = !held;
    ChargeInput in{held, r.one(20)};
    auto o = run([&] { return stepCharge(h, u, tick, in); });
    Dig e;
    e(o.has_value(), u.started, u.lastTick, u.charging, u.latched,
      u.initialized);
    if (o) {
      e(o->started, o->cancelled, o->release.has_value());
      if (o->release)
        e(o->release->heldTicks, o->release->tier, o->release->fraction,
          o->release->scale, o->release->automatic, o->release->belowMin);
    }
    out(e);
  }
  if (valid(h)) {
    Dig e;
    const auto x = chargeRelease(h, uint32_t(r.below(30)), true);
    e(x.heldTicks, x.tier, x.fraction, x.scale, x.automatic, x.belowMin);
    out(e);
  }
}
void mounts(Rng &r, int size) {
  WeaponFrame f;
  const int n = 1 + int(r.below(size + 3));
  for (int64_t i = 1; i <= n; i++) {
    StatLimit l;
    l.minimum = r.real(-90000, 0);
    l.base = r.real(0, 90000);
    l.maximum = l.base + r.real(0, 90000);
    f.stats[i * 3] = l;
  }
  int64_t at = 0;
  for (int i = int(1 + r.below(6)); i > 0; i--)
    f.slots.push_back(at += 1 + r.below(3));
  AttachmentSet d;
  for (int64_t i = 1; i <= 2 + r.below(size * 2); i++) {
    AttachmentDef a;
    a.id = i;
    a.slot = f.slots[size_t(r.below(int64_t(f.slots.size())))];
    for (int k = int(r.below(size + 1)); k > 0; k--) {
      StatModifier m;
      m.stat = 3 * (1 + r.below(n));
      m.op = StatOp(r.below(2));
      m.value = m.op == StatOp::Mul ? r.real(0, 2000) : r.real(-20000, 20000);
      a.modifiers.push_back(m);
    }
    d[i] = a;
  }
  if (r.one(4))
    switch (r.below(12)) {
    case 0:
      f.slots.push_back(1);
      break;
    case 1:
      f.slots[0] = 0;
      break;
    case 2:
      f.stats[3].minimum = 100_fx * 1000;
      break;
    case 3:
      f.stats[0] = {};
      break;
    case 4:
      d[1].id = 2;
      break;
    case 5:
      d[1].slot = 99;
      break;
    case 6:
      d[2].modifiers.push_back({4, StatOp::Add, 1_fx});
      break;
    case 7:
      d[2].modifiers.push_back({3, StatOp(2), 1_fx});
      break;
    case 8:
      d[2].modifiers.push_back({3, StatOp::Mul, -1_fx});
      break;
    case 9:
      d[0] = {0, f.slots[0], {}};
      break;
    case 10:
      f.stats.clear();
      break;
    case 11:
      d[2].modifiers.push_back({3, StatOp::Mul, 1001_fx});
    }
  LoadoutState s;
  if (r.one(12))
    s.slots[f.slots[0]] = 99;
  if (r.one(20))
    s.slots[-1] = 1;
  {
    Dig e;
    e(valid(f), valid(f, d), valid(s), valid(f, d, s));
    out(e);
  }
  for (int k = 0; k < 12; k++) {
    Dig e;
    if (!r.one(4)) {
      const auto w = 1 + r.below(size * 2 + 2);
      auto o = run([&] { return equipAttachment(f, d, s, w); });
      e(o.has_value(), o.value_or(0));
    } else {
      const auto w = f.slots[size_t(r.below(int64_t(f.slots.size())))];
      auto o = run([&] { return removeAttachment(f, d, s, w); });
      e(o.has_value(), o.value_or(0));
    }
    auto o = run([&] { return resolveStats(f, d, s); });
    e.m(s.slots);
    e(o.has_value());
    if (o)
      e.m(*o);
    out(e);
  }
}
PerceivedTarget enemy(Rng &r, int64_t id, const AttackSet &a, uint32_t tick,
                      Vec3 near) {
  PerceivedTarget t;
  t.id = id;
  t.team = r.below(3);
  t.position = near + r.place(r.one(3) ? 3000 : 30000);
  if (!r.one(4))
    t.position.y = near.y;
  t.velocity = r.one(3) ? Vec3{} : r.place(6000);
  t.yaw = r.real(-1000, 1000);
  t.visible = !r.one(5);
  t.guarding = r.one(4);
  t.vulnerable = r.one(6);
  t.healthMilli = r.below(1001);
  if (r.one(2)) {
    auto it = a.begin();
    std::advance(it, r.below(int64_t(a.size())));
    t.threat = {it->first,         tick - std::min(tick, uint32_t(r.below(9))),
                it->second.windup, it->second.active,
                r.real(500, 9000), r.one(3)};
  }
  return t;
}
void put(Dig &e, const MeleeBotState &s) {
  e(s.target, s.threatAttack, s.noticedAt, s.threatStarted, s.lastDecision,
    s.lastTick, s.move, s.defense, s.threatRead, s.decided, s.initialized);
}
void put(Dig &e, const RangedBotState &s) {
  e(s.target, s.cover, s.noticedAt, s.lastDecision, s.lastTick, s.errorYaw,
    s.errorPitch, s.decision, s.cooling, s.decided, s.initialized);
}
BotDifficulty skill(Rng &r) {
  BotDifficulty d;
  d.reactionTicks = uint32_t(r.below(6));
  d.decisionTicks = uint32_t(1 + r.below(5));
  d.aimError = r.one(4) ? Real{} : r.real(0, 120);
  d.misreadMilli = r.one(3) ? 0 : r.below(1001);
  if (r.one(60))
    d.decisionTicks = 0;
  return d;
}
void spoil(Rng &r, std::vector<PerceivedTarget> &v) {
  if (v.empty())
    return;
  auto &t = v[size_t(r.below(int64_t(v.size())))];
  switch (r.below(9)) {
  case 0:
    t.id = 0;
    break;
  case 1:
    t.id = v[0].id;
    break;
  case 2:
    t.team = -1;
    break;
  case 3:
    t.position.x = 100001_fx;
    break;
  case 4:
    t.velocity.y = 1001_fx;
    break;
  case 5:
    t.yaw = 2_fx;
    break;
  case 6:
    t.healthMilli = 1001;
    break;
  case 7:
    t.threat.windup = 5000;
    break;
  case 8:
    t.threat = {0, 1, 0, 0, {}, false};
  }
}
void blades(Rng &r, int size) {
  AttackSet a;
  const int n = 1 + int(r.below(5));
  for (int64_t i = 1; i <= n; i++) {
    AttackDef d;
    d.id = i;
    d.windup = uint32_t(1 + r.below(6));
    d.active = uint32_t(1 + r.below(5));
    d.recovery = uint32_t(1 + r.below(9));
    d.cancelFrom = d.windup + uint32_t(r.below(d.active + d.recovery));
    d.bufferTicks = uint32_t(r.below(6));
    for (int64_t k = 1; k <= n; k++)
      if (r.one(2))
        d.combos.push_back(k);
    a[i] = d;
  }
  if (r.one(20))
    a[1].id = 2;
  MeleeBotConfig c;
  c.minRange = r.real(0, 2000);
  c.maxRange = c.minRange + r.real(r.one(40) ? -9 : 0, 3000);
  c.attackRange = r.real(500, 5000);
  c.opener = 1 + r.below(r.one(9) ? n + 1 : n);
  c.strafeTicks = uint32_t(r.below(9));
  c.dodgeMilli = r.one(5) ? 0 : r.below(1001);
  c.openMilli = r.one(5) ? 1000 : r.below(1001);
  c.useDodge = !r.one(4);
  c.useGuard = !r.one(4);
  c.useLockOn = !r.one(4);
  c.useCombos = !r.one(4);
  c.respectGuard = r.one(2);
  c.difficulty = skill(r);
  DodgeConfig dc;
  dc.invulnFrom = uint32_t(r.below(4));
  dc.invulnTo = dc.invulnFrom + uint32_t(r.below(6));
  dc.duration = dc.invulnTo + uint32_t(r.below(5));
  GuardConfig g;
  g.parryTicks = uint32_t(r.below(9));
  MeleeBotState s;
  uint32_t tick = uint32_t(5 + r.below(9));
  if (r.one(20)) {
    s.move = MeleeMove(r.below(5));
    s.target = r.below(3) - 1;
    s.initialized = r.one(2);
    s.threatAttack = r.below(2);
  }
  Random rng{uint64_t(r.next()), uint64_t(r.next())};
  MeleeBotSelf me;
  me.id = 1 + r.below(4);
  me.team = r.below(3);
  me.pose.position = r.place(9000);
  me.pose.yaw = r.real(-1000, 1000);
  {
    Dig e;
    e(valid(c), valid(s));
    out(e);
  }
  std::vector<PerceivedTarget> v;
  for (int k = 0; k < 50; k++) {
    tick += uint32_t(r.one(30) ? 0 : 1);
    if (k % 6 == 0) {
      v.clear();
      int64_t id = 0;
      for (int i = int(r.below(size + 1)); i > 0; i--)
        v.push_back(enemy(r, id += 1 + r.below(3), a, tick, me.pose.position));
      if (r.one(2))
        std::reverse(v.begin(), v.end());
      if (r.one(12))
        spoil(r, v);
      if (v.size() && r.one(20))
        v[0].threat.started = tick + 3;
    }
    if (r.one(4)) {
      me.melee.attack = r.below(r.one(30) ? n + 2 : n + 1);
      me.melee.started = tick - uint32_t(r.below(5));
      me.melee.queued = r.one(3) ? 1 : 0;
      me.melee.hitTargets.clear();
      for (int64_t i = 1; i < 9; i++)
        if (r.one(2))
          me.melee.hitTargets.push_back(i);
    }
    if (r.one(6))
      me.melee.attack = 0;
    if (r.one(5)) {
      me.combat.dodge.dodged = r.one(2);
      me.combat.dodge.started = tick - uint32_t(r.below(5));
      me.combat.dodge.readyAt = me.combat.dodge.started + uint32_t(r.below(9));
    }
    if (r.one(5))
      me.combat.poise.stunUntil = tick + uint32_t(r.below(3));
    if (r.one(5))
      me.combat.lock.target = r.below(8);
    if (r.one(3))
      me.pose.position = me.pose.position + Vec3{r.real(-300, 300), {}, Real{}};
    auto o =
        run([&] { return stepMeleeBot(c, a, dc, g, s, tick, me, v, rng); });
    Dig e;
    e(o.has_value(), int64_t(rng.state()));
    put(e, s);
    if (o)
      e(o->move, o->face, o->attack, o->dodge, o->dodgeDirection, o->guard,
        o->lock.toggle);
    out(e);
    const auto want = r.below(9);
    const auto *p = run(
        [&] { return pickTarget(me.pose.position, me.id, me.team, v, want); });
    Dig e2;
    e2(p ? p - v.data() : -1, validTargets(v));
    if (v.size())
      e2(valid(v[0]), valid(v[0].threat));
    out(e2);
  }
}
void guns(Rng &r, int size) {
  AttackSet a;
  a[1] = {1};
  RangedBotConfig c;
  c.minRange = r.real(0, 6000);
  c.preferredRange = c.minRange + r.real(0, 9000);
  c.maxRange = c.preferredRange + r.real(r.one(40) ? -9 : 0, 30000);
  c.projectileSpeed = r.one(3)    ? Real{}
                      : r.one(30) ? r.real(1, 70)
                                  : r.real(9000, 200000);
  c.gravity = r.one(3) ? Real{} : r.real(0, 12000);
  c.aim.maxIterations = uint32_t(r.below(r.one(9) ? 66 : 9));
  if (!r.one(9))
    c.aim.maxIterations++;
  c.aim.preferHigh = r.one(5);
  c.turnPerTick = r.real(5, r.one(3) ? 500 : 80);
  c.fireTolerance = r.real(0, 120);
  c.recoilTolerance = r.real(0, 240);
  c.recoilCompensationMilli = r.below(1001);
  c.reloadIdleMilli = r.below(1001);
  c.heatResumeMilli = r.below(700);
  c.heatStopMilli = c.heatResumeMilli + r.below(300);
  c.retreatHealthMilli = r.below(1001);
  c.coverDistanceWeight = r.below(400);
  c.strafeTicks = uint32_t(r.below(9));
  c.difficulty = skill(r);
  auto feed = rules(r);
  RangedBotState s;
  if (r.one(20)) {
    s.decision = RangedDecision(r.below(6));
    s.initialized = r.one(2);
    s.cover = r.below(3) - 1;
    s.errorYaw = r.real(-200, 200);
  }
  uint32_t tick = uint32_t(5 + r.below(9));
  Random rng{uint64_t(r.next()), uint64_t(r.next())};
  RangedBotSelf me;
  me.id = 1 + r.below(4);
  me.team = r.below(3);
  me.position = r.place(9000);
  me.eye = me.position + Vec3{{}, Real::fromRatio(8, 5), {}};
  me.feed = makeFeed(feed);
  {
    Dig e;
    e(valid(c), valid(s), valid(me));
    out(e);
  }
  std::vector<PerceivedTarget> v;
  std::vector<CoverCandidate> w;
  for (int k = 0; k < 50; k++) {
    tick += uint32_t(r.one(30) ? 0 : 1);
    if (k % 6 == 0) {
      v.clear();
      w.clear();
      int64_t id = 0;
      for (int i = int(r.below(size + 1)); i > 0; i--)
        v.push_back(enemy(r, id += 1 + r.below(3), a, tick, me.position));
      if (r.one(2))
        std::reverse(v.begin(), v.end());
      if (r.one(12))
        spoil(r, v);
      id = 0;
      for (int i = int(r.below(size + 2)); i > 0; i--) {
        CoverCandidate x;
        x.id = id += 1 + r.below(3);
        x.position = me.position + r.place(9000);
        x.protectionMilli = r.one(5) ? 0 : r.below(1001);
        x.reachable = !r.one(5);
        w.push_back(x);
      }
      if (w.size() && r.one(20))
        switch (r.below(4)) {
        case 0:
          w[0].id = 0;
          break;
        case 1:
          w[0].id = w.back().id;
          break;
        case 2:
          w[0].protectionMilli = 1001;
          break;
        case 3:
          w[0].position.z = 100001_fx;
        }
    }
    if (r.one(3)) {
      me.feed.loaded = usesMagazine(feed.kind)
                           ? uint32_t(r.below(std::min(feed.capacity, 20u) + 1))
                           : 0;
      me.feed.heat =
          feed.heatPerShot ? uint32_t(r.below(feed.heatCapacity + 1)) : 0;
      me.feed.phase = r.one(5) ? FeedPhase(r.below(3)) : FeedPhase::Ready;
      me.feed.initialized = true;
      me.feed.lastTick = tick;
      me.reserve = uint32_t(r.below(9));
      me.healthMilli = r.below(1001);
      me.recoil.yaw = r.one(2) ? Real{} : r.real(-60, 60);
      me.recoil.pitch = r.one(2) ? Real{} : r.real(0, 60);
    }
    if (r.one(60))
      me.healthMilli = 1001;
    auto o =
        run([&] { return stepRangedBot(c, feed, s, tick, me, v, w, rng); });
    Dig e;
    e(o.has_value(), int64_t(rng.state()));
    put(e, s);
    if (o) {
      e(o->move, o->yaw, o->pitch, o->feed.fire, o->feed.reload, o->feed.cancel,
        o->cover, o->decision);
      me.yaw = o->yaw;
      me.pitch = o->pitch;
    }
    out(e);
    const auto x = run([&] { return chooseCover(c, me.position, w); });
    Dig e2;
    e2(x, validCover(w), valid(me));
    out(e2);
  }
}

int failed = 0;
template <class F>
void check(const char *name, uint64_t expected, int runs, F f) {
  sum = 1469598103934665603ull;
  Rng r{77777};
  for (int i = 0; i < runs; i++)
    f(r, 1 + int(r.below(r.one(6) ? 20 : 5)));
  if (sum != expected) {
    std::printf("%s: %016llx instead of %016llx\n", name,
                (unsigned long long)sum, (unsigned long long)expected);
    failed++;
  }
}
} // namespace
int main() {
  check("shots", 0x1b0d894c760c94f8ull, 200, shots);
  check("feeds", 0x349ee801f1159dfeull, 200, feeds);
  check("mounts", 0x10f1cf2474bfc3acull, 300, mounts);
  check("blades", 0x02ef8088a79fc2dcull, 150, blades);
  check("guns", 0xf19a9e73e1f95dacull, 150, guns);
  std::printf("weapons: %d failed\n", failed);
  return failed;
}
