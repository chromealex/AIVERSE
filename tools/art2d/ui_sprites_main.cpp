#include "UiSprites.h"
#include <iostream>

int main(int argc, char** argv) {
    if (argc < 3 || argc > 5) {
        std::cerr << "Usage: aiverse_ui_sprites candy|pixel|relic|neon NEW_DIRECTORY [1|2] [#RRGGBB]\n";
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
        if (argc == 5) recipe.accent = argv[4];
        auto sheet = aiverse::art2d::bakeUiSprites(recipe);
        aiverse::art2d::exportUiSprites(sheet, argv[2]);
        std::cout << recipe.style << " / " << sheet.manifest["sprites"].size() << " sprites / "
                  << sheet.image.width << 'x' << sheet.image.height << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
