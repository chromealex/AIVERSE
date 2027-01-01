#pragma once
// The profiles that the demo has inside itself, for a start without the JSON files beside it. Presets.cmake takes them from
// examples/libraries/mechanics/anatomy, tests/libraries/anatomy_tests.cpp compares them with the files.
#include <AnatomyPresets.h>
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <string>

namespace nemi::demo::anatomy_fps {

template<std::size_t N> std::string embeddedText(const unsigned char (&bytes)[N]) { return {reinterpret_cast<const char*>(bytes), N}; }

inline lib::mechanics::AnatomyProfileDef buildEmbeddedHumanoidProfile(bool multiLayerFlesh) {
    return lib::mechanics::AnatomyJsonReader::parseText(multiLayerFlesh ? embeddedText(files::humanoid_flesh) : embeddedText(files::humanoid_sof));
}
inline lib::mechanics::AnatomyProfileDef buildEmbeddedCombatMechProfile() {
    return lib::mechanics::AnatomyJsonReader::parseText(embeddedText(files::combat_mech));
}
inline lib::mechanics::AnatomyProfileDef buildEmbeddedSpiderArachnidProfile() {
    return lib::mechanics::AnatomyJsonReader::parseText(embeddedText(files::spider_arachnid));
}

} // namespace nemi::demo::anatomy_fps
