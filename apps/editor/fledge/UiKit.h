#pragma once
// Pictures of UI kits, for tools/art2d. Written in Fledge (ui_tiles.fdg, ui_icons.fdg, ui_art.fdg). Pixels as in Pictures.h. Throws
// std::runtime_error for a wrong name or sheet.
#include "Pictures.h"

namespace nemi {
struct JsonRows;
}

namespace nemi::fledge {

struct UiPalette {
    Paint accent, trim, base, rim;
    int32_t finish;
    int32_t contour, surface, ornament; // numbers of ui_tiles.fdg
    int32_t radius, stroke, lift, relief;
    int32_t rays, crown;
    int32_t pixel; // 1: drawn in large pixels
};

UiPalette uiPalette(std::string_view style); // modern, flat, candy, pixel, relic, neon
UiPalette uiDesign(uint32_t seed);

std::vector<uint8_t> uiControl(const UiPalette& palette, std::string_view name, int w, int h, int scale);
std::string uiDesignWords(const UiPalette& palette); // a JSON document
std::vector<uint8_t> uiSign(std::string_view name, Paint paint);                    // 128 by 128 pixels

struct UiPicture {
    std::vector<uint8_t> px;
    int w, h;
};
std::vector<UiPicture> cutUiSheet(Pixels sheet, int rows, int columns);

// The sheet of a whole kit. `sprites`: the rectangle of each, as a JSON object; first the controls, then the resources, which have no border.
struct UiSheetWords {
    std::string styles, sprites;
};
inline constexpr int kUiSheetWidth = 640, kUiSheetControls = 9;
inline int uiSheetHeight(bool expanded) { return expanded ? 480 : 224; }
UiSheetWords uiSheetWords(bool expanded, int scale);
std::vector<uint8_t> uiSheet(const UiPalette& palette, bool expanded, int scale);

// A control or a resource made of its artwork. `cool`: the light on a resource is blue, else red.
std::vector<uint8_t> uiPainted(Pixels art, std::string_view name, bool resource, int w, int h, int scale, bool cool, Paint accent);
void showUiState(std::span<uint8_t> px, std::string_view state); // normal, hover, pressed, disabled

struct UiDyes {
    Paint border, surface, ornament;
    int32_t hasBorder, hasSurface, hasOrnament; // 1 or 0
    int32_t panel, painted, flat;               // 1 or 0; not a panel: a button
};
void dyeUiPicture(Canvas to, const UiDyes& dyes);
std::vector<uint8_t> uiPlate(int w, int h, int scale, bool flat, Paint paint, Paint rim);

// A single control of a kit, or all its buttons: ui_controls.fdg.
struct UiComponent {
    UiPicture image;
    std::string styles, document; // the document has the "sprites" and the "parts" of the sheet
    std::vector<UiPicture> parts; // one more than the document has if the game stretches the control itself: the picture for that
};
struct UiSources {
    Pixels frame, button; // 256 by 256, 320 by 128
    Paint accent, base, trim;
    bool painted, flat;
};
UiComponent uiComponent(const JsonRows& asked, const UiSources& from, int scale);

} // namespace nemi::fledge
