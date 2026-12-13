#include "UiSprites.h"
#include <iostream>
#include <charconv>
#include <string_view>

int main(int argc, char** argv) {
    if (argc < 3 || argc > 6) {
        std::cerr << "Usage: aiverse_ui_sprites auto|candy|pixel|relic|neon NEW_DIRECTORY [1|2] [#RRGGBB|-] [SEED]\n";
        return 2;
    }
    try {
        aiverse::art2d::UiRecipe recipe;
        recipe.style = argv[1];
        if (argc >= 4) {
            std::string scale = argv[3];
            if (scale != "1" && scale != "2") throw std::invalid_argument("Scale must be 1 or 2");
            recipe.scale = scale == "2" ? 2 : 1;
        }
        if (argc >= 5 && std::string_view(argv[4]) != "-") recipe.accent = argv[4];
        if (argc == 6) {
            std::string_view text = argv[5];
            uint32_t seed;
            auto [end,error] = std::from_chars(text.data(),text.data()+text.size(),seed);
            if (error != std::errc{} || end != text.data()+text.size())
                throw std::invalid_argument("Seed must be an unsigned 32-bit integer");
            recipe.seed = seed;
        }
        auto sheet = aiverse::art2d::bakeUiSprites(recipe);
        aiverse::art2d::exportUiSprites(sheet, argv[2]);
        if (sheet.manifest.has("seed")) std::cout << "Seed " << sheet.manifest.getInt("seed") << " / ";
        std::cout << recipe.style << " / " << sheet.manifest["sprites"].size() << " sprites / "
                  << sheet.image.width << 'x' << sheet.image.height << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
