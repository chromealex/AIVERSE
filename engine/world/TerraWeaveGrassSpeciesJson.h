// JSON authoring for TerraWeave meadow grass (species, clumps, fields).
//
//   "meadow": "dryMeadow"                       // a preset name, or
//   "meadow": {
//     "preset": "meadow",                       // optional base (default: empty)
//     "seed": 7,                                // world seed for clumps/fields
//     "species": [                              // replaces the preset's species
//       {"preset": "meadowFine", "weightPermille": 600, "heightCm": 45},
//       {"preset": "tallDry", "weightPermille": 250},
//       {"name": "myReed", "heightCm": 90, "halfWidthMm": 7, "tipColor": [190,180,120],
//        "head": "spike", "headPermille": 300}
//     ],
//     "clumps": {"spacingCm": 55, "radiusCm": 22, "gapPermille": 250},
//     "field":  {"periodCm": 2500, "dryPatchPermille": 300}
//   }
//
// Absent block (or "legacy") = legacy uniform grass, unchanged. Unknown keys,
// presets and out-of-range values throw readable std::invalid_argument errors.
#pragma once
#include "engine/data/Json.h"
#include "engine/world/TerraWeaveGrassSpecies.h"
#include <string>

namespace nemi::terraweave {

// The readers are engine/fledge/meadow_papers.fdg; `where` begins their messages.
GrassSpecies parseGrassSpecies(const Json& j,const std::string& where);
// Parses a "meadow" value (string preset or object). Validates the result.
GrassMeadow parseGrassMeadow(const Json& j,const std::string& where="grass meadow");

} // namespace nemi::terraweave
