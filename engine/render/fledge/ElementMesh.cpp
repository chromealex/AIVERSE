#include "ElementMesh.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
using namespace detail;

std::vector<ElementPoint> elementPoints(ElementKind kind, std::span<const float> elements, uint32_t sides) {
    const size_t count = elements.size() / (kind == ElementKind::Box ? 13 : 8);
    std::vector<ElementPoint> out(count * (kind == ElementKind::Tube ? 2 * (size_t(sides) + 1) : 24));
    const ThreadMemory memory;
    nemi_fdg_element_points(int32_t(kind), view(elements), int32_t(sides), items(std::span(out)));
    return out;
}

void addElementCorners(std::vector<uint32_t>& out, ElementKind kind, size_t count, uint32_t sides, uint32_t base) {
    const size_t start = out.size();
    out.resize(start + count * (kind == ElementKind::Tube ? 6 * size_t(sides) : 36));
    const ThreadMemory memory;
    nemi_fdg_element_corners(int32_t(kind), int32_t(count), int32_t(sides), int32_t(base), view(std::span<const uint32_t>(out).subspan(start)));
}

} // namespace nemi::fledge
