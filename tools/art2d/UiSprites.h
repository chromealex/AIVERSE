// Host-only artwork for RmlUi. No device, project or simulation is needed to bake a sheet.
#pragma once
#include "tools/branding/BrandImage.h"
#include <filesystem>
#include <optional>

namespace aiverse::art2d {
struct UiRecipe {
    std::string style = "candy";
    std::string accent; // optional #RRGGBB
    int scale = 1;
    // For style "auto" only. Omit to generate a new design, reuse the returned seed to replay.
    std::optional<uint32_t> seed = std::nullopt;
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
