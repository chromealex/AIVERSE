#pragma once
// Icons and launch screens of a game, for tools/branding and Studio: drawing, what is wrong, previews. Written in Fledge (app_icons.fdg,
// icon_set.fdg, launch_look.fdg); the files of a build are made by brand_files.fdg of tools/nemibuild. A mistake in the settings of
// game.json throws std::runtime_error.
#include "Pictures.h"

#include <string>

namespace nemi {
class Json;
}

namespace nemi::fledge {

struct AppIconLook {
    float padding, margin, corner; // parts of the size
    Paint paint;
    bool hasPaint, opaque, circle;
};
std::vector<uint8_t> drawnIcon(Pixels from, int size, const AppIconLook& look);

// A picture that wantedIcons named, or why it could not be read.
struct IconSource {
    Pixels from;
    std::string fault;
};
// The pictures that the icons of a game are drawn from. `usual` is the one for all icons if the game names none, or "".
std::vector<std::string> wantedIcons(const Json& game, const std::string& usual);
// The picture for all icons ("" for that of the engine) and then what is wrong.
std::vector<std::string> checkedIcons(const Json& game, const std::string& usual, std::span<const IconSource> sources);

struct DrawnIcon {
    std::string label;
    int w, h;
    std::vector<uint8_t> px;
};
// The icons that a build for the platform ("iOS", "Android" ...) has, at their size; without a platform one picture with all of them.
std::vector<DrawnIcon> shownIcons(const Json& game, const std::string& usual, std::span<const IconSource> sources, const std::string& platform,
                                  std::vector<std::string>& warnings);

// The screen that the system shows before the engine draws.
struct LaunchLook {
    bool on = false;
    std::string image, colour; // the colour as #rrggbb
};
LaunchLook launchLook(const Json& game);
// Pictures that a game needs at its start, for the first part of a split pack.
std::vector<std::string> firstPictures(const Json& game);

} // namespace nemi::fledge
