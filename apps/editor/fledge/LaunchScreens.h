#pragma once
// What the system shows of a game before the engine draws, for tools/branding. Written in Fledge (launch_screens.fdg).
#include "Pictures.h"

namespace nemi::fledge {

struct LaunchScreen {
    Paint back, bar;
    float scale;   // the width of the logo as a part of the screen's short side
    int w, h;      // of the smallest picture of the logo, 0 without one
    bool icon, moving; // Android 12 has a picture to show; it moves
};

// The files with texts; launch_screens.fdg has a function for each `what`.
std::string launchText(std::string_view what, const LaunchScreen& screen);
// Pixels of the square with the logo for the densities of "ios", "android" or "android icon".
std::vector<int> launchSizes(std::string_view platform, float scale);

// A strip for frames of w x h with their times below: the first goes to (first, first), the next `step` further.
struct LaunchStrip {
    std::vector<uint8_t> px;
    int w, h, first, step;
};
LaunchStrip launchStrip(std::span<const float> times, int w, int h);

} // namespace nemi::fledge
