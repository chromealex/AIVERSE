// Compatibility header: the visual fog effect is now an independent
// engine-level View feature, not an unit-specific algorithm.
#pragma once
#include "engine/view/VisibilityField.h"

namespace nemi::game {
using FogLook=::nemi::view::VisibilityLook;
using FogOfWar=::nemi::view::VisibilityField;
inline FogLook parseFogLook(const Json& rulesFog,const Json& gameFog) {
    return ::nemi::view::parseVisibilityLook(rulesFog,gameFog);
}
} // namespace nemi::game
