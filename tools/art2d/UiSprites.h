// Host-only artwork for RmlUi. No device, project or simulation is needed to bake a sheet.
#pragma once
#include "tools/branding/BrandImage.h"
#include <filesystem>

namespace aiverse::art2d {
struct UiRecipe {
    std::string style = "candy";
    std::string accent; // optional #RRGGBB
    int scale = 1;
};

struct UiSheet {
    branding::Image image;
    Json manifest;
    std::string rcss;
};

UiSheet bakeUiSprites(const UiRecipe& recipe);
// Creates a new directory only. Never replaces an existing pack or edits screen files.
void exportUiSprites(const UiSheet& sheet, const std::filesystem::path& directory);
} // namespace aiverse::art2d
