// Built-in, editable Enhanced Input examples (engine/fledge/input_presets.fdg). Do not duplicate the default key layout in clients.
// Use this as a starting project asset; gameplay rules remain in Commands/ECS systems.
#pragma once
#include "EnhancedInputConfig.h"

namespace nemi::platform::enhanced_presets {
namespace ei = nemi::lib::gameplay::inputflow;
namespace ecfg = nemi::platform::enhanced_config;

// A character on foot: context "Character".
ecfg::Asset characterReference();
// Units seen from above: gameplay, camera, pointer, direct control, gestures, planet and possession have contexts of their own, all in "Units.".
ecfg::Asset unitsReference();
// A headset: controllers and bare hands share the actions. Pinch and grab come from tracked hands or from trigger and grip.
ecfg::Asset xrReference();
// A headset that keyboard and mouse drive (XrSimulator.h): context "XR.Simulator".
ecfg::Asset xrSimulator();

} // namespace nemi::platform::enhanced_presets
