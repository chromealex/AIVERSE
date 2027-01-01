// cloth.fdg gives the numbers that the C++ it replaced gave, on every machine.
#include "engine/cloth/Cloth.h"
#include <bit>
#include <chrono>
#include <cstdio>
using namespace nemi::cloth;

static uint64_t hang(int k) {
    Settings s;
    s.cells = 6 + 3 * k;
    s.substeps = 1 + k;
    s.width = 1.5f + float(k);
    s.bendCompliance = k == 1 ? 0 : .002f;
    Cloth cloth(std::make_shared<const Grid>(s), {});
    const Capsule shapes[]{{{.5f, -1, .4f}, {1.5f, -1.25f, .4f}, .375f}, {{1, -2.5f, .25f}, {1, -2.5f, .25f}, .5f}};
    Environment air;
    air.floor = -2.75f;
    air.capsules = shapes;
    uint64_t sum = 0;
    for (int i = 0; i < 150; ++i) {
        if (i == 60) cloth.movePins({.25f, .125f, 0});
        cloth.windScale = i % 50 < 25 ? 1.f : .5f;
        cloth.step(i % 10 ? 1.f / 64 : 1.f / 16, air);
        for (auto p : cloth.positions()) for (float v : {p.x, p.y, p.z}) sum = (sum ^ std::bit_cast<uint32_t>(v + 0.f)) * 1099511628211ull;
        sum = (sum ^ std::bit_cast<uint32_t>(cloth.maxStretch())) * 1099511628211ull;
    }
    return cloth.healthy() ? sum : 0;
}

int main() {
    // written down from the C++ of 6.0.0 before the move
    constexpr uint64_t kExpected[]{0x25e97ff095c3add1ull, 0x7ccb5a045b57d340ull, 0xdd75be07c98f9b73ull};
    int failed = 0;
    for (int k = 0; k < 3; ++k) if (const uint64_t sum = hang(k); sum != kExpected[k]) { std::printf("cloth %d: 0x%016llxull\n", k, static_cast<unsigned long long>(sum)); ++failed; }
    Cloth cloth(std::make_shared<const Grid>(Settings{}), {});
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < 100; ++i) { cloth.step(1.f / 60, {}); cloth.wake(); }
    std::printf("bench 24x24 cells: %.3f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / 100);
    std::puts(failed ? "cloth: FAILED" : "cloth: OK");
    return failed != 0;
}
