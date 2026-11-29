// engine/render/ImpactMarks.h: bounded ring, per-parent clearing, mark frame orientation.
#include "engine/render/ImpactMarks.h"
#include <cstdio>

using namespace aiverse::render;
static int failures = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++failures; } } while (0)

int main() {
    ImpactMarkBuffer b(3);
    for (int i = 0; i < 5; ++i) b.add(i % 2, {float(i), 0, 0}, {0, 0, 2}, 0.02f);
    CHECK(b.marks().size() == 3);
    uint64_t lo = ~0ull;
    for (const auto& m : b.marks()) lo = std::min(lo, m.serial);
    CHECK(lo == 3);                                     // the two oldest were replaced
    for (const auto& m : b.marks()) CHECK(std::abs(length(m.normal) - 1) < 1e-5f);
    b.clearParent(1);                                   // serial 4 (i = 3) belonged to parent 1
    CHECK(b.marks().size() == 2);
    for (const auto& m : b.marks()) CHECK(m.parent == 0);
    b.add(7, {0, 0, 0}, {0, 1, 0}, 0.1f);
    CHECK(b.marks().size() == 3);
    b.age(0.5f);
    for (const auto& m : b.marks()) CHECK(m.age == 0.5f);
    // The disc's +Y lands on the normal, scaled by size, lifted off the surface; frame is right-handed.
    ImpactMark m{0, {1, 2, 3}, {0, 0, -1}, 0.05f, 0.7f, 0, 1};
    const mat4 x = ImpactMarkBuffer::markMatrix(m, 0.01f);
    CHECK(std::abs(x.at(0, 1)) < 1e-6f && std::abs(x.at(1, 1)) < 1e-6f && std::abs(x.at(2, 1) + 0.05f) < 1e-6f);
    CHECK(std::abs(x.at(2, 3) - 2.99f) < 1e-6f && x.at(0, 3) == 1 && x.at(1, 3) == 2);
    const float3 c0{x.at(0, 0), x.at(1, 0), x.at(2, 0)}, c1{x.at(0, 1), x.at(1, 1), x.at(2, 1)}, c2{x.at(0, 2), x.at(1, 2), x.at(2, 2)};
    CHECK(dot(c0, cross(c1, c2)) > 0);
    CHECK(std::abs(dot(c0, c1)) < 1e-6f && std::abs(dot(c1, c2)) < 1e-6f);
    if (failures) return 1;
    std::printf("impact_marks_test: all checks passed\n");
    return 0;
}
