// The scene of demos/soft-ground: a crossing sinks as deep as the matter asks, dropped things come to rest and leave dents.
#include "demos/soft-ground/Beds.h"
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::tracksdemo;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)
int main() {
    Beds b;
    const auto run = [&](int ticks) { for (int i = 0; i < ticks; ++i) b.update(1. / 60); };
    b.lane(-1); b.walk(); run(600);
    CHECK(b.crossing() == Beds::Crossing::None && b.prints() >= 9, "%d prints", b.prints());
    std::printf("walker: snow %.0f cm, mud %.0f, sand %.0f, clay %.1f\n", double(b.deepest(0)) * 100, double(b.deepest(1)) * 100, double(b.deepest(2)) * 100, double(b.deepest(3)) * 100);
    CHECK(b.deepest(0) > .06f && b.deepest(0) < .2f && b.deepest(1) > .06f && b.deepest(2) < b.deepest(0) && b.deepest(3) < .05f, "depths");
    b.lane(1); b.wheel(); run(600);
    std::printf("wheel:  snow %.0f cm, mud %.0f, sand %.0f, clay %.1f\n", double(b.deepest(0)) * 100, double(b.deepest(1)) * 100, double(b.deepest(2)) * 100, double(b.deepest(3)) * 100);
    CHECK(b.height(Beds::corner(0)[0] + 1, 1) < kSoft - .03f, "a rut in the snow");
    for (int bed = 0; bed < 4; ++bed) { b.drop(Drop::Stone, Beds::corner(bed)[0] + .5f, 0); b.drop(Drop(bed + 1), Beds::corner(bed)[0] + 1.4f, 0); }
    run(420);
    for (const auto& s : b.stones()) { CHECK(s.lies, "the stone lies"); std::printf("stone in %s: %.0f cm deep\n", kBeds[size_t(s.bed)], double(kSoft - s.at[1] + Beds::kStone) * 100); }
    for (const auto& k : b.blocks()) {
        const auto e = k.body.extent(), c = k.body.centre();
        std::printf("%s on %s: %.2f high, middle at %.2f\n", k.body.config().material.c_str(), kBeds[size_t(k.bed)], double(e[1]), double(c[1]));
        CHECK(e[1] > .2f && e[1] < .7f && c[1] > .3f && c[1] < 1, "the block rests on the ground");
    }
    Point p;
    CHECK(b.hit({0.5f, 5, 0}, {0, -1, 0}, p) && p[1] > .2f && !b.hit({20, 5, 0}, {0, -1, 0}, p), "the pointer finds the ground");
    b.smooth();
    CHECK(std::abs(b.height(Beds::corner(0)[0] + 1, 1) - kSoft) < 1e-4f && b.stones().empty() && b.blocks().empty(), "fresh");
    std::puts(failed ? "soft ground demo: FAILED" : "soft ground demo: OK");
    return failed != 0;
}
