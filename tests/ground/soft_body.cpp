// Soft bodies: they fall as Newton says, weigh what they weigh, come back or keep the dent, press the ground, and repeat bit for bit.
#include "engine/core/Archive.h"
#include "engine/world/ground/SoftBody.h"
#include <chrono>
#include <cmath>
#include <cstdio>
#include <stdexcept>
using namespace aiverse;
using namespace aiverse::ground;
static int failed = 0;
#define CHECK(x, ...) do { if (!(x)) { ++failed; std::printf("FAIL line %d: %s ", __LINE__, #x); std::printf(__VA_ARGS__); std::puts(""); } } while (0)
constexpr float kTick = 1.f / 60;

int main() {
    for (const auto& m : softMaterials()) {
        SoftBody b({.at = {2, 6, 2}, .size = {.5f, .4f, .5f}, .material = m.name, .speed = {1, 0, 0}});
        const auto from = b.centre();
        for (int i = 0; i < 60; ++i) b.step(kTick);
        const auto to = b.centre();
        CHECK(std::abs(from[1] - to[1] - 4.905f) < .06f && std::abs(to[0] - from[0] - 1) < .01f, "%s fell %.3f m", m.name, double(from[1] - to[1]));
        b = SoftBody({.at = {2, .02f, 2}, .size = {.5f, .4f, .5f}, .material = m.name});
        double force = 0;
        for (int i = 0; i < 300; ++i) { b.step(kTick); if (i >= 240) force += double(b.weightOnGround()) / 60; }
        const auto rest = b.extent();
        CHECK(std::abs(force / (double(b.mass()) * 9.81) - 1) < .03, "%s weighs %.1f of %.1f N", m.name, force, double(b.mass()) * 9.81);
        // a stone of 20 cm goes 35 % deep and is taken away
        const auto c = b.centre();
        float most = 0;
        SoftPress stone{.shape = SoftPress::Ball, .at = {c[0], rest[1] + .2f, c[2]}, .half = {.2f, .2f, .2f}};
        for (int i = 0; i < 120; ++i) { stone.at[1] -= rest[1] * .35f / 60 * float(i < 60); most = std::max(most, b.step(kTick, nullptr, std::span(&stone, 1))); }
        const size_t top = b.index(3, 6, 3);
        const float pressed = b.point(top)[1];
        for (int i = 0; i < 300; ++i) b.step(kTick);
        const float back = (b.point(top)[1] - pressed) / (rest[1] - pressed);
        std::printf("%-7s stands %.2f m high, pushes back %5.0f N, %3.0f %% of the dent comes back, dent %.2f\n", m.name, double(rest[1]), double(most), double(back) * 100, double(b.dent()));
        CHECK(most > 5, "%s pushes back", m.name);
        if (m.yield == 0) CHECK(back > .9f && b.dent() == 0, "%s comes back: %.2f", m.name, double(back));
        if (std::string_view(m.name) == "clay" || std::string_view(m.name) == "dough") CHECK(back < .5f && b.dent() > .005f, "%s keeps the dent: %.2f", m.name, double(back));
        for (const auto& p : b.points()) CHECK(p[1] >= 0 && p[1] < SoftBody::kUnit * 2, "%s stays whole", m.name);
    }
    // a heavy block leaves its print in snow, as deep as its weight asks
    GroundField snow({.size = {80, 80}, .cell = .05f, .material = "snow", .depth = .5f});
    SoftBody block({.at = {1.5f, .55f, 1.5f}, .size = {.8f, .6f, .8f}, .material = "rubber"});
    for (int i = 0; i < 400; ++i) { block.step(kTick, &snow); snow.step(); }
    const double pressure = double(block.mass()) * 9.81 / .64, exact = (pressure - 3000) / 250000;
    const float print = .5f - snow.heightAt(1.9f, 1.9f);
    std::printf("a block of %.0f kg sank %.3f m, its weight alone asks %.3f\n", double(block.mass()), double(print), exact);
    CHECK(print > exact * .8 && print < exact * 6 + .05, "the print");
    CHECK(snow.heightAt(.5f, .5f) == .5f, "the rest of the snow is untouched");
    // the same future after a save
    std::string bytes;
    { Archive a(&bytes); io(a, block); }
    SoftBody copy;
    { Archive a(std::as_const(bytes)); io(a, copy); CHECK(a.ok(), "reads"); }
    auto other = snow;
    for (int i = 0; i < 60; ++i) { block.step(kTick, &snow); copy.step(kTick, &other); }
    CHECK(block.checksum() == copy.checksum() && snow.checksum() == other.checksum(), "the same future");
    const auto refuses = [](SoftBodyConfig c) { try { SoftBody x(c); } catch (const std::invalid_argument&) { return true; } return false; };
    CHECK(refuses({.material = "steel"}) && refuses({.cells = {0, 1, 1}}) && refuses({.size = {0, 1, 1}}) && refuses({.at = {NAN, 0, 0}}), "bad bodies");
    SoftBody b({.size = {1, 1, 1}, .cells = {10, 10, 10}, .material = "jelly"});
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < 60; ++i) b.step(kTick);
    std::printf("bench 10x10x10 cells: %.2f ms a tick\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count() / 60);
    std::puts(failed ? "soft body: FAILED" : "soft body: OK");
    return failed != 0;
}
