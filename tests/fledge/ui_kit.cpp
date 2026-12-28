// Designs, dyes and plates of UI kits (apps/editor/fledge/UiKit.h). The result was recorded when whole kits were
// equal to those of the C++ before, and must not change with the platform. Shapes with curves are not in it, because their sines come from the C library; the
// CTest ui_sprites looks at whole kits.
#include "apps/editor/fledge/UiKit.h"
#include <cstdio>
#include <cstring>
#include <stdexcept>
using namespace nemi::fledge;

static uint32_t hash = 2166136261u;
static void add(const void* data, size_t size) {
    for (size_t i = 0; i < size; ++i) hash = (hash ^ static_cast<const uint8_t*>(data)[i]) * 16777619u;
}

// Every colour, light and dark, with some pixels that are not there.
static std::vector<uint8_t> colours(int w, int h) {
    std::vector<uint8_t> px;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            for (const int c : {x * 3 + y, y * 5, x * y, (x + y) % 7 ? 255 : 0}) px.push_back(uint8_t(c));
    return px;
}

int main() {
    for (uint32_t seed = 0; seed < 3000; ++seed) {
        const UiPalette design = uiDesign(seed * 1431655u);
        for (const int32_t n : {design.contour, design.surface, design.ornament, design.radius, design.stroke, design.lift, design.relief, design.rays,
                                design.crown, design.pixel})
            add(&n, sizeof n);
        for (const Paint* c : {&design.accent, &design.trim, &design.base, &design.rim}) add(c, sizeof *c);
    }
    const Paint red{0.9f, 0.1f, 0.2f, 1}, blue{0.1f, 0.3f, 1, 1}, gold{1, 0.8f, 0.2f, 1};
    for (int kind = 0; kind < 8; ++kind) {
        auto px = colours(320, 128);
        dyeUiPicture({px, 320, 128}, {red, blue, gold, kind & 1, 1, kind & 4 ? 1 : 0, kind & 2 ? 1 : 0, kind & 4 ? 1 : 0, kind == 3});
        add(px.data(), px.size());
    }
    for (const char* state : {"normal", "hover", "pressed", "disabled"}) {
        auto px = colours(90, 90);
        showUiState(px, state);
        add(px.data(), px.size());
        px = uiPlate(100, 37, 2, false, red, gold);
        showUiState(px, state);
        add(px.data(), px.size());
    }
    for (const char* name : {"button", "hover", "pressed", "disabled", "selected", "panel", "track"}) {
        auto px = colours(160, 64);
        shadeUiPicture({px, 160, 64}, name, false, false, blue);
        shadeUiPicture({px, 160, 64}, name, true, true, gold);
        add(px.data(), px.size());
    }
    bool good = hash == 0x55946c88u;
    if (!good) std::printf("the kits differ: %08x\n", hash);

    if (uiResources().size() != 50 || uiSign("tick", red).size() != 128 * 128 * 4) good = false;
    try {
        uiPalette("no such look");
        good = false;
    } catch (const std::runtime_error&) {
    }
    std::printf(good ? "UI kits: ok\n" : "UI kits: FAILED\n");
    return good ? 0 : 1;
}
