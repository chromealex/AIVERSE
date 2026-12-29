// What Studio may set in the light of a map and in a light, one value at a time. The pages check too, for comfort; this check counts.
// The rules are Fledge (apps/editor/fledge/studio_forms.fdg).
#pragma once
#include "apps/editor/fledge/StudioForms.h"

namespace nemi::studio {
inline bool validLightingScalar(std::string_view key, double value) { return fledge::studioFormNumber(fledge::StudioForm::Lighting, key, value); }
inline bool validLightScalar(std::string_view key, double value) { return fledge::studioFormNumber(fledge::StudioForm::Light, key, value); }
inline bool validLightText(std::string_view key, std::string_view value) { return fledge::studioFormText(fledge::StudioForm::Light, key, value); }
inline bool validLightBoolean(std::string_view key) { return fledge::studioFormFlag(fledge::StudioForm::Light, key); }
} // namespace nemi::studio
