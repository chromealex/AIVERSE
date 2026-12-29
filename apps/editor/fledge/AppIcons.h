#pragma once
// Icons of a game: settings, drawing, files of each platform, previews. Written in Fledge (app_icons.fdg), for tools/branding.
#include "Pictures.h"

namespace nemi {
struct JsonRows;
}

namespace nemi::fledge {

struct AppIconLook {
    float padding, margin, corner; // parts of the size
    Paint paint;
    bool hasPaint, opaque, circle;
};

// Nine looks (the constants of app_icons.fdg have their order) and that of the layers of Android; thirteen pictures.
struct AppIcons {
    std::vector<AppIconLook> looks;
    std::vector<std::string> images;
};
AppIcons appIcons(const JsonRows& game); // throws what is wrong in game.json

std::vector<uint8_t> drawnIcon(Pixels from, int size, const AppIconLook& look);

struct IconFile {
    std::string file;
    int what, look, size; // `what`: 0 an icon, 1 the foreground, 2 the background, 3 the picture in one colour, 4 the layers together
};
std::vector<IconFile> iconFiles(std::string_view platform, std::string_view program, bool back, bool single);
std::vector<IconFile> iconParts(std::string_view platform); // those within its .ico or .icns

// A text among the files; app_icons.fdg has the functions and what they take.
std::string iconText(std::string_view what, const std::vector<std::string>& words = {}, Paint paint = {}, bool back = false, bool single = false);

struct IconUse {
    std::string path, key;
};
std::vector<IconUse> iconUses(const std::vector<std::string>& images);
std::vector<std::string> iconIssues(const IconUse& use, int w, int h);

struct ShownIcon {
    std::string platform, label;
    int what, look, size;
    int mask, corner; // -1: no mask; ten thousandths of the size
};
std::vector<ShownIcon> shownIcons();
// All of them with their labels, without the pictures: `places` gets the size of the sheet, then x and y of each.
std::vector<uint8_t> iconSheet(const std::vector<std::string>& labels, std::span<const int32_t> sizes, std::vector<int32_t>& places);

} // namespace nemi::fledge
