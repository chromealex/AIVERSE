// Designs, dyes and plates of UI kits (apps/editor/fledge/UiKit.h). The result was recorded when whole kits were
// equal to those of the C++ before, and must not change with the platform. Shapes with curves are not in it, because their sines come from the C library; the
// CTest ui_sprites looks at whole kits.
#include "apps/editor/fledge/UiKit.h"
#include "engine/data/Json.h"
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
    for (const char* name : {"button", "hover", "pressed", "disabled", "selected", "panel", "track", "fill"}) {
        const auto art = colours(200, 90);
        for (const bool resource : {false, true}) {
            const auto px = uiPainted({art, 200, 90}, name, resource, 160, 64, 1 + resource, resource, resource ? gold : blue);
            add(px.data(), px.size());
        }
    }
    for (const bool expanded : {false, true})
        for (const int scale : {1, 2}) {
            const auto words = uiSheetWords(expanded, scale);
            add(words.styles.data(), words.styles.size());
            add(words.sprites.data(), words.sprites.size());
        }
    const std::string design = uiDesignWords(uiDesign(7));
    add(design.data(), design.size());
    bool good = hash == 0x25d84e90u;
    if (!good) std::printf("the kits differ: %08x\n", hash);

    hash = 2166136261u;
    const auto frame = colours(256, 256), button = colours(320, 128);
    size_t parts = 0;
    for (const char* asked : {R"({"kind":"frame","border":"#ff8800","centerMode":"round"})", R"({"kind":"frame","width":77,"height":300,"transparent":true,"state":"hover"})",
                              R"({"kind":"button","horizontal":"repeat","mark":"#102030"})", R"({"kind":"checkbox","checked":false,"surface":"#00FF7f"})",
                              R"({"kind":"switch","state":"disabled"})", R"({"kind":"slider","value":30})", R"({"kind":"progress","width":20,"height":90,"value":0})"})
        for (const int look : {0, 1, 2}) {
            nemi::JsonRows rows;
            rows.add(nemi::Json::parse(asked));
            const auto made = uiComponent(rows, {{frame, 256, 256}, {button, 320, 128}, red, blue, gold, look == 1, look == 2}, 1 + look % 2);
            add(made.styles.data(), made.styles.size());
            add(made.document.data(), made.document.size());
            add(made.image.px.data(), made.image.px.size());
            for (const auto& p : made.parts) add(p.px.data(), p.px.size());
            parts += made.parts.size();
        }
    std::printf("components of %zu parts: %08x\n", parts, hash);
    if (hash != 0xfaf87110u) good = false;

    if (uiSheet(uiPalette("flat"), true, 1).size() != 640 * 480 * 4 || uiSign("tick", red).size() != 128 * 128 * 4) good = false;
    try {
        uiPalette("no such look");
        good = false;
    } catch (const std::runtime_error&) {
    }
    std::printf(good ? "UI kits: ok\n" : "UI kits: FAILED\n");
    return good ? 0 : 1;
}
