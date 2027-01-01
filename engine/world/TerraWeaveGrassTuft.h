// TerraWeave tufts: grass, sedge and meadow flowers as geometry, no cut-out pictures.
// A tuft is a list of blades, stems and heads that depends on the seed alone. A level of detail takes the
// first part of that list and more or fewer cross sections, so a blade keeps its place and shape on approach.
// Every blade maps to its own opaque strip of the grass atlas (paintGrassAtlas): x across, y root to tip.
// Vertex colour: r light that reaches the place, g dry tissue, a freedom in the wind. Material 1 is grass
// (multiply by the leaf colour, mix to straw by g), material 0 petals (g = 1 the disc in the middle).
// Presentation only: floats, never authoritative.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveSprigAtlas.h"
#include <string>

namespace nemi::terraweave {

enum class TuftHead : int32_t { None, Panicle, Spike, Fan, Daisy };

struct GrassTuftNumbers {
    float heightCm = 40, spreadCm = 6;   // leaves; radius of the root collar
    int32_t blades = 120;
    float widthCm = .45f, lean = .35f, bend = 1.1f, fold = .45f, twist = .8f; // radians
    float straw = .1f;                   // share of dead blades
    float dryTip = .5f;
    float greenBase = 0;                 // straw blades stay green up to here (0..1)
    int32_t culms = 6;                       // flowering stems
    float culmCm = 60, headCm = 9;
    TuftHead head = TuftHead::Panicle;
    float ripe = .8f;                    // how dry the head is
    float petalCm = 0;
};
struct GrassTuftForm : GrassTuftNumbers {
    std::string name;
    std::string broadLeaf;               // rosette of broad leaves instead of blades
};

struct GrassTuftTier {
    int32_t rows = 6, columns = 1;           // of a blade, columns on each side of the midrib
    float share = 1, widen = 1;          // part of the blades, and how much wider they get for it
    int32_t stemSides = 4, stemRows = 6;
    float headShare = 1;                 // part of the spikelets
    int32_t seedSides = 4, seedRings = 3;    // 0 sides: one diamond
    bool hairs = false;
};

// -2 close-up with hairs, -1 offline film, 0..2 the levels of a game.
inline GrassTuftTier grassTuftTier(int level) { return fledge::grassTuftTier(level); }

inline const std::vector<GrassTuftForm>& grassTufts() {
    static const std::vector<GrassTuftForm> all = fledge::grassTufts();
    return all;
}
inline const GrassTuftForm* findGrassTuft(std::string_view name) {
    for (const auto& f : grassTufts()) if (f.name == name) return &f;
    return nullptr;
}

inline ArborMesh buildGrassTuft(const GrassTuftForm& form, uint64_t seed, const GrassTuftTier& tier) { return fledge::grassTuft(form, seed, tier); }

// Opaque strips, brightness without hue. surface: r transmission, g roughness, b wood, a dry tissue.
inline void paintGrassAtlas(SprigAtlas& atlas, std::string_view broadLeaf, uint64_t seed, int samples = 2, int firstRow = 0, int lastRow = 1 << 30) {
    fledge::paintGrass(atlas, broadLeaf, seed, samples, firstRow, lastRow);
}

} // namespace nemi::terraweave
