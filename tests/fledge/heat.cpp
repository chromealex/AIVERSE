// heat.fdg gives the numbers that the C++ it replaced gave, on every machine.
#include "engine/world/heat/HeatField.h"
#include <chrono>
#include <cstdio>
using namespace nemi::heat;

struct Rolls {
    uint32_t state;
    int below(int n) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return int(state % uint32_t(n)); }
};

int main() {
    // written down from the C++ of 6.0.0 before the move
    constexpr uint64_t kExpected[]{0x8b921bb4dc515097ull, 0x4e949f56da1bf8e8ull, 0xce10e732d2fad060ull,
                                   0x3260ef018f13c6c2ull, 0x55d8428c38d4a53bull, 0xbd50f197e077cbcaull};
    int failed = 0;
    for (int round = 0; round < 6; ++round) {
        Rolls r{uint32_t(round) * 977u + 5u};
        HeatConfig c;
        c.size = {1 + r.below(37), 2 + r.below(9), 1 + r.below(9)};
        c.speed = round % 3 ? 100.f : 20000.f;
        c.drains = round % 2;
        HeatField f(c);
        for (int z = 0; z < c.size[2]; ++z) for (int y = 0; y < c.size[1]; ++y) for (int x = 0; x < c.size[0];) {
            const auto m = uint8_t(r.below(int(materials().size()) + 1));
            for (int run = 1 + r.below(12); run-- && x < c.size[0]; ++x) f.set(x, y, z, m, float(r.below(4000)));
        }
        f.air({{3, 2, 2}, 5, 3000, 8});
        uint64_t digest = 0;
        for (int i = 0; i < 60; ++i) {
            const auto t = f.step();
            digest = (digest ^ f.checksum() ^ uint64_t(t.melted + 7 * t.frozen + 31 * t.boiled + 101 * t.moved + 307 * t.fell + 1009 * t.drained)) * 1099511628211ull;
        }
        for (const int32_t e : f.energies()) if (e < 0 || e > kMaxEnergy) { std::printf("energy %d\n", e); ++failed; }
        if (digest != kExpected[round]) { std::printf("round %d: 0x%016llxull\n", round, static_cast<unsigned long long>(digest)); ++failed; }
    }
    HeatConfig c;
    c.size = {96, 32, 96};
    HeatField f(c);
    f.box({10, 0, 10}, {70, 20, 70}, "ice", 263);
    f.box({10, 0, 30}, {70, 20, 10}, "iron", 1500);
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < 10; ++i) f.conduct();
    std::printf("bench conduct 96x32x96: %.2f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / 10);
    std::puts(failed ? "heat: FAILED" : "heat: OK");
    return failed != 0;
}
