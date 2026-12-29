// Survivors, populations, plants that grow again, animals, pipes, rooms and
// herds on random and spoiled input. The digests are those of the C++ before
// the move.
#include "nemilib/mechanics/HerdsTaming.h"
#include "nemilib/mechanics/SurvivalEcology.h"
#include "nemilib/mechanics/UtilityNetworks.h"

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
    } else if constexpr (std::is_same_v<T, Vec2>) {
      n(q16(x.x));
      n(q16(x.y));
    } else if constexpr (std::is_same_v<T, Real>)
      n(q16(x));
    else
      n(int64_t(x));
  }
  template <class... T> void operator()(const T &...x) { (put(x), ...); }
  void m(const std::map<int64_t, int64_t> &v) {
    n(int64_t(v.size()));
    for (auto &[a, b] : v)
      (*this)(a, b);
  }
};
Dig all;
Dig D() { return {}; }
void out(const Dig &d) { all(d.h); }
void say(const std::string &s) {
  for (char c : s)
    all(c);
  all(int64_t(s.size()));
}
constexpr int64_t kBad[] = {-1,     0,        1,       -200001,    200001,
                            100001, 1001,     1000001, 1000000001, 24,
                            -2,     60000001, 5};
int64_t bad(Rng &r) { return kBad[r.below(13)]; }
int64_t *any(void *p, size_t bytes, Rng &r) {
  return static_cast<int64_t *>(p) + r.below(int64_t(bytes / 8));
}

void survival(Rng &r, int size) {
  SurvivalConfig c;
  if (r.one(2)) {
    c.coolingMicro = r.below(200);
    c.heatingMicro = r.below(200);
    c.recoveryMicro = r.below(9000);
    c.exertionHeatMicro = r.below(3000);
    c.hungerPerTick = r.below(400);
    c.thirstPerTick = r.below(400);
    c.exertionHungerMilli = r.below(4000);
    c.shiverHungerMilli = r.below(4000);
    c.sweatThirstMilli = r.below(400);
    c.staminaDrain = r.below(4000);
    c.staminaRegen = r.below(3000);
    c.lowAt = r.below(60000);
    c.wetChillMilli = r.below(20000);
    c.dryPerTick = r.below(900);
    c.dryPerDegreeMicro = r.below(90000);
    c.starveDamage = r.below(4000);
    c.thirstDamage = r.below(4000);
    c.coldDamage = r.below(4000);
    c.heatDamage = r.below(4000);
    c.conditionRegen = r.below(300);
    auto &w = c.weather;
    w.windChillMilli = r.below(4000);
    w.wetPerTick = r.below(5000);
    w.ratedWindMilli = 1 + r.below(30000);
    w.growMinMilli = -r.below(9000);
    w.growBestMilli = 1 + r.below(20000);
    w.growMaxMilli = w.growBestMilli + 1 + r.below(20000);
    w.rainGrowthMilli = r.below(1001);
    w.stormWindMilli = 1 + r.below(30000);
  }
  for (int k = 0; k < 4; k++) {
    auto q = c;
    for (int j = r.below(3); j > 0; j--)
      *any(&q, sizeof q, r) = r.one(2) ? bad(r) : r.below(300000) - 150000;
    say(survivalConfigError(q));
    auto d = D();
    d(valid(q.weather), valid(q));
    out(d);
  }
  SurvivalState s;
  int64_t id = r.below(4);
  for (int i = 0; i < size; i++) {
    id += r.one(4) ? 1 + r.below(9) : 1;
    auto d = D();
    d(survivalAddBody(c, s, id));
    auto it = s.bodies.find(id);
    if (it != s.bodies.end()) {
      auto &b = it->second;
      b.coreMicro = r.below(8)
                        ? c.coreNormalMilli * 1000 + r.below(9000000) - 4500000
                        : r.below(60000001);
      b.wetness = r.below(100001);
      b.hunger = r.one(5) ? r.below(50) : r.below(100001);
      b.thirst = r.one(5) ? r.below(50) : r.below(100001);
      b.stamina = r.below(100001);
      b.condition = r.one(5) ? 1 + r.below(3000) : r.below(100001);
      b.status = r.below(2048);
      b.dead = r.one(12);
    }
    out(d);
  }
  int64_t tick = r.below(5);
  for (int k = 0; k < 10; k++) {
    SurvivalInput in;
    in.weather = {r.below(70000) - 30000, r.below(40000), r.below(1001),
                  r.below(1001)};
    if (r.one(30))
      *any(&in.weather, sizeof in.weather, r) = bad(r);
    for (auto &[i, b] : s.bodies)
      if (r.below(4)) {
        auto &e = in.bodies[i];
        e.sheltered = r.one(2);
        e.shelterMilli = r.below(50000) - 10000;
        e.shelterInsulationMilli = r.below(1001);
        e.heatMilli = r.one(2) ? 0 : r.below(60000);
        e.submerged = r.one(9);
        e.clothing = {r.below(1001), r.below(1001), r.below(1001)};
        e.exertionMilli = r.one(2) ? 0 : r.below(1001);
        e.resting = r.one(2);
        e.eatHunger = r.one(3) ? r.below(100001) : 0;
        e.eatThirst = r.one(3) ? r.below(100001) : 0;
        if (r.one(200))
          e.exertionMilli = bad(r);
        if (r.one(200))
          e.shelterMilli = bad(r);
        if (r.one(200))
          e.eatHunger = bad(r);
        if (r.one(200))
          e.heatMilli = bad(r);
      }
    if (r.one(40))
      in.bodies[bad(r)];
    auto q = s;
    if (r.one(12) && !s.bodies.empty()) {
      auto &b = std::next(s.bodies.begin(), r.below(int64_t(s.bodies.size())))
                    ->second;
      if (r.one(8))
        b.status = 2048 + r.below(5);
      else
        *any(&b, 56, r) = bad(r);
    }
    tick += r.below(5);
    auto a = survivalWeatherEffects(c.weather, in.weather);
    auto rep = stepSurvival(c, s, tick, in);
    auto d = D();
    d(rep.has_value(), valid(s));
    d(a.ambientMilli, a.windChillMilli, a.wetPerTick, a.solarMilli,
      a.windPowerMilli, a.growthMilli, a.activityMilli);
    if (rep) {
      d.m(rep->feltMilli);
      for (auto &e : rep->events)
        d(e.kind, e.body, e.value);
      auto &w = rep->weather;
      d(w.ambientMilli, w.windChillMilli, w.wetPerTick, w.solarMilli,
        w.windPowerMilli, w.growthMilli, w.activityMilli);
    }
    d(s.lastTick, s.initialized);
    for (auto &[i, b] : s.bodies) {
      d(i, b.id, b.coreMicro, b.wetness, b.hunger, b.thirst, b.stamina,
        b.condition, b.status, b.dead, survivalMood(b));
      auto e = in.bodies.find(i);
      d(survivalFelt(c, a, b,
                     e == in.bodies.end() ? SurvivalBodyInput{} : e->second));
    }
    out(d);
    if (!rep)
      s = q;
  }
}
EcologyDefs ecoWorld(Rng &r, int kinds, int regions) {
  EcologyDefs d;
  d.periodTicks = 1 + r.below(5);
  d.noiseMilli = r.one(2) ? 0 : r.below(1001);
  std::vector<int64_t> k, g;
  int64_t id = 0;
  for (int i = 0; i < kinds; i++)
    k.push_back(id += r.one(5) ? 1 + r.below(9) : 1);
  id = 0;
  for (int i = 0; i < regions; i++)
    g.push_back(id += r.one(5) ? 1 + r.below(9) : 1);
  for (auto x : k) {
    EcologySpeciesDef s;
    s.id = x;
    s.growthMilli = r.below(2000);
    s.mortalityMilli = r.below(300);
    s.migrateMilli = r.one(2) ? 0 : r.below(1001);
    if (r.one(2)) {
      for (auto y : k)
        if (y != x && r.one(4))
          s.diet.push_back({y, r.below(3000), 1 + r.below(300), r.below(600)});
    }
    if (!s.diet.empty() && r.below(3)) {
      s.foodNeedMilli = r.below(3000);
      s.starvationMilli = r.below(900);
    }
    d.species[x] = s;
  }
  for (auto x : g) {
    EcologyRegionDef q;
    q.id = x;
    for (auto y : k)
      if (r.below(4))
        q.capacity[y] = r.one(6) ? 0 : r.below(r.one(5) ? 1000000000 : 900);
    for (auto y : g)
      if (y != x && r.one(3))
        q.neighbors.push_back(y);
    d.regions[x] = q;
  }
  return d;
}
void ecology(Rng &r, int kinds, int regions) {
  auto d = ecoWorld(r, kinds, regions);
  auto K = [&] {
    return std::next(d.species.begin(), r.below(int64_t(d.species.size())))
        ->first;
  };
  auto G = [&] {
    return std::next(d.regions.begin(), r.below(int64_t(d.regions.size())))
        ->first;
  };
  for (int k = 0; k < 6; k++) {
    auto q = d;
    for (int j = r.below(3); j > 0; j--) {
      auto &s = q.species[K()];
      auto &g = q.regions[G()];
      int64_t b = bad(r);
      switch (r.below(16)) {
      case 0:
        q.periodTicks = b;
        break;
      case 1:
        q.noiseMilli = b;
        break;
      case 2:
        s.id = b;
        break;
      case 3:
        s.growthMilli = b;
        break;
      case 4:
        s.migrateMilli = b;
        break;
      case 5:
        s.foodNeedMilli = b;
        break;
      case 6:
        s.diet.push_back({b, 1, 1, 1});
        break;
      case 7:
        if (!s.diet.empty())
          s.diet[0].halfSaturation = b;
        break;
      case 8:
        if (!s.diet.empty())
          s.diet[0].attackMilli = b;
        break;
      case 9:
        g.id = b;
        break;
      case 10:
        g.capacity[b] = 1;
        break;
      case 11:
        g.capacity[K()] = b;
        break;
      case 12:
        g.neighbors.push_back(b);
        break;
      case 13:
        q.species[b].id = b;
        break;
      case 14:
        q.regions[b].id = b;
        break;
      case 15:
        s.mortalityMilli = b;
      }
    }
    say(ecologyDefsError(q));
  }
  EcologyState s;
  for (auto &[g, x] : d.regions)
    for (auto &[k, y] : d.species)
      if (r.below(3)) {
        auto e = D();
        e(ecologySetPopulation(d, s, g, k,
                               r.one(8)   ? 0
                               : r.one(9) ? bad(r)
                                          : r.below(r.one(6) ? 1000000 : 700)));
        out(e);
      }
  Random rng(r.next());
  int64_t tick = r.below(4);
  for (int k = 0; k < 12; k++) {
    EcologyInput in;
    in.growthMilli = r.below(1500);
    for (int n = r.below(4); n > 0; n--)
      in.harvests.push_back({G(), K(), r.below(r.one(2) ? 2000 : 20)});
    if (r.one(2))
      for (auto &[g, x] : d.regions)
        if (r.one(2))
          in.capacityMilli[g] = r.below(2500);
    auto q = s;
    if (r.one(12)) {
      int64_t b = bad(r);
      switch (r.below(7)) {
      case 0:
        in.growthMilli = b;
        break;
      case 1:
        in.harvests.push_back({b, 1, 1});
        break;
      case 2:
        in.harvests.push_back({1, b, 1});
        break;
      case 3:
        in.harvests.push_back({1, 1, b});
        break;
      case 4:
        in.capacityMilli[b] = b;
        break;
      case 5:
        s.populations[{b, 1}] = {1, 0};
        break;
      case 6:
        s.populations[{1, 1}] = {b, r.one(2) ? b : 0};
      }
    }
    tick += r.below(4);
    auto rep = stepEcology(d, s, tick, in, rng);
    auto e = D();
    e(rep.has_value(), valid(s), s.lastTick, s.initialized, rng.state(),
      rng.inc());
    if (rep) {
      e(rep->period);
      for (auto &x : rep->events)
        e(x.kind, x.region, x.species, x.value);
      for (auto &x : rep->changes)
        e(x.region, x.species, x.before, x.after, x.births, x.deaths, x.eaten,
          x.migrated);
    }
    for (auto &[k2, p] : s.populations)
      e(k2.first, k2.second, p.count, p.carry);
    out(e);
    if (!rep)
      s = q;
  }
  EcologyResourceState n;
  int64_t id = 0;
  for (int i = 0; i < kinds * regions; i++) {
    EcologyResourceNode x;
    x.id = id += r.one(5) ? 1 + r.below(9) : 1;
    x.resource = 1 + r.below(5);
    x.region = r.below(6);
    x.capacity = r.below(300);
    x.amount = r.below(x.capacity + 1);
    x.regrowPerPeriod = r.below(40);
    x.periodTicks = 1 + r.below(5);
    x.regrowDelayTicks = r.below(20);
    x.carry = r.below(1000);
    x.depletedAt = r.one(4) ? r.below(5) : -1;
    if (r.one(20))
      *any(&x, 80, r) = bad(r);
    auto e = D();
    e(ecologyAddResource(n, x));
    out(e);
  }
  tick = 0;
  for (int k = 0; k < 12 && !n.nodes.empty(); k++) {
    EcologyResourceInput in;
    in.growthMilli = r.below(2000);
    for (int j = r.below(9); j > 0; j--)
      in.harvests.push_back(
          {std::next(n.nodes.begin(), r.below(int64_t(n.nodes.size())))->first,
           r.below(4), r.below(200)});
    if (r.one(2))
      for (int g = 0; g < 6; g++)
        if (r.one(2))
          in.regionGrowthMilli[g] = r.below(3000);
    auto q = n;
    if (r.one(12)) {
      int64_t b = bad(r);
      switch (r.below(5)) {
      case 0:
        in.growthMilli = b;
        break;
      case 1:
        in.harvests.push_back({b, 1, 1});
        break;
      case 2:
        in.harvests.push_back({n.nodes.begin()->first, b, b});
        break;
      case 3:
        in.regionGrowthMilli[b] = b;
        break;
      case 4:
        *any(&n.nodes.begin()->second, 80, r) = b;
      }
    }
    tick += r.below(4);
    auto rep = stepEcologyResources(n, tick, in);
    auto e = D();
    e(rep.has_value(), valid(n), n.lastTick, n.initialized);
    if (rep) {
      e.m(rep->taken);
      for (auto &x : rep->events)
        e(x.kind, x.node, x.requester, x.value);
    }
    for (auto &[i, x] : n.nodes)
      e(i, x.id, x.amount, x.carry, x.depletedAt);
    out(e);
    if (!rep)
      n = q;
  }
}
void animals(Rng &r, int size) {
  EcologyAnimalDefs d;
  d.ticksPerHour = 1 + r.below(30);
  int w = 5 + int(r.below(60));
  d.boundsMin = {Real::fromInt(-w), Real::fromInt(-w)};
  d.boundsMax = {Real::fromInt(w), Real::fromInt(w)};
  auto R = [&](int64_t most) { return Real::fromRatio(r.below(most), 1000); };
  std::vector<int64_t> kinds;
  int64_t id = 0;
  for (int i = 1 + int(r.below(5)); i > 0; i--)
    kinds.push_back(id += r.one(4) ? 1 + r.below(5) : 1);
  for (auto k : kinds) {
    EcologyAnimalDef a;
    a.species = k;
    if (r.one(3))
      a.fears.push_back(0);
    for (auto x : kinds) {
      if (r.one(3))
        a.prey.push_back(x);
      if (r.one(3))
        a.fears.push_back(x);
    }
    a.walkSpeed = R(500);
    a.runSpeed = R(3000);
    a.fleeDistance = R(20000);
    a.catchDistance = R(4000);
    a.wanderRadius = r.one(6) ? Real{} : R(30000);
    a.hungerPerTick = r.below(60);
    a.grazeGain = r.one(4) ? 0 : r.below(90);
    a.huntGain = r.below(1001);
    a.grazeBelow = r.below(1001);
    a.huntBelow = r.below(1001);
    a.fullAt = r.below(1001);
    a.energyPerTick = r.below(60);
    a.sleepGain = r.below(90);
    a.sleepBelow = r.below(500);
    if (r.one(3)) {
      a.sleepFrom = r.below(24);
      a.sleepTo = r.below(24);
    }
    a.wanderTicks = 1 + r.below(9);
    a.huntGiveUpTicks = 1 + r.below(9);
    a.fleeCalmTicks = 1 + r.below(9);
    a.huntCooldownTicks = 1 + r.below(9);
    a.fleeFrom = Awareness(r.below(4));
    a.huntFrom = Awareness(r.below(4));
    d.species[k] = a;
  }
  for (int k = 0; k < 6; k++) {
    auto q = d;
    for (int j = r.below(3); j > 0; j--) {
      auto &a = q.species[kinds[size_t(r.below(int64_t(kinds.size())))]];
      int64_t b = bad(r);
      switch (r.below(14)) {
      case 0:
        q.ticksPerHour = b;
        break;
      case 1:
        q.boundsMin.x = q.boundsMax.x;
        break;
      case 2:
        a.species = b;
        break;
      case 3:
        a.prey.push_back(b);
        break;
      case 4:
        a.fears.insert(a.fears.begin(), b);
        break;
      case 5:
        a.walkSpeed = Real::fromInt(b);
        break;
      case 6:
        a.wanderRadius = Real::fromInt(b);
        break;
      case 7:
        a.hungerPerTick = b;
        break;
      case 8:
        a.sleepBelow = b;
        break;
      case 9:
        a.sleepFrom = b;
        break;
      case 10:
        a.sleepTo = b;
        break;
      case 11:
        a.wanderTicks = b;
        break;
      case 12:
        a.huntCooldownTicks = b;
        break;
      case 13:
        a.fleeFrom = Awareness(uint8_t(b));
      }
    }
    say(ecologyAnimalDefsError(q));
  }
  EcologyAnimalState s;
  id = 0;
  auto P = [&] {
    return Vec2{Real::fromRatio(r.below(2000 * w) - 1000 * w, 1000),
                Real::fromRatio(r.below(2000 * w) - 1000 * w, 1000)};
  };
  for (int i = 0; i < size; i++) {
    id += r.one(5) ? 1 + r.below(5) : 1;
    const auto kind = kinds[size_t(r.below(int64_t(kinds.size())))];
    const auto place = r.below(4);
    ecologyAddAnimal(d, s, id, kind, place, P());
    auto it = s.animals.find(id);
    if (it == s.animals.end())
      continue;
    auto &a = it->second;
    a.hunger = r.below(1001);
    a.energy = r.below(1001);
    a.behavior = EcologyBehavior(r.below(5));
    if (r.one(3))
      a.goal = P();
  }
  Random rng(r.next());
  int64_t tick = r.below(4);
  for (int k = 0; k < 14 && !s.animals.empty(); k++) {
    EcologyAnimalInput in;
    in.activityMilli = r.below(1001);
    auto A = [&] {
      return std::next(s.animals.begin(), r.below(int64_t(s.animals.size())))
          ->first;
    };
    for (int n = r.below(int64_t(s.animals.size()) * 3 + 1); n > 0; n--) {
      PerceivedTarget p;
      p.observer = r.one(20) ? r.below(50) : A();
      p.target = r.one(5) ? 1000 + r.below(4) : r.one(20) ? 0 : A();
      p.level = Awareness(r.below(4));
      p.visibleNow = r.below(3);
      auto q = P();
      p.lastKnown = {q.x, {}, q.y};
      in.perceived.push_back(p);
    }
    for (int n = r.below(4); n > 0; n--) {
      const auto kind =
          r.one(3) ? 0 : kinds[size_t(r.below(int64_t(kinds.size())))];
      const auto place = P();
      const auto who = r.one(3) ? A() : 1000 + r.below(4);
      in.facts[who] = {kind, place};
    }
    for (int g = 0; g < 4; g++)
      if (r.below(3))
        in.vegetation[g] = r.below(9);
    for (int n = r.below(3); n > 0; n--) {
      auto p = P();
      if (r.one(3))
        p = p + p;
      in.poses[A()] = p;
    }
    if (r.one(5))
      for (int n = 1 + r.below(2); n > 0; n--)
        in.removed.push_back(r.one(5) ? 999 : A());
    auto q = s;
    if (r.one(12)) {
      int64_t b = bad(r);
      auto &a = s.animals[A()];
      switch (r.below(8)) {
      case 0:
        in.activityMilli = b;
        break;
      case 1:
        in.poses[b] = {};
        break;
      case 2:
        in.vegetation[b] = b;
        break;
      case 3:
        a.id = b;
        break;
      case 4:
        a.species = b;
        break;
      case 5:
        a.hunger = b;
        break;
      case 6:
        a.nextWander = b;
        break;
      case 7:
        a.alive = r.one(2);
      }
    }
    tick += r.below(4);
    auto rep = stepEcologyAnimals(d, s, tick, in, rng);
    auto e = D();
    e(rep.has_value(), valid(s), s.lastTick, s.initialized, rng.state());
    if (rep) {
      e.m(rep->grazed);
      for (auto &x : rep->events)
        e(x.kind, x.animal, x.target, x.value);
    }
    for (auto &[i, a] : s.animals)
      e(i, a.id, a.species, a.region, a.position, a.home, a.goal, a.behavior,
        a.hunger, a.energy, a.target, a.since, a.nextWander, a.calmUntil,
        a.huntReadyAt, a.alive);
    out(e);
    if (!rep)
      s = q;
  }
}
void utility(Rng &r, int size) {
  FluidNetwork n;
  n.sweeps = 1 + uint32_t(r.below(20));
  std::vector<int64_t> ids;
  int64_t id = 0;
  for (int i = 0; i < size; i++) {
    FluidNode x;
    x.id = id += r.one(5) ? 1 + r.below(5) : 1;
    ids.push_back(id);
    x.kind = FluidNodeKind(r.below(4));
    x.head = r.below(90000);
    x.maxOutput = r.below(4000);
    x.demand = r.below(2000);
    x.capacity = 1 + r.below(20000);
    x.elevation = r.below(9000) - 3000;
    n.nodes[id] = x;
  }
  auto N = [&] { return ids[size_t(r.below(int64_t(ids.size())))]; };
  id = 0;
  for (int i = 0; i < size + size / 2 && size > 1; i++) {
    FluidPipe p;
    p.id = id += r.one(5) ? 1 + r.below(5) : 1;
    p.a = N();
    do
      p.b = N();
    while (p.b == p.a);
    p.conductanceMilli = r.below(300);
    p.maxFlow = r.below(3000);
    p.pumpHead = r.one(4) ? r.below(20000) : 0;
    p.open = r.below(6);
    n.pipes[id] = p;
  }
  FluidState s;
  for (auto &[i, x] : n.nodes)
    if (x.kind == FluidNodeKind::Tank && r.below(3))
      s.tankLevel[i] = r.below(x.capacity + 1);
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 10; k++) {
    auto q = n;
    auto z = s;
    if (r.one(4))
      for (auto &[i, p] : n.pipes) {
        if (r.one(5))
          s.valves[i] = r.one(2);
      }
    if (r.one(8)) {
      int64_t b = bad(r);
      auto &x = q.nodes[N()];
      auto *p = q.pipes.empty() ? nullptr : &q.pipes.begin()->second;
      switch (r.below(11)) {
      case 0:
        q.sweeps = uint32_t(b);
        break;
      case 1:
        x.id = b;
        break;
      case 2:
        x.kind = FluidNodeKind(uint8_t(b));
        break;
      case 3:
        x.capacity = b;
        break;
      case 4:
        x.demand = b;
        break;
      case 5:
        if (p)
          p->a = b;
        break;
      case 6:
        if (p)
          p->b = p->a;
        break;
      case 7:
        if (p)
          p->maxFlow = b;
        break;
      case 8:
        s.tankLevel[b] = 1;
        break;
      case 9:
        s.tankLevel[N()] = b;
        break;
      case 10:
        if (p)
          p->id = b;
      }
    }
    if (q.sweeps > 300)
      q.sweeps = 0;
    tick += uint32_t(r.below(4));
    auto e = D();
    e(valid(q));
    auto rep = stepFluid(q, s, tick);
    e(rep.has_value(), valid(s), s.lastTick, s.initialized);
    if (rep) {
      e.m(rep->flow);
      e.m(rep->delivered);
      e.m(rep->shortfall);
      e.m(rep->spilled);
      e.m(rep->pressure);
    }
    e.m(s.tankLevel);
    e.m(s.pressure);
    out(e);
    if (!rep)
      s = z;
  }
  HeatNetwork h;
  ids.clear();
  id = 0;
  for (int i = 0; i < size; i++) {
    id += r.one(5) ? 1 + r.below(5) : 1;
    ids.push_back(id);
    h.rooms[id] = {id, 1 + r.below(3000)};
  }
  id = 0;
  for (int i = 0; i < size * 2; i++) {
    HeatLink l;
    l.id = id += r.one(5) ? 1 + r.below(5) : 1;
    l.a = N();
    l.b = r.one(3) ? 0 : N();
    if (l.a == l.b)
      l.b = 0;
    l.conductance = r.below(500);
    l.open = r.one(2);
    l.openConductance = r.one(2) ? 0 : r.below(3000);
    h.links[id] = l;
  }
  id = 0;
  for (int i = 0; i < size / 2; i++) {
    HeatDevice x;
    x.id = id += 1 + r.below(2);
    x.room = N();
    x.power = r.below(400000) - 200000;
    if (r.one(2))
      x.target = r.below(40000);
    h.devices[id] = x;
  }
  HeatState t;
  tick = 0;
  for (int k = 0; k < 10; k++) {
    auto q = h;
    auto z = t;
    if (r.one(3)) {
      for (auto &[i, l] : h.links)
        if (r.one(5))
          t.doorOpen[i] = r.one(2);
      for (auto &[i, l] : h.devices)
        if (r.one(5))
          t.deviceOn[i] = r.one(2);
    }
    if (r.one(8)) {
      int64_t b = bad(r);
      switch (r.below(8)) {
      case 0:
        q.rooms.begin()->second.capacity = b;
        break;
      case 1:
        q.rooms.begin()->second.id = b;
        break;
      case 2:
        q.links.begin()->second.a = b;
        break;
      case 3:
        q.links.begin()->second.b = b;
        break;
      case 4:
        q.links.begin()->second.conductance = b;
        break;
      case 5:
        if (!q.devices.empty())
          q.devices.begin()->second.room = b;
        break;
      case 6:
        t.temperature[b] = b;
        break;
      case 7:
        q.links.begin()->second.openConductance = b;
      }
    }
    int64_t outside = r.below(50000) - 20000;
    tick += uint32_t(r.below(4));
    auto e = D();
    e(valid(q));
    auto rep = stepHeat(q, t, tick, outside);
    e(rep.has_value(), valid(t), t.lastTick, t.initialized);
    if (rep) {
      e.m(rep->temperature);
      e.m(rep->deviceEnergy);
      e(rep->outdoorExchange);
    }
    e.m(t.temperature);
    out(e);
    if (!rep)
      t = z;
  }
}
void herds(Rng &r, int size) {
  HerdConfig c;
  auto R = [&](int64_t most) {
    return Real::fromRatio(1 + r.below(most), 1000);
  };
  if (r.below(3)) {
    c.cohesionRadius = R(9000);
    c.spacing = r.one(5) ? R(20) : R(4000);
    c.wanderRadius = R(30000);
    c.arriveRadius = R(9000);
    c.panicTicks = uint32_t(r.below(6));
    c.wanderPauseTicks = uint32_t(r.below(6));
    c.birthPerDayMicro = r.below(400000);
    c.deathPerDayMicro = r.below(400000);
  }
  c.ticksPerDay = 1 + uint32_t(r.below(6));
  c.maxMembers = size_t(1 + r.below(64));
  HerdState s;
  s.seed = r.next();
  int64_t a = 0;
  std::map<int64_t, Vec3> at;
  auto P = [&](int w) {
    return Vec3{Real::fromRatio(r.below(2000 * w) - 1000 * w, 1000),
                Real::fromRatio(r.below(3000), 1000),
                Real::fromRatio(r.below(2000 * w) - 1000 * w, 1000)};
  };
  for (int i = 0; i < 4; i++) {
    Herd h;
    h.id = r.one(9) ? 0 : s.herds.size() + 1 + (r.one(4) ? r.below(9) : 0);
    h.species = 1 + r.below(3);
    h.home = P(50);
    if (r.one(30))
      h.home.x = Real::fromInt(100001);
    for (int k = r.below(size); k > 0; k--) {
      a += r.one(5) ? 1 + r.below(4) : 1;
      h.members.push_back(a);
      at[a] = h.home + P(6);
    }
    if (r.one(9) && !h.members.empty())
      h.members.push_back(h.members[0]);
    if (r.one(3) && !h.members.empty())
      h.leader = h.members[size_t(r.below(int64_t(h.members.size())))];
    auto e = D();
    e(addHerd(s, h));
    e(herdGoal(c, s.seed, 7, h), herdRand(s.seed, 3, h.id, 9));
    out(e);
  }
  std::map<int64_t, TamingDef> tame;
  for (int64_t k = 1; k <= 3; k++)
    if (r.below(4))
      tame[k] = {k,
                 1 + r.below(3),
                 r.below(900),
                 r.below(400),
                 r.below(500),
                 r.below(300),
                 300 + r.below(1500),
                 uint32_t(r.below(5))};
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 14; k++) {
    std::vector<MemberFact> f;
    for (auto &[i, p] : at) {
      if (r.one(40))
        continue;
      MemberFact m;
      m.id = i;
      m.position = p;
      m.alive = r.below(40);
      m.alarmed = r.one(60);
      m.threat = p + P(5);
      f.push_back(m);
      if (r.below(3))
        p = p + P(1);
    }
    if (r.one(12) && f.size() > 1)
      std::swap(f[0], f.back());
    if (r.one(40) && !f.empty())
      f.push_back(f[0]);
    if (r.one(40) && !f.empty())
      f[0].id = -1;
    if (r.one(40) && !f.empty())
      f[0].position.z = Real::fromInt(-100001);
    std::vector<TameCommand> w;
    for (int n = r.below(5); n > 0; n--)
      w.push_back({TameCommandKind(r.below(3)), 1 + r.below(a + 1),
                   1 + r.below(3), 1 + r.below(3), uint8_t(r.below(4))});
    if (r.one(40))
      w.push_back({TameCommandKind::Feed, 0, 1});
    std::vector<int64_t> far;
    for (auto &[i, h] : s.herds)
      if (r.one(4))
        far.push_back(i);
    if (r.one(40))
      far.push_back(777);
    auto q = c;
    if (r.one(40))
      q.spacing = {};
    if (r.one(40))
      q.ticksPerDay = 0;
    if (r.one(40))
      q.birthPerDayMicro = -1;
    auto z = s;
    tick += uint32_t(r.below(4));
    auto rep = stepHerds(q, tame, s, tick, f, w, far);
    auto e = D();
    e(rep.has_value(), valid(s), s.lastTick, s.initialized);
    if (rep) {
      for (auto &x : rep->steer)
        e(x.animal, x.direction, x.speed, x.fleeing);
      for (auto &x : rep->events)
        e(x.kind, x.herd, x.animal, x.player, x.value);
    }
    for (auto &[i, h] : s.herds) {
      e(i, h.id, h.species, h.leader, h.home, h.goal, h.panicUntil,
        h.pauseUntil, h.threat, h.offscreenCount, h.offscreen,
        h.members.size());
      for (auto m : h.members)
        e(m);
    }
    for (auto &[i, m] : s.bonds)
      for (auto &[p, b] : m) {
        e(i, p, b.trust, b.owner, b.lastFed, b.order, b.tamed);
      }
    out(e);
    if (!rep)
      s = z;
  }
}

template <class F> bool same(const char *what, uint64_t want, F run) {
  all = {};
  Rng r{77777};
  for (int i = 0; i < 60; i++)
    run(r);
  if (all.h != want)
    std::printf("%s: %016llx, not %016llx\n", what, (unsigned long long)all.h,
                (unsigned long long)want);
  return all.h == want;
}

} // namespace

int main() {
  bool fine = same("survivors", 0x11790ec797fe5189ull,
                   [](Rng &r) { survival(r, 1 + int(r.below(6))); });
  fine &= same("populations", 0xc39eb12a2be9c2e0ull, [](Rng &r) {
    const int kinds = 1 + int(r.below(6));
    ecology(r, kinds, 1 + int(r.below(5)));
  });
  fine &= same("animals", 0x356eace18d6e06e4ull,
               [](Rng &r) { animals(r, 1 + int(r.below(12))); });
  fine &= same("pipes and rooms", 0x0a20416f82471f81ull,
               [](Rng &r) { utility(r, 2 + int(r.below(10))); });
  fine &= same("herds", 0xeb99f1a51b451b2eull,
               [](Rng &r) { herds(r, 2 + int(r.below(12))); });
  return fine ? 0 : 1;
}
