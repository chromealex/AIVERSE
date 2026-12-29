#include "engine/cloth/TemporalLod.h"
#include "engine/mechanics/AttackTiming.h"
#include "engine/mechanics/Narrative.h"
#include "engine/mechanics/traffic/TrafficRoutes.h"
#include <chrono>
#include <cstdio>
using namespace nemi; using namespace nemi::lib::mechanics;
template <class F> static void time(const char* n, int k, F f) { double best = 1e30; for (int r = 0; r < 7; ++r) { auto a = std::chrono::steady_clock::now(); for (int i = 0; i < k; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / k); } printf("%s %.1f ns  ", n, best); }
int main() {
    volatile int64_t sink = 0; AttackTimingState s; Real cd{}; const Real t = Real::fromRatio(1, 60);
    time("windup", 200000, [&](int i) { if (i % 9 == 0) beginAttackWindup(s, Entity{1, 1}, Real::fromRatio(1, 8)); sink = sink + consumeAttackPhase(s, t).complete; });
    time("rest", 200000, [&](int i) { if (i % 9 == 0) { s.phase = WeaponAttackPhase::Recovery; s.remaining = Real::fromRatio(1, 8); cd = Real::fromRatio(1, 9); } sink = sink + consumeAttackRest(s, cd, t).recoveryCompleted; });
    time("detour", 60, [&](int) { sink = sink + int64_t(trafficLocalDetour(Vec2{}, Vec2{Real::fromInt(3), {}}, [](Vec2 p) { return !(p.x > Real::fromInt(1) && p.x < Real::fromInt(2) && p.y > Real::fromInt(-1)); }).size()); });
    std::vector<uint8_t> road(200 * 200); for (int z = 0; z < 200; ++z) for (int x = 0; x < 200; ++x) road[size_t(z * 200 + x)] = z % 20 < 4 || x % 20 < 4;
    auto net = buildTrafficNet(200, 200, road, {});
    time("exit", 2000, [&](int i) { sink = sink + trafficWideExit(net, i % int(net.junctions.size()), 0, 0, i * 7 % int(net.pieces.size()), 1); });
    Story g; for (int i = 1; i <= 20; ++i) { StoryNode n{i, "n", {}}; for (int k = 1; k <= 3; ++k) n.choices.push_back({k, i % 20 + 1, "c", {{1, 0, 9}}, {{k, 1, true}}}); g[i] = n; }
    auto st = *beginStory(g, 1, {{1, 1}}); uint64_t c = 0;
    time("choices", 3000, [&](int) { sink = sink + int64_t(storyChoices(g, st).size()); });
    time("choose", 3000, [&](int) { sink = sink + chooseStory(g, st, 2, ++c); });
    { using namespace nemi::cloth; Settings set; set.cells = 3; set.substeps = 1; set.iterations = 1; auto grid = std::make_shared<Grid>(set); std::vector<Cloth> l; for (int i = 0; i < 64; ++i) { l.emplace_back(grid, Vec{float(i * 2), 0, 0}); }
      Batch b(1, true); TemporalLod lod; time("cloth64", 200, [&](int) { lod.step(l, b, {}, {}); sink = sink + int64_t(lod.counts()[0]); }); }
    puts("");
}
