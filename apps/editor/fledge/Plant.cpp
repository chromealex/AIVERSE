#include "Plant.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

static std::vector<PlantVertex> vertices(const fl_arr_f32& made) {
    std::vector<PlantVertex> out(size_t(made.len / 8));
    if (!out.empty()) std::memcpy(out.data(), made.ptr, out.size() * sizeof(PlantVertex));
    return out;
}

std::vector<uint8_t> plantCutout(Pixels photo, std::span<const uint8_t> mask, PlantBox box) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_plant_cutout(items(photo.px), photo.w, items(mask), box.x, box.y, box.w, box.h));
}

void hidePlantBackdrop(std::span<uint8_t> px, std::span<const uint8_t> mask) {
    const EditorMemory memory;
    nemi_editor_fdg_plant_hide(items(px), items(mask));
}

std::vector<uint8_t> plantNormals(Canvas plant) {
    const EditorMemory memory;
    return copiedAs<uint8_t>(nemi_editor_fdg_plant_normals(items(plant.px), plant.w, plant.h));
}

void spreadPlantColor(Canvas plant, int rows) {
    const EditorMemory memory;
    nemi_editor_fdg_plant_spread(items(plant.px), plant.w, plant.h, rows);
}

float plantRoot(Pixels plant) {
    const EditorMemory memory;
    float root = 0;
    need(nemi_editor_fdg_plant_root(items(plant.px), plant.w, plant.h, &root));
    return root;
}

PlantMesh plantCards(const PlantStand& stand, std::span<const float> outline, int planes, bool fan) {
    const EditorMemory memory;
    PlantMesh out;
    out.vertices = vertices(nemi_editor_fdg_plant_cards(value(stand), items(outline), planes, fan));
    out.triangles = copied(nemi_editor_fdg_plant_card_triangles(int32_t(outline.size() / 2), planes, fan));
    return out;
}

PlantMesh plantBloom(const PlantStand& stand, Pixels plant, int split, int rows, int sides) {
    const EditorMemory memory;
    PlantMesh out;
    fl_arr_f32 made{};
    need(nemi_editor_fdg_plant_bloom(value(stand), items(plant.px), split, rows, sides, &made));
    out.vertices = vertices(made);
    out.triangles = copied(nemi_editor_fdg_plant_bloom_triangles(rows, sides));
    return out;
}

} // namespace nemi::fledge
