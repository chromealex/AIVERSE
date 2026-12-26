// The town of demos/world-servers without a picture.
#include "demos/world-servers/Town.h"
#include <cstdio>
#include <cstdlib>
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); std::exit(1); } } while (0)
using namespace aiverse::town;
int main() {
    Town t;
    for (int i = 0; i < 120; ++i) t.update(1 / 60.);
    CHECK(t.tick() >= 38 && t.people().size() > 90 && t.same());
    t.stop(1);
    const auto waits = t.tick();
    for (int i = 0; i < 120; ++i) t.update(1 / 60.);
    CHECK(!t.up(1) && t.tick() <= waits + 1);
    for (int i = 0; i < 120; ++i) t.update(1 / 60.);
    CHECK(t.up(1) && t.starts(1) == 2 && t.tick() > waits + 10 && t.same());
    int most = 0;
    t.call(14, 14);
    for (int i = 0; i < 900; ++i) { if (i % 200 == 50) t.stop(i / 200); t.update(1 / 60.); if (i > 700) most = std::max(most, t.peopleOf(0)); }
    std::printf("tick %d, %d moves, %d of %zu people on the first server\n", int(t.tick()), t.crossings(), most, t.people().size());
    CHECK(t.same() && t.crossings() > 40 && t.coins() == kPeople * 10);
    std::puts("world servers demo: OK");
}
