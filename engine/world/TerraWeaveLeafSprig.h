// TerraWeave sprigs: a shoot with its own leaves, the unit a crown is covered with.
// The same sprig is a mesh next to the camera and a picture on a card further away, so nothing changes
// its shape on approach. Centimetres, stem from the origin along +y, upper side of the leaves to +z.
// Presentation only. The sprig itself is made in engine/fledge/sprig.fdg wherever it is drawn.
#pragma once
#include "engine/world/TerraWeaveLeafForm.h"
#include <string>

namespace nemi::terraweave {

struct LeafSprig {
    std::string species;
    uint64_t seed = 0;
    int32_t sides = 0;       // above 0: a bough with this many side sprigs
    float length = 1;        // of a bough, 1 is that of a sprig
    LeafForm form;
    float sizeCm = 40;       // square that holds the sprig, stem at the middle of its bottom edge
};

inline LeafSprig makeBough(std::string_view species, uint64_t seed, int sides, float length) {
    LeafSprig s{std::string(species), seed, sides, length, leafForm(species), 0};
    s.sizeCm = fledge::sprigSize(s);
    return s;
}
inline LeafSprig makeSprig(std::string_view species, uint64_t seed) { return makeBough(species, seed, 0, 1); }

} // namespace nemi::terraweave
