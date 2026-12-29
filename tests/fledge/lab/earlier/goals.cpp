// Matches over match_rounds.fdg, objectives.fdg and race.fdg: rounds, zones, a cart, lives, ways out, a bomb, gates, the clock, whom one
// watches, and races. The digests come from the C++ that they took the place of.
#include "engine/mechanics/RaceCourse.h"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <chrono>

using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
int failures = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
// In hundredths: from low/100 to high/100.
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t reach) {
    const auto x = part(-reach, reach), y = part(-100, 100), z = part(-reach, reach);
    return {x, y, z};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(std::bit_cast<uint64_t>(v)); }
void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }
long kinds[40], refused = 0, steps = 0;
template <class S> void addState(const S& s) { add(objectiveHash(s)); }
void add(const std::optional<ObjectiveEvents>& events) {
    ++steps;
    if (!events) { add(uint64_t(77)); ++refused; return; }
    add(events->size());
    for (const auto& e : *events) { ++kinds[int(e.kind)]; add(uint64_t(e.kind)); add(uint64_t(e.team)); add(uint64_t(e.subject)); add(uint64_t(e.value)); }
}
// Sometimes a tick that is not later than the last.
uint32_t later(uint32_t tick) { return once(30) ? tick : tick + uint32_t(once(10) ? pick(1, 20) : 1); }
template <class T> void spoil(T& v, int64_t low, int64_t high) { if (once(60)) v = T(pick(low, high)); }

void rounds() {
    MatchConfig c;
    c.warmupTicks = uint32_t(pick(0, 4)); c.roundTicks = uint32_t(pick(1, 25)); c.overtimeTicks = uint32_t(pick(0, 8)); c.intermissionTicks = uint32_t(pick(0, 4));
    c.roundsToWin = uint32_t(pick(1, 3)); c.maxRounds = uint32_t(pick(1, 6)); c.scoreToWin = pick(0, 12);
    add(uint64_t(valid(c)));
    std::vector<int64_t> ids;
    for (int64_t i = pick(1, 6); i > 0; --i) ids.push_back(pick(0, 30));
    auto s = makeMatch(ids);
    add(uint64_t(s.has_value()));
    if (!s) return;
    uint64_t next = uint64_t(pick(0, 3));
    ObjectiveScoring scoring;
    for (int i = 0; i < 6; ++i) scoring[ObjectiveEventKind(pick(0, 25))] = pick(once(20) ? -1 : 0, 3);
    uint32_t tick = uint32_t(pick(0, 5));
    CaptureState zone;
    const uint32_t needs = uint32_t(pick(once(20) ? 0 : 1, 5));
    for (int i = 0; i < 60; ++i) {
        const int64_t team = ids[size_t(pick(0, int64_t(ids.size()) - 1))];
        if (once(3)) add(uint64_t(awardScore(*s, once(20) ? 31 : team, uint64_t(pick(0, 3)) + next, once(50) ? INT64_MAX - 3 : pick(-1, 3)) ? 1 : 2));
        if (once(4)) {
            ObjectiveEvents events;
            for (int64_t k = pick(0, 4); k > 0; --k) events.push_back({ObjectiveEventKind(pick(0, 25)), once(5) ? 0 : ids[size_t(pick(0, int64_t(ids.size()) - 1))], pick(0, 9), pick(0, 9)});
            const auto many = awardObjectiveEvents(*s, scoring, events, next);
            add(uint64_t(many ? *many : 99));
        }
        if (once(25)) add(uint64_t(awardObjectiveWin(c, *s, team, next)));
        const auto a = leadingTeam(*s), b = leadingTeam(*s, true);
        add(uint64_t(a.first)); add(uint64_t(a.second)); add(uint64_t(b.first)); add(uint64_t(b.second));
        tick = later(tick);
        add(uint64_t(stepMatch(c, *s, tick)));
        for (const auto& [id, t] : s->teams) { add(uint64_t(t.score)); add(uint64_t(t.wins)); add(t.lastEvent); }
        add(uint64_t(s->phase)); add(uint64_t(s->phaseStart)); add(uint64_t(s->lastTick)); add(uint64_t(s->round)); add(uint64_t(s->winner)); add(next);
        std::map<int64_t, uint32_t> there;
        for (int64_t k = pick(0, 2); k > 0; --k) there[pick(once(30) ? 0 : 1, 2)] = uint32_t(pick(0, 2));
        const auto taken = stepCapture(zone, there, needs, tick);
        add(uint64_t(taken ? *taken : 9)); add(uint64_t(zone.owner)); add(uint64_t(zone.candidate)); add(uint64_t(zone.progress)); add(uint64_t(zone.lastTick));
    }
}

void zones() {
    ZoneConfig c;
    c.captureTicks = uint32_t(pick(1, 30)); c.decayPerTick = uint32_t(pick(0, 3)); c.maxCapturers = uint32_t(pick(1, 4)); c.contest = ContestRule(pick(0, 1));
    c.neutralizeFirst = once(2); c.holdScoreInterval = once(3) ? 0 : uint32_t(pick(1, 9)); c.holdRequiresPresence = once(2);
    spoil(c.captureTicks, 0, 1); spoil(c.maxCapturers, 0, 65); spoil(c.contest, 2, 3);
    add(uint64_t(valid(c)));
    ZoneState s;
    s.owner = pick(0, 2);
    uint32_t tick = 0;
    int64_t base = pick(1, 3);
    for (int i = 0; i < 150; ++i) {
        if (once(12)) base = pick(1, 3);
        Occupants there;
        if (!once(6)) there[base] = uint32_t(pick(0, 4));
        if (once(3)) there[pick(once(40) ? 0 : 1, 4)] = uint32_t(once(60) ? 100001 : pick(0, 4));
        tick = later(tick);
        spoil(s.progress, 0, 40); spoil(s.holdTicks, 0, 10); spoil(s.capturer, -1, 3);
        add(uint64_t(valid(s))); add(stepZone(c, s, 5, there, tick)); addState(s);
    }
    const HillRotation r{uint32_t(pick(0, 9)), uint32_t(pick(0, 65))};
    const auto hill = activeHill(r, uint32_t(pick(0, 5)), uint32_t(pick(0, 300)));
    add(uint64_t(hill ? *hill : 99));
}

void carts() {
    std::vector<Vec3> points;
    std::vector<Real> marks;
    for (int64_t i = pick(once(9) ? 0 : 2, 9); i > 0; --i) points.push_back(!points.empty() && once(40) ? points.back() : point(once(60) ? 20000000 : 2000));
    Real at;
    for (int64_t i = pick(0, 4); i > 0; --i) marks.push_back(at += part(once(20) ? 0 : 1, 600));
    auto t = makePayloadTrack(points, marks);
    add(uint64_t(t.has_value()));
    if (!t) return;
    for (auto l : t->segments) add(l);
    add(t->length);
    for (int i = 0; i < 6; ++i) { const auto p = payloadPoint(*t, part(-300, 9000)); if (p) add(*p); }
    PayloadConfig c;
    c.pushSpeed = part(1, 200); c.extraPusher = part(0, 80); c.reverseSpeed = part(0, 60); c.maxPushers = uint32_t(pick(1, 4)); c.reverseDelayTicks = uint32_t(pick(0, 9));
    c.checkpointBonusTicks = uint32_t(pick(0, 90)); c.contestBlocks = once(2); c.checkpointLock = once(2);
    spoil(c.maxPushers, 0, 65); if (once(40)) c.pushSpeed = part(-1, 0); if (once(40)) c.extraPusher = part(-1, 1100);
    add(uint64_t(valid(c)));
    auto s = makePayload(pick(once(40) ? 0 : 1, 3));
    uint32_t tick = 0;
    bool pushed = true;
    for (int i = 0; i < 120; ++i) {
        if (once(15)) pushed = !pushed;
        tick = later(tick);
        if (once(200)) t->checkpoints.push_back(part(0, 3000));
        if (once(200)) s.progress = part(-10, 3000);
        spoil(s.reached, 0, 3);
        add(uint64_t(valid(*t))); add(uint64_t(valid(s)));
        add(stepPayload(c, *t, s, uint32_t(pushed ? pick(0, 5) : 0), uint32_t(once(4) ? pick(0, 2) : 0), tick)); addState(s);
    }
}

void lives() {
    EliminationConfig c;
    c.lives = uint32_t(pick(0, 3)); c.respawnDelayTicks = uint32_t(pick(0, 12)); c.respawnWaveTicks = once(2) ? 0 : uint32_t(pick(1, 15)); c.wipeEliminates = once(2);
    spoil(c.lives, 1000, 1001);
    add(uint64_t(valid(c)));
    std::vector<std::pair<int64_t, int64_t>> roster;
    for (int64_t i = pick(1, 14); i > 0; --i) roster.push_back({pick(once(90) ? 0 : 1, 200), pick(1, 4)});
    auto s = makeElimination(c, roster);
    add(uint64_t(s.has_value()));
    if (!s) return;
    uint32_t tick = once(20) ? UINT32_MAX - 40 : uint32_t(pick(0, 9));
    for (int i = 0; i < 80; ++i) {
        std::vector<int64_t> deaths;
        for (const auto& p : roster) if (once(20) && (once(30) || s->players.at(p.first).alive)) deaths.push_back(p.first);
        if (once(60)) deaths.push_back(pick(1, 200));
        if (deaths.size() > 1) std::swap(deaths[0], deaths[deaths.size() / 2]);
        tick = later(tick);
        if (once(200)) s->eliminated.push_back(pick(0, 5));
        spoil(s->lastStanding, -2, 5);
        add(uint64_t(valid(*s))); add(stepElimination(c, *s, tick, deaths)); addState(*s);
    }
}

void exits() {
    ExtractionConfig c;
    c.holdTicks = uint32_t(pick(1, 9)); c.requiredItems = uint32_t(pick(0, 2)); c.opensAtTicks = uint32_t(pick(0, 9)); c.contestBlocks = once(2); c.resetOnLeave = once(2);
    spoil(c.holdTicks, 0, 1); spoil(c.requiredItems, 1000, 1001);
    add(uint64_t(valid(c)));
    ExtractionState s;
    std::map<int64_t, Extractor> bodies;
    uint32_t tick = 0;
    const int64_t teams = pick(1, 2);
    for (int i = 0; i < 80; ++i) {
        for (int k = 0; k < 2; ++k) if (once(4)) { const int64_t id = pick(once(90) ? 0 : 1, 12); if (!bodies.erase(id)) bodies[id] = {id, pick(1, teams), uint32_t(pick(0, 3))}; }
        std::vector<Extractor> inside;
        for (const auto& [id, b] : bodies) inside.insert(inside.begin() + pick(0, int64_t(inside.size())), b);
        if (!inside.empty() && once(80)) inside.push_back(inside[0]);
        tick = later(tick);
        if (once(200)) s.progress[pick(0, 12)] = uint32_t(pick(0, 10));
        if (once(200)) s.extracted.push_back(pick(0, 12));
        add(uint64_t(valid(s))); add(stepExtraction(c, s, tick, inside)); addState(s);
    }
}

void bombs() {
    BombConfig c;
    c.plantTicks = uint32_t(pick(1, 6)); c.defuseTicks = uint32_t(pick(1, 12)); c.kitDefuseTicks = uint32_t(pick(1, int64_t(c.defuseTicks))); c.fuseTicks = uint32_t(pick(1, 60));
    c.plantResets = once(2); c.defuseResets = once(2);
    spoil(c.kitDefuseTicks, 0, 13); spoil(c.fuseTicks, 0, 1);
    add(uint64_t(valid(c)));
    auto s = makeBomb(pick(1, 2), pick(2, 3), pick(once(30) ? -1 : 0, 4));
    add(uint64_t(s.has_value()));
    if (!s) return;
    uint32_t tick = 0;
    int64_t site = 1;
    std::vector<BombActor> defusers;
    for (int i = 0; i < 120; ++i) {
        if (once(6)) site = once(90) ? -1 : pick(0, 2);
        if (once(5)) {
            defusers.clear();
            for (int64_t id = 9; id > 0; --id) if (once(3)) defusers.push_back({id, pick(1, 3), once(2)});
            if (once(30)) defusers.push_back({pick(0, 9), 2, false});
        }
        std::vector<BombActor> pickups;
        for (int64_t id = 9; id > 0; --id) if (once(9)) pickups.push_back({id, pick(1, 3), false});
        tick = later(tick);
        spoil(s->defuseProgress, 0, 13); spoil(s->plantProgress, 0, 7); spoil(s->defuser, -1, 9);
        add(uint64_t(valid(*s))); add(stepBomb(c, *s, tick, {site, defusers, pickups, once(12)})); addState(*s);
    }
}

void gates() {
    for (int i = 0; i < 20; ++i) {
        RouteGate g{1, point(300), point(200), part(0, 500)};
        add(uint64_t(crossesGate(g, point(600), point(600))));
    }
    const RouteConfig c{uint32_t(pick(once(20) ? 0 : 1, 5)), uint32_t(pick(once(20) ? 0 : 1, 3))};
    add(uint64_t(valid(c)));
    std::vector<std::pair<int64_t, int64_t>> racers;
    for (int64_t i = pick(once(9) ? 0 : 1, 8); i > 0; --i) racers.push_back({pick(once(90) ? 0 : 1, 100), pick(1, 3)});
    auto s = makeRoute(racers);
    add(uint64_t(s.has_value()));
    if (!s) return;
    uint32_t tick = 0;
    for (int i = 0; i < 60; ++i) {
        std::vector<GateCrossing> passed;
        for (int k = 0; k < 5; ++k) {
            const int64_t id = once(150) ? pick(1, 100) : racers[size_t(pick(0, int64_t(racers.size()) - 1))].first;
            passed.push_back({id, once(4) ? uint32_t(pick(0, 4)) : (s->racers.count(id) ? s->racers.at(id).nextGate : 0) + uint32_t(pick(0, 1))});
            if (passed.back().gate >= c.gates && !once(50)) passed.back().gate = 0;
        }
        tick = later(tick);
        if (once(200)) s->racers.begin()->second.place = uint32_t(pick(0, 3));
        add(uint64_t(valid(*s))); add(stepRoute(c, *s, tick, passed)); addState(*s);
        if (valid(*s)) for (auto id : routeStandings(*s)) add(uint64_t(id));
    }
}

void clocks() {
    ObjectiveClockConfig c;
    c.limitTicks = uint32_t(pick(1, 40)); c.graceTicks = uint32_t(pick(0, 6)); c.maxOvertimeTicks = uint32_t(pick(0, 20)); c.maxDeadlineTicks = uint32_t(pick(30, 90)); c.overtime = !once(4);
    spoil(c.limitTicks, 0, 0);
    add(uint64_t(valid(c)));
    uint32_t tick = once(20) ? UINT32_MAX - 30 : uint32_t(pick(0, 9));
    auto s = startClock(c, tick);
    add(uint64_t(s.has_value()));
    if (!s) return;
    bool fought = false;
    for (int i = 0; i < 90; ++i) {
        if (once(6)) fought = !fought;
        if (once(20)) add(uint64_t(extendClock(c, *s, uint32_t(pick(0, 30)))));
        spoil(s->overtimeStart, 0, 60); spoil(s->overtime, 0, 1);
        tick = later(tick);
        add(uint64_t(valid(*s))); add(uint64_t(clockRemaining(*s, tick))); add(stepClock(c, *s, tick, fought)); addState(*s);
    }
}

void watchers() {
    const SpectatorConfig c{uint32_t(once(30) ? 10000001 : pick(0, 12)), once(2), once(2)};
    add(uint64_t(valid(c)));
    auto s = makeSpectator(pick(once(30) ? 0 : 1, 12), pick(1, 3));
    add(uint64_t(s.has_value()));
    if (!s) return;
    std::vector<SpectatorCandidate> others;
    for (int64_t id = 1; id <= 12; ++id) if (!once(4)) others.insert(others.begin() + pick(0, int64_t(others.size())), {id, pick(1, 3), true});
    uint32_t tick = 0;
    for (int i = 0; i < 80; ++i) {
        for (auto& o : others) if (once(12)) o.alive = !o.alive;
        if (once(10)) add(uint64_t(spectatorDied(c, *s, pick(once(20) ? -1 : 0, 12), tick)));
        if (once(40)) add(uint64_t(spectatorRespawned(*s)));
        if (once(20) && others.size() > 2) others.pop_back();
        if (once(60) && !others.empty()) others.push_back(others[0]);
        spoil(s->target, -1, 12);
        tick = later(tick);
        add(uint64_t(valid(*s))); add(stepSpectator(c, *s, tick, others, once(5) ? int(pick(-1, once(30) ? 2 : 1)) : 0)); addState(*s);
    }
}

void add(const std::vector<RaceStanding>& list) {
    for (const auto& s : list) { add(uint64_t(s.racer)); add(uint64_t(s.place)); add(uint64_t(s.lap)); add(uint64_t(s.nextCheckpoint)); add(s.distanceToNext); add(uint64_t(s.finished)); add(uint64_t(s.wrongWay)); }
}

void races() {
    RaceCourse c;
    c.laps = uint32_t(pick(1, 3));
    const int64_t many = pick(1, 8);
    for (int64_t i = 0; i < many; ++i) {
        const Real turn = Real::fromRatio(i, many);
        const Vec3 at{fxSinTurns(turn) * 40, {}, fxCosTurns(turn) * 40};
        c.checkpoints.push_back({{i, at, {fxCosTurns(turn), {}, -fxSinTurns(turn)}, part(300, 1500)}, at + point(100), part(-50, 50)});
    }
    for (int64_t i = pick(0, 6); i > 0; --i) c.grid.push_back({point(300), part(-50, 50)});
    if (once(30)) c.checkpoints[0].gate.normal = {part(80, 120), {}, {}};
    if (once(40)) c.checkpoints[0].respawnYaw = part(-120, 120);
    spoil(c.laps, 0, 1001);
    RaceConfig r;
    r.wrongWayTicks = uint32_t(pick(1, 9)); r.wrongWaySpeed = part(0, 400); r.respawnWrongWayTicks = uint32_t(pick(0, 20)); r.stuckSpeed = part(0, 200); r.stuckTicks = uint32_t(pick(0, 12));
    spoil(r.wrongWayTicks, 0, 0);
    add(uint64_t(valid(c))); add(uint64_t(valid(r)));
    std::vector<std::pair<int64_t, int64_t>> racers;
    for (int64_t i = pick(1, 8); i > 0; --i) racers.push_back({pick(1, 100), pick(1, 3)});
    auto s = makeRace(c, racers);
    add(uint64_t(s.has_value()));
    if (!s) return;
    std::map<int64_t, std::pair<Real, Real>> cars; // turn and speed
    for (const auto& [id, t] : racers) cars[id] = {part(-10, 2), part(20, 160) / 100};
    uint32_t tick = 0;
    for (int i = 0; i < 250; ++i) {
        std::vector<RaceSample> seen;
        for (auto& [id, car] : cars) {
            if (once(60)) car.second = part(-120, 160) / 100;
            const Real wide = part(3000, 5000) / 1;
            const Vec3 at{fxSinTurns(car.first) * 40, {}, fxCosTurns(car.first) * 40};
            car.first += car.second / 4;
            const Vec3 now{fxSinTurns(car.first) * 40, {}, fxCosTurns(car.first) * 40};
            if (!once(40)) seen.insert(seen.begin() + pick(0, int64_t(seen.size())), {id, once(300) ? Vec3{wide, {}, {}} : now, (now - at) * Real::fromRatio(1, 2)});
        }
        if (!seen.empty() && once(150)) seen.push_back(seen[0]);
        std::vector<int64_t> asks;
        if (once(40)) asks.push_back(once(20) ? 101 : racers[0].first);
        if (once(400)) s->racers.begin()->second.finishTick = 100000;
        tick = later(tick);
        const auto report = stepRace(c, r, *s, tick, seen, asks);
        add(uint64_t(report.has_value())); add(uint64_t(valid(*s)));
        if (report) {
            for (const auto& e : report->events) { ++kinds[int(e.kind) + 28]; add(uint64_t(e.kind)); add(uint64_t(e.racer)); add(uint64_t(e.value)); }
            for (const auto& p : report->respawns) { add(uint64_t(p.racer)); add(p.position); add(p.yaw); add(uint64_t(p.checkpoint)); }
            add(report->standings);
        }
        addState(s->route);
        for (const auto& [id, x] : s->racers) { add(x.last); add(uint64_t(x.wrongWayFor)); add(uint64_t(x.slowFor)); add(uint64_t(x.respawns)); add(uint64_t(x.finishTick)); add(uint64_t(x.wrongWay)); add(uint64_t(x.seen)); }
    }
    add(raceStandings(c, *s));
    add(uint64_t(raceFinished(*s))); add(uint64_t(raceWinner(*s)));
}

} // namespace

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"rounds", rounds}, {"zones", zones}, {"carts", carts}, {"lives", lives}, {"exits", exits}, {"bombs", bombs}, {"gates", gates}, {"clocks", clocks}, {"watchers", watchers}, {"races", races}};
    for (const auto& part : all) {
        const auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i));
            sum = 0;
            part.run();
            if (argc < 4) std::printf("%s %d %llx\n", part.name, i, (unsigned long long)sum);
        }
        if (argc > 3) std::printf("%s %.1f us\n", part.name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / runs);
    }
    if (argc < 4) { for (long k : kinds) std::printf("%ld ", k); std::printf("steps %ld refused %ld\n", steps, refused); }
}
