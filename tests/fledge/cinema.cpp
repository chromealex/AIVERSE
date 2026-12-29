// Clocks, keys to press, runs of cutscenes and their files (time_domains,
// quick_events, scene_rules, scene_runs, scene_file). The digests are those of
// the C++ before the move.
#include "engine/core/Fixed.h"
#include "engine/core/FixedMath.h"
#include "engine/data/Json.h"
#include "nemilib/mechanics/Cinematic.h"
#include "nemilib/mechanics/CinematicData.h"
#include "nemilib/mechanics/CinematicPersistence.h"
#include <cstdio>
#include <cstring>
#include <optional>
#include <string>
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
uint64_t sum = 0;
void out(uint64_t h, const std::string &t = "") {
  sum = (sum ^ h) * 1099511628211ull;
  for (char c : t)
    sum = (sum ^ uint8_t(c)) * 1099511628211ull;
}
TimeRatio ratio(Rng &r) {
  static const int64_t d[] = {1, 1, 1, 2, 3, 4, 5, 7, 16, 720720, 17};
  const int64_t den = d[r.below(r.one(30) ? 11 : 10)];
  return {r.one(50) ? -1 : r.below(den * (r.one(30) ? 17 : 3) + 1), den};
}
TimeConfig clocks(Rng &r) {
  auto c = defaultTimeConfig();
  if (r.one(2))
    return c;
  if (r.one(3))
    c.domains.clear();
  int64_t id = 5;
  for (int n = 1 + int(r.below(r.one(40) ? 40 : 6)); n > 0; n--) {
    TimeDomainDef d;
    d.id = id += 1 + r.below(4);
    if (!c.domains.empty() && r.one(2)) {
      auto it = c.domains.begin();
      std::advance(it, r.below(int64_t(c.domains.size())));
      d.parent = it->first;
    }
    if (r.one(80))
      d.parent = id + r.below(3);
    d.base = ratio(r);
    d.name = std::string(size_t(r.below(r.one(40) ? 80 : 9)), 'n');
    auto k = d.id;
    if (r.one(90))
      d.id++;
    c.domains[k] = d;
  }
  return c;
}
int64_t someClock(Rng &r, const TimeConfig &c) {
  if (c.domains.empty() || r.one(60))
    return 77;
  auto it = c.domains.begin();
  std::advance(it, r.below(int64_t(c.domains.size())));
  return it->first;
}
TimeRequest ask(Rng &r, const TimeConfig &c) {
  TimeRequest q;
  q.tag = r.below(4) - (r.one(90) ? 1 : 0);
  q.domain = someClock(r, c);
  q.scale = ratio(r);
  q.priority = int32_t(r.below(5) - 2) * (r.one(60) ? 1000000 : 1);
  q.duration = uint32_t(r.one(3) ? 0 : r.below(r.one(80) ? 20000000 : 12));
  q.blend = TimeBlend(r.below(r.one(80) ? 3 : 2));
  return q;
}
void times(Rng &r, int size) {
  auto c = clocks(r);
  out(0, timeConfigError(c));
  TimeState s;
  uint32_t tick = uint32_t(r.below(5));
  for (int k = 0; k < size * 4; k++) {
    TimeInput in;
    for (int n = int(r.below(4)) - 1; n > 0; n--)
      in.add.push_back(ask(r, c));
    if (r.one(150)) {
      const auto who = someClock(r, c);
      const auto n = size_t(200 + r.below(80));
      in.add.resize(n, slowMotion(who, {1, 2}, uint32_t(r.below(4))));
    }
    for (int n = int(r.below(4)) - 2; n > 0; n--)
      in.cancel.push_back(1 + r.below(s.nextRequest));
    if (r.one(6))
      in.cancelTags.push_back(r.below(4));
    if (!in.add.empty())
      out(validRequest(c, in.add[0]));
    auto t = stepTime(c, s, tick, in);
    out(t ? cinematicHash(*t) : 1, "");
    out(cinematicHash(s));
    if (r.one(5))
      out(uint64_t(valid(s)) + 2 * compatible(c, s));
    if (r.one(60) && !s.clocks.empty()) {
      auto b = s;
      switch (r.below(8)) {
      case 0:
        b.nextRequest = 0;
        break;
      case 1:
        b.clocks.begin()->second.accumulator = -1;
        break;
      case 2:
        b.clocks.begin()->second.units = 17 * kTimeUnit;
        break;
      case 3:
        b.clocks.erase(b.clocks.begin());
        break;
      case 4:
        b.initialized = false;
        break;
      case 5:
        if (b.requests.size() > 1)
          std::swap(b.requests[0], b.requests[1]);
        break;
      case 6:
        if (b.requests.size())
          b.requests[0].start = b.lastTick + 1;
        break;
      case 7:
        if (b.requests.size())
          b.requests[0].request.scale = {1, 17};
      }
      out(uint64_t(valid(b)) + 2 * compatible(c, b));
      auto u = stepTime(c, b, tick + 1, in);
      out(u ? cinematicHash(*u) : 1);
      out(cinematicHash(b));
    }
    tick += uint32_t(r.one(5) ? r.below(40) : r.one(20) ? 0 : 1);
  }
}
QteDef keys(Rng &r, int64_t id) {
  QteDef q;
  q.id = id;
  q.kind = QteKind(r.below(4));
  q.button = 1 + r.below(3);
  q.open = uint32_t(1 + r.below(6));
  q.close = uint32_t(q.open + r.below(12));
  if (r.one(2)) {
    q.perfectOpen = uint32_t(q.open + r.below(q.close - q.open + 1));
    q.perfectClose =
        uint32_t(q.perfectOpen + r.below(q.close - q.perfectOpen + 1));
  }
  q.count = uint32_t(1 + r.below(5));
  q.hold = uint32_t(1 + r.below(9));
  if (q.kind == QteKind::Sequence)
    for (int n = 1 + int(r.below(4)); n > 0; n--)
      q.steps.push_back({1 + r.below(3), uint32_t(1 + r.below(12))});
  q.strict = r.one(3);
  q.failAborts = r.one(8);
  if (r.one(150))
    switch (r.below(12)) {
    case 0:
      q.id = 0;
      break;
    case 1:
      q.kind = QteKind(4);
      break;
    case 2:
      q.onFail = -1;
      break;
    case 3:
      q.button = 0;
      break;
    case 4:
      q.close = 0;
      break;
    case 5:
      q.open = 0;
      break;
    case 6:
      q.perfectOpen = 50;
      q.perfectClose = 60;
      break;
    case 7:
      q.count = 0;
      break;
    case 8:
      q.hold = 0;
      break;
    case 9:
      q.steps.clear();
      break;
    case 10:
      q.steps.push_back({0, 3});
      break;
    case 11:
      q.close = 200000;
    }
  return q;
}
QteOptions options(Rng &r) {
  QteOptions o;
  if (r.one(2))
    return o;
  o.windowScaleMilli = 300 + r.below(2500);
  o.accessibleWindowMilli = 1000 + r.below(1500);
  o.mashScaleMilli = 200 + r.below(1800);
  o.holdScaleMilli = 100 + r.below(1800);
  o.autoSucceed = r.one(12);
  if (r.one(90))
    o.accessibleWindowMilli = 900;
  return o;
}
void put(uint64_t &h, int64_t v) {
  h = (h ^ uint64_t(v)) * 1099511628211ull;
  h ^= h >> 29;
}
void presses(Rng &r, int size) {
  for (int k = 0; k < size * 3; k++) {
    auto q = keys(r, 1 + r.below(9));
    auto o = options(r);
    out(uint64_t(valid(o)), qteError(q));
    auto w = scaleQteWindow(q.open, q.close, qteWindowMilli(o));
    out(uint64_t(w.first) << 32 | w.second);
    if (!valid(q))
      continue;
    uint32_t t = uint32_t(r.below(100));
    auto p = startQte(q, o, t);
    out(cinematicHash(p));
    for (int n = 0; n < 12; n++) {
      std::vector<QteInput> in;
      uint32_t at = t;
      t += uint32_t(1 + r.below(4));
      for (int m = int(r.below(4)); m > 0; m--) {
        at += uint32_t(r.below(3));
        in.push_back({std::min(at, t), 1 + r.below(3), !r.one(3)});
      }
      auto how = judgeQte(q, p, in, t);
      out(cinematicHash(p) * 31 + uint64_t(how) + (valid(p) ? 7 : 0));
      if (r.one(5)) {
        shiftQte(p, 2);
        t += 2;
      }
      if (how != QteOutcome::None)
        break;
    }
    auto b = p;
    switch (r.below(5)) {
    case 0:
      b.qte = -1;
      break;
    case 1:
      b.base = b.start - 1;
      break;
    case 2:
      b.windowMilli = 99;
      break;
    case 3:
      b.pressed = b.count + 1;
      break;
    case 4:
      b.holding = true;
      b.heldAt = b.start;
    }
    out(valid(b));
  }
}
SceneDef scene(Rng &r, const SceneLibrary &l, int64_t id, int size) {
  SceneDef d;
  d.id = id;
  d.version = 1 + r.below(3);
  d.domain = r.one(3) ? 0 : someClock(r, l.time);
  d.length = uint32_t(5 + r.below(10 * size));
  d.skippable = !r.one(5);
  d.checkpointBefore = r.one(2);
  d.checkpointAfter = r.one(2);
  for (int n = int(r.below(4)); n > 0; n--) {
    MarkDef m;
    m.id = 1 + r.below(5);
    m.position = r.place(5000);
    m.tolerance = r.real(1, 2000);
    d.marks[m.id] = m;
  }
  for (int n = int(r.below(5)); n > 0; n--) {
    ParticipantDef p;
    p.id = 1 + r.below(6);
    p.lockInput = r.one(2);
    p.timeout = uint32_t(1 + r.below(12));
    p.fallback = StagingFallback(r.one(6) ? 2 : r.below(2));
    if (!d.marks.empty() && !r.one(4)) {
      auto it = d.marks.begin();
      std::advance(it, r.below(int64_t(d.marks.size())));
      p.mark = it->first;
    }
    d.participants[p.id] = p;
  }
  auto who = [&] {
    if (d.participants.empty())
      return int64_t(0);
    auto it = d.participants.begin();
    std::advance(it, r.below(int64_t(d.participants.size())));
    return it->first;
  };
  int64_t cid = 0;
  for (int n = int(r.below(4 * size)); n > 0; n--) {
    CueDef c;
    c.id = cid += 1 + r.below(3);
    c.track = 1 + r.below(3);
    c.at = uint32_t(r.below(d.length + 1));
    c.kind = CueKind(r.below(9));
    c.ref = 1 + r.below(50);
    c.duration = uint32_t(r.below(9));
    c.essential = r.one(4);
    c.actor = r.one(2) ? who() : 0;
    if (c.kind >= CueKind::Move) {
      c.actor = who();
      if (!c.actor || (c.kind == CueKind::Move && d.marks.empty()))
        c.kind = CueKind::Event;
      else if (c.kind == CueKind::Move) {
        auto it = d.marks.begin();
        std::advance(it, r.below(int64_t(d.marks.size())));
        c.ref = it->first;
      }
    }
    if (c.kind == CueKind::TimeScale) {
      if (l.presets.empty())
        c.kind = CueKind::Sound;
      else {
        auto it = l.presets.begin();
        std::advance(it, r.below(int64_t(l.presets.size())));
        c.ref = it->first;
      }
    }
    d.cues.push_back(c);
  }
  for (size_t i = d.cues.size(); i > 1; i--)
    std::swap(d.cues[i - 1].id, d.cues[size_t(r.below(int64_t(i)))].id);
  std::sort(d.cues.begin(), d.cues.end(), [](auto &a, auto &b) {
    return std::tuple(a.at, a.track, a.id) < std::tuple(b.at, b.track, b.id);
  });
  int64_t sid = 0;
  for (int n = int(r.below(size + 1)); n > 0; n--) {
    SyncDef s;
    s.id = sid += 1 + r.below(3);
    s.at = uint32_t(r.below(d.length + 1));
    s.timeout = uint32_t(1 + r.below(20));
    s.checkpoint = r.one(2);
    for (int k = int(r.below(4)); k > 0; k--) {
      WaitDef w;
      w.kind = WaitKind(r.below(3));
      if (w.kind == WaitKind::InPosition) {
        if (d.participants.empty())
          continue;
        if (r.one(2))
          w.participants = {who()};
      } else {
        std::vector<int64_t> c;
        for (auto &x : d.cues)
          if (x.at < s.at && (x.kind == CueKind::Animation ||
                              (x.kind == CueKind::Dialogue &&
                               w.kind == WaitKind::LineFinished)))
            c.push_back(x.id);
        if (c.empty())
          continue;
        w.cue = c[size_t(r.below(int64_t(c.size())))];
        if (w.kind == WaitKind::Marker)
          w.marker = 1 + r.below(3);
      }
      s.waits.push_back(w);
    }
    d.syncs.push_back(s);
  }
  std::sort(d.syncs.begin(), d.syncs.end(), [](auto &a, auto &b) {
    return std::pair(a.at, a.id) < std::pair(b.at, b.id);
  });
  int64_t qid = 0;
  for (int n = int(r.below(size)); n > 0; n--) {
    auto q = keys(r, qid += 1 + r.below(3));
    q.at = uint32_t(r.below(d.length + 1));
    for (auto &s : d.syncs) {
      if (r.one(4) && s.at > q.at)
        q.onSuccess = s.id;
      if (r.one(5))
        q.onFail = s.id;
    }
    d.qtes.push_back(q);
  }
  std::sort(d.qtes.begin(), d.qtes.end(), [](auto &a, auto &b) {
    return std::pair(a.at, a.id) < std::pair(b.at, b.id);
  });
  return d;
}
void spoil(Rng &r, SceneLibrary &l) {
  auto it = l.scenes.begin();
  std::advance(it, r.below(int64_t(l.scenes.size())));
  auto &d = it->second;
  auto cue = [&]() -> CueDef & {
    static CueDef x;
    return d.cues.empty() ? x : d.cues[size_t(r.below(int64_t(d.cues.size())))];
  };
  auto sync = [&]() -> SyncDef & {
    static SyncDef x;
    return d.syncs.empty() ? x
                           : d.syncs[size_t(r.below(int64_t(d.syncs.size())))];
  };
  switch (r.below(34)) {
  case 0:
    d.id++;
    break;
  case 1:
    d.version = 0;
    break;
  case 2:
    d.domain = 99;
    break;
  case 3:
    d.length = 20000000;
    break;
  case 4:
    for (auto &[i, m] : d.marks)
      m.tolerance = Real{};
    break;
  case 5:
    for (auto &[i, m] : d.marks)
      m.position.y = Real::fromInt(-100001);
    break;
  case 6:
    for (auto &[i, m] : d.marks)
      m.id++;
    break;
  case 7:
    for (auto &[i, p] : d.participants)
      p.mark = 77;
    break;
  case 8:
    for (auto &[i, p] : d.participants)
      p.timeout = 0;
    break;
  case 9:
    for (auto &[i, p] : d.participants)
      p.fallback = StagingFallback(3);
    break;
  case 10:
    cue().id = 0;
    break;
  case 11:
    cue().track = -1;
    break;
  case 12:
    cue().at = d.length + 1;
    break;
  case 13:
    cue().kind = CueKind(9);
    break;
  case 14:
    cue().actor = 88;
    break;
  case 15:
    cue().ref = 0;
    break;
  case 16:
    cue().duration = 20000000;
    break;
  case 17:
    cue().id = cue().id;
    break;
  case 18:
    if (d.cues.size() > 1)
      std::swap(d.cues[0], d.cues[1]);
    break;
  case 19:
    sync().id = 0;
    break;
  case 20:
    sync().timeout = 0;
    break;
  case 21:
    sync().waits.push_back({WaitKind::LineFinished, 9999, 0, {}});
    break;
  case 22:
    sync().waits.push_back({WaitKind::InPosition, 0, 0, {55}});
    break;
  case 23:
    sync().waits.push_back({WaitKind(3), 0, 0, {}});
    break;
  case 24:
    sync().waits.resize(33);
    break;
  case 25:
    sync().at = d.length + 1;
    break;
  case 26:
    if (d.qtes.size())
      d.qtes[0].onSuccess = 99;
    break;
  case 27:
    if (d.qtes.size())
      d.qtes[0].at = d.length + 1;
    break;
  case 28:
    if (d.qtes.size() && d.syncs.size())
      d.qtes.back().onSuccess = d.syncs[0].id;
    break;
  case 29:
    l.triggers[5] = 6;
    break;
  case 30:
    for (auto &[i, s] : l.scenes)
      s.trigger = 7;
    break;
  case 31:
    for (auto &[i, p] : l.presets)
      p.request.tag = 1;
    break;
  case 32:
    for (auto &[i, p] : l.presets)
      p.id++;
    break;
  case 33:
    if (d.cues.size() > 1)
      d.cues[1].id = d.cues[0].id;
  }
}
SceneLibrary library(Rng &r, int size, bool sound) {
  SceneLibrary l;
  do {
    l.time = clocks(r);
  } while (!timeConfigError(l.time).empty());
  for (int n = int(r.below(4)); n > 0; n--) {
    TimePreset p;
    p.id = 1 + r.below(9);
    do {
      p.request = ask(r, l.time);
      p.request.tag = 0;
    } while (!validRequest(l.time, p.request));
    l.presets[p.id] = p;
  }
  int64_t id = 0;
  for (int n = 1 + int(r.below(4)); n > 0; n--) {
    id += 1 + r.below(5);
    SceneDef d;
    do
      d = scene(r, l, id, size);
    while (sound && !sceneDefError(l, d).empty());
    if (r.one(2))
      d.trigger = 100 + id;
    l.scenes[id] = d;
  }
  indexTriggers(l);
  if (!sound && r.one(2))
    spoil(r, l);
  return l;
}
SceneInput input(Rng &r, const SceneLibrary &l, const SceneState &s,
                 uint32_t tick, uint64_t &seq) {
  SceneInput in;
  const SceneDef *d = nullptr;
  if (s.scene)
    d = &l.scenes.at(s.scene);
  if (r.one(s.scene ? 14 : 3))
    for (int n = 1 + int(r.below(2)); n > 0; n--) {
      SceneCommand c;
      c.seq = r.one(20) ? seq : ++seq;
      c.kind = SceneCommandKind(s.scene ? r.below(9) : r.below(2));
      if (r.one(90))
        c.kind = SceneCommandKind(9);
      auto it = l.scenes.begin();
      std::advance(it, r.below(int64_t(l.scenes.size())));
      c.value = c.kind == SceneCommandKind::TriggerCue ? it->second.trigger
                : c.kind == SceneCommandKind::Seek
                    ? r.below((d ? d->length : 9) + 2) - (r.one(9) ? 1 : 0)
                    : it->first;
      if (r.one(30))
        c.value = 999;
      if (int(c.kind) < 2) {
        for (auto &[i, p] : it->second.participants)
          if (r.one(2))
            c.bindings.push_back({i, 100 + i});
        if (r.one(30))
          c.bindings.push_back({50, 1});
        if (r.one(60) && c.bindings.size())
          c.bindings.push_back(c.bindings[0]);
      }
      in.commands.push_back(c);
    }
  if (in.commands.size() > 1 && r.one(2))
    std::swap(in.commands[0], in.commands[1]);
  for (auto &[id, q] : s.cues) {
    if (r.one(8))
      in.finished.push_back(
          {id, uint32_t(std::max<int64_t>(0, int64_t(tick) - r.below(3) +
                                                 (r.one(20) ? 2 : 0)))});
    if (r.one(6))
      in.markers.push_back(
          {id, 1 + r.below(4),
           uint32_t(std::max<int64_t>(0, int64_t(tick) - r.below(3)))});
  }
  if (r.one(40))
    in.finished.push_back({1 + r.below(99), tick});
  if (r.one(300))
    in.finished.push_back({0, tick});
  if (r.one(300))
    in.markers.push_back({1, 0, tick});
  if (d)
    for (auto &[id, p] : d->participants) {
      if (r.one(9))
        in.arrived.push_back(id);
      if (r.one(3)) {
        auto v = r.place(3000);
        if (p.mark)
          v = v + d->marks.at(p.mark).position;
        in.poses.push_back({id, v});
      }
    }
  if (r.one(300))
    in.poses.push_back({0, {}});
  if (r.one(300) && in.poses.size())
    in.poses.push_back(in.poses[0]);
  uint32_t at = s.initialized ? s.lastTick + 1 : 0;
  for (int n = int(r.below(3)); n > 0; n--) {
    at += uint32_t(r.below(2));
    if (at <= tick || r.one(100))
      in.qte.push_back({at, 1 + r.below(3), !r.one(4)});
  }
  for (auto &[id, c] : l.time.domains)
    if (!r.one(5))
      in.domainSteps[id] = uint64_t(r.one(9) ? r.below(9) : r.below(3));
  if (r.one(12))
    in.options = options(r);
  return in;
}
std::string tell(const SceneReport &t) {
  std::string o;
  for (auto &e : t.events) {
    o += "[" + std::to_string(int(e.kind));
    for (auto v :
         {e.scene, e.id, e.ref, e.actor, e.entity, e.value, int64_t(e.flags)})
      o += " " + std::to_string(v);
    o += "]";
  }
  for (auto &q : t.timeAdd)
    o += "add " + std::to_string(q.tag) + "," + std::to_string(q.domain) + "," +
         std::to_string(q.scale.num) + "/" + std::to_string(q.scale.den) + "," +
         std::to_string(q.priority) + "," + std::to_string(q.duration) + "," +
         std::to_string(int(q.blend));
  for (auto v : t.timeCancelTags)
    o += " tag " + std::to_string(v);
  return o + " " + std::to_string(t.cuesSkipped);
}
void play(Rng &r, int size) {
  auto l = library(r, size, true);
  out(sceneLibraryHash(l), sceneLibraryError(l));
  for (auto &[id, d] : l.scenes)
    for (auto &x : sceneStops(d))
      out(uint64_t(x.at) << 20 | uint64_t(x.qte) << 16 | x.index,
          std::to_string(x.id));
  SceneState s;
  uint64_t seq = 0;
  uint32_t tick = uint32_t(r.below(4));
  for (int k = 0; k < size * 30; k++) {
    auto in = input(r, l, s, tick, seq);
    auto t = stepScene(l, s, tick, in);
    out(t ? cinematicHash(*t) : 1, t ? tell(*t) : "no");
    out(cinematicHash(s));
    if (r.one(10))
      out(uint64_t(valid(s)) + 2 * compatible(l, s));
    if (r.one(25)) {
      auto b = s;
      switch (r.below(16)) {
      case 0:
        b.scene = 99;
        break;
      case 1:
        b.version = 9;
        break;
      case 2:
        b.phase = ScenePhase(r.below(7));
        break;
      case 3:
        b.position = 1 << 20;
        break;
      case 4:
        b.cursor = 9999;
        break;
      case 5:
        b.nextStop = 9999;
        break;
      case 6:
        b.lastSync = uint32_t(r.below(4));
        break;
      case 7:
        b.participants[70] = {};
        break;
      case 8:
        b.cues[1 + r.below(9)] = {};
        break;
      case 9:
        b.essentialDone.push_back(1);
        break;
      case 10:
        b.results[1 + r.below(5)] = QteOutcome(r.below(7));
        break;
      case 11:
        b.queue.push_back({1 + r.below(6), {{1, 1}}});
        break;
      case 12:
        b.qte.qte = 3;
        break;
      case 13:
        b.options.mashScaleMilli = 1;
        break;
      case 14:
        for (auto &[i, p] : b.participants) {
          auto v = r.below(5);
          p.status = StageStatus(v ? v + 1 : 0);
        }
        break;
      case 15:
        for (auto &[i, c] : b.cues)
          c.markers = {2, 1};
      }
      out(uint64_t(valid(b)) + 2 * compatible(l, b));
      auto u = stepScene(l, b, tick + 1, in);
      out(u ? cinematicHash(*u) : 1);
      out(cinematicHash(b));
    }
    tick += uint32_t(r.one(9) ? r.below(9) : 1);
  }
  auto bad = library(r, size, false);
  out(1, sceneLibraryError(bad));
}
// files
Json J(const std::string &s) { return Json::string(s); }
Json N(int64_t v) { return Json::number(v); }
Json file(Rng &r, const SceneLibrary &l) {
  static const char *kc[] = {"dialogue", "animation", "camera",
                             "sound",    "event",     "timeScale",
                             "move",     "inputLock", "inputRelease"},
                    *kw[] = {"lineFinished", "marker", "inPosition"},
                    *kq[] = {"press", "mash", "hold", "sequence"},
                    *kf[] = {"teleport", "proceed", "abort"};
  auto milli = [](Real v) {
    return N(int64_t(std::llround(v.toDouble() * 1000)));
  };
  auto pair = [](TimeRatio q) {
    auto a = Json::array();
    a.push(N(q.num));
    a.push(N(q.den));
    return a;
  };
  auto B = [](bool b) { return Json::fromBool(b); };
  auto top = Json::object();
  if (!r.one(4)) {
    auto a = Json::array();
    for (auto &[i, d] : l.time.domains) {
      auto o = Json::object();
      o.set("id", N(i));
      if (d.parent)
        o.set("parent", N(d.parent));
      o.set("scale", pair(d.base));
      if (!d.name.empty())
        o.set("name", J(d.name));
      a.push(o);
    }
    top.set("domains", a);
  }
  {
    auto a = Json::array();
    for (auto &[i, p] : l.presets) {
      auto o = Json::object();
      o.set("id", N(i));
      o.set("domain", N(p.request.domain));
      o.set("scale", pair(p.request.scale));
      o.set("ticks", N(p.request.duration));
      o.set("priority", N(p.request.priority));
      if (p.request.blend == TimeBlend::Multiply || r.one(2))
        o.set("blend", J(p.request.blend == TimeBlend::Multiply ? "multiply"
                                                                : "override"));
      a.push(o);
    }
    top.set("timePresets", a);
  }
  auto all = Json::array();
  std::vector<const SceneDef *> order;
  for (auto &[i, s] : l.scenes)
    order.push_back(&s);
  if (r.one(2))
    std::reverse(order.begin(), order.end());
  for (auto p : order) {
    auto &s = *p;
    auto o = Json::object();
    o.set("id", N(s.id));
    o.set("version", N(s.version));
    if (s.trigger)
      o.set("trigger", N(s.trigger));
    o.set("domain", N(s.domain));
    o.set("length", N(s.length));
    o.set("skippable", B(s.skippable));
    o.set("checkpointBefore", B(s.checkpointBefore));
    o.set("checkpointAfter", B(s.checkpointAfter));
    auto a = Json::array();
    for (auto &[i, m] : s.marks) {
      auto x = Json::object();
      x.set("id", N(i));
      auto v = Json::array();
      v.push(milli(m.position.x));
      v.push(milli(m.position.y));
      v.push(milli(m.position.z));
      x.set("position", v);
      x.set("toleranceMilli", milli(m.tolerance));
      a.push(x);
    }
    o.set("marks", a);
    a = Json::array();
    for (auto &[i, q] : s.participants) {
      auto x = Json::object();
      x.set("id", N(i));
      if (q.mark)
        x.set("mark", N(q.mark));
      x.set("lockInput", B(q.lockInput));
      x.set("timeout", N(q.timeout));
      if (r.one(2) || q.fallback != StagingFallback::Teleport)
        x.set("fallback", J(kf[std::min(2, int(q.fallback))]));
      a.push(x);
    }
    o.set("participants", a);
    a = Json::array();
    auto cues = s.cues;
    if (r.one(2))
      std::reverse(cues.begin(), cues.end());
    for (auto &c : cues) {
      auto x = Json::object();
      x.set("id", N(c.id));
      x.set("track", N(c.track));
      x.set("at", N(c.at));
      x.set("kind", J(kc[std::min(8, int(c.kind))]));
      x.set("ref", N(c.ref));
      if (c.actor)
        x.set("actor", N(c.actor));
      x.set("duration", N(c.duration));
      if (r.one(2))
        x.set("essential", B(c.essential));
      a.push(x);
    }
    o.set("cues", a);
    a = Json::array();
    for (auto &y : s.syncs) {
      auto x = Json::object();
      x.set("id", N(y.id));
      x.set("at", N(y.at));
      x.set("timeout", N(y.timeout));
      x.set("checkpoint", B(y.checkpoint));
      auto w = Json::array();
      for (auto &d : y.waits) {
        auto z = Json::object();
        z.set("kind", J(kw[std::min(2, int(d.kind))]));
        if (d.cue)
          z.set("cue", N(d.cue));
        if (d.marker)
          z.set("marker", N(d.marker));
        if (!d.participants.empty()) {
          auto v = Json::array();
          for (auto i : d.participants)
            v.push(N(i));
          z.set("participants", v);
        }
        w.push(z);
      }
      x.set("wait", w);
      a.push(x);
    }
    o.set("syncs", a);
    a = Json::array();
    for (auto &q : s.qtes) {
      auto x = Json::object();
      x.set("id", N(q.id));
      x.set("at", N(q.at));
      x.set("kind", J(kq[std::min(3, int(q.kind))]));
      if (q.kind != QteKind::Sequence) {
        x.set("button", N(q.button));
        x.set("close", N(q.close));
      }
      if (q.kind == QteKind::Press) {
        x.set("open", N(q.open));
        if (q.perfectClose) {
          auto v = Json::array();
          v.push(N(q.perfectOpen));
          v.push(N(q.perfectClose));
          x.set("perfect", v);
        }
      }
      if (q.kind == QteKind::Mash)
        x.set("count", N(q.count));
      if (q.kind == QteKind::Hold)
        x.set("hold", N(q.hold));
      if (q.kind == QteKind::Sequence) {
        auto v = Json::array();
        for (auto t : q.steps) {
          auto z = Json::object();
          z.set("button", N(t.button));
          z.set("window", N(t.window));
          v.push(z);
        }
        x.set("steps", v);
      }
      x.set("strict", B(q.strict));
      x.set("onSuccess", N(q.onSuccess));
      x.set("onFail", N(q.onFail));
      x.set("failAborts", B(q.failAborts));
      a.push(x);
    }
    o.set("qtes", a);
    all.push(o);
  }
  top.set("scenes", all);
  return top;
}
std::string damage(Rng &r, std::string s) {
  static const char *with[] = {"0",
                               "-1",
                               "9999999999999",
                               "1.5",
                               "\"x\"",
                               "null",
                               "[]",
                               "{}",
                               "true",
                               "1",
                               "2",
                               "3",
                               "[1]",
                               "99999999999999999999",
                               "\"press\"",
                               "\"marker\"",
                               "1e3"};
  std::vector<std::pair<size_t, size_t>> v;
  for (size_t i = 0; i < s.size(); i++) {
    if (s[i] == ':' || s[i] == '[' || s[i] == ',') {
      size_t a = i + 1;
      while (a < s.size() && isspace(s[a]))
        a++;
      size_t b = a;
      if (b < s.size() && s[b] == '"') {
        b++;
        while (s[b] != '"')
          b++;
        b++;
      } else
        while (b < s.size() && (isalnum(s[b]) || s[b] == '-' || s[b] == '.'))
          b++;
      if (b > a && (s[b] == ',' || s[b] == ']' || s[b] == '}' || isspace(s[b])))
        v.push_back({a, b});
    }
  }
  for (int n = 1 + int(r.below(2)); n > 0 && !v.empty(); n--) {
    auto [a, b] = v[size_t(r.below(int64_t(v.size())))];
    s = s.substr(0, a) + with[r.below(17)] + s.substr(b);
    break;
  }
  if (r.one(5)) {
    const char *what = r.one(2) ? "\"at\"" : r.one(2) ? "\"kind\"" : "\"id\"";
    auto a = s.find(what, size_t(r.below(int64_t(s.size()))));
    if (a != std::string::npos)
      s.replace(a + 1, 1, "q");
  }
  return s;
}
void files(Rng &r, int size) {
  auto l = library(r, size, r.one(2));
  auto text = file(r, l).dump();
  for (int k = 0; k < 12; k++) {
    std::string t = k ? damage(r, text) : text;
    Json j;
    try {
      j = Json::parse(t);
    } catch (const std::exception &) {
      continue;
    }
    std::string e;
    SceneLibrary x;
    try {
      x = readSceneLibrary(j);
      ;
    } catch (const JsonError &w) {
      e = w.what();
    }
    out(sceneLibraryHash(x), e);
  }
}

int failed = 0;
template <class F>
void check(const char *name, uint64_t expected, int runs, F f) {
  sum = 1469598103934665603ull;
  Rng r{77777};
  for (int i = 0; i < runs; i++)
    f(r, 1 + int(r.below(5)));
  if (sum != expected) {
    std::printf("%s: %016llx instead of %016llx\n", name,
                (unsigned long long)sum, (unsigned long long)expected);
    failed++;
  }
}
} // namespace
int main() {
  check("times", 0x391a671ee2a9eb2full, 300, times);
  check("presses", 0x5d669e06392c9d84ull, 300, presses);
  check("play", 0x80716bb07b38932eull, 120, play);
  check("files", 0xc0fc6e3443b4141aull, 150, files);
  std::printf("cinema: %d failed\n", failed);
  return failed;
}
