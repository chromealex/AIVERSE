// The clock of a world, its weather, growth without players and prestige (engine/fledge/Calendar.h, Growth.h): random cases, wrong ones among them. The digests come from the C++ that they took the place of.
#include "engine/fledge/Calendar.h"
#include "engine/fledge/Growth.h"
#include "engine/core/Random.h"
using namespace nemi; using namespace nemi::fledge;
#include <cmath>
#include <cstdio>
#include <cstring>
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
int main() {
    const struct { const char* name; uint64_t (*run)(int); int cases; uint64_t expected; } parts[] = {
        {"days", days, 400, 0x93249f03f4da0afdull}, {"errands", errands, 300, 0x15e84ae89b1fa3c2ull}, {"weather", weather, 300, 0xd3df2f8b6edf730bull},
        {"offline", offline, 300, 0xdedd2cd4eaa9b23aull}, {"layers", layers, 600, 0x39f0672073859ae0ull},
    };
    int failures = 0;
    for (const auto& part : parts) {
        Sum all;
        for (int i = 0; i < part.cases; ++i) all(part.run(i));
        if (all.h == part.expected) continue;
        std::printf("%s: 0x%llxull\n", part.name, (unsigned long long)all.h);
        ++failures;
    }
    if (!failures) std::puts("growth: ok");
    return failures;
}
