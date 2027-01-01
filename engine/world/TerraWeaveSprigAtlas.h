// TerraWeave sprig atlas: pictures of the real sprig geometry for leaf cards.
// Orthographic, unlit: brightness without hue, opacity, normal, transmission, roughness and where wood is.
// CPU only, no image files needed: engine/fledge/sprig_picture.fdg draws them.
#pragma once
#include "engine/world/TerraWeaveLeafSprig.h"
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct SprigAtlas {
    int size = 0;
    // Row 0 at the top. colour: rgb brightness (display), a opacity. normal: x right, y up, z to the viewer.
    // surface: r transmission, g roughness, b wood, a dry tissue.
    std::vector<uint8_t> colour, normal, surface;
    explicit SprigAtlas(int n) : size(n), colour(size_t(n) * n * 4), normal(size_t(n) * n * 4), surface(size_t(n) * n * 4) {}
};
struct SprigCell { int x = 0, y = 0, width = 0, height = 0; }; // pixels

inline void paintSprig(SprigAtlas& atlas, const LeafSprig& sprig, SprigCell cell, float widthCm, int samples = 3) {
    if (cell.width < 8 || cell.height < 8 || cell.x < 0 || cell.y < 0 || cell.x + cell.width > atlas.size || cell.y + cell.height > atlas.size || samples < 1 || samples > 8)
        throw std::invalid_argument("TerraWeave sprig atlas cell");
    fledge::paintSprig(atlas, sprig, cell, widthCm, samples);
}
// Colours under transparent pixels: pushed out from the leaves, so mip levels have no dark rims.
inline void bleedSprigAtlas(SprigAtlas& atlas) { fledge::bleedSprigs(atlas); }

} // namespace nemi::terraweave
