// The small map of planets and star systems (engine/spatial/fledge/PlanetMap.h).
#include "engine/spatial/fledge/PlanetMap.h"
#include "tests/TestCheck.h"
#include <algorithm>
#include <cstdio>
#include <vector>

using namespace nemi;
using fledge::SkyBody;

namespace {
constexpr int kSide = fledge::kPlanetMapSide;
constexpr uint32_t kSpace = 6u | 8u << 8 | 14u << 16 | 230u << 24;
constexpr uint32_t kWhite = 0xffffffffu;

void systems() {
    std::vector<uint32_t> pixels(static_cast<size_t>(fledge::kPlanetMapPixels));
    const SkyBody bodies[] = {{{0, 0, 0}, 10, 0, -1, SkyBody::Star, 0}, {{90, 0, 0}, 10, 90, 0, SkyBody::Air, 1}};
    fledge::systemMap(pixels, bodies, 1);
    const auto at = [&](int x, int y) { return pixels[size_t(y * kSide + x)]; };
    NEMI_TEST_CHECK(at(96, 96) == (255u | 220u << 8 | 140u << 16 | 255u << 24));
    NEMI_TEST_CHECK(at(175, 96) == (90u | 150u << 8 | 230u << 16 | 255u << 24));
    NEMI_TEST_CHECK(at(0, 0) == kSpace);
    NEMI_TEST_CHECK(fledge::systemMapAt(bodies, .5f, .5f) == 1);   // the star has no ground
    fledge::systemMap(pixels, {}, -1);
    NEMI_TEST_CHECK(at(96, 96) == kSpace && fledge::systemMapAt({}, .5f, .5f) == -1);
}

void globes() {
    const fledge::MapGlobe globe{{0, 1, 0}, {0, 0, -1}};
    std::vector<int32_t> cells(static_cast<size_t>(fledge::kPlanetMapPixels));
    std::vector<float> shades(cells.size());
    fledge::mapGlobe(cells, shades, globe, {0, 1, 0}, 1);
    NEMI_TEST_CHECK(cells[0] == -1 && cells[size_t(96 * kSide + 96)] == 2 && shades[size_t(96 * kSide + 96)] == 1);
    const auto shown = cells.size() - size_t(std::count(cells.begin(), cells.end(), -1));
    NEMI_TEST_CHECK(shown > 26000 && shown < 27000);   // the area of the globe
    for (int32_t& c : cells) c = std::min(c, 0);

    const std::vector<float> height(24, 1.f);   // the corners of six cells
    const std::vector<uint8_t> flags(6, 1), unseen(6, 0);
    const auto dry = fledge::mapGround(1, height, flags, 0, 2, -1e9f, false), wet = fledge::mapGround(1, height, flags, 0, 2, 1.5f, false);
    NEMI_TEST_CHECK(dry.size() == 6 && dry[0] == (70u | 110u << 8 | 55u << 16 | 255u << 24));
    NEMI_TEST_CHECK(wet[0] == (40u | 85u << 8 | 140u << 16 | 255u << 24));

    std::vector<uint32_t> pixels(cells.size());
    const fledge::MapDot dots[] = {{{0, 5, 0}, 2, int32_t(0xff0000ffu)}, {{0, -5, 0}, 90, int32_t(0xff00ff00u)}};
    fledge::planetMap(pixels, dry, cells, shades, {}, globe, dots, 20);
    NEMI_TEST_CHECK(pixels[size_t(96 * kSide + 96)] == 0xff0000ffu);   // the unit on the other side is hidden
    NEMI_TEST_CHECK(pixels[size_t(90 * kSide + 90)] == dry[0]);
    NEMI_TEST_CHECK(pixels[size_t(76 * kSide + 96)] == kWhite && pixels[0] == kSpace);
    fledge::planetMap(pixels, dry, cells, shades, unseen, globe, {}, 20);
    NEMI_TEST_CHECK(pixels[size_t(90 * kSide + 90)] == (12u | 14u << 8 | 18u << 16 | 255u << 24));

    render::float3 way;
    NEMI_TEST_CHECK(fledge::planetMapAt(globe, .5f, .5f, way) && way.y == 1);
    NEMI_TEST_CHECK(!fledge::planetMapAt(globe, 0, 0, way));
}
} // namespace

int main() {
    systems();
    globes();
    std::puts("planet map: ok");
}
