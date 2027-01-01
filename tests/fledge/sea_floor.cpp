// The bed of the sea around the eye (engine/render/NereidSeaFloor.h): a coast, learnt at once and learnt a few places a frame, and what the shaders
// are told of the lens. The first version was compared with the C++ bit for bit; here a few numbers of it are held, and that both ways of learning end in one bed.
#include "engine/render/NereidSeaFloor.h"
#include <cmath>
#include <cstdio>
#include <stdexcept>

using namespace nemi::render::nereidsea;

namespace {
int failed = 0;
void check(bool ok, const char* what) {
    if (!ok) { std::printf("FAIL: %s\n", what); ++failed; }
}
bool near(double a, double b, double by) { return std::fabs(a - b) <= by; }

constexpr double kRadius = 1e9;
// Land to the west, a bank of sand far out to the east.
double ground(double x) { return x < 0 ? 5 : x > 900 && x < 1000 ? 1.5 : -std::fmin(x * .02, 40); }

SeaFloor::Lie plane() { return {{0, 1, 0}, {1, 0, 0}, {0, 0, -1}, kRadius, 0, true}; }

void coast() {
    const auto heights = [](Vec d, double) { return ground(d.x * kRadius); };
    SeaFloor still(heights, {}), slow(heights, {});
    const Vec eye{200, kRadius + 3, 0};
    check(still.survey(plane(), eye, 3, true) == 63 && still.unsure() == 0, "a still learns every level at once");
    for (int i = 0; i < 4000; ++i) slow.survey(plane(), eye, 3, false);
    check(slow.unsure() == 0, "in the end all is known");
    for (const double x : {80., 131.3, 200., 301.7}) {
        check(near(still.height(x, 5), ground(x), .05), "the bed is the ground");
        check(near(slow.height(x, 5), still.height(x, 5), 1e-6), "both ways end in one bed");
        check(near(slow.open(x, 5), still.open(x, 5), .02), "and in the same waves");
    }
    check(still.open(75, 5) == 1, "half of the horizon open is an open beach");
    SeaFloor pond([](Vec d, double) { return std::fabs(d.x * kRadius - 200) < 60 && std::fabs(d.z * kRadius) < 60 ? -3. : 5.; }, {});
    pond.survey(plane(), eye, 3, true);
    check(pond.open(200, 0) > 0 && pond.open(200, 0) < .3, "a pond has no waves of a sea");
    check(!still.dry(), "there is water");
    std::vector<float> rows(size_t(SeaFloor::kCells) * SeaFloor::kCells * 4);
    still.rows(1, rows);
    float high = -1e9f, low = 1e9f;
    for (size_t i = 0; i < rows.size(); i += 4) { high = std::fmax(high, rows[i]); low = std::fmin(low, rows[i]); }
    check(high == 2 && low < -10, "high land is all one to the water");
}

void iced() {
    const auto deep = [](Vec, double) { return -100.; };
    SeaFloor sea(deep, [](Vec) { return 1.; }), free(deep, {});
    const Vec eye{0, kRadius + 3, 0};
    sea.survey(plane(), eye, 3, true);
    free.survey(plane(), eye, 3, true);
    check(free.open(0, 0) == 1 && sea.open(0, 0) < .3, "ice takes the waves away");
    SeaFloor land([](Vec, double) { return 50.; }, {}), wrong([](Vec, double) -> double { throw std::runtime_error("no ground"); }, {});
    land.survey(plane(), eye, 3, true);
    check(land.dry() && land.open(0, 0) <= 1, "no water on a mountain");
    bool told = false;
    try { wrong.survey(plane(), eye, 3, true); } catch (const std::runtime_error&) { told = true; }
    check(told, "what the host throws comes through");
}

void lens() {
    SeaLook v;
    v.high = 5; v.bed = -30; v.sea = kRadius; v.flat = true; v.width = 1280; v.height = 720; v.reach = 2e4;
    const float wide[4] = {.8f, .45f, 0, 0}, colour[3] = {.02f, .05f, .04f};
    float block[80] = {}, beds[24] = {};
    const std::array<Vec, 7> ways{Vec{10, kRadius + 5, 0}, {1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 1, 0}, {1, 0, 0}, {0, 0, -1}};
    const SeaGrid all = v.fill(ways, wide, colour, block, beds);
    check(all.drawn > 2 && all.drawn < 16 && all.rings > 100 && all.over == 0 && all.sun == 1, "the grid that a level lens sees");
    check(block[58] == 512 && block[59] == float(all.rings) && beds[0] == 0 && beds[2] == 5, "is told to the shaders");
    v.sight = 3; v.high = -20;
    const float clear = block[64];
    v.under = true;
    const SeaGrid below = v.fill(ways, wide, colour, block, beds);
    check(below.over == 20 && block[64] > clear && block[67] == 1, "murky water takes more light");
}
} // namespace

int main() {
    coast();
    iced();
    lens();
    if (!failed) std::puts("PASS sea_floor");
    return failed ? 1 : 0;
}
