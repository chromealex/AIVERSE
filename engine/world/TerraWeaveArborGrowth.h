// TerraWeave Arbor growth: tree skeletons that grow towards light.
// Branches compete for points of light inside the outline of a crown (space colonization,
// Runions, Lane, Prusinkiewicz 2007), conifers extend whorls of boughs, and a branch is as thick as
// the shoots it feeds (da Vinci's rule, areas add up). Integer millimetres, no global RNG: the same
// form and seed give the same tree on every platform, so colliders and wind may use it.
// The growth itself is engine/fledge/trees.fdg. Meshes: TerraWeaveArborGrowthMesh.h.
#pragma once
#include "engine/fledge/Trees.h"
#include "engine/world/TerraWeave.h"
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

enum class ArborCrown : uint8_t { Round, Umbrella, Whorled, Bush, Palm };

struct ArborGrowthForm {
    ArborCrown crown = ArborCrown::Round;
    int32_t heightCm = 1600;
    int32_t crownRadiusCm = 620;
    int32_t trunkRadiusCm = 42;
    uint32_t crownBasePermille = 220; // height of the lowest leaves
    uint32_t bolePermille = 0;        // height of the first fork, 0 = where the crown begins
    uint32_t masses = 13;             // rounded clumps of foliage that make the outline
    uint32_t massPermille = 420;      // size of a clump against the crown
    uint32_t lights = 3200;           // points of light: more give a finer crown
    uint32_t hollowPermille = 450;    // empty share inside each clump
    uint32_t limbs = 4;               // scaffold limbs (Bush: stems from the ground, Palm: fronds)
    uint32_t limbLengthPermille = 170;// against the height
    uint32_t limbRisePermille = 1000; // 1000 = 45 degrees
    int32_t stepCm = 34;
    uint32_t wanderPermille = 160;    // crookedness
    uint32_t droopPermille = 40;      // weight of the shoots
    uint32_t leanPermille = 40;       // lean of the bole
    uint32_t twigs = 2;               // leafy side twigs on every thin node, 0..4
    int32_t twigCm = 46;              // Palm: length of the frond that one sprig covers
    uint32_t twigRisePermille = 150;
    // Whorled crowns.
    uint32_t boughsPerWhorl = 6;
    int32_t whorlCm = 62;
    uint32_t boughRisePermille = 300; // young boughs rise, old ones sag by droopPermille
    uint32_t taperPermille = 820;     // 1000 = straight cone, less = fuller
};

struct ArborGrowthNode {
    int32_t x = 0, y = 0, z = 0; // mm, y up, ground at 0
    int32_t parent = -1;
    int32_t load = 0;            // shoots fed through this node
    int32_t radiusUm = 0;
    int32_t chain = -1;          // branch that owns this node
    uint32_t children = 0;
};

struct ArborGrowth {
    ArborGrowthForm form;
    uint64_t seed = 0;
    std::vector<ArborGrowthNode> nodes;
    std::vector<std::vector<int32_t>> chains; // fork to tip; [0] of a side branch is a node of its parent
    std::vector<int32_t> chainParent;         // always an earlier chain, trunk -1
    std::vector<int32_t> row;                 // the same as the list that engine/fledge/trees.fdg reads
};

// The numbers of a form in the order of engine/fledge/trees.fdg.
inline std::array<int32_t, 24> arborFormRow(const ArborGrowthForm& f) {
    return {int32_t(f.crown), f.heightCm, f.crownRadiusCm, f.trunkRadiusCm, int32_t(f.crownBasePermille), int32_t(f.bolePermille),
            int32_t(f.masses), int32_t(f.massPermille), int32_t(f.lights), int32_t(f.hollowPermille), int32_t(f.limbs),
            int32_t(f.limbLengthPermille), int32_t(f.limbRisePermille), f.stepCm, int32_t(f.wanderPermille), int32_t(f.droopPermille),
            int32_t(f.leanPermille), int32_t(f.twigs), f.twigCm, int32_t(f.twigRisePermille), int32_t(f.boughsPerWhorl), f.whorlCm,
            int32_t(f.boughRisePermille), int32_t(f.taperPermille)};
}
inline ArborGrowthForm arborFormOf(std::span<const int32_t> r) {
    return {ArborCrown(r[0]), r[1], r[2], r[3], uint32_t(r[4]), uint32_t(r[5]), uint32_t(r[6]), uint32_t(r[7]), uint32_t(r[8]),
            uint32_t(r[9]), uint32_t(r[10]), uint32_t(r[11]), uint32_t(r[12]), r[13], uint32_t(r[14]), uint32_t(r[15]), uint32_t(r[16]),
            uint32_t(r[17]), r[18], uint32_t(r[19]), uint32_t(r[20]), r[21], uint32_t(r[22]), uint32_t(r[23])};
}

inline void validateArborGrowth(const ArborGrowthForm& f) {
    if (!fledge::soundTreeForm(arborFormRow(f))) throw std::invalid_argument("TerraWeave Arbor growth form");
}

inline ArborGrowth growArbor(const ArborGrowthForm& form, uint64_t seed) {
    auto row = fledge::growTree(arborFormRow(form), seed);
    if (row.empty()) throw std::invalid_argument("TerraWeave Arbor growth form");
    ArborGrowth out;
    out.form = form; out.seed = seed;
    const size_t n = size_t(row[0]), m = size_t(row[1]);
    const int32_t* at = row.data() + 2;
    out.nodes.resize(n);
    for (size_t i = 0; i < n; ++i, ++at)
        out.nodes[i] = {at[0], at[n], at[2 * n], at[3 * n], at[5 * n], at[6 * n], at[7 * n], uint32_t(at[4 * n])};
    at += (fledge::kTreeNode - 1) * n;
    out.chainParent.assign(at, at + m);
    const int32_t *starts = at + m, *links = starts + m + 1;
    out.chains.reserve(m);
    for (size_t i = 0; i < m; ++i) out.chains.emplace_back(links + starts[i], links + starts[i + 1]);
    out.row = std::move(row);
    return out;
}

} // namespace nemi::terraweave
