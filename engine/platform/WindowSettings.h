// game.json "window": how the game window opens on desktops (macOS, Windows, Linux).
//
//   "window": {
//     "mode": "windowed" | "fixed" | "maximized" | "fullscreen",   // fixed = windowed without resizing
//     "width": 1280, "height": 720,       // logical points of the window's content (windowed / fixed)
//     "resizable": true,                  // windowed only; "fixed" means false
//     "minWidth": 960, "minHeight": 540,  // smallest size when resizable (0 = no limit)
//     "keepAspect": false,                // resizing keeps width : height
//     "allowFullscreen": true,            // F11, Alt+Enter (Windows), the green button (macOS)
//     "macos": {...}, "windows": {...}, "linux": {...}   // per-platform overrides of the keys above
//   }
//
// Mobile apps are always fullscreen (orientation: game.json "orientation"); the web build ignores
// the block. The rules are Fledge (engine/fledge/game_settings.fdg). Used by the game client (AppCallbacks::configure) and checked by the editor and nemibuild.
#pragma once
#include <string>
#include <vector>
#include "Platform.h"
#include "engine/data/Json.h"

namespace nemi::platform {

const char* windowModeId(AppConfig::WindowMode mode, bool resizable);

// Problems of a "window" block (unknown mode, sizes out of range); empty = fine. Russian, for the editor.
std::vector<std::string> windowSettingsProblems(const Json& window);

// Applies the block to the config. keepSize: the size came from the command line (--size), leave it.
void applyWindowSettings(AppConfig& cfg, const Json& window, const std::string& platform, bool keepSize = false);

} // namespace nemi::platform
