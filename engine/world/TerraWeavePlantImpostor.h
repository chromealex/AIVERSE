// TerraWeave far plants: a grown tree photographed from a dome of directions, on the CPU.
// The pictures come from the near mesh and its sprig atlas, so the far tree has the same height, outline and
// brightness. Frames sit on the vertices of a hemi-octahedral grid; a viewer blends the three around its own
// direction (docs/terrain/terra-plants.md has the shader). Presentation only.
#pragma once
#include "engine/world/TerraWeaveArborMesh.h"
#include "engine/world/TerraWeaveSprigAtlas.h"
#include <array>

namespace nemi::terraweave {

struct PlantImpostor {
    int frames = 8;              // on each side
    float centreY = 0, radius = 0; // cm, sphere the frames show
    // colour: r brightness, g wood, b light in the crown, a opacity. normal: axes of the plant.
    // surface: r depth towards the viewer (.5 centre, +-radius), g transmission, b roughness.
    SprigAtlas pictures;
    // Straight from above, for ground that stands in for a whole forest.
    float topBrightness = 0, topLight = 0, topCover = 0, topHeight = 0; // cover: share of the crown's circle; height: mean, 0..1
    float crownRadius = 0, height = 0;
};

// Frame i,j of n -> direction from the plant to the viewer, y up, horizon at the rim of the grid.
inline std::array<float, 3> impostorDirection(int i, int j, int n) {
    std::array<float, 3> out;
    fledge::plantDirection(i, j, n, out);
    return out;
}
// Right of a frame; its up is direction x right.
inline std::array<float, 3> impostorRight(const std::array<float, 3>& direction) {
    std::array<float, 3> out;
    fledge::plantRight(direction, out);
    return out;
}

// barkBrightness: mean of the bark picture relative to the scale of the sprig atlas.
inline PlantImpostor bakePlantImpostor(const ArborMesh& mesh, const SprigAtlas& sprigs, int size, int frames = 8, float barkBrightness = .5f, float cutoff = .4f, int samples = 4, int firstRow = 0, int lastRow = 1 << 30) {
    if (mesh.indices.empty() || frames < 2 || frames > 16 || size < frames * 16 || size > 8192 || size % frames || samples < 1 || samples > 8) throw std::invalid_argument("TerraWeave plant impostor");
    PlantImpostor out{frames, 0, 0, SprigAtlas(size)};
    fledge::photographPlant(out, mesh, sprigs, barkBrightness, cutoff, samples, firstRow, lastRow);
    return out;
}

} // namespace nemi::terraweave
