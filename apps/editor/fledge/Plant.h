#pragma once
// A plant made from a photo, for tools/terrain. Written in Fledge (plant.fdg). Pixels as in Pictures.h; alpha 0 is an empty pixel.
// Throws std::runtime_error with a text for the user.
#include "Pictures.h"

namespace nemi::fledge {

struct PlantBox {
    int x, y, w, h;
};
std::vector<uint8_t> plantCutout(Pixels photo, std::span<const uint8_t> mask, PlantBox box);
void hidePlantBackdrop(std::span<uint8_t> px, std::span<const uint8_t> mask); // alpha only
std::vector<uint8_t> plantNormals(Canvas plant);                              // and colours empty pixels next to the plant
void spreadPlantColor(Canvas plant, int rows);                                // into the empty pixels of the first rows
float plantRoot(Pixels plant);                                                // x of the middle of the stem at the soil

// How a picture of w by h pixels stands: `root` above 0 0 0, `height` metres tall, moved by `lean` along x for each metre up.
struct PlantStand {
    int32_t w, h;
    float root, height, lean;
};
struct PlantVertex {
    float x, y, z, nx, ny, nz, u, v;
};
struct PlantMesh {
    std::vector<PlantVertex> vertices;
    std::vector<uint32_t> triangles;
};
// Upright cards with the shape `outline` (x, y in pixels); `fan`: with a vertex in the middle.
PlantMesh plantCards(const PlantStand& stand, std::span<const float> outline, int planes, bool fan);
PlantMesh plantBloom(const PlantStand& stand, Pixels plant, int split, int rows, int sides); // what is above row `split`, closed

} // namespace nemi::fledge
