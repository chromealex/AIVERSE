// The program nemi_ui_sprites: what its words mean stands in apps/editor/fledge/ui_sprites.fdg.
#include "UiSprites.h"
#include "apps/editor/fledge/UiKit.h"
#include <iostream>

int main(int argc, char** argv) {
    using namespace nemi;
    try {
        const std::vector<std::string> words(argv + 1, argv + argc);
        const std::string read = fledge::uiPackWords(words);
        if (read.empty()) {
            std::cerr << fledge::uiPackUsage() << '\n';
            return 2;
        }
        const Json asked = Json::parse(read), &wanted = asked["recipe"];
        art2d::UiRecipe recipe;
        recipe.style = wanted.getStr("style");
        recipe.accent = wanted.getStr("accent");
        recipe.scale = int(wanted.getInt("scale", 1));
        if (wanted.has("seed")) recipe.seed = uint32_t(wanted.getInt("seed"));
        recipe.variant = int(wanted.getInt("variant"));
        recipe.expanded = wanted.getBool("expanded");
        recipe.component = wanted["component"];
        const auto sheet = art2d::bakeUiSprites(recipe);
        art2d::exportUiSprites(sheet, asked.getStr("folder"));
        if (sheet.manifest.has("seed")) std::cout << "Seed " << sheet.manifest.getInt("seed") << " / ";
        if (sheet.manifest.has("variant")) std::cout << "Variant " << sheet.manifest.getInt("variant") << " / ";
        std::cout << recipe.style << " / " << sheet.manifest["sprites"].size() << " sprites / " << sheet.image.width << 'x' << sheet.image.height << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
