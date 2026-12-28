// soft_ground.fdg and soft_body.fdg give the numbers that the C++ they replaced gave, on every machine.
#include "engine/world/ground/SoftBody.h"
#include <bit>
#include <chrono>
#include <cstdio>
using namespace nemi::ground;

struct Rolls {
    uint32_t state;
    int below(int n) { state ^= state << 13; state ^= state >> 17; state ^= state << 5; return int(state % uint32_t(n)); }
    float part() { return float(below(1024)) / 1024; }
};
template <class F> static double milliseconds(int times, F run) {
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < times; ++i) run();
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count() / times;
}

int main() {
    // written down from the C++ of 6.0.0 before the move: the ground with what the tools felt, the body with its forces
    constexpr uint64_t kExpected[][2]{
        {0x59d63360996a5360ull, 0x83a40a6dd9b81176ull},
        {0x5ccd32bd97768ab2ull, 0x3507041e884ac70eull},
        {0x8ce4524526864470ull, 0xeab6c7c55fd6b9b1ull},
        {0x95b801c30ce6122eull, 0xcc910875ee026f9aull},
        {0x8f5a124f548a377full, 0x97f1c50792d5eb10ull},
        {0xa81cd0ed072cf0e9ull, 0xa3a04fc7f74fff81ull},
        {0xe616b7da87631c22ull, 0x3cc65a9befa4ba54ull}};
    int failed = 0;
    for (size_t k = 0; k < materials().size(); ++k) {
        Rolls r{uint32_t(k) * 977u + 5u};
        GroundField f({.size = {61, 47}, .cell = .06f, .material = materials()[k].name, .depth = .6f});
        SoftBody b({.at = {1.5f, .8f, 1.25f}, .size = {.5f, .4f, .75f}, .cells = {3, 4, 5}, .material = softMaterials()[k % softMaterials().size()].name, .speed = {.5f, 0, -.25f}});
        uint64_t ground = 0, body = 0;
        const auto add = [](uint64_t& to, uint64_t v) { to = (to ^ v) * 1099511628211ull; };
        for (int i = 0; i < 160; ++i) {
            if (i % 40 == 0) f.heap(r.part() * 3.6f, r.part() * 2.8f, .5f + r.part(), 2 * r.part() - .75f);
            if (i % 50 == 49) f.fall(.05f);
            const auto t = f.press({.shape = GroundTool::Shape(r.below(4)), .at = {r.part() * 3.6f, r.part() * 2.8f}, .along = {r.part() - .5f, r.part() - .5f}, .width = .05f + r.part() * .4f, .length = .05f + r.part() * .6f, .radius = .1f + r.part() * .4f, .load = 100 + 9000 * r.part()});
            add(ground, std::bit_cast<uint32_t>(t.height)); add(ground, std::bit_cast<uint32_t>(t.sink)); add(ground, uint64_t(t.cells) * 2 + t.carried);
            const auto c = b.centre();
            const SoftPress press{.shape = SoftPress::Shape(i / 40 % 2), .at = {c[0], c[1] + .5f - .004f * float(i % 40), c[2]}, .half = {.2f, .15f, .2f}};
            add(body, std::bit_cast<uint32_t>(b.step(1.f / 60, &f, std::span(&press, 1))));
            add(body, std::bit_cast<uint32_t>(b.weightOnGround())); add(body, b.checksum());
            add(ground, f.step()); add(ground, f.checksum()); add(ground, f.version());
        }
        if (ground != kExpected[k][0] || body != kExpected[k][1]) { std::printf("%s: {0x%016llxull, 0x%016llxull}\n", materials()[k].name, static_cast<unsigned long long>(ground), static_cast<unsigned long long>(body)); ++failed; }
    }
    // a body that is thrown far away must not break anything
    SoftBody thrown({.at = {499, 0, 499}, .speed = {200, 200, 200}});
    for (int i = 0; i < 1000; ++i) thrown.step(1.f / 60);
    GroundField sand({.size = {512, 512}, .cell = .05f, .material = "sand", .depth = .4f});
    for (int i = 0; i < 40; ++i) sand.heap(float(i % 8) * 3 + 2, float(i / 8) * 5 + 2, 1.5f, 3);
    SoftBody clay({.size = {1, 1, 1}, .cells = {10, 10, 10}, .material = "clay"});
    std::printf("bench step 512x512: %.2f ms, body of 10x10x10 cells: %.2f ms\n", milliseconds(60, [&] { sand.step(); }), milliseconds(30, [&] { clay.step(1.f / 60); }));
    std::puts(failed ? "soft ground: FAILED" : "soft ground: OK");
    return failed != 0;
}
