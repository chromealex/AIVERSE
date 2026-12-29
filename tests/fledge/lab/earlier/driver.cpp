// A driver of a race that a machine plays over race_driver.fdg. The digests come from the C++ that it took the place of.
#include "engine/core/Hash.h"
#include "engine/bots/RaceBot.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
long steps = 0, refused = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t low, int64_t high) {
    const auto x = part(low, high), y = part(low, high), z = part(low, high);
    return {x, y, z};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(v.bits()); }
void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }
using namespace nemi::lib::bots;
Real real(int64_t low, int64_t high, int64_t most) { return part(once(600) ? -1 : low, once(600) ? most * 100 + 1 : high); }
void drivers() {
    std::vector<Vec3> points(size_t(pick(once(50) ? 0 : 3, once(6) ? 200 : 40)));
    const auto turn = Real::fromRatio(1, int64_t(points.size()) + 1);
    for (size_t i = 0; i < points.size(); ++i) {
        const auto a = turn * int64_t(i), r = part(3000, 9000);
        points[i] = {fxSinTurns(a) * r, part(-300, 300), fxCosTurns(a) * r};
    }
    if (once(60) && points.size() > 2) points[1] = points[2];
    const auto line = makeRaceLine(points);
    add(uint64_t(line.has_value()));
    if (!line) return;
    for (const auto v : line->distance) add(v);
    for (const auto v : line->curvature) add(v);
    add(line->length);
    RaceBotConfig c;
    if (!once(4)) {
        c.lookahead = real(0, 2000, 1000); c.lookaheadTime = real(0, 100, 10); c.maxSpeed = real(100, 9000, 1000); c.cornerAccel = real(100, 2000, 1000);
        c.brakeDecel = real(100, 2000, 1000); c.brakeHorizon = real(0, 20000, 10000); c.speedMargin = real(0, 300, 100); c.steerGain = real(0, 300, 100);
        c.maxSteer = part(once(600) ? 0 : 1, 25); c.laneOffset = real(0, 500, 100); c.laneStep = real(0, 100, 10); c.overtakeDistance = real(0, 3000, 1000);
        c.laneWidth = real(0, 600, 100); c.carLength = real(0, 700, 100); c.carWidth = real(0, 300, 100); c.followDistance = real(0, 2000, 1000);
        c.handbrakeAngle = once(2) ? Real{} : part(1, 50); c.handbrakeSpeed = real(0, 3000, 1000);
    }
    c.skillMilli = pick(once(600) ? 99 : 100, 2000);
    c.rubberBandMilli = once(2) ? 0 : pick(0, 500);
    add(uint64_t(valid(c)));
    RaceBotState s;
    s.segment = uint32_t(once(20) ? 9999 : 0);
    uint32_t tick = uint32_t(pick(0, 9)), hint = 0;
    RaceBotView v;
    v.position = points[0];
    v.velocity = {};
    for (int i = 0; i < 60; ++i) {
        std::vector<RaceBotOpponent> near(size_t(pick(0, 6)));
        for (size_t k = 0; k < near.size(); ++k) near[k] = {int64_t(1 + (k * 5) % 7), v.position + point(-1500, 1500), point(-3000, 3000)};
        v.opponents = near;
        v.racers = uint32_t(pick(1, 9));
        v.place = uint32_t(once(300) ? 0 : pick(1, v.racers));
        const auto out = stepRaceBot(c, *line, s, tick, v);
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else {
            for (const auto x : {out->input.throttle, out->input.brake, out->input.steer, out->input.pitch, out->input.roll, out->input.yaw, out->targetSpeed}) add(x);
            add(uint64_t(out->input.handbrake));
            add(out->target);
            add(uint64_t(out->overtaking));
            const auto way = out->target - v.position;
            v.yaw = fxAtan2Turns(way.x, way.z) + part(-9, 9);
            v.velocity = fxNormalize(way) * fxMin(out->targetSpeed, 90_fx) * part(50, 130);
            v.position = v.position + v.velocity * Real::fromRatio(1, 20);
            if (once(90)) v.position = point(-8000, 8000);
        }
        for (const auto x : {uint64_t(s.segment), uint64_t(s.lastTick), uint64_t(s.overtaking), uint64_t(s.initialized)}) add(x);
        add(s.lane);
        add(s.laneTarget);
        const auto far = raceLineProgress(*line, v.position, hint, size_t(once(2) ? 0 : pick(1, 30)));
        add(far);
        add(uint64_t(hint));
        const auto [at, side] = raceLinePoint(*line, far + part(-20000, 90000));
        add(at); add(side.x); add(side.y);
        tick += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

} // namespace

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"drivers", drivers}};
    for (const auto& part : all) {
        const auto start = std::chrono::steady_clock::now();
        const long before = steps, off = refused;
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i));
            sum = 0;
            part.run();
            if (argc < 4) std::printf("%s %d %llx\n", part.name, i, (unsigned long long)sum);
        }
        if (argc > 3) std::printf("%s %.1f us\n", part.name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / runs);
        else std::printf("%s steps %ld refused %ld\n", part.name, steps - before, refused - off);
    }
}
