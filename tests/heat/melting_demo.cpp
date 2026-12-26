// The bench of demos/melting: every figure melts under its flame, runs into the basin, the frost brings it back; lava turns ice to steam.
#include "demos/melting/Bench.h"
#include <cmath>
#include <cstdio>
using namespace aiverse;
using namespace aiverse::meltdemo;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)
int main() {
    Bench b;
    for (int k = 0; k < int(kFigures.size()); ++k) {
        b.figure(k);
        const int whole = b.solid();
        CHECK(whole > 1200 && !b.liquid(), "%s of %d cells", kFigures[size_t(k)].material, whole);
        Point p;
        CHECK(b.hit({.0f, 1.1f, 4}, {0, 0, -1}, p) && p[2] > 0, "the pointer meets the figure");
        b.aim({p[0], p[1], p[2] + .1f}); b.tool(Tool::Flame);
        double first = -1;
        int i = 0;
        for (; i < 40 * 30; ++i) { if (i % 30 == 0 && b.hit({.0f, .7f + .02f * float(i / 30), 4}, {0, 0, -1}, p)) b.aim({p[0], p[1], p[2] + .1f}); b.update(1 / 30.); if (first < 0 && b.melted()) first = i / 30.; if (b.melted() > whole / 8) break; }
        std::printf("%s: melts after %.1f s, an eighth after %.1f s, hottest %.0f K\n", kFigures[size_t(k)].material, first, i / 30., b.hottest());
        CHECK(first >= 0 && first < 12 && i < 40 * 30, "%s starts after %.1f s", kFigures[size_t(k)].material, first);
        CHECK(b.solid() + b.liquid() == whole || k == 0, "nothing is lost: %d of %d", b.solid() + b.liquid(), whole);
        b.tool(Tool::Off);
        for (int t = 0; t < 60; ++t) b.update(1 / 30.);
    }
    b.figure(0); b.tool(Tool::Flame);
    for (int t = 0; t < 600; ++t) b.update(1 / 30.);
    const int wet = b.frozen();
    b.tool(Tool::Frost); b.aim({.95f, .15f, .6f});
    for (int t = 0; t < 900; ++t) b.update(1 / 30.);
    CHECK(b.kelvinAt() < 250 && b.frozen() > wet + 20, "frost: %.0f K, %d after %d", b.kelvinAt(), b.frozen(), wet);
    b.lava();
    float steam = 0;
    const int ice = heat::findMaterial("ice") + 1;
    const auto left = [&] { int n = 0; for (uint8_t m : b.field().matter()) n += m == ice; return n; };              // as ice or as water: only steam takes it away
    const int before = left();
    for (int t = 0; t < 1200; ++t) { b.update(1 / 30.); steam = std::max(steam, b.steam()); }
    CHECK(steam > .05f && left() < before - 10 && b.melted() > 150, "steam %.2f, ice %d of %d, %d cells melted", steam, left(), before, b.melted());
    if (!failed) std::puts("melting demo: OK");
    return failed != 0;
}
