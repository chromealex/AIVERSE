// Rules of a match (engine/fledge/MatchRules.h). The recorded results must not change with the platform. They are those of
// the Fledge code after 600000 random matches in which it and the Lua before it agreed (docs/agent-handoffs/fledge-apps-match-rules.md).
#include "by_order.h"
#include "engine/fledge/MatchRules.h"
#include <cstdio>
#include <cstring>
using namespace nemi;
using namespace nemi::fledge;

static uint64_t state = 1;
static uint64_t next() {
    state ^= state << 13u;
    state ^= state >> 7u;
    state ^= state << 17u;
    return state;
}
static int32_t below(int32_t n) { return int32_t(next() % uint64_t(n)); }

static uint32_t hash = 0;
static void add(int64_t value) {
    for (unsigned shift = 0; shift < 64; shift += 8) hash = (hash ^ uint32_t((uint64_t(value) >> shift) & 255u)) * 16777619u;
}
static void add(Fixed value) { add(value.raw); }
static void add(FloatReal value) {
    int64_t bits;
    std::memcpy(&bits, &value.v, sizeof bits);
    add(bits);
}

template <class S> static S part(int32_t most) { return S::fromRatio(below(most * 64), 64); }

template <class S> static uint32_t digest() {
    state = 1;
    hash = 2166136261u;
    for (int round = 0; round < 20000; ++round) {
        const MatchRules rules{below(20), below(8), below(2), below(2), below(2), below(2), below(3)};
        std::vector<MatchSide> sides;
        std::vector<S> tickets, points;
        for (int32_t i = below(6); i > 0; --i) {
            sides.push_back({below(10), i, below(4), below(8) > 0, below(8) == 0, below(4) > 0, below(64)});
            tickets.push_back(S::fromInt(below(3) - 1));
            points.push_back(part<S>(3));
        }
        for (const int32_t slot : lostSides<S>(rules, sides, tickets)) add(int64_t(slot));
        add(int64_t(wonBy<S>(rules, sides, points, below(30), part<S>(1), below(40))));

        std::vector<MatchWave> waves;
        std::vector<S> growth;
        std::vector<WaveGroup> groups;
        for (int32_t i = below(4); i > 0; --i) {
            const auto first = int32_t(groups.size());
            for (int32_t k = below(4); k > 0; --k) groups.push_back({below(9), below(5)});
            waves.push_back({below(6), below(4), below(5) - 1, below(5), first, int32_t(groups.size())});
            growth.push_back(part<S>(2));
        }
        for (const auto& step : dueWaves<S>(waves, growth, groups, below(12))) {
            add(step.count);
            add(int64_t(step.wave));
            add(int64_t(step.kind));
        }
        add(waveOffset<S>(part<S>(1), part<S>(9)));
        add(grownCost<S>(part<S>(90), part<S>(1), below(9)));
        add(sellShare<S>(part<S>(1), part<S>(50), part<S>(60)));

        std::vector<int32_t> pool, open;
        for (int32_t i = below(5); i > 0; --i) {
            pool.push_back(below(6));
            open.push_back(below(2));
        }
        add(int64_t(pickBuilding(pool, open, below(9) - 2, 6, {[](void*, int32_t n) { return below(n); }, nullptr})));
    }
    return hash;
}

int main() {
    const uint32_t fixed = digest<Fixed>(), floating = digest<FloatReal>();
    std::printf("fixed %08x, float %08x\n", fixed, floating);
    return fixed == BY_ORDER(0xe2f4df31u, 0x845cdf28u) && floating == BY_ORDER(0x3bb48f11u, 0x5476957au) ? 0 : 1;
}
