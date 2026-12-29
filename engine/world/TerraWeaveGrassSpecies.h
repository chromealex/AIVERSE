// TerraWeave meadow grass: species presets, clumps and macro fields.
//
// The work is in Fledge: engine/fledge/meadow.fdg. The render adapter
// (engine/render/TerraWeaveGrassRender.h) turns a placed blade into geometry. An empty GrassMeadow (no species) keeps the legacy grass
// generator byte-for-byte; projects opt in through JSON (see
// TerraWeaveGrassSpeciesJson.h) or the C++ presets below.
//
// Placement is anchored to WORLD centimetres (clump cells, field noise), not to
// the patch, so clumps and dry/lush areas continue across patch borders and
// do not repeat per patch. Every blade still comes from GrassPatch's bounded
// stratified sample: no per-blade entities, no persistent blade arrays.
#pragma once
#include "engine/world/TerraWeave.h"
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::terraweave {

struct GrassRgb {
    uint8_t r=0,g=0,b=0;
    constexpr bool operator==(const GrassRgb&) const = default;
};

enum class GrassHead : uint8_t {
    None=0,    // leaf blades only
    Panicle=1, // loose, drooping seed cluster on a thin stem (bent/timothy/oat grass)
    Spike=2,   // compact upright seed spike (timothy, plantain)
    Flower=3,  // small open flower facing up (daisy, buttercup, clover)
};

// One grass species. All values are bounded integers so presets diff/hash
// cleanly and JSON authoring stays exact. Units in field names.
struct GrassSpecies {
    std::string name="grass";
    uint32_t weightPermille=1000;          // share in the mix (relative), 0..1000
    uint32_t heightCm=40;                  // mean leaf height 3..150
    uint32_t heightVariationPermille=350;  // +- relative, 0..800
    uint32_t halfWidthMm=5;                // blade half width 1..120 mm
    uint32_t widthVariationPermille=300;   // +- relative, 0..800
    uint32_t curvaturePermille=350;        // tip sweep as fraction of height, 0..1000
    uint32_t droopPermille=0;              // tip falls back down (long soft blades), 0..1000
    uint32_t leanPermille=180;             // lean away from the clump centre, 0..1000 (~0..50 deg)
    uint32_t twistPermille=0;              // twist along the blade, 0..1000 (= 0..180 deg)
    uint32_t taperPermille=500;            // 0 strap with blunt tip .. 1000 needle
    uint32_t shoulderPermille=200;         // where the blade reaches full width, 0..900
    uint32_t segments=3;                   // 1..4 ribbon segments (host cap: quality.bladeSegments)
    uint32_t basalLeaves=0;                // 0..4 short leaves at a non-flowering root
    GrassRgb rootColor{46,62,22};
    GrassRgb midColor{92,128,44};
    GrassRgb tipColor{150,170,78};
    uint32_t colorJitterPermille=120;      // per blade brightness/hue jitter, 0..500
    uint32_t dryPermille=60;               // share of dry (straw) blades, 0..1000
    GrassRgb dryColor{176,152,92};
    GrassHead head=GrassHead::None;
    uint32_t headPermille=0;               // share of blades that are flowering stems, 0..1000
    uint32_t stemHeightPermille=1300;      // stem height relative to the leaf height, 500..2500
    uint32_t headLengthMm=60;              // 4..300
    uint32_t headHalfWidthMm=8;            // 1..80
    GrassRgb headColor{168,150,100};
    uint32_t fieldAffinityPermille=500;    // where in the macro field (0..1000) it dominates
    uint32_t fieldTolerancePermille=1000;  // 1000 = everywhere; smaller = patchier species
    uint32_t flexPermille=1000;            // wind response scale for hosts with sway, 100..2000
    bool operator==(const GrassSpecies&) const = default;
};

struct GrassClumpSettings {
    uint32_t spacingCm=60;                 // jittered-grid clump cell 10..600 (blue-noise-like)
    uint32_t radiusCm=20;                  // mean clump radius 2..200
    uint32_t radiusVariationPermille=450;  // 0..900
    uint32_t clumpedPermille=820;          // share of blades in clumps; rest scattered fill, 0..1000
    uint32_t gapPermille=200;              // share of empty clump cells (bare gaps), 0..950
    uint32_t mixPermille=120;              // blades of another species inside a clump, 0..1000
    uint32_t centreDensityPermille=600;    // 0 even disc .. 1000 dense centre / sparse rim
    uint32_t fillHeightPermille=620;       // scattered fill blade height factor, 200..1000
    bool operator==(const GrassClumpSettings&) const = default;
};

struct GrassFieldSettings {
    uint32_t periodCm=2200;                // macro noise period 200..50000
    uint32_t densityContrastPermille=380;  // thin/lush areas, 0..1000
    uint32_t heightContrastPermille=250;   // short/tall areas, 0..800
    uint32_t dryPatchPermille=260;         // dry/yellow areas, 0..1000
    bool operator==(const GrassFieldSettings&) const = default;
};

struct GrassMeadow {
    std::vector<GrassSpecies> species;     // empty: legacy uniform grass
    GrassClumpSettings clumps{};
    GrassFieldSettings field{};
    uint64_t worldSeed=0x4d454144ull;      // world-anchored clumps and fields
    bool enabled() const {return !species.empty();}
    bool operator==(const GrassMeadow&) const = default;
};

inline constexpr size_t kMaxGrassSpecies=8;

void validateGrassMeadow(const GrassMeadow& m); // throws std::invalid_argument

// Presets of species and of whole meadows (species mix, clumps, field); "legacy" is empty = the uniform generator.
std::optional<GrassSpecies> grassSpeciesPreset(std::string_view name);
std::vector<std::string> grassSpeciesPresetNames();
std::optional<GrassMeadow> grassMeadowPreset(std::string_view name);
std::vector<std::string> grassMeadowPresetNames();

// The numbers and colours of a species by the name of their field, for formats that people write.
std::vector<std::string> grassSpeciesFields();
uint32_t GrassSpecies::* grassSpeciesNumber(std::string_view field); // null for colours and `head`
GrassRgb GrassSpecies::* grassSpeciesColor(std::string_view field);

struct GrassFieldSample {
    uint32_t speciesField=500;  // 0..1000 picks which species dominate
    uint32_t density=1000;      // 0..1000 local density multiplier
    uint32_t height=1000;       // permille height multiplier
    uint32_t dry=0;             // 0..1000 dryness tint
};
GrassFieldSample sampleGrassField(const GrassMeadow& m,int64_t x,int64_t z);
uint32_t pickGrassSpecies(const GrassMeadow& m,uint32_t field,uint64_t roll);

struct GrassClump {
    int64_t xCm=0,zCm=0;
    uint64_t hash=0;
    uint32_t radiusCm=0;
    uint32_t species=0;
    uint32_t vigorPermille=1000;  // per-clump height scale
    uint32_t exists=0;
};
// The clump of the cell (cx,cz) of the grid, the same for every patch that asks; `Centre` has only its place and its hash.
GrassClump grassClumpCentre(const GrassMeadow& m,int64_t cx,int64_t cz);
GrassClump grassClumpAt(const GrassMeadow& m,int64_t cx,int64_t cz);

struct GrassBladeSite {
    int64_t xCm=0,zCm=0;
    uint64_t clumpHash=0;
    uint32_t species=0;
    uint32_t radialPermille=0;     // 0 clump centre .. 1000 clump rim (1000 for fill)
    uint32_t heightPermille=1000;  // clump vigor x field height x fill factor
    uint32_t dryPermille=0;        // macro dryness 0..1000
    float outwardX=0,outwardZ=1;   // lean direction (unit), presentation only
    uint32_t clumped=0;
    uint32_t placed=0;             // 0: the blade fell into a gap or outside the patch (neighbour patches own it)
};
// Places a blade for each stable 64-bit hash; the lists are equally long.
void placeMeadowBlades(const GrassMeadow& m,const RectCm& bounds,std::span<const uint64_t> hashes,std::span<GrassBladeSite> out);
std::optional<GrassBladeSite> placeMeadowBlade(const GrassMeadow& m,const RectCm& bounds,uint64_t hash);

} // namespace nemi::terraweave
