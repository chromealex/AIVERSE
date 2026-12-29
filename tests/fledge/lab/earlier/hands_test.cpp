// Things that are carried, thrown and pushed, ropes, doors, platforms, things
// that break, boats and aircraft on random and spoiled input. The digests are
// those of the C++ before the move.
#include "nemilib/mechanics/PhysicalInteractions.h"
#include "nemilib/mechanics/Watercraft.h"
#include <cstdio>
using namespace nemi;
using namespace nemi::lib::mechanics;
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
    else if constexpr (std::is_same_v<T, world::Bounds>) {
      put(x.min);
      put(x.max);
    } else if constexpr (std::is_same_v<T, RopeEnd>) {
      n(int64_t(x.anchor));
      put(x.point);
      n(x.body);
      put(x.mass);
    } else
      n(int64_t(x));
  }
  template <class... T> void operator()(const T &...x) { (put(x), ...); }
  void events(const std::vector<InteractionEvent> &v) {
    n(int64_t(v.size()));
    for (auto &e : v)
      (*this)(e.kind, e.object, e.actor, e.value, e.collider, e.position);
  }
};
uint64_t sum = 1469598103934665603ull;
Dig D() { return {}; }
void out(const char *, const Dig &d) {
  sum = (sum ^ d.h) * 1099511628211ull;
  sum ^= sum >> 29;
}
void say(const char *, const std::string &t) {
  for (char c : t)
    sum = (sum ^ uint64_t(uint8_t(c))) * 1099511628211ull;
  sum ^= sum >> 29;
}
template <class F> auto timed(F f) { return f(); }
void lap(const char *) {}
Real badReal(Rng &r) {
  static const int64_t v[] = {-1000,      0,   1,   100001000,  1001000,
                              -100001000, 250, 251, 10000001000};
  return Real::fromRatio(v[r.below(9)], 1000);
}
int64_t bad(Rng &r) {
  static const int64_t v[] = {-1, 0, 1001, 3601, 1000001, 65, 5, 100000001};
  return v[r.below(8)];
}
world::SpatialWorld land(Rng &r) {
  world::SpatialWorld w;
  (void)w.add({1, {{-50_fx, -1_fx, -50_fx}, {50_fx, Real{}, 50_fx}}});
  uint32_t id = 1;
  for (int i = int(r.below(14)); i > 0; i--) {
    auto a = r.place(6000),
         b = Vec3{r.real(50, 2000), r.real(50, 2500), r.real(50, 2000)};
    a.y = r.real(-200, 1500);
    (void)w.add({++id, {a, a + b}});
  }
  return w;
}
InteractionConfig laws(Rng &r, bool wild) {
  InteractionConfig c;
  if (r.one(2)) {
    c.gravity = r.real(0, 20000);
    c.skin = r.real(1, 60);
    c.maxMass = r.real(1000, 60000);
    c.reach = r.real(0, 6000);
    c.holdDistance = r.real(0, 2000);
    c.holdHeight = r.real(0, 2000);
    c.followSpeed = r.real(100, 30000);
    c.breakDistance = r.real(0, 1500);
    c.speedPenaltyMilli = r.below(1001);
    c.minSpeedMilli = r.below(1001);
    c.throwMinImpulse = r.real(0, 50000);
    c.throwMaxImpulse = c.throwMinImpulse + r.real(0, 200000);
    c.chargeTicks = uint32_t(1 + r.below(20));
    c.maxFlightTicks = uint32_t(1 + r.below(60));
    c.pushMaxSpeed = r.real(100, 5000);
    c.gridMoveTicks = uint32_t(1 + r.below(6));
    c.ropeIterations = uint32_t(1 + r.below(20));
    c.ropeDampingMilli = r.below(200);
  }
  if (wild) {
    switch (r.below(18)) {
    case 0:
      c.gravity = badReal(r);
      break;
    case 1:
      c.skin = badReal(r);
      break;
    case 2:
      c.maxMass = badReal(r);
      break;
    case 3:
      c.reach = badReal(r);
      break;
    case 4:
      c.holdDistance = badReal(r);
      break;
    case 5:
      c.holdHeight = badReal(r);
      break;
    case 6:
      c.followSpeed = badReal(r);
      break;
    case 7:
      c.breakDistance = badReal(r);
      break;
    case 8:
      c.speedPenaltyMilli = bad(r);
      break;
    case 9:
      c.minSpeedMilli = bad(r);
      break;
    case 10:
      c.throwMinImpulse = badReal(r);
      break;
    case 11:
      c.throwMaxImpulse = badReal(r);
      break;
    case 12:
      c.chargeTicks = uint32_t(bad(r));
      break;
    case 13:
      c.maxFlightTicks = uint32_t(bad(r));
      break;
    case 14:
      c.pushMaxSpeed = badReal(r);
      break;
    case 15:
      c.gridMoveTicks = uint32_t(bad(r));
      break;
    case 16:
      c.ropeIterations = uint32_t(bad(r));
      break;
    case 17:
      c.ropeDampingMilli = bad(r);
    }
  }
  return c;
}
static const auto kDt = [](Rng &r) {
  return r.one(60)  ? badReal(r)
         : r.one(3) ? Real::fromRatio(1, 30)
                    : r.real(5, 120);
};
void carry(Rng &r, int size) {
  auto w = land(r);
  WorldCollision col(w);
  auto c = laws(r, false);
  say("laws", interactionConfigError(laws(r, true)));
  Carryables defs;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    CarryableDef d{id,
                   uint32_t(100 + id),
                   r.real(100, 45000),
                   {r.real(50, 500), r.real(50, 500), r.real(50, 500)},
                   !r.one(6)};
    defs[id] = d;
    auto q = d;
    switch (r.below(6)) {
    case 0:
      q.mass = badReal(r);
      break;
    case 1:
      q.half.y = badReal(r);
      break;
    case 2:
      q.id = bad(r);
    }
    auto e = D();
    e(valid(q), carrySpeedMilli(c, d), throwImpulse(c, r.below(1400) - 200));
    CarrierInput in;
    in.position = r.place(4000);
    in.velocity = r.place(5000);
    in.yaw = r.real(-1000, 1000);
    in.pitch = r.real(-250, 250);
    e(carryHoldPoint(c, in), throwVelocity(c, d, in, r.below(1001)));
    const auto step = kDt(r);
    const auto most = uint32_t(r.below(50));
    auto p = previewThrow(c, q, in.position, in.velocity, 3, col, step, most);
    e(p.landed, p.ticks, p.landing.hit, p.landing.id, p.landing.fraction,
      p.landing.normal, p.landingPosition);
    for (auto x : p.points)
      e(x);
    out("throw", e);
  }
  std::map<int64_t, Vec3> lie;
  for (auto &[i, d] : defs)
    lie[i] = {r.real(-4000, 4000), r.real(200, 1500), r.real(-4000, 4000)};
  CarryState s;
  uint32_t tick = uint32_t(r.below(3));
  std::vector<CarrierInput> men(size_t(1 + r.below(size)));
  int64_t m = 0;
  for (auto &x : men) {
    x.carrier = m += 1 + r.below(3);
    x.collider = uint32_t(50 + m);
    x.position = {r.real(-4000, 4000), r.real(0, 100), r.real(-4000, 4000)};
  }
  auto I = [&] {
    return std::next(defs.begin(), r.below(int64_t(defs.size())))->first;
  };
  for (int k = 0; k < 16; k++) {
    CarryInput in;
    for (auto &x : men) {
      x.position = x.position + Vec3{r.real(-300, 300), {}, r.real(-300, 300)};
      x.velocity = r.place(3000);
      x.yaw = r.real(-1000, 1000);
      x.pitch = r.real(-250, 250);
      x.pickUp = 0;
      if (r.one(2)) {
        auto n = I();
        x.pickUp = n;
        for (auto &[i, p] : lie)
          if ((p - x.position).length() < 2_fx && r.one(2))
            x.pickUp = i;
      }
      x.drop = r.one(12);
      x.charge = r.one(3) ? !x.charge : x.charge;
      if (r.below(9))
        in.carriers.push_back(x);
    }
    if (r.one(3))
      std::reverse(in.carriers.begin(), in.carriers.end());
    for (auto &[i, p] : lie)
      if (r.below(12))
        in.objects.push_back({i, p});
    if (r.one(3))
      std::reverse(in.objects.begin(), in.objects.end());
    auto q = s;
    auto cc = c;
    if (r.one(12)) {
      switch (r.below(9)) {
      case 0:
        cc = laws(r, true);
        break;
      case 1:
        if (!in.carriers.empty())
          in.carriers[0].carrier = bad(r);
        break;
      case 2:
        if (!in.carriers.empty())
          in.carriers[0].pickUp = bad(r);
        break;
      case 3:
        if (!in.objects.empty())
          in.objects[0].id = bad(r);
        break;
      case 4:
        in.objects.push_back({1, {}});
        break;
      case 5:
        if (!s.held.empty())
          s.held.begin()->second.object = bad(r);
        break;
      case 6:
        if (!s.flights.empty())
          s.flights.begin()->second.velocity.x = badReal(r);
        break;
      case 7:
        if (!s.held.empty())
          s.held.begin()->second.chargeStart = 99999;
        break;
      case 8:
        s.held[-1] = {};
      }
    }
    tick += uint32_t(r.below(4) ? 1 : r.below(3));
    auto dt = kDt(r);
    auto rep = timed([&] { return stepCarry(cc, defs, s, tick, dt, in, col); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep) {
      for (auto &x : rep->carriers)
        e(x.carrier, x.object, x.position, x.holdPoint, x.speedMilli,
          x.chargeMilli);
      e.events(rep->events);
      for (auto &x : rep->events)
        if (lie.contains(x.object))
          lie[x.object] = x.position;
    }
    for (auto &[i, h] : s.held)
      e(i, h.object, h.position, h.since, h.chargeStart, h.charging,
        carryChargeMilli(c, h, tick + 3));
    for (auto &[i, f] : s.flights)
      e(i, f.thrower, f.throwerCollider, f.position, f.velocity, f.age);
    out("carry", e);
    if (!rep)
      s = q;
  }
  lap("carry");
}
void push(Rng &r, int size) {
  auto w = land(r);
  WorldCollision col(w);
  auto c = laws(r, false);
  Pushables defs;
  PushState s;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    PushableDef d{id,
                  uint32_t(100 + id),
                  r.real(1000, 90000),
                  {r.real(100, 700), r.real(100, 700), r.real(100, 700)},
                  r.below(1200),
                  r.one(2),
                  !r.one(4),
                  r.real(300, 1500)};
    auto q = d;
    switch (r.below(9)) {
    case 0:
      q.mass = badReal(r);
      break;
    case 1:
      q.half.y = badReal(r);
      break;
    case 2:
      q.id = bad(r);
      break;
    case 3:
      q.frictionMilli = bad(r);
      break;
    case 4:
      q.cell = badReal(r);
    }
    auto e = D();
    e(valid(q), pushResistance(c, d));
    out("heavy", e);
    defs[id] = d;
    addPushable(s, d,
                {r.real(-4000, 4000), r.real(100, 900), r.real(-4000, 4000)});
  }
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 16; k++) {
    std::vector<PushCommand> cs;
    for (int n = int(r.below(size * 2 + 1)); n > 0; n--)
      cs.push_back(
          {1 + r.below(5),
           std::next(defs.begin(), r.below(int64_t(defs.size())))->first,
           r.one(3) ? Vec3{Real::fromInt(r.below(3) - 1), r.real(-500, 500),
                           Real::fromInt(r.below(3) - 1)}
                    : r.place(2000),
           r.one(9) ? Real{} : r.real(0, 900000), r.one(4)});
    auto q = s;
    auto cc = c;
    if (r.one(12))
      switch (r.below(6)) {
      case 0:
        cc = laws(r, true);
        break;
      case 1:
        if (!cs.empty())
          cs[0].actor = 0;
        break;
      case 2:
        if (!cs.empty())
          cs[0].object = bad(r);
        break;
      case 3:
        if (!cs.empty())
          cs[0].force = badReal(r);
        break;
      case 4:
        s.bodies.begin()->second.velocity.z = badReal(r);
        break;
      case 5:
        s.bodies[bad(r)] = {};
      }
    tick += uint32_t(r.below(3));
    auto dt = kDt(r);
    auto rep = timed([&] { return stepPush(cc, defs, s, tick, dt, cs, col); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep)
      e.events(rep->events);
    for (auto &[i, b] : s.bodies)
      e(i, b.position, b.velocity, b.from, b.to, b.actor, b.moveStart, b.moving,
        b.blocked, b.resisted);
    out("push", e);
    if (!rep)
      s = q;
  }
  lap("push");
}
RopeEnd end(Rng &r) {
  RopeEnd e;
  e.anchor = RopeAnchor(r.below(4));
  if (e.anchor == RopeAnchor::Point || r.one(5))
    e.point = r.place(5000);
  if (e.anchor == RopeAnchor::Body || r.one(5))
    e.body = 1 + r.below(4);
  if (e.anchor == RopeAnchor::Load || r.one(5))
    e.mass = r.real(100, 200000);
  return e;
}
void rope(Rng &r, int size) {
  auto c = laws(r, false);
  RopeDefs defs;
  RopeState s;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    RopeDef d{id,
              r.real(500, 9000),
              uint32_t(1 + r.below(r.one(4) ? 64 : 12)),
              r.real(10, 900),
              r.one(2) ? Real{} : r.real(0, 40),
              r.one(3) ? r.real(1000, 900000) : Real{},
              end(r),
              end(r)};
    auto q = d;
    switch (r.below(12)) {
    case 0:
      q.length = badReal(r);
      break;
    case 1:
      q.segments = uint32_t(bad(r));
      break;
    case 2:
      q.particleMass = badReal(r);
      break;
    case 3:
      q.compliance = badReal(r);
      break;
    case 4:
      q.breakForce = badReal(r);
      break;
    case 5:
      q.a.point.x = badReal(r);
      break;
    case 6:
      q.b.mass = badReal(r);
      break;
    case 7:
      q.a.anchor = RopeAnchor(4 + r.below(3));
      break;
    case 8:
      q.id = bad(r);
    }
    auto x = r.place(6000), y = r.place(6000);
    auto e = D();
    auto m = makeRope(q, x, y);
    e(valid(q), m.has_value());
    if (m) {
      for (auto p : m->points)
        e(p);
      for (auto p : m->velocities)
        e(p);
      e(m->a, m->b, m->tension, m->broken);
    }
    out("hang", e);
    defs[id] = d;
    s.ropes[id] = *makeRope(d, x, y);
  }
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 16; k++) {
    RopeInput in;
    for (int b = 1; b < 5; b++)
      if (r.below(5))
        in.bodies.push_back({b, r.place(5000)});
    if (r.one(3))
      std::reverse(in.bodies.begin(), in.bodies.end());
    if (r.one(3))
      for (int n = int(r.below(4)); n > 0; n--) {
        RopeCommand x{
            std::next(defs.begin(), r.below(int64_t(defs.size())))->first,
            uint8_t(r.below(2)), RopeAction(r.below(2)), end(r)};
        if (x.anchor.anchor == RopeAnchor::Free && r.below(9))
          x.action = RopeAction::Detach;
        in.commands.push_back(x);
      }
    auto q = s;
    auto cc = c;
    if (r.one(12)) {
      auto &x = s.ropes.begin()->second;
      switch (r.below(10)) {
      case 0:
        cc = laws(r, true);
        break;
      case 1:
        x.points.pop_back();
        break;
      case 2:
        x.velocities.pop_back();
        break;
      case 3:
        x.points[0].x = badReal(r);
        break;
      case 4:
        x.tension = badReal(r);
        break;
      case 5:
        in.bodies.push_back({bad(r), {}});
        break;
      case 6:
        in.commands.push_back({bad(r)});
        break;
      case 7:
        in.commands.push_back({1, 2, RopeAction::Detach});
        break;
      case 8:
        x.a.anchor = RopeAnchor(9);
        break;
      case 9:
        s.ropes[777] = {};
      }
    }
    tick += uint32_t(r.below(3));
    auto dt = kDt(r);
    auto rep = timed([&] { return stepRopes(cc, defs, s, tick, dt, in); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep) {
      for (auto &x : rep->ropes)
        e(x.rope, x.tension, x.endA, x.endB, x.pullA, x.pullB, x.broken);
      e.events(rep->events);
    }
    for (auto &[i, x] : s.ropes) {
      for (auto p : x.points)
        e(p);
      for (auto p : x.velocities)
        e(p);
      e(x.a, x.b, x.tension, x.broken);
    }
    out("rope", e);
    if (!rep)
      s = q;
  }
  lap("rope");
}
void door(Rng &r, int size) {
  auto w = land(r);
  auto c = laws(r, false);
  DoorDefs defs;
  DoorState s;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    DoorDef d;
    d.id = id;
    d.collider = uint32_t(100 + id);
    d.kind = DoorKind(r.below(2));
    d.panelMin = r.place(5000);
    d.panelMax = d.panelMin + Vec3{r.real(50, 2000), r.real(50, 2000),
                                   r.one(3) ? d.panelMax.x : r.real(50, 2000)};
    if (!(d.panelMax.z > d.panelMin.z))
      d.panelMax.z = d.panelMin.z + 1_fx;
    d.pivot = r.one(2) ? d.panelMin : r.place(5000);
    d.slide = r.place(2000);
    d.openAngle = r.real(-500, 500);
    d.openTicks = uint32_t(1 + r.below(6));
    d.closeTicks = uint32_t(1 + r.below(6));
    d.autoCloseTicks = r.one(2) ? 0 : uint32_t(1 + r.below(6));
    d.locked = r.one(3);
    d.autoReverse = r.one(2);
    d.key = r.one(3) ? 0 : 1 + r.below(3);
    d.oneWay = int8_t(r.one(2) ? 0 : r.below(3) - 1);
    auto q = d;
    switch (r.below(12)) {
    case 0:
      q.id = bad(r);
      break;
    case 1:
      q.panelMin.x = badReal(r);
      break;
    case 2:
      q.panelMax.z = badReal(r);
      break;
    case 3:
      q.slide.y = badReal(r);
      break;
    case 4:
      q.openAngle = badReal(r);
      break;
    case 5:
      q.openTicks = uint32_t(bad(r));
      break;
    case 6:
      q.closeTicks = uint32_t(bad(r));
      break;
    case 7:
      q.autoCloseTicks = uint32_t(bad(r));
      break;
    case 8:
      q.key = -1;
      break;
    case 9:
      q.oneWay = 2;
      break;
    case 10:
      q.kind = DoorKind(3);
    }
    auto e = D();
    e(valid(q), doorSide(d, r.place(6000)));
    for (int k = 0; k < 3; k++)
      e(doorBoundsAt(d, r.below(int64_t(d.openTicks) * d.closeTicks + 4) - 2));
    out("door", e);
    defs[id] = d;
    addDoor(s, d);
  }
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 24; k++) {
    std::vector<DoorCommand> cs;
    if (r.one(2))
      for (int n = int(1 + r.below(size)); n > 0; n--) {
        DoorCommand x;
        x.actor = r.below(4);
        x.door = std::next(defs.begin(), r.below(int64_t(defs.size())))->first;
        x.action = DoorAction(r.below(5));
        for (int j = int(r.below(3)); j > 0; j--)
          x.keys.push_back(1 + r.below(3));
        x.position = r.place(6000);
        x.scripted = r.one(6);
        cs.push_back(x);
      }
    if (r.one(3)) {
      w.remove(2);
      (void)w.add(
          {2, {{-2_fx, -2_fx, -2_fx}, {r.real(-1900, 3000), 2_fx, 2_fx}}});
    }
    WorldCollision col(w);
    auto q = s;
    auto cc = c;
    if (r.one(14)) {
      auto &x = s.doors.begin()->second;
      switch (r.below(8)) {
      case 0:
        cc = laws(r, true);
        break;
      case 1:
        if (!cs.empty())
          cs[0].actor = -1;
        break;
      case 2:
        if (!cs.empty())
          cs[0].door = bad(r);
        break;
      case 3:
        if (!cs.empty())
          cs[0].keys.assign(65, 1);
        break;
      case 4:
        x.openness = bad(r);
        break;
      case 5:
        x.phase = DoorPhase(r.below(6));
        break;
      case 6:
        x.openedAt = 99999;
        break;
      case 7:
        s.doors[777] = {};
      }
    }
    tick += uint32_t(r.below(3));
    auto rep = timed([&] { return stepDoors(cc, defs, s, tick, cs, col); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep) {
      for (auto &x : rep->doors)
        e(x.door, x.phase, x.opennessMilli, x.bounds, x.locked, x.blocked);
      e.events(rep->events);
    }
    for (auto &[i, x] : s.doors)
      e(i, x.phase, x.openness, x.openedAt, x.actor, x.locked, x.blocked);
    out("doors", e);
    if (!rep)
      s = q;
  }
  lap("doors");
}
void platform(Rng &r, int size) {
  auto c = laws(r, false);
  PlatformDefs defs;
  PlatformState s;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    PlatformDef d;
    d.id = id;
    d.waypoints.clear();
    for (int n = 2 + int(r.below(4)); n > 0; n--)
      d.waypoints.push_back(r.place(r.one(2) ? 800 : 5000));
    d.mode = PlatformMode(r.below(3));
    d.speed = r.real(100, 9000);
    d.waits.clear();
    if (r.one(2))
      d.waits.push_back(uint32_t(r.below(4)));
    else
      for (size_t n = 0; n < d.waypoints.size(); n++)
        d.waits.push_back(uint32_t(r.below(4)));
    d.startActive = r.below(4);
    auto q = d;
    switch (r.below(12)) {
    case 0:
      q.id = bad(r);
      break;
    case 1:
      q.half.x = badReal(r);
      break;
    case 2:
      q.waypoints[1] = q.waypoints[0];
      break;
    case 3:
      q.waypoints[0].x = badReal(r);
      break;
    case 4:
      q.waypoints.back() = q.waypoints[0];
      break;
    case 5:
      q.speed = badReal(r);
      break;
    case 6:
      q.waits.push_back(1);
      q.waits.push_back(1);
      break;
    case 7:
      q.waits[0] = uint32_t(bad(r));
      break;
    case 8:
      q.waypoints.resize(r.one(2) ? 1 : 257);
      break;
    case 9:
      q.mode = PlatformMode(3);
    }
    auto e = D();
    e(valid(q));
    out("sound", e);
    if (!valid(d))
      continue;
    defs[id] = d;
    addPlatform(s, d);
  }
  if (defs.empty())
    return;
  uint32_t tick = uint32_t(r.below(3));
  auto P = [&] {
    return std::next(defs.begin(), r.below(int64_t(defs.size())))->first;
  };
  std::map<int64_t, int64_t> on;
  for (int k = 0; k < 20; k++) {
    std::vector<PlatformCommand> cs;
    for (int n = int(r.below(3)); n > 0 && r.one(3); n--)
      cs.push_back({P(), r.below(3) != 0});
    for (int n = 0; n < size * 2; n++)
      if (r.one(5))
        on[1 + n] = r.one(3) ? 0 : P();
    std::vector<RiderContact> rs;
    for (auto &[a, b] : on)
      if (r.below(9))
        rs.push_back({a, b});
    if (r.one(3))
      std::reverse(rs.begin(), rs.end());
    auto q = s;
    auto cc = c;
    if (r.one(12)) {
      auto &x = s.platforms.begin()->second;
      switch (r.below(9)) {
      case 0:
        cc = laws(r, true);
        break;
      case 1:
        cs.push_back({bad(r)});
        break;
      case 2:
        rs.push_back({bad(r), 0});
        break;
      case 3:
        rs.push_back({99, 777});
        break;
      case 4:
        x.target = 99;
        break;
      case 5:
        x.direction = 0;
        break;
      case 6:
        x.riders = {2, 2};
        break;
      case 7:
        x.velocity.x = badReal(r);
        break;
      case 8:
        s.platforms[777] = {};
      }
    }
    tick += uint32_t(r.below(3));
    auto dt = kDt(r);
    auto rep =
        timed([&] { return stepPlatforms(cc, defs, s, tick, dt, cs, rs); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep) {
      for (auto &x : rep->platforms)
        e(x.platform, x.position, x.velocity, x.delta, x.moving);
      for (auto &x : rep->carry)
        e(x.rider, x.platform, x.delta, x.velocity);
      e.events(rep->events);
    }
    for (auto &[i, x] : s.platforms) {
      e(i, x.position, x.velocity, x.delta, x.target, x.waitUntil, x.direction,
        x.active, x.waiting, x.finished);
      for (auto a : x.riders)
        e(a);
    }
    out("platforms", e);
    if (!rep)
      s = q;
  }
  lap("platforms");
}
void breaks(Rng &r, int size) {
  BreakableDefs defs;
  BreakableState s;
  int64_t id = 0;
  auto falls = [&] {
    std::vector<DebrisSpec> v;
    for (int n = int(r.below(4)); n > 0; n--)
      v.push_back({1 + r.below(9), uint32_t(1 + r.below(9))});
    return v;
  };
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 2 : 1;
    BreakableDef d;
    d.id = id;
    d.health = 10 + r.below(900);
    d.defaultScaleMilli = r.below(2000);
    int64_t t = 0;
    for (int n = int(r.below(4)); n > 0; n--)
      d.damage.push_back(
          {t += 1 + r.below(2), r.one(5) ? 0 : r.below(3000), r.below(60)});
    int64_t h = d.health;
    t = 0;
    for (int n = int(r.below(4)); n > 0; n--) {
      h -= 1 + r.below(d.health / 4 + 1);
      if (h > 0)
        d.stages.push_back({t += 1 + r.below(2), h, falls()});
    }
    d.brokenDebris = falls();
    auto q = d;
    switch (r.below(14)) {
    case 0:
      q.id = bad(r);
      break;
    case 1:
      q.health = bad(r);
      break;
    case 2:
      q.defaultScaleMilli = bad(r);
      break;
    case 3:
      q.damage.push_back({1, 1, 1});
      break;
    case 4:
      q.damage.assign(65, {1, 1, 1});
      break;
    case 5:
      if (!q.damage.empty())
        q.damage[0].scaleMilli = bad(r);
      break;
    case 6:
      if (!q.damage.empty())
        q.damage[0].threshold = -1;
      break;
    case 7:
      q.stages.push_back({1, 1, {}});
      break;
    case 8:
      if (!q.stages.empty())
        q.stages[0].health = bad(r);
      break;
    case 9:
      if (!q.stages.empty())
        q.stages[0].debris.push_back({0, 1});
      break;
    case 10:
      q.brokenDebris.push_back({1, 0});
      break;
    case 11:
      q.brokenDebris.assign(17, {1, 1});
      break;
    case 12:
      q.brokenDebris.push_back({1, 1001});
    }
    DamageInput x{1, id, 1 + r.below(5), r.below(5000)};
    auto e = D();
    e(valid(q), breakableScaled(d, x), breakableThreshold(d, x.type));
    out("thing", e);
    defs[id] = d;
    addBreakable(s, d);
  }
  uint32_t tick = uint32_t(r.below(3));
  int64_t blow = 1;
  for (int k = 0; k < 14; k++) {
    std::vector<DamageInput> v;
    for (int n = int(r.below(size * 2)); n > 0; n--) {
      DamageInput x{
          r.one(9) ? 1 + r.below(blow) : blow++,
          std::next(defs.begin(), r.below(int64_t(defs.size())))->first,
          1 + r.below(5), r.below(200), r.below(9)};
      x.position = r.place(9000);
      v.push_back(x);
    }
    auto q = s;
    if (r.one(10)) {
      auto &x = s.objects.begin()->second;
      switch (r.below(8)) {
      case 0:
        v.push_back({bad(r), 1, 1, 1});
        break;
      case 1:
        v.push_back({9999, bad(r), 1, 1});
        break;
      case 2:
        v.push_back({9999, 1, 0, 1});
        break;
      case 3:
        v.push_back({9999, 1, 1, -1});
        break;
      case 4:
        v.push_back({9999, 1, 1, 1, 1, {kPhysCoordLimit + 1_fx, {}, {}}});
        break;
      case 5:
        x.health = bad(r);
        break;
      case 6:
        x.broken = !x.broken;
        break;
      case 7:
        s.objects[777] = {};
      }
    }
    tick += uint32_t(r.below(3));
    auto rep = timed([&] { return stepBreakables(defs, s, tick, v); });
    auto e = D();
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep) {
      e.events(rep->events);
      for (auto &x : rep->debris)
        e(x.object, x.stage, x.kind, x.count, x.position, x.seed);
    }
    for (auto &[i, x] : s.objects)
      e(i, x.health, x.stage, x.lastDamage, x.broken);
    out("breaks", e);
    if (!rep)
      s = q;
  }
  lap("breaks");
}
void boats(Rng &r, int size) {
  std::vector<HullBlock> b;
  for (int i = 0; i < size; i++)
    b.push_back({i, r.place(4000), r.real(1000, 300000),
                 r.one(5) ? Real{} : r.real(10, 900)});
  if (r.one(9) && !b.empty()) {
    if (r.one(2))
      b[0].mass = badReal(r);
    else
      b[0].volume = badReal(r);
  }
  auto h = assembleHull(b);
  auto e = D();
  e(h.has_value());
  if (h) {
    e(h->mass, h->centerOfMass, h->inertia);
    for (auto p : h->points)
      e(p);
    for (auto p : h->pointVolume)
      e(p);
  }
  {
    const auto at = r.place(5000);
    const auto yaw = r.real(-1000, 1000), pitch = r.real(-250, 250),
               roll = r.real(-500, 500);
    e(rotateYPR(at, yaw, pitch, roll));
  }
  out("hull", e);
  AircraftConfig a;
  if (r.one(2)) {
    a.mass = r.real(100000, 3000000);
    a.wingArea = r.real(5000, 40000);
    a.maxThrust = r.real(1000000, 20000000);
  }
  AircraftState f;
  f.position = {Real{}, r.real(0, 90000), Real{}};
  f.velocity = r.place(60000);
  f.yaw = r.real(-1000, 1000);
  uint32_t tick = 1;
  for (int k = 0; k < 20; k++) {
    AircraftInput in{r.real(0, 1000), r.real(-1000, 1000), r.real(-1000, 1000),
                     r.real(-1000, 1000)};
    if (r.one(40))
      in.elevator = 2_fx;
    tick += uint32_t(r.below(5) != 0);
    auto dt = kDt(r);
    auto wind = r.place(9000);
    auto rep = timed([&] { return stepAircraft(a, f, in, tick, dt, wind); });
    auto e = D();
    e(rep.has_value(), f.position, f.velocity, f.yaw, f.pitch, f.roll,
      f.lastTick, f.stalled, f.onGround, f.initialized);
    if (rep)
      e(rep->alpha, rep->lift, rep->drag, rep->airspeed, rep->stalled,
        rep->crashed);
    out("aircraft", e);
  }
  lap("aircraft");
  if (!h)
    return;
  BoatConfig c;
  if (r.one(2)) {
    c.blockHeight = r.real(100, 2000);
    c.maxThrust = r.real(1000000, 90000000);
    c.linearDrag = r.real(0, 900);
    c.quadDrag = r.real(0, 300);
    c.capsizeRoll = r.real(50, 400);
  }
  BoatState s;
  s.position.y = r.real(-1000, 1000);
  s.velocity = r.place(5000);
  s.roll = r.real(-300, 300);
  tick = 1;
  for (int k = 0; k < 20; k++) {
    BoatInput in{r.real(-1000, 1000), r.real(-1000, 1000)};
    if (r.one(40))
      in.rudder = 2_fx;
    tick += uint32_t(r.below(5) != 0);
    auto dt = kDt(r);
    auto rep = timed([&] {
      return stepBoat(c, *h, s, in, tick, dt, [&](Vec3 p) {
        return WaterSample{
            p.x * Real::fromRatio(1, 20),
            {p.z * Real::fromRatio(1, 9), Real{}, Real::fromRatio(1, 3)}};
      });
    });
    auto e = D();
    e(rep.has_value(), s.position, s.velocity, s.yaw, s.pitch, s.roll,
      s.yawRate, s.pitchRate, s.rollRate, s.lastTick, s.capsized, s.sunk,
      s.initialized);
    if (rep)
      e(rep->submergedMilli, rep->buoyancy, rep->capsized, rep->sunk);
    out("boat", e);
  }
  lap("boat");
}

int failed = 0;
template <class F> void check(const char *name, uint64_t expected, F run) {
  sum = 1469598103934665603ull;
  Rng r{77777};
  for (int i = 0; i < 60; i++)
    run(r, 1 + int(r.below(r.one(6) ? 20 : 5)));
  if (sum != expected) {
    std::printf("%s: %016llx instead of %016llx\n", name,
                (unsigned long long)sum, (unsigned long long)expected);
    failed++;
  }
}
} // namespace
int main() {
  check("carry", 0x516d618d6551ff77ull, carry);
  check("push", 0xe2628d5e05ace299ull, push);
  check("rope", 0xb95e7c8f706090caull, rope);
  check("door", 0x9a3bb66f780c267bull, door);
  check("platform", 0xbb6241595371b207ull, platform);
  check("breaks", 0xf8913cf7693e412dull, breaks);
  check("boats", 0xc386d4a547ad3d09ull, boats);
  std::printf("hands: %d failed\n", failed);
  return failed;
}
