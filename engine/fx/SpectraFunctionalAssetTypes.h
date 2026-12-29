// Fields of fire and smoke as documents (engine/fledge/volume_records.fdg, field_presets.fdg).
#pragma once
#include "SpectraFunctionalVolume.h"
#include "engine/data/Json.h"
#include <string>

namespace nemi::spectra::functional {

struct SceneFunctionalAsset {
    Definition definition;
    float priority = 1, level = 3;
    uint32_t filtered = 0;
    bool valid() const { return definition.valid() && volume::between(priority, .01f, 100) && volume::between(level, 0, 3); }
};

// A document that is not right changes only `error`.
bool readFunctionalAsset(const Json& root, SceneFunctionalAsset& out, std::string& error);
bool writeFunctionalAsset(const SceneFunctionalAsset& asset, Json& out, std::string& error);
// fire, smoke, explosion, fog, cloud, magic; fire_fronts and fire_tongues are older looks of fire.
bool makeFunctionalPreset(const std::string& name, SceneFunctionalAsset& out);

} // namespace nemi::spectra::functional
