#include "Picking.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

float rayTriangles(const Ray& ray, std::span<const float> corners, int size, std::span<const uint32_t> order, float edge, float flat) {
    const EditorMemory memory;
    return nemi_editor_fdg_ray_triangles(value(ray), items(corners), size, items(order), edge, flat);
}

float rayBox(const Ray& ray, const PickBox& box) {
    const EditorMemory memory;
    return nemi_editor_fdg_ray_box(value(ray), value(box));
}

PickHit rayBoxes(const Ray& ray, std::span<const PickBox> boxes) {
    const EditorMemory memory;
    const auto hit = nemi_editor_fdg_ray_boxes(value(ray), items(boxes));
    return {hit.number, hit.distance};
}

} // namespace nemi::fledge
