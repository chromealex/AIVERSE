// Settlements, power grids and jobs (engine/toolkit/fledge/Colony.h, Tasks.h): random
// laws, towns, grids, plans and files, wrong ones among them. The digests come
// from the C++ that they took the place of.
#include "nemilib/mechanics/Colony.h"
#include "engine/core/Random.h"
#include "engine/data/Json.h"
#include "nemilib/bots/ColonyPlannerData.h"
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::bots;

namespace {
uint64_t sum = 0;
const char *const LAWS =
    R"~({"restNeed":2,"needs":[{"id":1,"decayPerTick":25,"initial":80000,"lowAt":40000,"criticalAt":12000,"mood":[{"below":12000,"mood":-40000},{"below":40000,"mood":-12000}]},{"id":2,"decayPerTick":40,"initial":90000,"lowAt":30000,"criticalAt":8000,"recoveredAt":95000,"mood":[{"below":8000,"mood":-30000},{"below":30000,"mood":-8000}]},{"id":3,"decayPerTick":10,"initial":70000,"lowAt":30000,"criticalAt":0,"mood":[{"below":30000,"mood":-10000},{"below":100001,"mood":5000}]}],"restores":[{"activity":"sleeping","need":2,"perTick":120},{"activity":"leisure","need":3,"perTick":90}],"meals":[{"resource":3,"need":1,"amount":50000,"ticks":20},{"resource":1,"need":1,"amount":15000,"ticks":10}],"workTypes":[{"id":1,"defaultPriority":2},{"id":2,"defaultPriority":3},{"id":3,"defaultPriority":3},{"id":4,"defaultPriority":3},{"id":5,"defaultPriority":0},{"id":6,"defaultPriority":4}],"recipes":[{"id":1,"workstationType":1,"workType":1,"work":40,"inputs":[[1,2]],"outputs":[[3,1]]}],"blueprints":[{"id":1,"workType":3,"work":400,"workstationType":1,"needsPower":true,"cost":[[2,25]]},{"id":2,"workType":3,"work":300,"cost":[[2,30]]}],"gathers":[{"id":1,"workType":4,"resource":1,"yield":6,"work":70},{"id":2,"workType":4,"resource":2,"yield":8,"work":90},{"id":3,"workType":5,"resource":1,"yield":10,"work":150}],"hauls":[{"id":1,"from":1,"to":2,"resource":1,"keep":200,"batch":10,"work":25,"workType":2},{"id":2,"from":1,"to":2,"resource":2,"keep":200,"batch":10,"work":25,"workType":2}],"alerts":[{"id":1,"workType":6,"priority":1000,"workPerSeverity":60,"mood":-6000,"preempt":true,"ignoreSchedule":true}]})~";
const char *const GRID =
    R"~({"restoreDelayTicks":50,"nodes":[{"id":1,"kind":"producer","output":60},{"id":2,"kind":"producer","output":80},{"id":3,"kind":"storage","capacity":4000,"rate":60,"charge":2000},{"id":4,"kind":"conduit"},{"id":10,"kind":"consumer","demand":70,"priority":10},{"id":11,"kind":"consumer","demand":25,"priority":9},{"id":12,"kind":"consumer","demand":20,"priority":1},{"id":50,"kind":"consumer","demand":40,"priority":8},{"id":20,"medium":2,"kind":"producer","output":30},{"id":21,"medium":2,"kind":"storage","capacity":3000,"rate":30,"charge":1500},{"id":22,"medium":2,"kind":"consumer","demand":12,"priority":5}],"links":[[1,4],[2,4],[3,4],[4,10],[4,11],[4,12],[4,50],[20,21],[21,22]]})~";
const char *const PLAN =
    R"~({"intervalTicks":50,"maxCommands":6,"rules":[{"id":1,"priority":100,"action":"priority","ref":6,"value":1,"when":[{"metric":"alerts","below":false,"threshold":1}]},{"id":2,"priority":99,"action":"priority","ref":6,"value":4,"when":[{"metric":"alerts","below":true,"threshold":1}]},{"id":3,"priority":90,"action":"build","ref":2,"stockpile":2,"cooldownTicks":1200,"when":[{"metric":"powerDeficit","below":false,"threshold":1},{"metric":"custom","ref":1,"below":true,"threshold":2}]},{"id":4,"priority":80,"action":"bill","ref":1,"value":40},{"id":5,"priority":75,"action":"gather","ref":1,"stockpile":1,"maxOpen":3,"when":[{"metric":"stockPerColonist","ref":1,"below":true,"threshold":4000}]},{"id":6,"priority":74,"action":"priority","ref":5,"value":3,"when":[{"metric":"stockPerColonist","ref":1,"below":true,"threshold":5000}]},{"id":7,"priority":73,"action":"gather","ref":3,"stockpile":1,"maxOpen":1,"cooldownTicks":600,"when":[{"metric":"stockPerColonist","ref":1,"below":true,"threshold":5000}]},{"id":8,"priority":60,"action":"gather","ref":2,"stockpile":1,"maxOpen":2,"when":[{"metric":"stock","ref":2,"below":true,"threshold":80}]},{"id":9,"priority":50,"action":"build","ref":1,"stockpile":2,"cooldownTicks":2400,"when":[{"metric":"structures","ref":1,"below":true,"threshold":2},{"metric":"colonists","below":false,"threshold":8},{"metric":"stock","ref":2,"below":false,"threshold":40}]}]})~";
struct H {
  uint64_t v = 1469598103934665603ull;
  void a(uint64_t x) {
    v = (v ^ x) * 1099511628211ull;
    v ^= v >> 29;
  }
  void a(const std::string &s) {
    a(s.size());
    for (unsigned char c : s)
      a(c);
  }
};
int R(Random &r, int a, int b) { return a + int(r.below(uint32_t(b - a + 1))); }
systems::Quantities quant(Random &r, int most, int res, int amount) {
  systems::Quantities q;
  for (int k = R(r, most > 1 ? 0 : 1, most); k > 0; --k) {
    int id = R(r, 1, res);
    q[id] = R(r, 1, amount);
  }
  return q;
}
ColonyDefs defs(Random &r, int c) {
  ColonyDefs d;
  auto &g = d.config;
  g.ticksPerHour = R(r, 1, 12);
  g.moodBase = R(r, -20000, 20000);
  if (R(r, 0, 1)) {
    g.breakAt = -R(r, 20000, 90000);
    g.lowAt = -R(r, 1000, 19000);
    g.highAt = R(r, 1000, 60000);
  }
  g.breakTicks = R(r, 1, 40);
  g.lowSpeedMilli = R(r, 0, 1000);
  g.highSpeedMilli = R(r, 1000, 3000);
  g.maxResponseJobs = R(r, 1, 20);
  int gap = c % 4 == 0 ? 7 : 1, nn = R(r, 1, 4);
  for (int i = 1; i <= nn; ++i) {
    ColonyNeedDef n;
    n.id = i * gap;
    n.decayPerTick = R(r, 0, 3000);
    n.initial = R(r, 0, 100000);
    n.criticalAt = R(r, 0, 30000);
    n.lowAt = n.criticalAt + R(r, 0, 30000);
    n.recoveredAt = n.lowAt + R(r, 0, 100000 - int(n.lowAt));
    int64_t b = 0;
    for (int k = R(r, 0, 3); k > 0; --k) {
      b += R(r, 1, 30000);
      n.mood.push_back({b, R(r, -60000, 20000)});
    }
    d.needs[n.id] = n;
  }
  for (int k = R(r, 0, 4); k > 0; --k)
    d.restores.push_back(
        {ColonyActivity(R(r, 1, 3)), R(r, 1, nn) * gap, R(r, 1, 9000)});
  for (int k = R(r, 0, 3); k > 0; --k)
    d.meals.push_back(
        {R(r, 1, 6), R(r, 1, nn) * gap, R(r, 1, 70000), R(r, 1, 10)});
  if (R(r, 0, 3))
    d.restNeed = R(r, 1, nn) * gap;
  int w = R(r, 1, 6);
  for (int i = 1; i <= w; ++i)
    d.workTypes[i * gap] = {i * gap, R(r, 0, 4)};
  auto W = [&] { return int64_t(R(r, 1, w) * gap); };
  for (int k = R(r, 0, 5); k > 0; --k) {
    auto q = quant(r, 3, 6, 3);
    auto o = quant(r, 3, 6, 3);
    if (o.empty())
      o[R(r, 1, 6)] = 1;
    d.recipes[k * gap] = {k * gap, R(r, 1, 3), W(), R(r, 1, 30), q, o};
  }
  for (int k = R(r, 0, 3); k > 0; --k) {
    auto q = quant(r, 3, 6, 6);
    auto t = W();
    d.blueprints[k * gap] = {k * gap,         t, R(r, 1, 40), R(r, 0, 3),
                             R(r, 0, 1) == 1, q};
  }
  for (int k = R(r, 0, 4); k > 0; --k) {
    auto t = W();
    d.gathers[k * gap] = {k * gap, t, R(r, 1, 6), R(r, 1, 9), R(r, 1, 20)};
  }
  for (int k = R(r, 0, 4); k > 0; --k) {
    auto t = W();
    int f = R(r, 1, 3), o = f % 3 + 1;
    d.hauls[k * gap] = {k * gap,     f,           o,           R(r, 1, 6),
                        R(r, 1, 40), R(r, 1, 12), R(r, 1, 15), t};
  }
  for (int k = R(r, 0, 3); k > 0; --k) {
    auto t = W();
    bool a = R(r, 0, 1), b = R(r, 0, 1);
    d.alerts[k * gap] = {
        k * gap, t, R(r, -100, 1000), R(r, 1, 9), R(r, -20000, 5000), a, b};
  }
  return d;
}
void breakDefs(Random &r, ColonyDefs &d) {
  switch (R(r, 0, 15)) {
  case 0:
    d.config.ticksPerHour = 0;
    break;
  case 1:
    d.config.lowAt = d.config.highAt;
    break;
  case 2:
    d.config.breakTicks = 0;
    break;
  case 3:
    d.config.lowSpeedMilli = -1;
    break;
  case 4:
    d.needs.begin()->second.id++;
    break;
  case 5:
    d.needs.begin()->second.lowAt = 100001;
    break;
  case 6:
    d.restNeed = 99;
    break;
  case 7:
    d.restores.push_back({ColonyActivity::Idle, d.needs.begin()->first, 3});
    break;
  case 8:
    d.meals.push_back({1, 55, 3, 1});
    break;
  case 9:
    d.workTypes.begin()->second.defaultPriority = 5;
    break;
  case 10:
    if (d.recipes.size())
      d.recipes.begin()->second.outputs.clear();
    break;
  case 11:
    if (d.blueprints.size())
      d.blueprints.begin()->second.cost[3] = -1;
    break;
  case 12:
    if (d.gathers.size())
      d.gathers.begin()->second.workType = 77;
    break;
  case 13:
    if (d.hauls.size())
      d.hauls.begin()->second.keep = 0;
    break;
  case 14:
    if (d.alerts.size())
      d.alerts.begin()->second.priority = 1000001;
    break;
  case 15:
    d.needs.begin()->second.mood = {{5, 1}, {5, 2}};
    break;
  }
}
template <class M> int64_t key(Random &r, const M &m, int other) {
  if (m.empty() || R(r, 0, 20) == 0)
    return R(r, 0, other);
  auto it = m.begin();
  std::advance(it, r.below(uint32_t(m.size())));
  return it->first;
}
ColonyState start(Random &r, const ColonyDefs &d, int folk, int gap) {
  ColonyState s;
  for (int i = 1; i <= 3; ++i) {
    auto q = quant(r, 6, 6, 60);
    int cap = R(r, 0, 2) ? 0 : R(r, 20, 300);
    colonyAddStockpile(s, i, cap, q);
  }
  for (int k = R(r, 1, 5 + folk / 4); k > 0; --k) {
    int a = R(r, 1, 200), b = R(r, 1, 3), c = R(r, 1, 3);
    colonyAddWorkstation(s, a, b, c, R(r, 0, 1));
  }
  for (int i = 1; i <= folk; ++i) {
    int a = R(r, -1, 24), b = R(r, -1, 24), c = R(r, -1, 24), e = R(r, -1, 24);
    auto sc = colonySchedule(a, b, c, e);
    int id = i * gap;
    colonyAddColonist(d, s, id, sc);
    auto &x = s.colonists.at(id);
    for (int k = R(r, 0, 4); k > 0; --k) {
      int64_t w = key(r, d.workTypes, 9) + 0;
      if (w > 0)
        x.priorities[w] = R(r, 0, 4);
    }
    for (int k = R(r, 0, 4); k > 0; --k) {
      int64_t w = key(r, d.workTypes, 9);
      if (w > 0)
        x.skills[w] = R(r, 0, 9) ? R(r, 200, 3000) : 0;
    }
  }
  return s;
}
ColonyInput input(Random &r, const ColonyDefs &d, const ColonyState &s,
                  int64_t &seq) {
  ColonyInput in;
  for (int k = R(r, -3, 4); k > 0; --k) {
    ColonyCommand c;
    c.seq = R(r, 0, 30) ? ++seq : R(r, 0, int(seq));
    c.kind = ColonyCommandKind(R(r, 0, 6));
    c.colonist = key(r, s.colonists, 50);
    c.stockpile = R(r, 0, 30) ? R(r, 1, 3) : R(r, 0, 5);
    switch (c.kind) {
    case ColonyCommandKind::SetPriority:
      c.ref = key(r, d.workTypes, 9);
      c.value = R(r, 0, 4);
      break;
    case ColonyCommandKind::SetSchedule:
      c.target = R(r, 0, 24);
      c.value = R(r, 0, 3);
      break;
    case ColonyCommandKind::SetBill:
      c.target = key(r, s.workstations, 9);
      c.ref = key(r, d.recipes, 9);
      c.value = R(r, 0, 1) ? R(r, 0, 60) : 0;
      break;
    case ColonyCommandKind::ClearBill:
      c.target = key(r, s.workstations, 9);
      break;
    case ColonyCommandKind::OrderBuild:
      c.ref = key(r, d.blueprints, 9);
      break;
    case ColonyCommandKind::OrderGather:
      c.ref = key(r, d.gathers, 9);
      c.target = R(r, 1, 5);
      break;
    case ColonyCommandKind::CancelJob:
      c.target = key(r, s.jobs, 9);
      break;
    }
    in.commands.push_back(c);
  }
  if (d.alerts.size() && R(r, 0, 25) == 0) {
    auto k = d.alerts.begin();
    std::advance(k, r.below(uint32_t(d.alerts.size())));
    in.raise.push_back({k->first, R(r, 0, 9), R(r, 1, 8)});
  }
  if (s.alerts.size() && R(r, 0, 20) == 0)
    in.clear.push_back(key(r, s.alerts, 9));
  for (int k = R(r, -2, 3); k > 0; --k) {
    in.moodModifiers[s.colonists.begin()->first] = R(r, -90000, 50000);
    auto q = key(r, s.colonists, 0);
    if (q)
      in.moodModifiers[q] = R(r, -90000, 50000);
  }
  if (R(r, 0, 12) == 0) {
    auto q = key(r, s.colonists, 0);
    if (q)
      in.incapacitated[q] = R(r, 0, 1);
  }
  if (R(r, 0, 3) == 0)
    for (auto &[id, c] : s.colonists)
      if (c.incapacitated)
        in.incapacitated[id] = false;
  for (auto &[id, w] : s.workstations)
    if (R(r, 0, 4) == 0)
      in.unpowered.push_back(id);
  for (int n = 1; n < 5; ++n)
    if (R(r, 0, 3))
      in.gatherAvailable[n] = R(r, 0, 30);
  return in;
}
template <class D> std::string bytes(const D &x) {
  auto c = x;
  std::string b;
  Archive a(&b);
  io(a, c);
  return b;
}
void breakState(Random &r, ColonyState &s) {
  auto &c = s.colonists.begin()->second;
  auto &p = s.stockpiles.begin()->second;
  switch (R(r, 0, 17)) {
  case 0:
    c.id++;
    break;
  case 1:
    c.mood = 100001;
    break;
  case 2:
    c.job = 99999;
    break;
  case 3:
    c.priorities[1] = 5;
    break;
  case 4:
    c.schedule[R(r, 0, 23)] = ColonyBlock(4);
    break;
  case 5:
    p.stock[1] = 0;
    break;
  case 6:
    p.reserved.tickets[9999] = {1, {{1, 1}}};
    break;
  case 7:
    p.capacity = -1;
    break;
  case 8:
    if (s.workstations.size())
      s.workstations.begin()->second.stockpile = 9;
    break;
  case 9:
    s.nextJob = 0;
    break;
  case 10:
    if (s.jobs.size())
      s.jobs.begin()->second.work = 0;
    break;
  case 11:
    if (s.jobs.size())
      s.jobs.begin()->second.task.status = TaskStatus::Done;
    break;
  case 12:
    if (s.jobs.size())
      s.jobs.rbegin()->second.task.worker += 1;
    break;
  case 13:
    s.lastTick = -1;
    break;
  case 14:
    s.alerts[s.nextAlert] = {};
    break;
  case 15:
    c.skills[3] = 100001;
    break;
  case 16:
    c.busyUntil = -1;
    break;
  case 17:
    c.needs[c.needs.begin()->first] = 100001;
    break;
  }
}
ColonyPlannerConfig planner(Random &r, const ColonyDefs &d) {
  ColonyPlannerConfig c;
  c.intervalTicks = R(r, 1, 5);
  c.maxCommands = R(r, 1, 6);
  for (int k = R(r, 1, 9); k > 0; --k) {
    ColonyPlanRule u;
    u.id = k * 3;
    u.priority = R(r, 0, 3);
    u.action = ColonyPlanAction(R(r, 0, 3));
    u.stockpile = R(r, 1, 3);
    u.maxOpen = R(r, 1, 3);
    u.cooldownTicks = R(r, 0, 1) ? R(r, 1, 30) : 0;
    if (u.action == ColonyPlanAction::Build) {
      if (d.blueprints.empty())
        continue;
      u.ref = d.blueprints.begin()->first;
    }
    if (u.action == ColonyPlanAction::Bill) {
      if (d.recipes.empty())
        continue;
      u.ref = d.recipes.rbegin()->first;
      u.value = R(r, 0, 30);
    }
    if (u.action == ColonyPlanAction::Gather) {
      if (d.gathers.empty())
        continue;
      u.ref = d.gathers.begin()->first;
    }
    if (u.action == ColonyPlanAction::Priority) {
      u.ref = d.workTypes.begin()->first;
      u.value = R(r, 0, 4);
    }
    for (int q = R(r, 0, 3); q > 0; --q) {
      auto m = ColonyPlanMetric(R(r, 0, 9));
      int f = m == ColonyPlanMetric::NeedLow ? int(d.needs.begin()->first)
                                             : R(r, 0, 6);
      bool b = R(r, 0, 1);
      u.when.push_back({m, f, b,
                        m == ColonyPlanMetric::StockPerColonist ? R(r, 0, 9000)
                                                                : R(r, 0, 20)});
    }
    c.rules.push_back(u);
  }
  return c;
}
void colony(int c) {
  Random r(c, 31);
  H h;
  int gap = c % 4 == 0 ? 7 : 1;
  auto d = defs(r, c);
  h.a(colonyDefsError(d));
  h.a(valid(d));
  h.a(colonyDefsHash(d));
  auto bad = d;
  breakDefs(r, bad);
  h.a(colonyDefsError(bad));
  int folk = c % 10 == 0 ? R(r, 30, 80) : R(r, 1, 12);
  auto s = start(r, d, folk, gap);
  int64_t seq = 0;
  auto pc = planner(r, d);
  h.a(colonyPlannerError(pc, d));
  ColonyPlannerState ps;
  int64_t t = R(r, 0, 3);
  for (int k = 0; k < (c % 10 ? 120 : 40); ++k) {
    t += R(r, 0, 8) ? 1 : R(r, 1, 9);
    auto in = input(r, d, s, seq);
    ColonyPlannerFacts f;
    f.powerDeficit = R(r, 0, 9);
    f.cold = R(r, 0, 4);
    for (int q = R(r, 0, 4); q > 0; --q)
      f.gatherNodes.push_back({R(r, 1, 4) * gap, R(r, 1, 4), R(r, 0, 20)});
    f.custom[2] = R(r, 0, 9);
    auto plan = planColony(pc, d, s, f, ps, t);
    h.a(bool(plan));
    if (plan) {
      for (auto x : plan->fired)
        h.a(x);
      for (auto &x : plan->commands) {
        for (int64_t v : {x.seq, int64_t(x.kind), x.colonist, x.target, x.ref,
                          x.value, x.stockpile})
          h.a(v);
        if (k % 2) {
          x.seq = ++seq;
          in.commands.push_back(x);
        }
      }
    }
    h.a(colonyPlannerHash(ps));
    if (k % 7 == 0)
      for (int m = 0; m < 10; ++m)
        h.a(colonyPlanMetric(d, s, f, {ColonyPlanMetric(m), R(r, 0, 6)}));
    for (auto &x : in.commands)
      h.a(colonyCommandValid(x));
    auto rep = stepColony(d, s, t, in);
    h.a(bool(rep));
    if (rep)
      h.a(colonyHash(*rep));
    h.a(colonyHash(s));
    if (k % 10 == 0) {
      h.a(valid(s));
      auto x = s;
      breakState(r, x);
      h.a(valid(x));
      h.a(valid(x.colonists.begin()->second));
      auto y = stepColony(d, x, t + 1, {});
      h.a(bool(y));
    }
    if (R(r, 0, 60) == 0 && s.colonists.size() > 1) {
      colonyRemoveColonist(s, key(r, s.colonists, 9));
      h.a(colonyHash(s));
    }
  }
  h.a(bool(stepColony(d, s, t, {})));
  auto in = ColonyInput{};
  in.moodModifiers[98765] = 1;
  h.a(bool(stepColony(d, s, t + 1, in)));
  h.a(bool(stepColony(bad, s, t + 1, {})));
  sum = (sum ^ h.v) * 1099511628211ull;
}
void power(int c) {
  Random r(c, 32);
  H h;
  PowerGridState s;
  s.restoreDelayTicks = R(r, 0, 6);
  int n = c % 8 ? R(r, 1, 14) : R(r, 50, 600);
  std::vector<int64_t> ids;
  for (int i = 0; i < n; ++i) {
    PowerNode a;
    a.id = c % 3 ? i + 1 : R(r, 1, 5000);
    a.medium = R(r, 1, 2);
    a.kind = PowerNodeKind(R(r, 0, 3));
    a.output = R(r, 0, 120);
    a.demand = R(r, 0, 50);
    a.priority = R(r, -2, 3);
    a.capacity = R(r, 0, 200);
    a.rate = R(r, 0, 40);
    a.charge = R(r, 0, int(a.capacity) + (R(r, 0, 30) == 0));
    a.enabled = R(r, 0, 9) != 0;
    h.a(valid(a));
    h.a(powerAddNode(s, a));
    ids.push_back(a.id);
  }
  for (int k = 0; k < n * 3 / 2; ++k) {
    auto a = ids[r.below(uint32_t(n))];
    auto b = ids[r.below(uint32_t(n))];
    if (c % 8 == 0)
      b = ids[std::min(n - 1,
                       int(&*std::find(ids.begin(), ids.end(), a) - &ids[0]) +
                           R(r, 1, 3))];
    h.a(powerLink(s, a, b));
  }
  h.a(valid(s));
  h.a(powerHash(s));
  for (auto &v : powerComponents(s)) {
    h.a(v.size());
    for (auto x : v)
      h.a(x);
  }
  int64_t t = 0;
  for (int k = 0; k < 25; ++k) {
    t += R(r, 0, 5) ? 1 : 0;
    PowerInput in;
    for (int q = R(r, 0, 4); q > 0; --q) {
      auto a = ids[r.below(uint32_t(n))];
      in.outputMilli[a] = R(r, 0, 1500);
    }
    if (R(r, 0, 3) == 0) {
      auto a = ids[r.below(uint32_t(n))];
      in.enabled[a] = R(r, 0, 1);
    }
    if (R(r, 0, 40) == 0)
      in.enabled[6000] = true;
    if (R(r, 0, 40) == 0)
      in.outputMilli[ids[0]] = 100001;
    auto p = stepPower(s, t, in);
    h.a(bool(p));
    if (p)
      h.a(colonyHash(*p));
    h.a(powerHash(s));
    if (k == 12) {
      h.a(powerRemoveNode(s, ids[0]));
      if (s.links.size()) {
        auto l = s.links[0];
        h.a(powerUnlink(s, l.second, l.first));
      }
    }
  }
  auto x = s;
  if (x.links.size()) {
    x.links.push_back(x.links[0]);
    h.a(valid(x));
  }
  x = s;
  if (x.nodes.size()) {
    x.nodes.begin()->second.id++;
    h.a(valid(x));
  }
  x = s;
  x.links.push_back({9000, 9001});
  h.a(valid(x));
  sum = (sum ^ h.v) * 1099511628211ull;
}
template <class F> void fault(H &h, F f) {
  try {
    f();
    h.a(1);
  } catch (const JsonError &e) {
    h.a(std::string(e.what()));
  }
}
void tasks(int c) {
  Random r(c, 33);
  H h;
  std::vector<Task> v;
  for (int i = R(r, 0, 9); i > 0; --i)
    v.push_back({i * 2, R(r, 0, 3), 0, TaskStatus::Pending});
  for (int k = 0; k < 40; ++k) {
    int w = R(r, 0, 4);
    auto put = [&](std::optional<size_t> x) { h.a(x ? *x + 1 : 0); };
    switch (R(r, 0, 3)) {
    case 0:
      put(claim(std::span<Task>(v), w));
      break;
    case 1: {
      int m = R(r, 1, 4);
      put(claim(std::span<Task>(v), w,
                [&](const Task &t) { return t.id % m != 0; }));
      break;
    }
    case 2:
      releaseWorker(v, w);
      break;
    case 3:
      if (v.size())
        h.a(finish(v[r.below(uint32_t(v.size()))], w));
    }
    for (auto &t : v) {
      h.a(t.worker);
      h.a(uint64_t(t.status));
    }
  }
  sum = (sum ^ h.v) * 1099511628211ull;
}
void files(int c) {
  Random r(c, 34);
  H h;
  static const std::string src[3] = {LAWS, GRID, PLAN};
  static ColonyDefs good = readColonyDefinitions(Json::parse(src[0]));
  int w = c % 3;
  auto t = src[w];
  if (c >= 3)
    for (int k = R(r, 1, 2); k > 0; --k) {
      size_t at = r.below(uint32_t(t.size()));
      if (R(r, 0, 1)) {
        while (at < t.size() && !isdigit((unsigned char)t[at]))
          at++;
        if (at < t.size()) {
          static const char *n[] = {"-1",    "0",   "5",    "2000000",
                                    "\"a\"", "1.5", "true", "[]"};
          t.replace(at, 1, n[R(r, 0, 7)]);
        }
      } else {
        at = t.find('"', at);
        if (at != std::string::npos && at + 2 < t.size())
          t[at + 1] = char('a' + R(r, 0, 25));
      }
    }
  for (size_t i = 1; i + 1 < t.size(); ++i)
    if (t[i] == '0' && isdigit((unsigned char)t[i + 1]) &&
        !isdigit((unsigned char)t[i - 1]) && t[i - 1] != '.')
      return; // not a number in JSON
  std::optional<Json> j;
  try {
    j = Json::parse(t);
  } catch (...) {
  }
  if (!j) {
    return;
  }
  if (w == 0)
    fault(h, [&] {
      auto d = readColonyDefinitions(*j);
      h.a(colonyDefsHash(d));
    });
  if (w == 1)
    fault(h, [&] {
      auto d = readPowerGrid(*j);
      h.a(powerHash(d));
    });
  if (w == 2)
    fault(h, [&] {
      auto d = readColonyPlanner(*j, good);
      h.a(d.intervalTicks);
      h.a(d.maxCommands);
      for (auto &u : d.rules) {
        for (int64_t v : {u.id, u.priority, int64_t(u.action), u.ref, u.value,
                          u.stockpile, u.maxOpen, u.cooldownTicks})
          h.a(v);
        for (auto &x : u.when)
          for (int64_t v :
               {int64_t(x.metric), x.ref, int64_t(x.below), x.threshold})
            h.a(v);
      }
    });
  sum = (sum ^ h.v) * 1099511628211ull;
}

struct Part {
  const char *name;
  void (*run)(int);
  int cases;
  uint64_t expected;
};
const Part parts[] = {{"towns", colony, 60, 0x2c541320bb10b9fbull},
                      {"grids", power, 120, 0xbbfeee23a21cf416ull},
                      {"jobs", tasks, 200, 0xe58635e4622b702bull},
                      {"files", files, 300, 0xeb6e60d065914f85ull}};
} // namespace

int main() {
  int failures = 0;
  for (const Part &part : parts) {
    sum = 14695981039346656037ull;
    for (int i = 0; i < part.cases; ++i)
      part.run(i);
    if (sum == part.expected)
      continue;
    std::printf("%s: 0x%llxull\n", part.name,
                static_cast<unsigned long long>(sum));
    ++failures;
  }
  if (!failures)
    std::puts("colony: ok");
  return failures;
}
