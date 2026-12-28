// Brushes for the heights of a map and the 16-bit pixels of heights (Relief.h). The digest was recorded when 12000 random dabs
// gave the same heights as the C++ before. The CTest of nemi_tests looks at planets.
#include "apps/editor/fledge/Relief.h"
#include "engine/data/Checksums.h"
#include "tests/TestCheck.h"
#include <random>

using namespace nemi;

int main() {
    std::mt19937 random(5);
    const auto between = [&](float a, float b) { return a + (b - a) * float(random() % 4097) / 4096.f; };
    std::vector<uint8_t> all;
    for (int turn = 0; turn < 30; ++turn) {
        const int w = 4 + int(random() % 40), h = 4 + int(random() % 40);
        std::vector<int16_t> corners(size_t(w + 1) * size_t(h + 1));
        for (auto& v : corners) v = int16_t(int(random() % 400) - 200);
        for (int i = 0; i < 20; ++i) {
            const auto brush = fledge::Brush(random() % 7);
            const float x = between(-3, float(w) + 3), z = between(-3, float(h) + 3), radius = between(0, 8);
            fledge::sculptCorners(corners, w, h, brush, {x, z, radius, between(-1, 2), uint32_t(random())});
        }
        const auto rows = fledge::heightRows(corners, w + 1, h + 1, 100, -20);
        all.insert(all.end(), rows.begin(), rows.end());
    }
    const uint32_t made = data::crc32(all);
    if (made != 0xa53d2866u) std::fprintf(stderr, "digest %08x\n", made);
    NEMI_TEST_CHECK(made == 0xa53d2866u);

    // One cell on each face, two steps to it: moving a corner moves the middle of its cell by a quarter.
    std::vector<int16_t> fine(6 * 9), corners(6 * 4);
    const auto before = corners;
    corners[0] = 16;
    fledge::followCorners({1, 2, fine, corners}, before);
    NEMI_TEST_CHECK(fine[0] == 256 && fine[1] == 128 && fine[4] == 64 && fine[8] == 0);
    std::puts("relief: ok");
}
