// rubble.fdg, bearing.fdg and splinters.fdg give the numbers that the C++ they replaced gave, on every machine.
#include "engine/destruction/Debris.h"
#include "engine/destruction/Load.h"
#include "engine/destruction/Split.h"
#include <chrono>
#include <cstdio>
namespace ds = nemi::destruction;

struct Dice {
    uint64_t state;
    int operator()(int a, int b) {
        state = state * 6364136223846793005ull + 1442695040888963407ull;
        return a + int((state >> 33) % uint64_t(b - a + 1));
    }
};
template <class T> static void add(uint64_t& sum, const std::vector<T>& list) {
    const auto* v = reinterpret_cast<const uint32_t*>(list.data());
    for (size_t i = 0; i < list.size() * sizeof(T) / 4; ++i) sum = (sum ^ v[i]) * 1099511628211ull;
}

struct Heap {
    std::vector<ds::DebrisState> bodies;
    std::vector<ds::DebrisSpin> spins;
    std::vector<ds::DebrisStatic> boxes;
    ds::DebrisParams rules;
    Heap(int n, int m, int wide, uint64_t seed) : bodies(size_t(n)), spins(size_t(n)), boxes(size_t(m)) {
        Dice d{seed};
        for (auto& b : bodies) {
            for (size_t a = 0; a < 3; ++a) b.pos[a] = d(a == 1 ? 0 : -wide, wide), b.vel[a] = d(-30000, 30000), b.half[a] = d(20, 600);
            b.pos[3] = d(0, 5) ? 0 : ds::kDebrisGhost;
        }
        for (auto& s : spins)
            for (size_t a = 0; a < 3; ++a) s.spin[a] = d(-900, 900);
        for (auto& b : boxes)
            for (size_t a = 0; a < 3; ++a) b.centre[a] = d(-wide, wide), b.half[a] = d(100, 900);
        rules.motion = {178, 0, int(seed % 200), 150};
        rules.limits = {1500, 160, n, m};
        rules.shape = {int(seed % 3) * 400, 0, 0, 0};
    }
    void step() { ds::debrisTickReference(bodies, spins, boxes, rules); }
};

static uint64_t rubble() {
    uint64_t sum = 0;
    for (uint64_t k = 1; k < 9; ++k) {
        Heap h(40, 12, 1500 * int(k), k);
        for (int t = 0; t < 180; ++t) h.step(), add(sum, h.bodies), add(sum, h.spins);
    }
    return sum;
}

static uint64_t weight() {
    uint64_t sum = 0;
    Dice d{5};
    for (int k = 0; k < 24; ++k) {
        ds::LoadGraph g;
        std::vector<ds::AreaChunk> chunks;
        const int wide = 6, n = 60;
        std::vector<std::vector<uint32_t>> beside(n);
        for (int i = 0; i < n; ++i)
            for (int j : {i + 1, i + wide})
                if (j < n && d(0, 5)) beside[size_t(i)].push_back(uint32_t(j)), beside[size_t(j)].push_back(uint32_t(i));
        g.offsets.push_back(0);
        for (int i = 0; i < n; ++i) {
            const std::array<int32_t, 6> box{i % wide * 700 + d(-90, 90), i / wide * 800, d(-200, 200), i % wide * 700 + 700, i / wide * 800 + 800, 900};
            g.mass.push_back(uint32_t(d(1, 5000)));
            g.anchor.push_back(i < wide && d(0, 2));
            if (k % 3) g.height.push_back(uint32_t(box[1]));
            if (k % 3 == 2) g.box.push_back(box);
            chunks.push_back({{box[0], box[1], box[2], d(0, 900)}, {box[3], box[4], box[5], d(0, 9) > 0}});
            auto& list = beside[size_t(i)];
            std::sort(list.begin(), list.end());
            g.adjacency.insert(g.adjacency.end(), list.begin(), list.end());
            g.offsets.push_back(uint32_t(g.adjacency.size()));
        }
        if (!ds::validLoadGraph(g)) return 0;
        for (const bool shared : {false, true}) {
            const auto r = ds::loadPathsReference(g, shared);
            add(sum, r.level), add(sum, r.parent), add(sum, r.load), add(sum, ds::bendingStress(g, r));
        }
        std::vector<ds::AreaRequest> blasts(5);
        for (auto& b : blasts) b.centre = {d(0, 4000), d(0, 8000), d(-500, 900), d(1, 6000)}, b.amount[0] = uint32_t(d(1, 1 << 30));
        add(sum, ds::areaDamageReference(chunks, blasts));
    }
    return sum;
}

static uint64_t pieces() {
    uint64_t sum = 0;
    Dice d{9};
    for (int k = 0; k < 40; ++k) {
        ds::SplitInput in;
        in.grid = uint32_t(d(2, 14));
        in.weight = {256, d(1, 256), d(1, 256)};
        const std::array<int32_t, 3> focus{d(0, 60), d(0, 60), d(0, 60)};
        in.sites = ds::splitSites(uint64_t(k) * 0x123456789abcdefull, in.grid, uint32_t(d(2, 32)), k % 2 ? &focus : nullptr, 20);
        if (!ds::validSplitInput(in)) return 0;
        const auto r = ds::splitReference(in);
        add(sum, in.sites), add(sum, r.labels), add(sum, r.cells), add(sum, r.contacts);
    }
    return sum;
}

int main() {
    // written down from the C++ of 6.0.0 before the move
    constexpr uint64_t kExpected[]{0xe5631c2b1884331cull, 0xa0f54bd5f5e9cc5dull, 0x5e3b83c44dcb677eull};
    const uint64_t sums[]{rubble(), weight(), pieces()};
    int failed = 0;
    for (int k = 0; k < 3; ++k)
        if (sums[k] != kExpected[k]) std::printf("rubble %d: 0x%016llxull\n", k, static_cast<unsigned long long>(sums[k])), ++failed;
    Heap h(1000, 500, 40000, 3);
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < 20; ++i) h.step();
    std::printf("bench 1000 bodies, 500 boxes: %.3f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / 20);
    std::puts(failed ? "rubble: FAILED" : "rubble: OK");
    return failed != 0;
}
