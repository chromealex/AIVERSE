#pragma once
// anatomy-damage: strict JSON profile loader with path-qualified JsonError diagnostics (engine/fledge/anatomy_file.fdg).
// Rejects unknown keys, out-of-range integers, bad enums, and invalid hierarchy trees.

#include "AnatomyBuilder.h"
#include "engine/data/Json.h"
#include <string>

namespace nemi::lib::mechanics {

class AnatomyJsonReader final {
public:
    static AnatomyProfileDef parse(const Json& root, const std::string& path = "anatomy") { return parseAnatomyProfile(root, path); }
    static AnatomyProfileDef parseText(const std::string& jsonText, const std::string& path = "anatomy") { return parse(Json::parse(jsonText), path); }
    static AnatomyProfileDef parseFile(const std::string& filePath, const std::string& path = "anatomy") { return parse(Json::parseFile(filePath), path); }
};

inline AnatomyProfileDef readAnatomyProfile(const Json& root) {
    return AnatomyJsonReader::parse(root);
}

inline AnatomyProfileDef readAnatomyProfileText(const std::string& jsonText) {
    return AnatomyJsonReader::parseText(jsonText);
}

} // namespace nemi::lib::mechanics
