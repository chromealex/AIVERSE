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

float shellInside(std::span<const float> corners, int size, std::span<const uint32_t> order) {
    const EditorMemory memory;
    return nemi_editor_fdg_shell_inside(items(corners), size, items(order));
}

bool shellHides(const render::float3& eye, const render::float3& ahead, bool flat, const render::float3& center, float bound, float inner) {
    const EditorMemory memory;
    return nemi_editor_fdg_shell_hides(value(eye), value(ahead), flat, value(center), bound, inner);
}

} // namespace nemi::fledge
