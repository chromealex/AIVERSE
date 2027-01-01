#include "SurfaceSides.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

void drawSurfaceSide(const SurfaceSource& source, const SurfaceSide& side, const SurfaceSheet& sheet, int left, int top, int size,
                     std::span<float> depth, int64_t& work) {
    static_assert(sizeof(SurfaceVertex) == 16 * sizeof(float));
    const std::span<const float> numbers(reinterpret_cast<const float*>(source.vertices.data()), 16 * source.vertices.size());
    const EditorMemory memory;
    need(nemi_editor_fdg_side_draw(items(numbers), items(std::span(source.look)), items(std::span(source.looks)),
                                   items(std::span(source.pictures)), items(std::span(source.px)), value(side), sheet.w,
                                   items(sheet.color), items(sheet.normal), items(sheet.packed), left, top, size, items(depth), work,
                                   &work));
}

void growSurfaceSide(const SurfaceSheet& sheet, int left, int top, int size, int steps) {
    const EditorMemory memory;
    nemi_editor_fdg_side_grow(sheet.w, items(sheet.color), items(sheet.normal), items(sheet.packed), left, top, size, steps);
}

} // namespace nemi::fledge
