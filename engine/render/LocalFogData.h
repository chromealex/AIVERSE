#pragma once
#include "LocalFog.h"
#include "../data/Json.h"
#include <vector>

namespace nemi::render {
// A map replaces the complete project atmosphere. Never publish a partial list.
inline bool readLocalFog(const Json& game, const Json& map, LocalFogSettings& settings,
                         LocalFogScene& scene, std::vector<std::string>* issues = nullptr) {
    const std::string wrong = scene.read((map.has("localFog") ? map : game)["localFog"], settings);
    if (issues && !wrong.empty()) issues->push_back("localFog: " + wrong);
    return wrong.empty();
}
} // namespace nemi::render
