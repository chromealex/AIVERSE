#ifdef OLD
#include <nemilib/systems/Calendar.h>
#include <nemilib/systems/WeatherTimeline.h>
#include <nemilib/strategy/Offline.h>
#include <nemilib/mechanics/prestige/PrestigeLayers.h>
#include "engine/core/Random.h"
using namespace nemi; using namespace nemi::lib::systems; using namespace nemi::lib::strategy; using namespace nemi::lib::mechanics;
#else
#include "engine/fledge/Calendar.h"
#include "engine/fledge/Growth.h"
#include "engine/core/Random.h"
using namespace nemi; using namespace nemi::fledge;
#endif
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void operator()(uint64_t x) { for (int i = 0; i < 8; ++i) { h ^= x & 255; h *= 1099511628211ull; x >>= 8; } }
    void f(float x) { uint32_t u; std::memcpy(&u, &x, 4); (*this)(u); }
    void d(double x) { uint64_t u; std::memcpy(&u, &x, 8); (*this)(u); }
    void s(const std::string& t) { for (unsigned char c : t) { h ^= c; h *= 1099511628211ull; } (*this)(t.size()); }
};
static int pick(Random& r, int a, int b) { return r.range(a, b); }
static CalendarConfig clockOf(Random& r) {
    CalendarConfig c; const uint32_t days[] = {0, 1, 7, 600, 1000, 1440, 86400, 4000000000u};
    c.dayTicks = days[r.below(8)]; c.startMinute = pick(r, 0, 1500); c.startWeekday = pick(r, 0, 6); c.workDays = pick(r, -1, 8); return c;
}
static uint64_t days(int run) {
    Sum o; Random r(run + 1, 3);
    for (int k = 0; k < 40; ++k) {
        const auto c = clockOf(r); uint64_t tick = r.next(); if (r.below(3) == 0) tick *= r.below(5000); if (r.below(3) == 0) tick %= 5000;
        const auto t = calendarAt(tick, c); o(t.day); o(t.minute); o(t.weekday); o(calendarAbsoluteMinute(tick, c)); o(calendarTickOf(calendarAbsoluteMinute(tick, c), c));
        int64_t m = int64_t(r.below(100000)); o(calendarTickOf(m - 2000, c)); int64_t day = int64_t(r.below(3000)); day -= 1000; o(calendarWeekday(day, c.startWeekday));
        WorkShift s; s.from = pick(r, 0, 1440); s.to = pick(r, 0, 1440); if (r.below(9) == 0) s.to = s.from; if (r.below(9) == 0) s = {};
        int minute = pick(r, 0, 1439); int64_t person = int64_t(r.below(50)); person -= 10; bool rot = r.below(2);
        o(overnight(s)); o(shiftLength(s)); o(shiftDay(day, minute, s)); o(workDay(day, person, rot, c)); o(onShift(day, minute, s, person, rot, c)); int horizon = pick(r, 0, 9); o(minutesUntilShift(day, minute, s, person, rot, c, horizon));
        DayRhythm h; h.wake = pick(r, 0, 800); h.sleep = pick(r, 700, 1440); h.restAfterNight = pick(r, 0, 500); o(awakeMinutesLeft(minute, s, h));
        int64_t was = int64_t(r.below(5000)); int64_t period = pick(r, -2, 900); o(needUrgency(m, was, period)); o(needUrgency(was, m, period, 700));
        std::vector<int> u(r.below(9)); for (auto& x : u) x = pick(r, 0, 5) * 100; o(mostUrgent(u)); o(mostUrgent(u, 300));
    }
    return o.h;
}
static uint64_t errands(int run) {
    Sum o; Random r(run + 1, 5); DailyErrands d; DailyErrandConfig c;
    c.oneIn = pick(r, -1, 9); c.from = pick(r, 0, 1400); c.to = pick(r, 0, 1439); c.maxPerDay = pick(r, 0, 60); c.maxActive = pick(r, 0, 8);
    for (int day = 0; day < 4; ++day) for (int minute = pick(r, 0, 400); minute < 1440; minute += pick(r, 60, 300)) {
        planDailyErrands(d, day, minute, 5 + run % 300, c, r); int active = pick(r, 0, 5); o(d.day); o(d.pending.size());
        for (auto i : dueErrands(d, minute, active, c)) { o(i); if (r.below(4)) markStarted(d, i); else markSkipped(d, i); }
        markStarted(d, r.below(60)); for (auto& e : d.pending) { o(e.person); o(e.due); o(e.started); } o(d.startedToday); o(r.state());
    }
    return o.h;
}
static WeatherTimelineConfig sky(Random& r, int run) {
    WeatherTimelineConfig c; if (run % 4 == 0) return c;
    c.seed = r.below(3) ? r.next() : 0; c.openWet = r.below(2); c.rainChance = float(pick(r, -1, 12)) / 10; c.windFromRain = float(pick(r, 0, 10)) / 10;
    if (run % 4 > 1) { c.slot = pick(r, -100, 5000); c.rainOffset = pick(r, 0, 2000); c.rainJitter = pick(r, -100, 3000) * 0.5; c.rainDuration = pick(r, 0, 900); c.rainDurationJitter = pick(r, 0, 300); c.fadeIn = pick(r, 0, 30); c.fadeOut = pick(r, 0, 30);
        c.gustOffset = pick(r, 0, 4000); c.gustJitter = pick(r, 0, 900); c.gustDuration = pick(r, 0, 300); c.gustDurationJitter = pick(r, 0, 90); c.wetRise = pick(r, 1, 90); c.puddleRise = pick(r, 1, 90); c.wetDry = pick(r, 1, 1900); c.puddleDry = pick(r, 1, 1900); }
    return c;
}
static uint64_t weather(int run) {
    Sum o; Random r(run + 1, 7); const auto c = sky(r, run);
    for (int k = 0; k < 300; ++k) {
        double s = r.below(4) ? double(r.below(40000)) * 0.73 : double(r.next()) * 1.7; if (k == 0) s = -1; if (k == 1) s = NAN; if (k == 2) s = INFINITY;
        const auto w = weatherAt(s, c); o.f(w.rain); o.f(w.wind); o.f(w.wet); o.f(w.puddles); int64_t slot = int64_t(r.next()) * (r.below(2) ? 1 : 3);
        o(weatherShowerIn(slot, c)); o.d(weatherShowerStart(slot, c)); o.d(weatherShowerDuration(slot, c)); uint32_t dt = r.below(5000); uint64_t t = uint64_t(r.next()) * 9; o.d(weatherDayPhase(t, dt, pick(r, -100, 3000)));
    }
    return o.h;
}
static BigNumber bigOf(Random& r, int size) { std::string s; int n = 1 + int(r.below(size)); for (int i = 0; i < n; ++i) s += char('0' + r.below(10)); return *BigNumber::parse(s); }
struct Farm { ProductionLaw law; OfflineState state; uint64_t now; };
static Farm farm(Random& r, int run) {
    Farm f; int n = 1 + int(r.below(run % 5 ? 5 : 16)); int size = run % 3 ? 3 : 30;
    f.law.matrix.resize(n);
    for (auto& row : f.law.matrix) for (int j = 0; j < n; ++j) row.push_back(r.below(3) ? BigNumber{} : r.below(2) ? BigNumber{1} : bigOf(r, size));
    for (int i = 0; i < n; ++i) { f.law.constant.push_back(r.below(2) ? BigNumber{} : bigOf(r, size)); f.state.amounts.push_back(r.below(9) ? bigOf(r, size) : BigNumber{}); }
    f.state.tick = r.below(100); f.now = f.state.tick + (run % 7 ? r.below(run % 2 ? 60 : 800) : r.next()); if (run % 11 == 0) f.now = r.below(200); return f;
}
static uint64_t offline(int run) {
    Sum o; Random r(run + 1, 9); auto f = farm(r, run); if (run % 13 == 0) f.law.constant.pop_back(); if (run % 17 == 0) f.law.matrix[0].pop_back(); o(valid(f.law)); o(valid(f.state));
    for (int k = 0; k < 3; ++k) { o(advanceOffline(f.law, f.state, f.now)); o(f.state.tick); for (auto& a : f.state.amounts) o.s(a.decimal()); f.now += r.below(300); }
    return o.h;
}
static BigFloat money(Random& r) { int64_t m = pick(r, 0, 100000); int64_t e = pick(r, -2, 60); return *BigFloat::scaled(m, e); }
static std::vector<PrestigeLayerDef> tower(Random& r, int run) {
    std::vector<PrestigeLayerDef> out; int n = 1 + int(r.below(5)); const char* keys[] = {"gold", "lamp", "total", "x.y", "Up_1"};
    for (int i = 0; i < n; ++i) {
        PrestigeLayerDef d; d.id = "layer" + std::to_string(i); d.currency = keys[r.below(5)];
        if (i) {
            int from = int(r.below(i)); d.sourceLayer = "layer" + std::to_string(from); d.sourceValue = r.below(2) ? out[from].currency : keys[r.below(5)];
            d.threshold = money(r).plus(BigFloat{1}).value(); d.gain = r.below(2) ? PrestigeGain::Root : PrestigeGain::Log10; d.root = 1 + r.below(8); d.scale = BigFloat{1 + int(r.below(9))};
            for (int j = 0; j < i; ++j) if (r.below(3)) { d.resets.push_back("layer" + std::to_string(j)); for (int k = r.below(4); k > 0; --k) { PrestigeKeep keep; keep.layer = d.resets.back(); uint32_t w = r.below(8); keep.value = w == 0 ? "*" : w == 1 ? "@resets" : keys[r.below(5)]; keep.after = r.below(4); d.keep.push_back(keep); } }
        }
        out.push_back(d);
    }
    if (run % 3 == 0) {
        auto& d = out[r.below(out.size())]; const char* bad[] = {"", "@x", "a b", "layer0", "layer9", "gold"}; const char* b = bad[r.below(6)];
        switch (r.below(12)) { case 0: d.id = b; break; case 1: d.currency = b; break; case 2: d.sourceLayer = b; break; case 3: d.sourceValue = b; break; case 4: d.threshold = BigFloat{-1}; break; case 5: d.scale = BigFloat{}; break;
            case 6: d.root = r.below(2) ? 0 : 65; break; case 7: d.resets.push_back(b); break; case 8: { PrestigeKeep k; k.layer = b; d.keep.push_back(k); break; } case 9: { if (!d.keep.empty()) d.keep[0].value = b; break; } case 10: d.id = std::string(65, 'a'); break; case 11: d.gain = PrestigeGain(2); break; }
    }
    if (run % 97 == 0) out.clear(); if (run % 101 == 0) out.resize(33); return out;
}
static uint64_t layers(int run) {
    Sum o; Random r(run + 1, 11); std::string why; auto g = PrestigeGraph::make(tower(r, run), &why); o.s(why); if (!g) return o.h;
    auto s = g->initial(); const char* keys[] = {"gold", "lamp", "total", "x.y", "Up_1", "@bad", ""}; const int n = int(g->layers().size());
    for (int k = 0; k < 60; ++k) {
        const std::string id = "layer" + std::to_string(r.below(n + 1)); const std::string key = keys[r.below(7)]; auto m = money(r); if (r.below(5) == 0) m = *BigFloat{}.minus(m);
        if (r.below(2)) o(g->add(s, id, key, m)); else if (r.below(2)) o(g->set(s, id, key, m));
        if (r.below(2)) { auto p = g->pending(s, id); o(bool(p)); if (p) o.s(p->text()); auto q = g->prestige(s, id); o(q.ok); o.s(q.error); o.s(q.gained.text()); for (auto& x : q.dropped) o.s(x); }
        for (auto& l : s.layers) { o(l.resets); for (auto& [a, b] : l.values) { o.s(a); o.s(b.text()); } } o.s(g->value(s, id, key).text());
    }
    o(g->valid(s)); s.layers[0].values["@no"] = {}; o(g->valid(s)); o(g->prestige(s, "layer0").ok); s.layers.pop_back(); o(g->valid(s)); return o.h;
}
#ifdef TIMES
static volatile uint64_t sink;
static void timed(const char* name, int n, const std::function<uint64_t()>& f) { double best = 1e30; for (int t = 0; t < 7; ++t) { auto a = std::chrono::steady_clock::now(); uint64_t x = 0; for (int i = 0; i < n; ++i) x += f(); sink = x; best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / n); } fprintf(stderr, "%s\t%d\t%.1f\n", name, n, best); }
#endif
int main() {
    struct { const char* name; uint64_t (*f)(int); int runs; } parts[] = {{"days", days, 400}, {"errands", errands, 300}, {"weather", weather, 300}, {"offline", offline, 300}, {"layers", layers, 600}};
    for (auto& p : parts) { Sum all; for (int i = 0; i < p.runs; ++i) { const uint64_t x = p.f(i); all(x);
#ifdef TIMES
        printf("%s %s%d %016llx\n", p.name, p.name, i, (unsigned long long)x);
#endif
        } printf("total %s %016llx\n", p.name, (unsigned long long)all.h); }
#ifdef TIMES
    CalendarConfig c; WorkShift s; uint64_t t = 0; Random r(1, 1); DailyErrandConfig ec; WeatherTimelineConfig w;
    timed("clock", 200000, [&] { return calendarAt(t += 77, c).minute; }); timed("shift", 200000, [&] { return onShift(5, int(t++ % 1440), s, 3, true, c); }); timed("next shift", 200000, [&] { return minutesUntilShift(4, int(t++ % 1440), s, 3, false, c); });
    timed("need", 200000, [&] { return needUrgency(int64_t(t++), 5, 300); }); timed("weather", 200000, [&] { return uint64_t(weatherAt(double(t++) * 1.3, w).wet * 9); });
    int64_t day = 0; DailyErrands e; timed("draw 400", 2000, [&] { planDailyErrands(e, ++day, 0, 400, ec, r); return e.pending.size(); }); timed("due", 100000, [&] { return dueErrands(e, 1100, 0, ec).size(); });
    Random q(5, 9); auto small = farm(q, 1); small.now = small.state.tick + 700; auto large = farm(q, 0); while (large.law.constant.size() < 12) large = farm(q, 0); large.now = large.state.tick + 700;
    timed("offline small", 200, [&] { auto x = small.state; return advanceOffline(small.law, x, small.now); }); timed("offline large", 1, [&] { auto x = large.state; return advanceOffline(large.law, x, large.now); });
    Random z(8, 11); auto defs = tower(z, 1); while (defs.size() < 5) defs = tower(z, 1); auto g = *PrestigeGraph::make(defs); auto st = g.initial(); g.set(st, defs[1].sourceLayer, defs[1].sourceValue, *BigFloat::scaled(1, 90)); for (auto& d : defs) for (int i = 0; i < 6; ++i) g.set(st, d.id, "v" + std::to_string(i), BigFloat{i});
    timed("graph", 5000, [&] { return PrestigeGraph::make(defs)->layers().size(); }); timed("add", 20000, [&] { return g.add(st, "layer0", "v1", BigFloat{1}); }); timed("pending", 20000, [&] { return bool(g.pending(st, "layer1")); }); timed("prestige", 20000, [&] { auto x = st; return g.prestige(x, "layer1").ok; });
#endif
}
