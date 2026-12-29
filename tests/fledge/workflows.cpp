// Jobs that wait for places (engine/fledge/workflows.fdg) through the headers
// of nemilib/process that call it. The digests are those of the C++ before the
// move.
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "nemilib/process/ProcessValidation.h"
#include <cstdio>
#include <cstring>
#include <optional>
#include <string>
using namespace nemi;
using namespace nemi::lib::process;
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
std::string fault;
// What was thrown is kept and told.
template <class F> auto ask(F f) {
  decltype(f()) r{};
  try {
    r = f();
  } catch (const std::exception &x) {
    r = {};
    fault = x.what();
  }
  return r;
}

void told(Dig &e) {
  for (char c : fault)
    e(int(c));
  fault.clear();
}
Scenario plan(Rng &r, int size, bool busy) {
  Scenario s;
  s.horizon = busy ? Time(2000) : 20 + r.below(300);
  const int n = 2 + int(r.below(size));
  const int keep = r.one(2) ? 1 + int(r.below(2)) : 0;
  std::vector<Id> ids;
  Id id = 0;
  for (int i = 0; i < n + keep; i++)
    ids.push_back(id += Id(r.one(9) ? 1 + r.below(r.one(9) ? 90000 : 40) : 1));
  for (int i = 0; i < n + keep; i++) {
    Pool p;
    p.id = ids[size_t(i)];
    p.capacity = uint32_t(1 + r.below(4));
    if (r.one(3)) {
      Time at = r.below(20) - 1;
      for (int k = int(r.below(5)); k > 0; k--) {
        at += 1 + r.below(s.horizon / 4);
        if (at < s.horizon)
          p.calendar.push_back({at, uint32_t(r.below(p.capacity + 1))});
      }
    }
    s.pools.push_back(p);
  }
  if (r.one(2))
    std::reverse(s.pools.begin(), s.pools.end());
  id = 0;
  const int m = int(r.below(size * 4 + 1)) + (busy ? size * 4 : 0);
  for (int i = 0; i < m; i++) {
    Job j;
    j.id = id += Id(1 + (r.one(5) ? r.below(9) : 0));
    j.arrival = r.one(3) ? 0 : r.below(s.horizon);
    j.priority = uint32_t(r.one(2) ? 0 : r.below(r.one(3) ? 101 : 3));
    for (int k = 1 + int(r.below(4)); k > 0; k--) {
      Step t;
      t.pool = ids[size_t(r.below(n))];
      t.duration = 1 + r.below(30);
      if (r.one(2))
        t.jitter = r.below(t.duration);
      for (int q = int(r.below(4)) - 1; q > 0; q--) {
        const Id x = ids[size_t(r.below(n))];
        if (x != t.pool &&
            std::find(t.additionalPools.begin(), t.additionalPools.end(), x) ==
                t.additionalPools.end())
          t.additionalPools.push_back(x);
      }
      if (r.one(9))
        t.sampleKey = uint32_t(100 + k);
      j.steps.push_back(t);
    }
    if (keep && r.one(2))
      j.retainedPools.push_back(ids[size_t(n + r.below(keep))]);
    s.jobs.push_back(j);
  }
  if (r.one(2))
    for (size_t i = s.jobs.size(); i > 1; i--)
      std::swap(s.jobs[i - 1], s.jobs[size_t(r.below(int64_t(i)))]);
  return s;
}
void spoil(Rng &r, Scenario &s) {
  if (s.jobs.empty()) {
    s.horizon = 0;
    return;
  }
  auto &p = s.pools[size_t(r.below(int64_t(s.pools.size())))];
  auto &j = s.jobs[size_t(r.below(int64_t(s.jobs.size())))];
  auto &t = j.steps[size_t(r.below(int64_t(j.steps.size())))];
  switch (r.below(24)) {
  case 0:
    s.horizon = r.one(2) ? -1 : maxTime + 1;
    break;
  case 1:
    p.id = 0;
    break;
  case 2:
    p.id = s.pools[0].id;
    break;
  case 3:
    p.capacity = 100001;
    break;
  case 4:
    p.capacity = 0;
    break;
  case 5:
    p.calendar.push_back({r.below(s.horizon + 9), 1});
    break;
  case 6:
    p.calendar = {{3, p.capacity + 1}};
    break;
  case 7:
    p.calendar = {{3, 1}, {3, 1}};
    break;
  case 8:
    j.id = 0;
    break;
  case 9:
    j.id = s.jobs[0].id;
    break;
  case 10:
    j.arrival = s.horizon;
    break;
  case 11:
    j.steps.clear();
    break;
  case 12:
    j.priority = 101;
    break;
  case 13:
    j.retainedPools.push_back(77777);
    break;
  case 14:
    j.retainedPools.push_back(t.pool);
    break;
  case 15: {
    const Id a = s.pools[0].id;
    j.retainedPools = {a, a};
  } break;
  case 16:
    t.pool = 77777;
    break;
  case 17:
    t.duration = 0;
    break;
  case 18:
    t.jitter = t.duration;
    break;
  case 19:
    t.additionalPools.push_back(t.pool);
    break;
  case 20:
    t.additionalPools.push_back(88888);
    break;
  case 21: {
    Step a = t;
    a.jitter = 1;
    a.duration = 2;
    a.sampleKey = 9;
    j.steps = {a, a};
  } break;
  case 22:
    t.duration = maxTime;
    t.jitter = 1;
    break;
  case 23:
    t.additionalPools.assign(17, p.id);
  }
}
void put(Dig &e, const Result &x) {
  e(x.completed, x.queued, x.inService, x.meanObservedWait, x.jobs.size(),
    x.pools.size());
  for (auto &j : x.jobs)
    e(j.id, j.state, j.observedWait, j.completedAt, j.priority);
  for (auto &p : x.pools)
    e(p.id, p.capacity, p.busyTime, p.maxQueue, p.queuedAtEnd, p.inServiceAtEnd,
      p.availableSlotTime, p.overCapacitySlotTime, p.availableAtEnd);
}
void once(Rng &r, int size) {
  for (int k = 0; k < 6; k++) {
    auto s = plan(r, size, r.one(2));
    if (r.one(4))
      spoil(r, s);
    const auto seed = uint64_t(r.next()) << 20;
    Dig e;
    auto v = ask([&] { return validate(s); });
    e(v);
    told(e);
    auto x = ask([&] { return run(s, seed); });
    put(e, x);
    told(e);
    out(e);
    if (s.jobs.size() && s.jobs[0].steps.size()) {
      Dig e2;
      const auto &t = s.jobs[0].steps[0];
      if (t.jitter > 0 && t.jitter <= t.duration)
        e2(sampledDuration(t, seed, s.jobs[0].id, size_t(k)));
      out(e2);
    }
  }
}
void pairs(Rng &r, int size) {
  auto a = plan(r, size, true), b = a;
  for (auto &p : b.pools)
    if (r.one(2)) {
      p.capacity += uint32_t(r.below(3));
      if (r.one(2))
        p.calendar.clear();
    }
  if (r.one(3))
    for (auto &j : b.jobs)
      j.steps[0].duration += r.below(5);
  if (r.one(9) && b.jobs.size())
    b.jobs[0].arrival = a.horizon - 1;
  if (r.one(20))
    b.horizon++;
  if (r.one(20))
    spoil(r, b);
  if (r.one(3))
    std::reverse(b.jobs.begin(), b.jobs.end());
  const auto repeats =
      uint32_t(r.one(20) ? r.one(2) ? 0 : 1001 : 1 + r.below(12));
  auto c = ask([&] { return compare(a, b, repeats, uint64_t(r.x)); });
  Dig e;
  e(c.runs.size(), c.meanWaitDelta, c.p05WaitDelta, c.p95WaitDelta,
    c.meanCompletedDelta);
  for (auto &x : c.runs)
    e(int64_t(x.seed), x.baselineWait, x.variantWait, x.baselineCompleted,
      x.variantCompleted);
  told(e);
  out(e);
}
void put(Dig &e, const HoldoutStats &h) {
  e(h.repeats, h.passed, h.completionFailures, h.waitFailures, h.groupFailures,
    h.elapsedFailures, h.worstCompleted, h.completedAcrossRuns, h.meanWait,
    h.p95MeanWait, h.meanElapsed, h.worstGroupMeanWait);
}
void search(Rng &r, int size) {
  auto s = plan(r, size, true);
  std::vector<PoolChoices> c;
  const int many =
      1 + int(r.below(std::min<int64_t>(3, int64_t(s.pools.size()))));
  for (int i = 0; i < many; i++) {
    PoolChoices d;
    d.pool = s.pools[size_t(i)].id;
    for (int k = 1 + int(r.below(4)); k > 0; k--) {
      PoolOption o;
      o.id = Id(k);
      o.pool = s.pools[size_t(i)];
      o.pool.capacity = uint32_t(1 + r.below(5));
      for (auto &q : o.pool.calendar)
        q.capacity = std::min(q.capacity, o.pool.capacity);
      if (r.one(3))
        o.pool.calendar = {{5, 0}, {9, 1}};
      o.cost = r.below(40);
      d.options.push_back(o);
    }
    c.push_back(d);
  }
  if (r.one(2))
    std::reverse(c.begin(), c.end());
  OptimizeLimits l;
  l.budget = 20 + r.below(100);
  l.fixedCost = r.below(20);
  l.minCompleted = uint32_t(r.below(int64_t(s.jobs.size()) / 2 + 1));
  l.repeats = uint32_t(1 + r.below(4));
  l.top = uint32_t(1 + r.below(7));
  l.seed = uint64_t(r.x);
  l.objective = Objective(r.below(3));
  if (r.one(2))
    l.maxMeanWait = r.below(300);
  if (r.one(3))
    l.maxGroupMeanWait = r.below(500);
  if (r.one(3))
    l.maxMeanElapsed = r.below(900);
  if (r.one(5))
    switch (r.below(14)) {
    case 0:
      l.budget = -1;
      break;
    case 1:
      l.repeats = 101;
      break;
    case 2:
      l.top = 0;
      break;
    case 3:
      l.objective = Objective(3);
      break;
    case 4:
      c[0].pool = 99999;
      break;
    case 5:
      c.push_back(c[0]);
      break;
    case 6:
      c[0].options.clear();
      break;
    case 7:
      c[0].options.push_back(c[0].options[0]);
      break;
    case 8:
      c[0].options[0].cost = -1;
      break;
    case 9:
      c[0].options[0].pool.id = 3;
      break;
    case 10:
      c[0].options[0].pool.calendar = {{5, 0}, {5, 0}};
      break;
    case 11: {
      auto o = c[0].options[0];
      for (auto &d : c) {
        d.options.clear();
        for (int i = 1; i <= 32; i++) {
          o.id = Id(i);
          o.pool.id = d.pool;
          d.options.push_back(o);
        }
      }
    } break;
    case 12:
      spoil(r, s);
      break;
    case 13:
      c.clear();
    }
  auto o = ask([&] { return optimize(s, c, l); });
  Dig e;
  e(o.combinations, o.evaluated, o.overBudget, o.infeasible, o.feasible,
    o.ranked.size());
  for (auto &x : o.ranked) {
    for (auto &[p, q] : x.selection)
      e(p, q);
    e(x.cost, x.completedAcrossRuns, x.worstCompleted, x.meanWait,
      x.worstMeanWait, x.worstGroupMeanWait, x.meanElapsed, x.worstMeanElapsed);
  }
  told(e);
  out(e);
  if (o.ranked.size() > 1) {
    Dig e;
    for (int w = 0; w < 3; w++)
      e(rankLess(o.ranked[0], o.ranked[1], Objective(w)),
        rankLess(o.ranked[1], o.ranked[0], Objective(w)));
    out(e);
  }
  HoldoutLimits h;
  h.repeats = uint32_t(1 + r.below(6));
  h.arrivalJitter = r.one(3) ? 0 : r.below(400);
  h.peakPermille = uint32_t(1000 + r.below(3001));
  if (r.one(9))
    switch (r.below(4)) {
    case 0:
      h.repeats = 0;
      break;
    case 1:
      h.arrivalJitter = -1;
      break;
    case 2:
      h.peakPermille = 999;
      break;
    case 3:
      l.minCompleted = 99999;
    }
  auto t = ask([&] { return validateCandidate(s, l, h); });
  Dig e2;
  put(e2, t.nominal);
  put(e2, t.peak);
  told(e2);
  out(e2);
  auto d = ask([&] { return holdoutDemand(s, h, l.seed, r.one(2)); });
  Dig e3;
  for (auto &j : d.jobs)
    e3(j.arrival);
  told(e3);
  out(e3);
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
  check("once", 0x381e97ac015710e3ull, 200, once);
  check("pairs", 0x21ab88b3b41c7d54ull, 200, pairs);
  check("search", 0x27811153986b9f7cull, 150, search);
  std::printf("workflows: %d failed\n", failed);
  return failed;
}
