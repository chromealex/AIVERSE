// What people of a settlement are to each other, the politics of a city, buses
// by a timetable, quests, and matches of heroes on random and spoiled input.
// The digests are those of the C++ before the move.
#include "nemilib/mechanics/CityPolicy.h"
#include "nemilib/mechanics/ColonistRelations.h"
#include "nemilib/mechanics/HeroMatch.h"
#include "nemilib/mechanics/QuestJournal.h"
#include "nemilib/mechanics/TransitSchedules.h"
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
    else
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
int64_t bad(Rng &r) {
  static const int64_t v[] = {-1, 0, 1001, 3601, 1000001, 65, 5, 100000001};
  return v[r.below(8)];
}
void social(Rng &r, int size) {
  RelationConfig c;
  if (r.one(2)) {
    c.familyBonus = r.below(60);
    c.partnerBonus = r.below(60);
    c.friendThreshold = r.below(60);
    c.rivalThreshold = -r.below(60);
    c.hysteresis = r.below(20);
    c.partnerThreshold = r.below(80);
    c.friendMood = r.below(9);
    c.rivalMood = -r.below(9);
    c.partnerMood = r.below(20);
  }
  c.formTicks = uint32_t(1 + r.below(20));
  c.ownedItemUsedMemory = r.below(8);
  MemoryDefs d;
  int64_t id = 0;
  for (int i = 0; i < 6; i++) {
    id += r.one(4) ? 2 : 1;
    d[id] = {id, r.below(80) - 40, uint32_t(1 + r.below(40)),
             uint32_t(1 + r.below(4)), r.one(2)};
  }
  auto K = [&] {
    return std::next(d.begin(), r.below(int64_t(d.size())))->first;
  };
  {
    auto q = d;
    switch (r.below(7)) {
    case 0:
      q[bad(r)] = {};
      break;
    case 1:
      q.begin()->second.id = 9;
      break;
    case 2:
      q.begin()->second.stackLimit = 0;
      break;
    case 3:
      q.begin()->second.durationTicks = 0;
      break;
    case 4:
      q.begin()->second.value = bad(r);
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  SocialState s;
  auto P = [&] { return 1 + r.below(size); };
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 30; k++) {
    std::vector<SocialCommand> v;
    if (k == 0)
      for (int i = 1; i <= size; i++)
        if (r.below(8))
          v.push_back({SocialCommandKind::AddColonist, i});
    for (int n = int(r.below(size + 2)); n > 0; n--) {
      SocialCommand x;
      x.kind = SocialCommandKind(r.one(5) ? r.below(9) : 3);
      x.a = P();
      x.b = r.one(4) && x.kind == SocialCommandKind::Remember ? 0 : P();
      if (!s.colonists.empty() && r.below(20)) {
        x.a = *std::next(s.colonists.begin(),
                         r.below(int64_t(s.colonists.size())));
        if (x.b)
          x.b = *std::next(s.colonists.begin(),
                           r.below(int64_t(s.colonists.size())));
      }
      if (x.a == x.b && (x.kind == SocialCommandKind::Family ||
                         x.kind == SocialCommandKind::Propose))
        continue;
      x.bits = uint32_t(r.below(8));
      x.value = x.kind == SocialCommandKind::Remember ? K() : 1 + r.below(12);
      if (x.kind == SocialCommandKind::RemoveColonist && r.below(4))
        continue;
      v.push_back(x);
    }
    auto q = s;
    auto cc = c;
    auto dd = d;
    bool hurt = false;
    if (r.one(14))
      switch (r.below(8)) {
      case 0:
        v.push_back({SocialCommandKind(9)});
        break;
      case 1:
        v.push_back({SocialCommandKind::AddColonist, 0});
        break;
      case 2:
        v.push_back({SocialCommandKind::Family, 1, 2, 0, 8});
        break;
      case 3:
        v.push_back({SocialCommandKind::Remember, 1, 2, 777});
        break;
      case 4:
        cc.formTicks = 0;
        break;
      case 5:
        s.memories[3].push_back({888, 1, 99});
        hurt = true;
        break;
      case 6:
        dd.begin()->second.stackLimit = 0;
        break;
      case 7:
        s.relations[55][66] = {r.one(2) ? 0u : 16u, 1, 2, true, false};
      }
    tick += uint32_t(r.below(4));
    auto rep = run([&] { return stepSocial(cc, dd, s, tick, v); });
    Dig e;
    e(rep.has_value(), s.lastTick, s.initialized);
    if (rep)
      for (auto &x : *rep)
        e(x.kind, x.a, x.b, x.value);
    for (auto x : s.colonists)
      e(x);
    for (auto &[a, m] : s.relations) {
      e(m.size());
      for (auto &[b, x] : m)
        e(a, b, x.bits, x.aboveSince, x.belowSince, x.above, x.below);
    }
    for (auto &[a, m] : s.memories) {
      e(m.size());
      for (auto &x : m)
        e(a, x.def, x.about, x.expires);
    }
    e.m(s.owners);
    out(e);
    if (!rep || hurt)
      s = q;
    Dig e2;
    for (int i = 0; i < 3; i++) {
      const auto a = P(), b = P();
      e2(opinion(c, d, s, a, b), moodOf(c, d, s, a));
    }
    out(e2);
  }
}
void city(Rng &r, int size) {
  CityConfig c;
  c.ticksPerDay = uint32_t(1 + r.below(4));
  c.reviewDays = uint32_t(1 + r.below(3));
  c.electionDays = uint32_t(1 + r.below(5));
  if (r.one(2)) {
    c.residentsPerLevel = 1 + r.below(40);
    c.jobsPerLevel = 1 + r.below(40);
    c.taxBaseCents = r.below(900);
    c.interestMilliPerDay = r.below(9);
    c.growThreshold = r.below(300);
    c.shrinkThreshold = -1 - r.below(300);
  }
  {
    auto q = c;
    switch (r.below(8)) {
    case 0:
      q.residentsPerLevel = bad(r);
      break;
    case 1:
      q.jobsPerLevel = bad(r);
      break;
    case 2:
      q.ticksPerDay = 0;
      break;
    case 3:
      q.reviewDays = 0;
      break;
    case 4:
      q.electionDays = 0;
      break;
    case 5:
      q.interestMilliPerDay = -1;
      break;
    case 6:
      q.growThreshold = q.shrinkThreshold;
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  CityData d;
  int64_t id = 0;
  for (int i = int(r.below(size / 2 + 2)); i > 0; i--) {
    id += r.one(4) ? 2 : 1;
    d.services[id] = {id,
                      1 + r.below(4),
                      r.place(50000),
                      r.real(100, 60000),
                      1 + r.below(500),
                      r.below(9000)};
  }
  id = 0;
  for (int i = int(r.below(5)); i > 0; i--) {
    id += r.one(4) ? 2 : 1;
    Policy p;
    p.id = id;
    p.upkeep = r.below(5000);
    for (int k = 0; k < 4; k++)
      if (r.one(2))
        p.factionDelta[1 + k] = r.below(400) - 200;
    for (auto &x : p.demandDelta)
      x = r.below(200) - 100;
    d.policies[id] = p;
  }
  id = 0;
  for (int i = int(r.below(4)); i > 0; i--) {
    id += r.one(4) ? 2 : 1;
    Faction f;
    f.id = id;
    f.weight = r.below(1000);
    for (int k = 1; k < 6; k++)
      if (r.one(2))
        f.serviceWeight[k] = r.below(1000);
    f.taxSensitivity = r.below(1000);
    d.factions[id] = f;
  }
  {
    auto q = d;
    switch (r.below(9)) {
    case 0:
      if (!q.services.empty())
        q.services.begin()->second.radius = Real{};
      break;
    case 1:
      if (!q.services.empty())
        q.services.begin()->second.id = 0;
      break;
    case 2:
      if (!q.services.empty())
        q.services.begin()->second.capacity = 0;
      break;
    case 3:
      q.policies[9] = {};
      break;
    case 4:
      q.factions[0] = {};
      break;
    case 5:
      q.factions[9] = {9, -1};
      break;
    case 6:
      if (!q.services.empty())
        q.services.begin()->second.service = 0;
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  CityState s;
  uint32_t tick = 0;
  for (int k = 0; k < 25; k++) {
    std::vector<CityCommand> v;
    for (int n = k ? int(r.below(4)) : size * 2; n > 0; n--) {
      CityCommand x;
      x.kind = CityCommand::Kind(k && r.below(3) ? 1 + r.below(5) : 0);
      x.id = 1 + r.below(x.kind ? 6 : size * 2);
      x.zone =
          ZoneType(x.kind == CityCommand::Zone ? r.below(5) : 1 + r.below(4));
      x.value = x.kind == 1 ? r.below(300) : 1 + r.below(100000);
      x.position = r.place(50000);
      if ((x.kind == CityCommand::EnablePolicy) && !d.policies.contains(x.id) &&
          r.below(30))
        continue;
      v.push_back(x);
    }
    auto q = s;
    auto cc = c;
    auto dd = d;
    if (r.one(14))
      switch (r.below(9)) {
      case 0:
        v.push_back({CityCommand::Kind(6)});
        break;
      case 1:
        v.push_back({CityCommand::Zone, 0});
        break;
      case 2:
        v.push_back({CityCommand::Zone, 1, ZoneType(5)});
        break;
      case 3:
        v.push_back({CityCommand::SetTax, 1, ZoneType::None, 5});
        break;
      case 4:
        v.push_back({CityCommand::SetTax, 1, ZoneType::Office, 501});
        break;
      case 5:
        v.push_back({CityCommand::TakeLoan});
        break;
      case 6:
        s.activePolicies.insert(99);
        break;
      case 7:
        cc.jobsPerLevel = 0;
        break;
      case 8:
        dd.factions[-1] = {};
      }
    if (!s.lots.empty() && r.one(5)) {
      auto &l =
          std::next(s.lots.begin(), r.below(int64_t(s.lots.size())))->second;
      l.landValue = r.below(1000);
      l.maxLevel = int32_t(r.below(6));
      l.level = int32_t(r.below(l.maxLevel + 1));
    }
    tick += uint32_t(r.below(8) ? 1 : 0);
    auto rep = run([&] { return stepCity(cc, dd, s, tick, v); });
    Dig e;
    e(rep.has_value(), s.lastTick, s.initialized, s.balance, s.loan,
      s.lastWinner, s.bankrupt);
    if (rep) {
      for (auto &x : rep->events)
        e(x.kind, x.id, x.value);
      e(rep->residents, rep->jobs, rep->income, rep->expenses);
      for (auto x : rep->demand)
        e(x);
    }
    for (auto &[i, l] : s.lots)
      e(i, l.id, l.zone, l.level, l.maxLevel, l.position, l.landValue);
    for (auto x : s.activePolicies)
      e(x);
    for (auto x : s.taxMilli)
      e(x);
    for (auto x : s.demand)
      e(x);
    e.m(s.coverage);
    e.m(s.approval);
    out(e);
    if (!rep)
      s = q;
  }
}
void transit(Rng &r, int size) {
  TransitNetwork n;
  int64_t id = 0;
  for (int i = 0; i < size + 2; i++)
    n.stops.insert(id += r.one(4) ? 2 : 1);
  auto S = [&] {
    return *std::next(n.stops.begin(), r.below(int64_t(n.stops.size())));
  };
  n.transferTicks = uint32_t(r.below(6));
  n.maxTransfers = uint32_t(r.below(5));
  id = 0;
  for (int i = 0; i < size; i++) {
    TransitLine l;
    l.id = id += r.one(4) ? 2 : 1;
    for (int k = 2 + int(r.below(6)); k > 0; k--)
      l.stops.push_back(S());
    for (size_t k = 1; k < l.stops.size(); k++)
      l.travel.push_back(uint32_t(1 + r.below(6)));
    l.firstDeparture = uint32_t(r.below(10));
    l.headway = uint32_t(1 + r.below(9));
    if (r.one(3))
      l.lastDeparture = uint32_t(r.below(60));
    l.capacity = 1 + r.below(40);
    n.lines[l.id] = l;
  }
  auto spoil = [&](TransitNetwork &q) {
    auto &l = q.lines.begin()->second;
    switch (r.below(9)) {
    case 0:
      q.maxTransfers = 9;
      break;
    case 1:
      l.id = 0;
      break;
    case 2:
      l.stops.resize(1);
      break;
    case 3:
      l.travel.push_back(1);
      break;
    case 4:
      l.headway = 0;
      break;
    case 5:
      l.capacity = 0;
      break;
    case 6:
      l.stops[0] = 999;
      break;
    case 7:
      l.travel[0] = 0;
      break;
    case 8:
      l.travel.clear();
    }
  };
  {
    auto q = n;
    if (r.one(2))
      spoil(q);
    Dig e;
    e(valid(q));
    for (int i = 0; i < 4; i++) {
      const auto a = S(), b = r.one(20) ? 999 : S();
      const auto t = uint32_t(r.below(60));
      auto w = planTransit(q, a, b, t);
      e(w.has_value());
      if (w) {
        e(w->arrival);
        for (auto &l : w->legs)
          e(l.line, l.board, l.alight);
      }
    }
    out(e);
  }
  std::vector<TransitDemand> v;
  id = 0;
  for (int i = int(r.below(size * 2 + 1)); i > 0; i--) {
    id += r.one(4) ? 2 : 1;
    v.push_back(
        {r.one(20) ? 1 : id, S(), S(), r.below(30), uint32_t(1 + r.below(9))});
  }
  TransitState s;
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 60; k++) {
    auto q = s;
    auto w = v;
    auto nn = n;
    if (r.one(30))
      switch (r.below(6)) {
      case 0:
        spoil(nn);
        break;
      case 1:
        w.push_back({0, S(), S(), 1, 1});
        break;
      case 2:
        w.push_back({5, 999, S(), 1, 1});
        break;
      case 3:
        w.push_back({5, S(), S(), -1, 1});
        break;
      case 4:
        w.push_back({5, S(), S(), 1, 0});
        break;
      case 5:
        if (!s.routes.empty())
          s.waiting[1000] = {{s.routes.begin()->first, 5, 1, 0}};
      }
    tick += uint32_t(r.below(12) ? 1 : 0);
    auto rep = run([&] { return stepTransit(nn, w, s, tick); });
    Dig e;
    e(rep.has_value(), s.lastTick, s.initialized, s.delivered, s.totalWait);
    if (rep) {
      for (auto &x : rep->stops)
        e(x.stop, x.waiting, x.oldest);
      e(rep->delivered, rep->boarded, rep->leftBehind);
      e.m(rep->lineLoadMilli);
    }
    for (auto &[i, g] : s.waiting) {
      e(i, g.size());
      for (auto &x : g)
        e(x.demand, x.units, x.since, x.leg);
    }
    for (auto &[i, x] : s.vehicles) {
      e(i.first, i.second, x.line, x.departure, x.stopIndex, x.nextArrival,
        x.onboard.size());
      for (auto &g : x.onboard)
        e(g.demand, g.units, g.since, g.leg);
    }
    for (auto &[i, x] : s.routes) {
      e(i, x.arrival);
      for (auto &l : x.legs)
        e(l.line, l.board, l.alight);
    }
    out(e);
    if (!rep)
      s = q;
  }
}
void quest(Rng &r, int size) {
  auto make = [&](uint32_t version) {
    QuestDefs d;
    int64_t id = 0;
    for (int i = 0; i < size; i++) {
      QuestDef q;
      q.id = id += r.one(6) ? 2 : 1;
      q.version = version;
      int64_t st = 0;
      for (int k = 1 + int(r.below(r.one(9) ? 30 : 4)); k > 0; k--) {
        QuestStage s;
        s.id = st += r.one(4) ? 2 : 1;
        int64_t o = 0;
        for (int j = int(r.below(4)); j > 0; j--)
          s.objectives.push_back({o += r.one(4) ? 2 : 1, 1 + r.below(6),
                                  1 + r.below(6), r.one(4)});
        if (r.one(4))
          std::reverse(s.objectives.begin(), s.objectives.end());
        s.timeLimitTicks = r.one(4) ? uint32_t(1 + r.below(20)) : 0;
        q.stages.push_back(s);
      }
      auto S = [&] {
        return r.one(4)
                   ? 0
                   : q.stages[size_t(r.below(int64_t(q.stages.size())))].id;
      };
      for (auto &s : q.stages) {
        s.nextStage = S();
        if (r.one(3))
          for (int j = 1 + int(r.below(3)); j > 0; j--)
            s.branches.push_back({1 + r.below(3), S()});
      }
      if (r.one(3))
        std::reverse(q.stages.begin(), q.stages.end());
      q.repeatable = r.one(2);
      q.canAbandon = r.below(4) != 0;
      q.fallbackStage = S();
      if (!d.empty() && r.one(3))
        q.prerequisites.push_back(
            std::next(d.begin(), r.below(int64_t(d.size())))->first);
      d[q.id] = q;
    }
    return d;
  };
  auto d = make(1);
  auto spoil = [&](QuestDefs &d) {
    auto &q = std::next(d.begin(), r.below(int64_t(d.size())))->second;
    auto &s = q.stages.back();
    switch (r.below(14)) {
    case 0:
      q.id = 0;
      break;
    case 1:
      q.version = 0;
      break;
    case 2:
      q.stages.clear();
      break;
    case 3:
      q.stages.push_back(q.stages[0]);
      break;
    case 4:
      s.id = 0;
      break;
    case 5:
      s.objectives.push_back({0, 1, 1});
      break;
    case 6:
      s.objectives.push_back({9, 0, 1});
      break;
    case 7:
      s.objectives.push_back({9, 1, 0});
      break;
    case 8:
      s.objectives.push_back({9, 1, 1});
      s.objectives.push_back({9, 1, 1});
      break;
    case 9:
      s.nextStage = 777;
      break;
    case 10:
      s.branches.push_back({0, 0});
      break;
    case 11:
      s.branches.push_back({1, 777});
      break;
    case 12:
      q.fallbackStage = 777;
      break;
    case 13:
      q.prerequisites.push_back(r.one(2) ? q.id : 777);
    }
  };
  {
    auto q = d;
    if (r.below(4))
      spoil(q);
    Dig e;
    e(valid(q));
    for (auto &[i, x] : q)
      e(valid(x));
    out(e);
  }
  QuestLog l;
  uint32_t tick = uint32_t(r.below(3));
  auto show = [&](Dig &e) {
    e(l.tracked, l.lastTick, l.initialized, l.journal.size());
    for (size_t i = l.journal.size() > 40 ? l.journal.size() - 40 : 0;
         i < l.journal.size(); i++) {
      auto &x = l.journal[i];
      e(x.tick, x.quest, x.stage, x.objective, x.value, x.kind);
    }
    for (auto &[i, p] : l.quests) {
      e(i, p.status, p.stage, p.version, p.stageStart, p.completions);
      e.m(p.counters);
    }
  };
  for (int k = 0; k < 40; k++) {
    std::vector<QuestCommand> c;
    for (int n = k ? int(r.below(4)) : size; n > 0; n--)
      c.push_back(
          {QuestCommandKind(r.below(3) ? (r.one(2) ? 0 : 3) : r.below(5)),
           std::next(d.begin(), r.below(int64_t(d.size())))->first,
           1 + r.below(3)});
    std::vector<QuestEvent> v;
    for (int n = int(r.below(6)); n > 0; n--)
      v.push_back({1 + r.below(7), r.below(4)});
    auto q = l;
    auto dd = d;
    if (r.one(20))
      switch (r.below(6)) {
      case 0:
        spoil(dd);
        break;
      case 1:
        c.push_back({QuestCommandKind(5), d.begin()->first});
        break;
      case 2:
        c.push_back({QuestCommandKind::Start, 777});
        break;
      case 3:
        l.quests[888] = {};
        break;
      case 4:
        if (!l.quests.empty())
          l.quests.begin()->second.stage = 555;
        break;
      case 5:
        v.push_back({1, -5});
      }
    tick += uint32_t(r.below(4));
    auto rep = run([&] { return stepQuests(dd, l, tick, c, v); });
    Dig e;
    e(rep.has_value());
    if (rep)
      for (auto &x : *rep)
        e(x.tick, x.quest, x.stage, x.objective, x.value, x.kind);
    show(e);
    out(e);
    if (!rep)
      l = q;
    if (k == 25) {
      auto d2 = make(2);
      if (r.one(3))
        for (auto &[i, x] : d2)
          if (r.one(2))
            x.version = 1;
      const bool ok = migrateQuests(d2, l, tick);
      Dig e;
      e(ok);
      show(e);
      out(e);
      if (ok)
        d = d2;
    }
  }
}
void heroes(Rng &r, int size) {
  DraftRules d;
  d.turnTicks = uint32_t(1 + r.below(4));
  for (int i = int(1 + r.below(10)); i > 0; i--)
    d.turns.push_back({int32_t(1 + r.below(2)), r.one(3)});
  for (int i = int(1 + r.below(14)); i > 0; i--)
    d.pool.insert(1 + r.below(20));
  {
    auto q = d;
    switch (r.below(7)) {
    case 0:
      q.turns.clear();
      break;
    case 1:
      q.turnTicks = 0;
      break;
    case 2:
      q.pool.clear();
      break;
    case 3:
      q.pool.insert(0);
      break;
    case 4:
      q.turns[0].team = 0;
    }
    Dig e;
    e(valid(q));
    out(e);
  }
  DraftState s;
  uint32_t tick = uint32_t(r.below(3));
  for (int k = 0; k < 16; k++) {
    std::vector<DraftAction> v;
    for (int n = int(r.below(4)); n > 0; n--)
      v.push_back({int32_t(1 + r.below(2)), 1 + r.below(20)});
    tick += uint32_t(r.below(3));
    auto dd = d;
    if (r.one(20))
      dd.turnTicks = 0;
    auto rep = stepDraft(dd, s, tick, v);
    Dig e;
    e(rep.has_value(), s.turn, s.turnStart, s.lastTick, s.done, s.initialized);
    if (rep)
      for (auto &x : *rep)
        e(x.team, x.hero);
    for (auto &[t, p] : s.picks) {
      e(t);
      for (auto x : p)
        e(x);
    }
    for (auto x : s.bans)
      e(x);
    out(e);
  }
  HeroMatchConfig c;
  c.slots = int32_t(1 + r.below(6));
  c.sellPercent = r.below(101);
  c.assistWindow = uint32_t(1 + r.below(10));
  c.recallTicks = uint32_t(1 + r.below(6));
  c.courierTicks = uint32_t(1 + r.below(5));
  c.respawnBase = uint32_t(r.below(5));
  c.respawnPerLevel = uint32_t(r.below(4));
  int64_t id = 0;
  for (int i = 0; i < 10; i++) {
    ShopItem x;
    x.id = id += r.one(4) ? 2 : 1;
    x.cost = r.below(200);
    if (i > 2)
      for (int k = int(r.below(4)); k > 0; k--)
        x.components.push_back(
            std::next(c.items.begin(), r.below(int64_t(c.items.size())))
                ->first);
    c.items[x.id] = x;
  }
  auto spoil = [&](HeroMatchConfig &q) {
    switch (r.below(7)) {
    case 0:
      q.slots = 0;
      break;
    case 1:
      q.slots = 33;
      break;
    case 2:
      q.sellPercent = 101;
      break;
    case 3:
      q.items[99] = {};
      break;
    case 4:
      q.items.begin()->second.cost = -1;
      break;
    case 5:
      q.items.begin()->second.components.push_back(777);
      break;
    case 6:
      q.items.begin()->second.components.push_back(q.items.begin()->first);
    }
  };
  {
    auto q = c;
    if (r.one(2))
      spoil(q);
    Dig e;
    e(valid(q));
    out(e);
  }
  HeroMatchState m;
  for (int i = 1; i <= size + 1; i++) {
    HeroRecord h;
    h.team = int32_t(1 + i % 2);
    h.gold = r.below(2000);
    h.level = int32_t(1 + r.below(30));
    m.heroes[i * (r.one(9) ? 1 : 1)] = h;
  }
  auto H = [&] {
    return std::next(m.heroes.begin(), r.below(int64_t(m.heroes.size())))
        ->first;
  };
  tick = 0;
  for (int k = 0; k < 40; k++) {
    std::vector<HeroCommand> v;
    for (int n = int(r.below(size * 2 + 1)); n > 0; n--) {
      HeroCommand x;
      x.kind = HeroCommandKind(r.one(2) ? r.below(8) : 4);
      x.hero = H();
      x.target = r.one(3) ? 100 + r.below(9) : H();
      x.item =
          std::next(c.items.begin(), r.below(int64_t(c.items.size())))->first;
      if (x.kind == HeroCommandKind::Sell && !m.heroes[x.hero].items.empty())
        x.item = m.heroes[x.hero].items[0];
      x.targetTeam = int32_t(1 + r.below(2));
      x.targetHealthMilli = r.below(1001);
      x.inShop = r.below(3) != 0;
      x.useCourier = r.one(3);
      v.push_back(x);
    }
    auto q = m;
    auto cc = c;
    if (r.one(16))
      switch (r.below(5)) {
      case 0:
        spoil(cc);
        break;
      case 1:
        v.push_back({HeroCommandKind(8), 1});
        break;
      case 2:
        v.push_back({HeroCommandKind::Buy, 888});
        break;
      case 3:
        m.deliveries.push_back({888, 1, 0});
        break;
      case 4:
        m.heroes[1].items = {888};
        v.push_back({HeroCommandKind::Sell, 1, 0, 888, 0, 0, true});
      }
    tick += uint32_t(r.below(6) ? 1 : 0);
    auto rep = run([&] { return stepHeroMatch(cc, m, tick, v); });
    Dig e;
    e(rep.has_value(), m.lastTick, m.initialized);
    if (rep)
      for (auto &x : *rep)
        e(x.kind, x.hero, x.other, x.value);
    for (auto &[i, h] : m.heroes) {
      e(i, h.team, h.level, h.gold, h.xp, h.kills, h.deaths, h.assists,
        h.lastHits, h.denies, h.streak, h.recallStart, h.respawnAt, h.recalling,
        h.dead);
      for (auto x : h.items)
        e(x);
    }
    for (auto &[a, g] : m.damageLog) {
      e(a, g.size());
      for (auto &[b, t] : g)
        e(b, t);
    }
    for (auto &x : m.deliveries)
      e(x.hero, x.item, x.arrives);
    out(e);
    if (!rep)
      m = q;
  }
}

int failed = 0;
template <class F> void check(const char *name, uint64_t expected, F f) {
  sum = 1469598103934665603ull;
  Rng r{77777};
  for (int i = 0; i < 60; i++)
    f(r, 1 + int(r.below(r.one(6) ? 20 : 5)));
  if (sum != expected) {
    std::printf("%s: %016llx instead of %016llx\n", name,
                (unsigned long long)sum, (unsigned long long)expected);
    failed++;
  }
}
} // namespace
int main() {
  check("social", 0x5c312011630b298aull, social);
  check("city", 0x5f85e106523da9f7ull, city);
  check("transit", 0x2cc13b826bab0d7dull, transit);
  check("quest", 0xd5ab85e5fdeadf75ull, quest);
  check("heroes", 0x86a22e88c3f82e03ull, heroes);
  std::printf("society: %d failed\n", failed);
  return failed;
}
