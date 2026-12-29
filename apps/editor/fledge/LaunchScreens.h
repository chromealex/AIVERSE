#pragma once
// The strip of frames of the splash, for tools/branding. Written in Fledge (launch_screens.fdg).
#include "Pictures.h"

namespace nemi::fledge {

// A strip for frames of w x h with their times below: the first goes to (first, first), the next `step` further.
struct LaunchStrip {
    std::vector<uint8_t> px;
    int w, h, first, step;
};
LaunchStrip launchStrip(std::span<const float> times, int w, int h);

} // namespace nemi::fledge
