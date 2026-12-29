#pragma once
// Sheets of pictures for the UI of a game, for tools/art2d. Written in Fledge (ui_sprites.fdg). Pixels as in Pictures.h. `recipe`: a document with
// style, accent, scale, seed, variant, expanded and component; `chance` decides where it has no seed. Throws std::runtime_error for a wrong recipe.
#include "Pictures.h"

namespace nemi {
struct JsonRows;
}

namespace nemi::fledge {

// "w", "h", "manifest" and "styles" of the sheet and "art": for each place a sheet of artwork times 100 and the picture in it, or -1. A recipe
// with a component has the artwork of its frame and of its button there.
std::string uiPackPlan(const JsonRows& recipe, uint32_t chance);
void uiPackDraw(const JsonRows& recipe, uint32_t chance, int place, Pixels art, Canvas to); // `to`: empty before the first place

struct UiPicture {
    std::vector<uint8_t> px;
    int w, h;
};
struct UiComponent {
    std::string styles, manifest;
    std::vector<UiPicture> parts; // one more than the manifest has if it names a patch: the picture for that
};
UiComponent uiPackControl(const JsonRows& recipe, uint32_t chance, Pixels frame, Pixels button, Canvas to);

// All 100 painted buttons
inline constexpr int kUiGalleryPlaces = 100, kUiGalleryWidth = 800, kUiGalleryHeight = 1280;
int uiGalleryArt(int place);
void uiGalleryDraw(int place, Pixels art, Canvas to);

// The pictures of a sheet of artwork: 0 kingdoms, 1 depths, 2 stations, 3 alien, 4 frames, 5 resources
std::vector<UiPicture> cutUiSheet(Pixels sheet, int number);

// The words of a command line as a document {"recipe", "folder"}; empty: show uiPackUsage()
std::string uiPackWords(const std::vector<std::string>& words);
std::string uiPackUsage();

} // namespace nemi::fledge
