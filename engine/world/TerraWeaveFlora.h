// TerraWeave Flora: CPU-side, game-independent foliage draw-list preparation.
// This is a presentation-only precursor to gfx::Device instance-buffer uploads.
// In Fledge: engine/fledge/forest_view.fdg, engine/world/fledge/ForestView.cpp.
#pragma once
#include "engine/world/TerraWeaveArbor.h"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct FloraView {
    int64_t cameraXcm = 0, cameraZcm = 0;
    int32_t highRangeCm = 3000;       // High mesh
    int32_t mediumRangeCm = 9000;     // Medium mesh
    int32_t lowRangeCm = 18000;       // Low mesh
    int32_t cullRangeCm = 50000;      // farther => omitted
    uint32_t farDensityPermille = 650; // stable thinning after lowRange (0..1000)
    // Optional spread of the geometry -> billboard transition across a
    // stable per-tree radius. 0 = legacy hard ring; units are centimetres.
    // This is spatial stochastic switching, NOT a pixel-level crossfade.
    int32_t impostorBlendWidthCm = 0;
};

struct FloraBatch {
    uint32_t speciesId = 0;
    TreeLOD lod = TreeLOD::High;
    std::vector<FoliageInstance> instances;
};

// Stable groups by species and level, whatever order the placements come in.
std::vector<FloraBatch> buildFloraBatches(const std::vector<FoliageInstance>& placements,
                                          const FloraView& view = {});

} // namespace nemi::terraweave
