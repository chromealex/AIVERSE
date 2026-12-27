// Outlines that become solid (engine/fledge/Outlines.h). The recorded results are those of the C++ that it took the place
// of.
#include "engine/fledge/Outlines.h"
#include <bit>
#include <cmath>
#include <cstdio>
using namespace nemi::fledge;

static int failures = 0;
static void check(bool ok, const char* what) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}

struct Shape {
    std::vector<FlatPoint> points;
    std::vector<uint32_t> ends;
    void add(std::initializer_list<FlatPoint> ring) {
        points.insert(points.end(), ring);
        ends.push_back(uint32_t(points.size()));
    }
    void square(float x, float y, float half) { add({{x - half, y - half}, {x + half, y - half}, {x + half, y + half}, {x - half, y + half}}); }
};

static OutlinePlan plan(const Shape& s, float bevel) { return planOutlines(s.points, s.ends, 1e-5f, bevel, .8f); }

static float area(const OutlinePlan& p) {
    float sum = 0;
    for (size_t t = 0; t + 2 < p.caps.size(); t += 3) {
        const auto a = p.points[p.caps[t]].target, b = p.points[p.caps[t + 1]].target, c = p.points[p.caps[t + 2]].target;
        sum += .5f * ((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x));
    }
    return sum;
}

static void recorded(const char* what, const OutlinePlan& p, uint32_t wanted) {
    uint32_t hash = 2166136261u;
    const auto add = [&](uint32_t v) { hash = (hash ^ v) * 16777619u; };
    for (const auto& v : p.points) {
        for (const auto& f : {v.point, v.target, v.before, v.after}) add(std::bit_cast<uint32_t>(f.x)), add(std::bit_cast<uint32_t>(f.y));
        add(uint32_t(v.smooth));
    }
    for (uint32_t i : p.caps) add(i);
    if (hash != wanted) std::fprintf(stderr, "%s: 0x%08x %s\n", what, hash, p.failure.c_str());
    check(p.failure.empty() && hash == wanted, what);
}

int main() {
    // A plate with holes, one of them with an island that has a hole of its own, and a part next to it.
    Shape plate;
    plate.square(4, 4, 4);
    plate.square(2, 2, 1);
    plate.square(6, 5, 1.5f);
    plate.square(6, 5, 1);
    plate.square(6, 5, .5f);
    plate.square(2, 6, .5f);
    plate.add({{10, 0}, {12, 0}, {12, 3}, {11, 1}, {10, 3}});
    const auto whole = plan(plate, 0);
    recorded("a plate with holes", whole, 0xa0630cfb);
    check(whole.regionRings == std::vector<uint32_t>{4, 6, 7} && whole.holes == 4 && whole.ringEnds.back() == whole.points.size(), "regions and holes");
    check(std::abs(area(whole) - (64 - 4 - 9 - 1 + 4 - 1 + 4)) < 1e-3f, "the area without the holes");
    const auto inset = plan(plate, .25f);
    recorded("moved inwards", inset, 0x72c968cd);
    check(inset.bevel < .25f && inset.bevel > 0 && area(inset) < area(whole), "the bevel is as wide as the ring allows");

    // A thin cross, whose bevel has to become smaller, and round corners, whose short edges shrink to one point.
    Shape cross;
    cross.add({{-1, -.125f}, {-.125f, -.125f}, {-.125f, -1}, {.125f, -1}, {.125f, -.125f}, {1, -.125f},
               {1, .125f}, {.125f, .125f}, {.125f, 1}, {-.125f, 1}, {-.125f, .125f}, {-1, .125f}});
    const auto thin = plan(cross, .5f);
    recorded("a thin cross", thin, 0x3a4c8e9f);
    check(thin.bevel == .0625f, "half and half again");
    Shape round;
    round.add({{0, 0}, {3.75f, 0}, {3.9375f, .0625f}, {4, .25f}, {4, 4}, {.25f, 4}, {.0625f, 3.9375f}, {0, 3.75f}});
    const auto soft = plan(round, 1);
    recorded("round corners", soft, 0xa2aae0c1);
    check(soft.bevel == 1 && soft.points[1].target.x == soft.points[3].target.x, "one point for a round corner");

    // Points that come twice, points in a line and the wrong way round change nothing.
    Shape messy;
    messy.add({{0, 0}, {0, 1}, {0, 2}, {0, 2}, {2, 2}, {2, 0}, {1, 0}, {0, 0}});
    const auto tidy = plan(messy, 0);
    check(tidy.points.size() == 4 && std::abs(area(tidy) - 4) < 1e-5f, "a tidy square");
    Shape line;
    line.add({{0, 0}, {1, 0}, {2, 0}});
    check(plan(line, 0).failure == "outline has no area" && plan({}, 0).failure == "outline has no area", "nothing to fill");
    if (!failures) std::puts("outlines: OK");
    return failures != 0;
}
