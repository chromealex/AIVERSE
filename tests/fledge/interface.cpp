// Colours, stretched pictures, touches and the screen reader of the interface, and the forms of particles, over the Fledge code
// (engine/ui/fledge/Interface.cpp, ParticleShapes.cpp). The recorded numbers are those of the C++ that it took the place of.
#include "engine/fledge/ParticleShapes.h"
#include "engine/ui/UiColor.h"
#include "engine/ui/UiPatch.h"
#include "engine/ui/UiScreenReader.h"
#include "tests/TestCheck.h"
#include <cstdio>
#include <cstring>

using namespace nemi;

template <class T> static uint32_t digest(const std::vector<T>& list) {
    uint32_t hash = 2166136261u;
    const auto* bytes = reinterpret_cast<const uint8_t*>(list.data());
    for (size_t i = 0; i < list.size() * sizeof(T); ++i) hash = (hash ^ bytes[i]) * 16777619u;
    return hash;
}

int main() {
    std::vector<uint8_t> pixels;
    for (int a = 0; a < 256; ++a)
        for (int c = 0; c < 256; ++c) pixels.insert(pixels.end(), {uint8_t(c), uint8_t(255 - c), uint8_t(c * 7), uint8_t(a)});
    ui::premultiplyLinearSrgb8(pixels.data(), pixels.size() / 4);

    using namespace ui::patch;
    std::vector<Quad> quads;
    const Layout plain{{0, 0, 320, 128}, {48, 20, 224, 88}}, panel{{0, 0, 256, 256}, {68, 68, 120, 120}, {86, 86, 84, 84}, {96, 96, 64, 64}};
    NEMI_TEST_CHECK(plain.valid() && panel.valid() && !Layout({{0, 0, 9, 9}, {4, 4, 9, 9}}).valid());
    for (const auto& layout : {plain, panel})
        for (int width : {713, 945, 21, 1})
            for (Mode m : {Mode::Stretch, Mode::Repeat, Mode::Round, Mode::Mirror}) {
                const auto more = layout.quads({m, Mode::Mirror, m == Mode::Mirror ? Mode::Hidden : m}, 256, 256, width, 407, .75f);
                quads.insert(quads.end(), more.begin(), more.end());
            }
    NEMI_TEST_CHECK(mode("mirror") == Mode::Mirror && mode("") == Mode::Invalid);
    const auto taken = samples(Mode::Repeat, 23, 8, 1);
    NEMI_TEST_CHECK(taken.size() == 23 && taken[22] == 6);

    ui::UiNodeInfo node;
    node.role = "heading"; node.level = 2; node.name = "Play"; node.description = "Start";
    NEMI_TEST_CHECK(ui::describeNode(node, "ru") == "Play, заголовок 2, Start" && ui::roleWord("text", "en").empty());
    NEMI_TEST_CHECK(ui::collapse("\n a  b\t") == "a b");

    size_t corners = 0;
    for (const char* name : {"cube", "sphere", "capsule", "cylinder", "plane", "quad"}) corners += fledge::particleShape(name).corners.size();
    NEMI_TEST_CHECK(corners == 1464 && fledge::particleShape("none").vertices.empty());
    const auto pictures = fledge::particlePictures();
    NEMI_TEST_CHECK(pictures.size() == 256 * 64 * 4 && digest(pictures) == 0x552cc2e1u);

    std::printf("%08x %08x %zu\n", digest(pixels), digest(quads), quads.size());
    NEMI_TEST_CHECK(digest(pixels) == 0x780d9c15u && digest(quads) == 0xceb45566u);
}
