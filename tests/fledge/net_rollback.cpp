// A match that runs ahead of the server and goes back (engine/net/Rollback.h, engine/fledge/net_rollback.fdg): a small game with late and
// changed commands, pauses, speeds and new connections gives the sum that the C++ of before gave.
#include "engine/net/Rollback.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <stdexcept>

using namespace nemi;
using namespace nemi::net;

namespace {
std::mt19937_64 numbers;
uint64_t sum = 1469598103934665603ull;
bool telling = false, breaks = false;
int64_t goal = 0;

int below(int n) { return int(numbers() % uint64_t(n)); }
void add(int64_t x) { sum = (sum ^ uint64_t(x)) * 1099511628211ull; }

struct Place { int64_t x = 0; };
struct Score { int64_t points = 0, speed = 4; };

class Game {
public:
    std::string name() const { return "rollback"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        for (int i = 0; i < 8; ++i) sim.world().add<Place>(sim.world().create(), Place{i});
        sim.world().setResource<Score>();
        sim.addSystem("move", [](Simulation& s) {
            if (breaks) throw std::runtime_error("the game breaks");
            auto& score = *s.world().resource<Score>();
            s.world().each<Place>([&](Entity, Place& p) { p.x = p.x * 31 + score.points; });
            ++score.points;
        });
    }
    void applyCommand(Simulation& sim, const Command& c) {
        auto& score = *sim.world().resource<Score>();
        score.points = score.points * 3 + c.param + c.player;
        if (c.param % 5 == 0) score.speed = 1 + c.param % 9;
    }
    void hashState(Simulation& sim, Hasher& h) {
        sim.world().each<Place>([&](Entity, Place& p) { h.i64(p.x); });
        h.i64(sim.world().resource<Score>()->points);
        h.i64(sim.world().resource<Score>()->speed);
    }
    double speedScale(Simulation& sim) { return double(sim.world().resource<Score>()->speed) / 4; }
    int result(Simulation& sim) { return goal && sim.tick() >= uint32_t(goal) && sim.world().resource<Score>()->points % 3 == 1 ? 1 : 0; }
};

void add(const Command& c) { add(c.tick); add(c.player); add(c.seq); add(c.param); }

void state(RollbackSession& s, Simulation& sim, uint64_t now) {
    add(int64_t(sim.checksum())); add(s.tick()); add(s.confirmedNext()); add(s.drift(now)); add(s.confirmedResult()); add(s.resultTick());
    add(int64_t(s.resultHash())); add(s.broken()); add(s.atStop()); add(int64_t(s.renderAlpha() * 1e9)); add(int64_t(s.clockRate() * 65536));
    const SessionStats& c = s.stats();
    add(c.rollbacks); add(c.resimulatedTicks); add(c.maxRollback); add(c.stallUpdates); add(c.predictedTicks);
    add(int64_t(s.confirmedChecksums().size()));
    for (const auto& [tick, hash] : s.confirmedChecksums()) { add(tick); add(int64_t(hash)); }
    if (telling) std::printf("  tick %u of %u drift %d result %d at %u broken %d stop %d back %u again %u longest %u stalls %u ahead %u sums %zu %016llx\n", s.tick(),
                             s.confirmedNext(), s.drift(now), s.confirmedResult(), s.resultTick(), s.broken(), s.atStop(), c.rollbacks, c.resimulatedTicks, c.maxRollback,
                             c.stallUpdates, c.predictedTicks, s.confirmedChecksums().size(), (unsigned long long)sum);
}

void round(int number) {
    numbers.seed(uint64_t(number));
    goal = below(3) ? 0 : 20 + below(100);
    Simulation sim({uint64_t(number), uint32_t(below(4) ? 20 : 30), 1, true}, std::make_unique<Game>());
    sim.setup(Json::object(), Json::object());
    uint32_t stop = UINT32_MAX;
    uint64_t now = 1000;
    std::vector<Command> known;          // what the server has, for the next confirmation
    double serverTick = 0;
    double rate = 1;
    for (int part = 0; part < 1 + below(3); ++part) {   // each is a session of its own on the same match
        SessionConfig cfg;
        cfg.inputDelay = uint32_t(below(4));
        cfg.rollbackWindow = uint32_t(below(10));
        cfg.checksumInterval = uint32_t(below(4) * 5);
        cfg.catchUpBudgetMs = 1000000;
        cfg.retainCheckpoints = below(2);
        cfg.incrementalWorldSnapshots = below(2);
        std::vector<uint8_t> mine;
        if (below(6)) mine.push_back(1);
        if (!below(5)) mine.push_back(3);
        known.clear();
        std::vector<std::pair<uint32_t, uint64_t>> sums;
        RollbackSession s(sim, cfg, mine,
                          [&](uint32_t tick, const std::vector<Command>& list) {
                              add(tick); add(int64_t(list.size()));
                              for (const auto& c : list) {
                                  add(c);
                                  Command there = c;
                                  if (!below(8)) there.tick += uint32_t(below(4));   // too late for its tick
                                  if (below(30)) known.push_back(there);
                              }
                          },
                          [&](uint32_t tick, uint64_t hash) { add(tick); add(int64_t(hash)); sums.emplace_back(tick, hash); });
        if (below(3)) s.setRollbackHook([&](bool before) { add(before); add(sim.tick()); });
        if (below(3)) s.setClockRateSender([&](uint32_t tick, uint32_t q) { add(tick); add(q); if (below(2)) { rate = q / 65536.0; s.clockRate(uint32_t(serverTick), q, 40, now); } });
        const int steps = 40 + below(200), lag = below(12);
        const bool silent = !below(6);
        serverTick = std::max(serverTick, double(sim.tick()));
        for (int i = 0; i < steps; ++i) {
            const uint64_t ms = uint64_t(below(20) ? 10 + below(30) : below(1500));
            now += ms;
            serverTick += double(ms) * sim.tickRate() / 1000 * rate;
            if (below(2)) {
                Command c;
                c.player = uint8_t(1 + below(3)); c.type = 1; c.param = below(50);
                if (below(3)) add(sim.submit(c));
                else { c.tick = s.confirmedNext() + uint32_t(below(6)); c.player = 2; c.seq = uint32_t(1000 + i); known.push_back(c); }
            }
            const int64_t ready = int64_t(serverTick) - below(lag + 1);
            if (ready > s.confirmedNext() && below(3)) {
                uint32_t first = s.confirmedNext();
                const uint32_t count = uint32_t(std::min<int64_t>(ready - first, 1 + below(40)));
                std::vector<Command> list, later;
                for (auto& c : known) {
                    if (c.tick < first) c.tick = first + count;
                    (c.tick < first + count ? list : later).push_back(c);
                }
                known = later;
                if (!below(400)) first += uint32_t(1 + below(3));   // a hole
                if (!below(30) && first > 3) { s.confirm(first - 3, 2, {}); }
                s.confirm(first, count, list);
            }
            if (!silent && below(3)) s.serverTime(uint32_t(serverTick), uint32_t(below(90)), now);
            if (!below(50)) stop = stop == UINT32_MAX ? sim.tick() + uint32_t(below(20)) : UINT32_MAX, s.setStopTick(stop);
            if (!below(90)) s.setControlled(below(2) ? std::vector<uint8_t>{1} : std::vector<uint8_t>{});
            if (!below(60)) s.resendUnconfirmed();
            add(s.update(double(ms) / 1000, now));
            if (!below(4)) state(s, sim, now);
            if (!sums.empty() && !below(5)) {
                const auto& [tick, hash] = sums[size_t(below(int(sums.size())))];
                const auto kept = s.checkpoint(tick, below(5) ? hash : hash + 1);
                add(kept ? kept->tick : 0);
            }
        }
        state(s, sim, now);
        if (s.tick() > s.confirmedNext()) return;   // a new session begins on a confirmed state
    }
}

// What the game throws comes through.
bool throws() {
    goal = 0;
    Simulation sim({1, 20, 1, true}, std::make_unique<Game>());
    sim.setup(Json::object(), Json::object());
    RollbackSession s(sim, {}, {1}, [](uint32_t, const std::vector<Command>&) {}, [](uint32_t, uint64_t) {});
    s.update(0.1, 100);
    breaks = true;
    bool came = false;
    try { s.update(0.1, 200); } catch (const std::runtime_error& e) { came = !std::strcmp(e.what(), "the game breaks"); }
    breaks = false;
    return came && s.tick() == 2 && !s.broken();
}
} // namespace

// net_rollback [FIRST COUNT [x]]: the sum of each round, x: with every state.
int main(int argc, char** argv) {
    const int first = argc > 2 ? std::atoi(argv[1]) : 0, count = argc > 2 ? std::atoi(argv[2]) : 300;
    telling = argc > 3;
    if (!throws()) { std::printf("an error of the game got lost\n"); return 1; }
    for (int i = first; i < first + count; ++i) {
        round(i);
        if (argc > 2) std::printf("%d %016llx\n", i, (unsigned long long)sum);
    }
    const uint64_t want = 0xd73a26810c6480b0ull;
    std::printf("%016llx\n", (unsigned long long)sum);
    return argc > 2 || sum == want ? 0 : 1;
}
