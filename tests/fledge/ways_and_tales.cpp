// Ways of vehicles, clocks of attacks, small stories and how often cloth moves (engine/fledge/traffic_ways.fdg, weapon_clock.fdg, small_stories.fdg,
// cloth_lod.fdg) against the digests of the C++ code they came from, on random numbers.
#include "engine/cloth/TemporalLod.h"
#include "engine/mechanics/AttackTiming.h"
#include "engine/mechanics/Narrative.h"
#include "engine/mechanics/traffic/TrafficRoutes.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <memory>
#include <random>
#include <stdexcept>
using namespace nemi;
using namespace nemi::lib::mechanics;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real num(int64_t a, int64_t b) { return Real::fromRatio(in(a * 4096, b * 4096), 4096); }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void d(double v) { if (v == 0) v = 0; uint64_t b; std::memcpy(&b, &v, 8); u(v != v ? 1 : b); }
    void r(Real v) { d(v.toDouble()); }
};
static int kinds[8];

static uint64_t exits() {
    Sum s;
    const int w = int(in(8, 40)), h = int(in(8, 40));
    std::vector<uint8_t> road(size_t(w * h));
    const auto band = [&](int at, int wide, bool along, int from, int to) {
        for (int a = from; a <= to; ++a)
            for (int k = 0; k < wide; ++k) {
                const int x = along ? a : at + k, z = along ? at + k : a;
                if (x >= 0 && z >= 0 && x < w && z < h) road[size_t(z * w + x)] = 1;
            }
    };
    for (int at = int(in(0, 5)); at < h;) { const int wide = int(in(1, 6)); const int from = int(in(-20, w / 2)), to = int(in(w / 2, w + 20)); band(at, wide, true, from, to); at += wide + int(in(3, 9)); }
    for (int at = int(in(0, 5)); at < w;) { const int wide = int(in(1, 6)); const int from = int(in(-20, h / 2)), to = int(in(h / 2, h + 20)); band(at, wide, false, from, to); at += wide + int(in(3, 9)); }
    TrafficNetConfig c; if (chance(30)) c.laneWidth = num(1, 3); c.parkingLanes = int(in(0, 1));
    auto net = buildTrafficNet(w, h, road, c);
    const int pieces = int(net.pieces.size()), junctions = int(net.junctions.size());
    if (pieces) for (int k = 0; k < 30; ++k) {
        const int junction = int(in(-1, junctions)), incoming = int(in(-1, 3)), from = int(in(0, pieces - 1)), to = int(in(0, pieces - 1)), usual = int(in(0, 3));
        const Real wide = chance(50) ? Real::fromInt(4) : num(0, 6);
        const int side = trafficWideExit(net, junction, incoming, from, to, usual, wide);
        if (side != usual) ++kinds[0];
        s.u(uint64_t(side));
    }
    return s.h;
}

static uint64_t detours() {
    Sum s;
    TrafficDetourConfig c;
    if (chance(70)) c.radius = int(in(0, 14));
    if (chance(40)) c.step = num(0, 1) + Real::fromRatio(1, 16);
    if (chance(30)) c.goalTolerance = num(0, 3);
    if (chance(30)) c.maxLeg = num(0, 5);
    if (chance(30)) c.samplesPerCell = int(in(0, 20));
    const Vec2 start{num(-50, 50), num(-50, 50)}, goal = start + Vec2{num(-4, 4), num(-4, 4)};
    struct Box { Vec2 low, high; };
    std::vector<Box> boxes(size_t(in(0, 6)));
    for (auto& b : boxes) { b.low = start + Vec2{num(-4, 3), num(-4, 3)}; b.high = b.low + Vec2{num(0, 3), num(0, 3)}; }
    int asked = 0;
    const auto route = trafficLocalDetour(start, goal, [&](Vec2 p) {
        ++asked;
        for (const auto& b : boxes) if (p.x > b.low.x && p.x < b.high.x && p.y > b.low.y && p.y < b.high.y) return false;
        return true;
    }, c);
    kinds[route.empty() ? 1 : 2]++;
    s.u(route.size()); s.u(uint64_t(asked));
    for (const auto& p : route) { s.r(p.x); s.r(p.y); }
    return s.h;
}

static uint64_t attacks() {
    Sum s;
    AttackTimingState state; Real cooldown{};
    const auto see = [&] { s.u(uint64_t(state.phase)); s.u(state.target.packed()); s.r(state.remaining); s.r(cooldown); };
    const Real tick = chance(50) ? Real::fromRatio(1, in(1, 60)) : num(0, 1);
    for (int i = 0; i < 60; ++i) {
        const Real passed = chance(80) ? tick : num(-1, 2);
        if (state.phase == WeaponAttackPhase::Idle && chance(60)) {
            const Entity target{uint32_t(in(1, 9)), 1};
            const Real windup = chance(50) ? tick * int(in(0, 6)) : num(-1, 2);
            beginAttackWindup(state, target, windup);
        }
        else if (state.phase == WeaponAttackPhase::Windup && chance(5)) cancelAttackWindup(state);
        if (state.phase == WeaponAttackPhase::Windup) {
            const auto step = consumeAttackPhase(state, passed);
            s.u(step.complete); s.r(step.unused); see();
            if (step.complete) { commitAttackRelease(state, chance(60) ? num(0, 1) : Real{}); cooldown = num(0, 1); }
        } else if (chance(80)) {
            const auto rest = consumeAttackRest(state, cooldown, passed);
            s.r(rest.available); s.u(rest.recoveryCompleted); kinds[3] += rest.recoveryCompleted;
        } else s.u(advanceAttackPhase(state, passed));
        see();
    }
    return s.h;
}

static uint64_t stories() {
    Sum s;
    Story g;
    const int nodes = int(in(1, 7));
    const int wrong = chance(20) ? int(in(1, 7)) : 0;
    const auto key = [&] { return wrong == 1 && chance(5) ? in(-1, 0) : in(1, 5); };
    for (int i = 1; i <= nodes; ++i) {
        StoryNode n; n.id = wrong == 2 && chance(20) ? i + 1 : i; n.textKey = wrong == 3 && chance(20) ? "" : "n";
        for (int k = int(in(0, 4)); k > 0; --k) {
            StoryChoice c; c.id = wrong == 4 ? in(0, 6) : k * 3 % 7 + 1; c.next = in(0, wrong == 5 ? nodes + 1 : nodes); c.textKey = wrong == 6 && chance(20) ? "" : "c";
            for (int q = int(in(0, 2)); q > 0; --q) { const int64_t f = key(), low = in(-3, 1), high = in(wrong == 7 ? -3 : 1, 4); c.conditions.push_back({f, low, high}); }
            for (int q = int(in(0, 3)); q > 0; --q) { FactChange f; f.key = key(); f.value = chance(4) ? (chance(50) ? INT64_MAX : INT64_MIN) : in(-3, 3); f.add = chance(50); c.changes.push_back(f); }
            n.choices.push_back(c);
        }
        g[wrong == 1 && chance(10) ? 0 : i] = n;
    }
    const bool good = valid(g); s.u(good); kinds[good ? 4 : 5]++;
    std::map<int64_t, int64_t> facts;
    for (int k = int(in(0, 5)); k > 0; --k) { const int64_t f = key(); facts[f] = in(-3, 3); }
    auto state = beginStory(g, in(1, nodes + chance(5)), facts);
    s.u(state.has_value());
    if (!state) { state.emplace(); state->node = in(0, nodes); state->facts = facts; }
    if (chance(3)) state->visits[in(1, nodes)] = INT64_MAX;
    uint64_t command = 0;
    for (int i = 0; i < 20; ++i) {
        const auto open = storyChoices(g, *state);
        for (auto c : open) s.u(uint64_t(c));
        command += uint64_t(in(chance(5) ? 0 : 1, 3));
        const int64_t id = open.empty() || chance(15) ? in(0, 7) : open[size_t(in(0, int64_t(open.size()) - 1))];
        const bool taken = chooseStory(g, *state, id, command); s.u(taken); kinds[6] += taken;
        s.u(uint64_t(state->node)); s.u(state->complete); s.u(state->lastCommand);
        for (const auto* m : {&state->facts, &state->visits}) { s.u(m->size()); for (auto [k, v] : *m) { s.u(uint64_t(k)); s.u(uint64_t(v)); } }
    }
    return s.h;
}

static uint64_t cloths() {
    using namespace nemi::cloth;
    Sum s;
    LodSettings l;
    const auto metres = [&](int a, int b) { return float(in(a * 8, b * 8)) / 8; };
    if (chance(50)) { l.distances = {metres(1, 9), metres(chance(10) ? 1 : 9, 20), metres(20, 50)}; l.hysteresis = float(in(-1, 33)) / 64; }
    if (chance(30)) l.periods = {unsigned(in(1, 30) / 30 + 1), unsigned(in(1, 3)), unsigned(in(3, 4)), unsigned(in(4, 7))};
    l.stagger = chance(60);
    std::unique_ptr<TemporalLod> lod;
    try { lod = std::make_unique<TemporalLod>(l); } catch (const std::invalid_argument& e) { for (const char* c = e.what(); *c; ++c) s.u(uint64_t(*c)); return s.h; }
    Settings set; set.cells = 3; set.substeps = 1; set.iterations = 1;
    auto grid = std::make_shared<Grid>(set);
    std::vector<Cloth> list;
    for (int i = int(in(1, 6)); i > 0; --i) list.emplace_back(grid, Vec{metres(0, 80), 0, 0});
    const int workers = int(in(1, 3)); const bool shared = chance(60);
    Batch batch(workers, shared);
    if (chance(20)) lod->setMinimumLevel(unsigned(in(0, 4)));
    Environment air;
    std::vector<LodHint> hints;
    for (int t = 0; t < 40; ++t) {
        if (chance(10)) lod->requestUpdate(size_t(in(0, 6)));
        if (chance(5)) lod->setEnabled(chance(60));
        if (chance(5)) list[size_t(in(0, int64_t(list.size()) - 1))].active = chance(60);
        if (chance(10)) { hints.clear(); if (chance(50)) for (size_t i = 0; i < list.size(); ++i) { const int level = int(in(-1, chance(5) ? 4 : 3)); hints.push_back({level, chance(80)}); } }
        lod->step(list, batch, Vec{metres(-20, 60), 0, 0}, air, {}, hints);
        for (float v : lod->timeSteps()) s.d(v);
        for (size_t n : lod->counts()) s.u(n);
        for (const auto& c : list) s.d(c.positions()[c.positions().size() - 1].y);
    }
    ++kinds[7];
    return s.h;
}

int main(int argc, char** argv) {
    const char* names[] = {"exits", "detours", "attacks", "stories", "cloths"};
    uint64_t (*parts[])() = {exits, detours, attacks, stories, cloths};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 300;
    const uint64_t wanted[2][5] = {{0xfbd92a41f4e386e2, 0xe6e6255bd97ea83c, 0x280d387a1099e5a6, 0xb224a791821854a8, 0xb6b2a6d249405da0},
                                   {0xfbd92a41f4e386e2, 0xe6e6255bd97ea83c, 0x8e5af013099d3952, 0xb224a791821854a8, 0xb6b2a6d249405da0}};
    int bad = 0;
    for (int k = 0; k < 5; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < (k == 4 ? cases / 4 : cases); ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: %016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "ways_and_tales FAILED\n" : "ways_and_tales ok\n");
    return bad;
}
