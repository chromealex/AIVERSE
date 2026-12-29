// Ball games: rules, formations and the player of the machine on random and
// spoiled input. The digests are those of the C++ before the move.
#include "engine/core/FixedMath.h"
#include "nemilib/bots/SportsBot.h"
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
Vec2 spot(Rng &r, int64_t w, int64_t h) {
  const Real a = r.real(-w, w), b = r.real(-h, h);
  return {a, b};
}
void game(Rng &r, int size) {
  SportsField f;
  f.halfLength = r.real(8000, 30000);
  f.halfWidth = r.real(5000, 20000);
  f.goalHalfWidth = r.real(500, 5000);
  f.penaltyDepth = r.real(0, 8000);
  f.penaltyHalfWidth = r.real(0, 5000);
  f.penaltySpot = r.real(0, 8000);
  f.goalKickDepth = r.real(0, 8000);
  f.boundary = SportsBoundary(r.below(3));
  for (int i = int(r.below(5)); i > 0; i--)
    f.faceoffSpots.push_back(spot(r, 8000, 5000));
  {
    auto q = f;
    switch (r.below(10)) {
    case 0:
      q.halfLength = {};
      break;
    case 1:
      q.goalHalfWidth = q.halfWidth + 1_fx;
      break;
    case 2:
      q.penaltyDepth = -1_fx;
      break;
    case 3:
      q.penaltySpot = q.halfLength + 1_fx;
      break;
    case 4:
      q.faceoffSpots.push_back({q.halfLength, q.halfWidth + 1_fx});
      break;
    case 5:
      q.boundary = SportsBoundary(3);
      break;
    case 6:
      q.halfWidth = Real::fromInt(10001);
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  SportsRulesConfig c;
  c.periods = uint32_t(1 + r.below(4));
  c.periodTicks = uint32_t(20 + r.below(200));
  c.overtimeTicks = r.one(2) ? 0 : uint32_t(1 + r.below(90));
  c.restartDelayTicks = uint32_t(r.below(12));
  c.maxStoppageTicks = uint32_t(r.below(60));
  c.clock = SportsClockMode(r.below(3));
  c.swapEnds = r.one(2);
  c.goldenGoal = r.one(2);
  if (r.one(2)) {
    c.pickupRadius = r.real(200, 3000);
    c.controlSpeed = r.real(0, 20000);
    c.dribbleOffset = r.real(0, 1500);
    c.friction = r.real(0, 9000);
    c.restitution = r.real(0, 1000);
    c.tackleRange = r.real(0, 6000);
    c.tackleBaseMilli = r.below(1001);
    c.interceptMilli = r.below(1001);
    c.behindFoulMilli = r.below(1001);
    c.failFoulMilli = r.below(1001);
    c.faceoffBiasMilli = r.below(1001);
    c.tackleCooldownTicks = uint32_t(r.below(50));
    c.possessionLockTicks = uint32_t(r.below(20));
    c.kickLockTicks = uint32_t(r.below(20));
    c.passError = r.real(0, 250);
    c.shotError = r.real(0, 250);
  }
  {
    auto q = c;
    switch (r.below(12)) {
    case 0:
      q.periods = 0;
      break;
    case 1:
      q.periods = 17;
      break;
    case 2:
      q.periodTicks = 0;
      break;
    case 3:
      q.pickupRadius = {};
      break;
    case 4:
      q.restitution = 2_fx;
      break;
    case 5:
      q.passSpeedMax = q.passSpeedMin - 1_fx;
      break;
    case 6:
      q.shotSpeedMax = Real::fromInt(201);
      break;
    case 7:
      q.shotError = 1_fx;
      break;
    case 8:
      q.interceptMilli = 1001;
      break;
    case 9:
      q.clock = SportsClockMode(3);
      break;
    case 10:
      q.kickLockTicks = 100001;
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  const auto one = 1 + r.below(3), two = 2 + r.below(3);
  auto made = makeSportsMatch(one, two);
  Dig e0;
  e0(made.has_value());
  out(e0);
  if (!made)
    return;
  auto s = *made;
  if (r.one(3)) {
    s.ball.position = spot(r, 8000, 5000);
  }
  std::vector<SportsPlayer> p;
  int64_t id = 0;
  for (int i = 0; i < size * 2; i++) {
    SportsPlayer x;
    x.id = id += r.one(5) ? 2 : 1;
    x.team = s.teams[size_t(i % 2)];
    x.position = spot(r, 14000, 8000);
    x.tackleMilli = r.below(1001);
    x.controlMilli = r.below(1001);
    x.accuracyMilli = r.below(1001);
    x.active = !r.one(9);
    p.push_back(x);
  }
  if (r.one(3))
    for (size_t i = p.size(); i > 1; i--)
      std::swap(p[i - 1], p[size_t(r.below(int64_t(i)))]);
  SportsFormation g[2];
  SportsBotConfig b[2];
  SportsBotState bs[2];
  std::vector<SportsSlotPlayer> mates[2];
  for (int t = 0; t < 2; t++) {
    g[t].id = 1 + t;
    int64_t k = 0;
    for (int i = 0; i < size + int(r.below(3)); i++) {
      SportsSlot x;
      x.id = k += r.one(4) ? 2 : 1;
      x.role = SportsRole(r.one(4) ? 0 : r.below(4));
      x.base = spot(r, 1000, 1000);
      x.attack = spot(r, 700, 300);
      x.defend = spot(r, 700, 300);
      x.ballPull = r.real(0, 1000);
      g[t].slots.push_back(x);
    }
    for (auto &x : p)
      if (x.team == s.teams[size_t(t)])
        mates[t].push_back({x.id, SportsRole(r.below(4)), x.position});
    if (r.one(2)) {
      auto &c = b[t];
      c.shootRange = r.real(0, 30000);
      c.laneWidth = r.real(0, 3000);
      c.pressureRadius = r.real(0, 6000);
      c.passMinGain = r.real(-3000, 5000);
      c.markDistance = r.real(0, 3000);
      c.keeperRange = r.real(0, 9000);
      c.runSpeed = r.real(1000, 9000);
      c.aimFraction = r.real(0, 1000);
      c.tackleMilli = r.below(1001);
      c.decisionTicks = uint32_t(1 + r.below(9));
      c.reactionTicks = uint32_t(r.below(9));
    }
    auto q = b[t];
    auto h = g[t];
    switch (r.below(12)) {
    case 0:
      q.runSpeed = {};
      break;
    case 1:
      q.decisionTicks = 0;
      break;
    case 2:
      q.passMinGain = Real::fromInt(-1001);
      break;
    case 3:
      q.aimFraction = 2_fx;
      break;
    case 4:
      h.id = 0;
      break;
    case 5:
      h.slots.clear();
      break;
    case 6:
      h.slots[0].id = 9;
      break;
    case 7:
      h.slots[0].role = SportsRole(4);
      break;
    case 8:
      h.slots[0].defend.y = 2_fx;
      break;
    case 9:
      h.slots[0].ballPull = -1_fx;
    }
    Dig e;
    e(valid(q), valid(h));
    out(e);
    Dig e2;
    std::map<int64_t, int64_t> prev;
    for (auto &x : g[t].slots)
      if (r.one(3))
        prev[x.id] = 1 + r.below(size * 2 + 2);
    {
      const int way = r.one(2) ? 1 : -1;
      const auto some = size_t(1 + r.below(int64_t(mates[t].size())));
      const auto phase = SportsTeamPhase(r.below(3));
      const auto at = spot(r, 9000, 9000);
      e2.m(sportsAssignSlots(f, g[t], way, std::span(mates[t]).first(some),
                             prev));
      e2(sportsSlotTarget(f, g[t].slots[0], way, phase, at));
    }
    out(e2);
  }
  Random rng(uint64_t(r.below(1000000)));
  const Real dt = Real::fromRatio(1, r.one(2) ? 30 : 60);
  uint32_t tick = uint32_t(r.below(3));
  const bool bots = r.below(3) != 0;
  for (int k = 0; k < 250; k++) {
    std::vector<SportsAction> v;
    tick += uint32_t(r.one(30) ? 0 : 1);
    if (bots)
      for (int t = 0; t < 2; t++) {
        auto q = bs[t];
        auto rosterNow = mates[t];
        if (r.one(60))
          rosterNow.push_back({999});
        auto o = run([&] {
          return stepSportsBot(b[t], c, f, g[t], bs[t], tick, dt,
                               s.teams[size_t(t)], rosterNow, p, s, rng);
        });
        Dig e;
        e(o.has_value(), bs[t].holder, bs[t].holderSince, bs[t].nextDecision,
          bs[t].lastTick, bs[t].phase, bs[t].initialized, rng.state());
        e.m(bs[t].slots);
        if (o)
          for (auto &x : *o) {
            e(x.player, x.moveTo, x.sprint, x.intent, x.action.player,
              x.action.kind, x.action.target, x.action.receiver,
              x.action.powerMilli);
            if (x.action.kind != SportsActionKind::None)
              v.push_back(x.action);
            for (auto &y : p)
              if (y.id == x.player) {
                auto way = x.moveTo - y.position;
                auto l = way.length();
                y.velocity =
                    l > Real::fromRatio(1, 5)
                        ? Vec2{way.x / l * Real::fromInt(x.sprint ? 7 : 5),
                               way.y / l * Real::fromInt(x.sprint ? 7 : 5)}
                        : Vec2{};
              }
          }
        out(e);
        if (!o)
          bs[t] = q;
      }

    if (!bots || r.one(10))
      for (int n = int(r.below(4)); n > 0; n--) {
        SportsAction a;
        a.player = p[size_t(r.below(int64_t(p.size())))].id;
        if (s.ball.owner && r.one(2))
          a.player = s.ball.owner;
        a.kind = SportsActionKind(r.below(4));
        a.target = spot(r, 20000, 12000);
        a.receiver = r.one(3) ? 0 : p[size_t(r.below(int64_t(p.size())))].id;
        a.powerMilli = r.below(1001);
        v.push_back(a);
      }
    auto pp = p;
    auto q = s;
    if (r.one(60))
      switch (r.below(8)) {
      case 0:
        pp.push_back(pp[0]);
        break;
      case 1:
        pp[0].velocity.x = Real::fromInt(201);
        break;
      case 2:
        pp[0].team = 77;
        break;
      case 3:
        v.push_back({999});
        break;
      case 4:
        v.push_back({pp[0].id, SportsActionKind(4)});
        break;
      case 5:
        v.push_back({pp[0].id, SportsActionKind::Pass, {}, -1});
        break;
      case 6:
        s.stunned[-3] = 9;
        break;
      case 7:
        s.ball.owner = 998;
      }
    auto rep = run([&] { return stepSports(c, f, s, tick, dt, pp, v, rng); });
    Dig e;
    e(rep.has_value(), rng.state(), valid(s));
    if (rep)
      for (auto &x : rep->events)
        e(x.kind, x.team, x.player, x.value, x.extra);
    e(s.score[0], s.score[1], s.ball.position, s.ball.velocity, s.ball.owner,
      s.ball.lastTouch, s.ball.lastTeam, s.ball.kicker, s.ball.kickedAt,
      s.ball.ownedSince, s.phase, s.restart, s.restartTeam, s.restartSpot,
      s.restartAt);
    e(s.period, s.elapsed, s.stoppage, s.lastTick, s.overtime, s.initialized,
      s.winner);
    e.m(s.stunned);
    out(e);
    if (!rep)
      s = q;
    if (r.one(12)) {
      Dig e;
      e(sportsAttackDirection(c, s, s.teams[0]),
        sportsAttackDirection(c, s, 77), sportsScore(s, s.teams[1]),
        sportsTicksLeft(c, s));
      const auto moves = spot(r, 9000, 9000), from = spot(r, 9000, 9000);
      const auto speed = r.real(0, 9000);
      const auto ticks = uint32_t(r.below(130));
      e(sportsBallAfter(c, s.ball.position, moves, ticks, dt));
      auto w = sportsInterceptPoint(c, s.ball, from, speed, dt, ticks);
      e(w.point, w.ticks, w.found);
      out(e);
    }
    for (auto &y : p) {
      if (!bots && r.one(8))
        y.velocity = spot(r, 7000, 7000);
      y.position += y.velocity * dt;
    }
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
  check("game", 0xf38c8f98198965c9ull, 12, game);
  std::printf("sports: %d failed\n", failed);
  return failed;
}
