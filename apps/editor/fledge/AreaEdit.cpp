#include "AreaEdit.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;

int64_t middleOf(std::span<const int64_t> centres) {
    const BriefEditorMemory memory;
    return nemi_editor_fdg_area_middle(items(centres));
}

AreaSpan scaledArea(const AreaSpan& s, const AreaScale& by, bool aroundItself) {
    const auto r = nemi_editor_fdg_area_scaled(s.center, s.half, by.pivot, by.numerator, by.denominator, aroundItself);
    return {r.center, r.half};
}

bool areaIsInside(int64_t center, int64_t half) { return nemi_editor_fdg_area_inside(center, half); }

AreaSpan draggedArea(const AreaSpan& s, int side, int64_t to, bool both) {
    const auto r = nemi_editor_fdg_area_dragged(s.center, s.half, side, to, both);
    return {r.center, r.half};
}

std::vector<int64_t> scaledAreas(std::span<const int64_t> rows, const AreaScale& x, const AreaScale& z, bool aroundThemselves) {
    const BriefEditorMemory memory;
    const auto r = nemi_editor_fdg_area_group(items(rows), x.pivot, x.numerator, x.denominator, z.pivot, z.numerator, z.denominator, aroundThemselves);
    return {r.ptr, r.ptr + r.len};
}

AreaSnap snappedEdge(double ownCenter, double ownHalf, double zero, std::span<const double> rows, std::span<const std::string_view> names, double to, double reach) {
    if (names.empty()) return {};
    std::vector<fl_str> called;
    called.reserve(names.size());
    for (const std::string_view n : names) called.push_back(given(n));
    const BriefEditorMemory memory;
    const auto r = nemi_editor_fdg_area_snap(ownCenter, ownHalf, zero, items(rows), items(std::span(called)), to, reach);
    return r.len == 0 ? AreaSnap{} : AreaSnap{int(r.ptr[0]), r.ptr[1], r.ptr[2], r.ptr[3]};
}

float pulledHandle(int kind, float size, float x, float z, float ownerX, float ownerZ) {
    return nemi_editor_fdg_area_pulled(kind, size, x, z, ownerX, ownerZ);
}

std::vector<int> nearPoints(std::span<const float> points, double x, double y, double reach) {
    if (points.empty()) return {};
    const BriefEditorMemory memory;
    const auto r = nemi_editor_fdg_points_near(items(points), x, y, reach);
    return {r.ptr, r.ptr + r.len};
}

} // namespace nemi::fledge
