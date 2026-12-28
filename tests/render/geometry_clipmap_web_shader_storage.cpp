// The texts for the ground of a large world, for each variant: without a GPU. Built as for the web too, where the texts for GL are
// the same and there are none for Metal.
#include "tests/render/LandVariants.h"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string_view>

int main(int argc, char** argv) {
    if (argc != 2) return 2;
    std::ofstream out(argv[1], std::ios::binary);
    if (!out) return 2;
    const auto all = nemi::test::landVariants();
    for (const auto& [name, variant] : all) {
        const auto texts = nemi::render::landTexts(variant);
#if defined(__EMSCRIPTEN__)
        constexpr bool forMetal = false;
#else
        constexpr bool forMetal = true;
#endif
        if (texts.vertex.empty() || texts.fragment.empty() || texts.metal.empty() == forMetal) {
            std::cerr << "FAIL " << name << (texts.metal.empty() ? ": no text\n" : ": a text for Metal on the web\n");
            return 1;
        }
        // The lengths make the comparison of two files independent of what is in the texts.
        const auto write = [&](std::string_view text) { out << text.size() << '\n' << text; };
        write(texts.vertex), write(texts.fragment);
        if (forMetal && !std::getenv("NEMI_TERRAIN_GLSL_ONLY")) write(texts.metal);
    }
    if (!out) return 2;
    std::cout << "PASS " << all.size() << " variants of the ground\n";
    return 0;
}
