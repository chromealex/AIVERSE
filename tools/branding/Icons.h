// Game icons for every platform from game.json "icons" (or the old single "icon"): what is wrong with them and previews, for Studio.
// nemibuild writes the files itself (tools/nemibuild/fledge/brand_files.fdg).
// Format: docs/game-format.md "Icons and splash".
//
//   "icons": {
//     "default": "branding/icon.png",                 // master, square, >= 1024 px
//     "background": "#1b2a3a", "padding": 0.0, "cornerRadius": 0.0,   // defaults for opaque icons
//     "ios": "branding/icon_ios.png",                 // path or {"image", "background", "padding"}
//     "macos": {"margin": 0.098, "cornerRadius": 0.225},
//     "android": {"legacy": ..., "round": ..., "foreground": "branding/fg.png", "background": "#1b2a3a",
//                 "monochrome": "branding/mono.png", "foregroundPadding": 0.17},
//     "windows": ..., "web": ..., "linux": ...
//   }
#pragma once
#include <string>
#include <vector>

#include "engine/data/Json.h"
#include "tools/branding/BrandImage.h"

namespace nemi::branding {

// How one platform's icon is drawn from an image: the icon square has a transparent `margin`
// around a body (rounded by cornerRadius, a fraction of the body size); the body is filled with
// `background` (if set) and holds the image inset by `padding` (fraction of the body).
struct IconLook {
    Color background{0, 0, 0, 0};
    bool hasBackground = false;
    bool opaque = false;          // the platform forbids alpha: flattened on background (or the image's edge colour)
    bool circle = false;          // round mask instead of the rounded rectangle
    float padding = 0, margin = 0, cornerRadius = 0;
};

Image defaultIcon(int size);      // the Nemi mark on white (no art in the game yet)
// Renders one icon of `size` pixels with a look.
Image renderIcon(const Image& src, int size, const IconLook& look);

// The settings of a game with the files that they name. Throws std::runtime_error on malformed values
// ("icons.android.background: expected a colour or an image path").
struct IconCheck {
    std::string master;           // project-relative path of the master image; empty = built-in default icon
    std::vector<std::string> warnings;   // files that are missing, smaller than 1024, not square, with alpha where the platform forbids it
};
IconCheck checkIcons(const Json& game, const std::string& projectDir);

// Every icon a platform ("iOS", "macOS", "Android", "Windows", "Web", "Linux") gets, at its size and masked as it is shown.
struct IconPreview { std::string label; Image image; };
std::vector<IconPreview> previewIcons(const Json& game, const std::string& projectDir, const std::string& platform, std::vector<std::string>& warnings);
// Contact sheet: one row per platform, every size at its real pixel size, labelled.
Image iconsContactSheet(const Json& game, const std::string& projectDir, std::vector<std::string>& warnings);

} // namespace nemi::branding
