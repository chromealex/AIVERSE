#pragma once
#include "UiSprites.h"
#include <string_view>

namespace nemi::art2d::controls {
struct Sources {
    branding::Image frame, button;
    branding::Color accent, base, trim;
    bool illustrated, flat;
};
void compose(UiSheet& sheet, const Sources& source, const Json& options, int scale);
} // namespace nemi::art2d::controls
