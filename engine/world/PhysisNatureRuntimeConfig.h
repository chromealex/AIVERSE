// PHYSIS nature runtime — data block and pure conversions (2026-11-22).
//
// A project that has a map-level "physis" block gets the nature presentation
// automatically: SpectraFX fire/smoke, fire/wind audio, TerraWeave vegetation
// wind, NEREID visual wind and PRISMA physical-sky weather. The optional
// "physis.presentation" object only tunes or switches parts off:
//
//   "physis": { ..., "presentation": {
//       "fx": true, "audio": true, "vegetationWind": true, "waterWind": true,
//       "sky": true, "radiusMeters": 160, "maxRegionCells": 96,
//       "fxWindScale": 0.35, "windFieldNodes": 16 } }
//
// "presentation": false switches the whole presentation off while the
// simulation still runs. Nothing here depends on a game, a renderer or a
// GPU; the functions only read a committed NaturePresentationFrame and return
// presentation values. In Fledge: engine/fledge/nature_places.fdg and nature_view.fdg. They never write PHYSIS / TerraWeave / NEREID state.
#pragma once
#include "engine/data/Json.h"
#include "engine/world/PhysisNaturePresentation.h"
#include "engine/world/TerraWeave.h"
#include "engine/world/TerraWeaveWindField.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

namespace nemi::world {

struct NatureRuntimeConfig {
    bool fx = true;              // SpectraFX flames / smoke / fire light
    bool audio = true;           // looping fire clusters + wind bed
    bool vegetationWind = true;  // TerraWeave Flora/Horizon wind (WorldScene)
    bool waterWind = true;       // NEREID visual wind (WorldScene)
    bool sky = true;             // PRISMA physical sky coverage / cloud drift
    bool tornado = true;         // SpectraFX tornado funnels + flying debris
    bool weather = false;        // PRISMA rain, snow, fog, dust, lightning, volumetric funnels, hurricane
    float radiusMeters = 160;    // presentation region around the camera focus
    int maxRegionCells = 96;     // hard cap of PHYSIS cells per frame axis
    float fxWindScale = 0.35f;   // particle drift per m/s of PHYSIS wind
    int windFieldNodes = 16;     // spatial vegetation wind lattice; 0 = uniform
    bool any() const { return fx || audio || vegetationWind || waterWind || sky || tornado || weather; }
};

// nullopt: no "physis" block, "physis.enabled": false or "presentation": false.
// Throws std::invalid_argument on malformed values (wrong type / out of range).
std::optional<NatureRuntimeConfig> natureRuntimeConfigFromMap(const Json& map);

namespace nature_runtime_detail {
std::uint32_t gustPermille(float speed);
// The wind on water: that of the strongest tornado around the focus when it blows harder than the wind itself.
void tornadoWaterWind(const NaturePresentationFrame& f, float focusX, float focusZ, Vec3& wind);
} // namespace nature_runtime_detail

// Region-mean PHYSIS wind as a TerraWeave sway state (cycle / flex / lean of
// `base` are kept, only velocity and gust follow the weather).
terraweave::ForestWindState forestWindFromNature(const NaturePresentationFrame& frame, terraweave::ForestWindState base = {});

// Spatial lattice over the frame region (nodes x nodes, 2..64), sampled from
// the bilinear PHYSIS wind incl. WindZone/WindShelter/storm contributions.
// Null when the frame is invalid, `nodes` is 0 or the region is degenerate.
std::shared_ptr<const terraweave::ForestWindField> forestWindFieldFromNature(const NaturePresentationFrame& frame, int nodes);

inline bool sameForestWindField(const terraweave::ForestWindField* a,
                                const terraweave::ForestWindField* b) {
    if (!a || !b) return a == b;
    return a->originXcm == b->originXcm && a->originZcm == b->originZcm &&
           a->spacingCm == b->spacingCm && a->columns == b->columns &&
           a->rows == b->rows && a->samples == b->samples;
}

} // namespace nemi::world
