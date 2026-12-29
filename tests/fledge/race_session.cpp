// Races from the start to the results in Fledge (engine/fledge/race_session.fdg) against numbers that the C++ gave before.
#include "engine/core/Random.h"
#include "engine/mechanics/RaceSession.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <type_traits>
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;

namespace {
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void add(uint64_t v) { h = (h ^ v) * 1099511628211ull, h ^= h >> 29; }
    void add(Real v) {
        uint64_t n;
        std::memcpy(&n, &v, 8);
        add(n);
    }
    void add(Vec3 v) { add(v.x), add(v.y), add(v.z); }
    void add(const VehicleInput& v) { add(v.throttle), add(v.brake), add(v.steer), add(uint64_t(v.handbrake)); }
    void add(const std::vector<RaceStanding>& all) {
        for (const auto& s : all) add(uint64_t(s.racer)), add(uint64_t(s.place)), add(uint64_t(s.lap)), add(uint64_t(s.nextCheckpoint)), add(s.distanceToNext), add(uint64_t(s.finished)), add(uint64_t(s.wrongWay));
    }
    void add(const RaceSessionState& s) {
        for (uint32_t v : {uint32_t(s.phase), s.goTick, s.firstFinishTick, s.endTick, s.lastInputTick, s.lastTick, uint32_t(s.firstFinished), uint32_t(s.inputsInitialized), uint32_t(s.initialized)}) add(uint64_t(v));
        for (const auto& [id, r] : s.race.racers) add(uint64_t(id)), add(r.last), add(uint64_t(r.wrongWayFor)), add(uint64_t(r.slowFor)), add(uint64_t(r.respawns)), add(uint64_t(r.finishTick));
        for (const auto& [id, b] : s.bots) add(uint64_t(id)), add(uint64_t(b.segment)), add(b.lane), add(uint64_t(b.overtaking));
        add(s.standings);
    }
};

uint64_t race(Random& g) {
    Sum s;
    const auto some = [&](int most) { return Real::fromRatio(int(g.below(uint32_t(2 * most * 8 + 1))) - most * 8, 8); };
    std::vector<Vec3> corners;
    const int n = 4 + int(g.below(4));
    for (int i = 0; i < n; ++i) corners.push_back({fxSinTurns(Real::fromRatio(i, n)) * 40, Real{}, fxCosTurns(Real::fromRatio(i, n)) * 40});
    RaceCourse course;
    course.laps = 1 + g.below(3);
    for (int i = 0; i < n; ++i) {
        const auto& p = corners[size_t((i + 1) % n)];
        const auto yaw = Real::fromRatio(i + 1, n) - Real::fromRatio(3, 4);
        course.checkpoints.push_back({{i + 1, p, {fxSinTurns(yaw), Real{}, fxCosTurns(yaw)}, Real::fromInt(12)}, p, yaw});
    }
    for (uint32_t i = g.below(4); i; --i) course.grid.push_back({corners[0] + Vec3{Real{}, Real{}, Real::fromInt(int(i))}, Real{}});
    const auto line = bots::makeRaceLine(corners);
    RaceSessionConfig c;
    c.countdownTicks = g.below(3) ? g.below(20) : 0, c.finishGraceTicks = g.below(3) ? g.below(60) : 0, c.timeoutTicks = g.below(3) ? 0 : 50 + g.below(300);
    if (g.below(60) == 0) c.timeoutTicks = 100000001;
    c.race.stuckTicks = g.below(2) * 30, c.race.wrongWayTicks = 1 + g.below(20), c.race.respawnWrongWayTicks = g.below(60);
    std::vector<RaceSessionRacer> racers;
    int64_t id = 0;
    const uint32_t cars = g.below(9);
    for (uint32_t i = 0; i < cars; ++i) {
        id += g.below(30) ? 1 + int64_t(g.below(3)) : 0;
        racers.push_back({id, g.below(2) == 0});
    }
    uint32_t tick = g.below(40) ? g.below(1000) : 100000001;
    auto made = makeRaceSession(course, c, racers, g.below(12) ? &*line : nullptr, tick);
    s.add(uint64_t(made.has_value()));
    if (!made) return s.h;
    auto& state = *made;
    s.add(state);
    if (g.below(40) == 0) tick = 0xffffff00u, state.goTick = tick + 20;
    std::vector<RaceDriver> at;
    std::map<int64_t, Real> far;
    const Real pace = Real::fromRatio(1 + int(g.below(4)), 2);
    for (const auto& r : racers) at.push_back({r.id, corners[0], {}, {}, {}}), far[r.id] = Real::fromInt(-int(r.id));
    for (int step = 0; step < 400; ++step, tick += g.below(20) ? 1 : g.below(3)) {
        for (auto& d : at) {
            auto& x = far[d.racer];
            const auto go = pace * Real::fromRatio(int(g.below(5)) - (g.below(40) ? 0 : 60), 3);
            if (state.phase == RacePhase::Running && d.racer % 5 != 4) x += go;
            const auto p = bots::raceLinePoint(*line, x).first;
            d.velocity = (p - d.position) * Real::fromInt(10), d.position = p, d.yaw = Real::fromRatio(int(g.below(100)), 100);
            d.input.throttle = Real::fromRatio(int(g.below(5)), 4);
            if (g.below(3000) == 0) d.position.y = Real::fromInt(100000);
            if (g.below(3000) == 0) d.position.y = Real::fromInt(-100001);
            if (g.below(3000) == 0) d.velocity.z = Real::fromInt(1001);
        }
        auto drivers = at;
        if (g.below(4) == 0)
            for (size_t i = drivers.size(); i > 1; --i) std::swap(drivers[i - 1], drivers[g.below(uint32_t(i))]);
        if (g.below(20) == 0) drivers.pop_back();
        if (!drivers.empty() && g.below(200) == 0) drivers.push_back(drivers[0]);
        if (!drivers.empty() && g.below(200) == 0) drivers[0].racer = 77;
        const auto pedals = raceSessionInputs(c, g.below(100) ? &*line : nullptr, state, tick, drivers);
        s.add(uint64_t(pedals.has_value()));
        if (pedals)
            for (const auto& p : *pedals) s.add(uint64_t(p.racer)), s.add(p.input), s.add(uint64_t(p.bot));
        std::vector<RaceSample> samples;
        for (const auto& d : at)
            if (g.below(30)) samples.push_back({d.racer, d.position, d.velocity});
        std::vector<int64_t> asks;
        if (!at.empty() && g.below(50) == 0) asks.push_back(at[g.below(uint32_t(at.size()))].racer);
        const auto told = stepRaceSession(course, c, state, tick, samples, asks);
        s.add(uint64_t(told.has_value()));
        if (told) {
            for (const auto& e : told->race.events) s.add(uint64_t(e.kind)), s.add(uint64_t(e.racer)), s.add(uint64_t(e.value));
            for (auto e : told->session) s.add(uint64_t(e) + 50);
            for (const auto& r : told->race.respawns) s.add(uint64_t(r.racer)), s.add(r.position), s.add(uint64_t(r.checkpoint));
            s.add(told->race.standings);
        }
        const auto v = raceView(course, state, int64_t(g.below(8)), tick);
        for (uint32_t x : {uint32_t(v.phase), uint32_t(v.place), uint32_t(v.racers), uint32_t(v.lap), uint32_t(v.laps), uint32_t(v.checkpoint), v.countdownTicks, uint32_t(v.finished), uint32_t(v.wrongWay), uint32_t(v.winner)}) s.add(uint64_t(x));
        s.add(uint64_t(raceSessionRunning(state, tick)));
        if (step % 16 == 0) s.add(state);
    }
    s.add(state);
    switch (g.below(7)) { // broken states
    case 0: state.phase = RacePhase(3); break;
    case 1: state.firstFinishTick = tick + 9, state.firstFinished = true; break;
    case 2: state.endTick = tick + 9; break;
    case 3: state.bots[60] = {}; break;
    case 4: if (!state.standings.empty()) state.standings[0].racer = 60; break;
    case 5: state.standings.push_back({}); break;
    default: break;
    }
    s.add(uint64_t(valid(state)));
    return s.h;
}

constexpr uint64_t kExpected = std::is_same_v<Real, Fixed> ? 0xd50eebc93670dae4 : 0xd58509e1cf396bf6;
} // namespace

int main(int argc, char** argv) {
    if (argc > 2) { // each case by itself: runs, seed
        for (int i = 0; i < std::atoi(argv[1]); ++i) {
            Random g(uint64_t(i) + uint64_t(std::atoi(argv[2])) * 1000003, 1);
            std::printf("race %d %016llx\n", i, static_cast<unsigned long long>(race(g)));
        }
        return 0;
    }
    Sum s;
    for (uint64_t i = 0; i < 120; ++i) {
        Random g(i, 1);
        s.add(race(g));
    }
    const bool good = s.h == kExpected;
    std::printf("%s race 0x%016llx\n", good ? "ok  " : "FAIL", static_cast<unsigned long long>(s.h));
    return good ? 0 : 1;
}
