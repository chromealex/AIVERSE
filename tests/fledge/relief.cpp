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

    // A planet of one cell on each face: a brush at the corner shared by three faces moves its three copies alike.
    const float ways[] = {1, 1, 1, 1, 1, 1, -1, 1, 1};
    const int32_t first[] = {0, 0, 2};
    int16_t heights[] = {0, 0, 5};
    const fledge::GlobeSpot spot{.57735026f, .57735026f, .57735026f, 1, 2, 0, 1};
    std::vector<float> unit;
    for (const float x : ways) unit.push_back(x * .57735026f);
    NEMI_TEST_CHECK(fledge::sculptPlanet(heights, 4, unit, first, fledge::Brush::Raise, spot) == 2);
    NEMI_TEST_CHECK(heights[0] == 32 && heights[1] == 32 && heights[2] == 5);
    const auto way = fledge::faceWay(3, 2, 2, 4);
    NEMI_TEST_CHECK(way.x == 0 && way.y == -1 && way.z == 0);
    const auto cells = fledge::cellsUnder(4, way, 1);
    NEMI_TEST_CHECK(cells == (std::vector<int32_t>{53, 54, 57, 58}));   // the four in the middle of the lower face
    std::puts("relief: ok");
}
