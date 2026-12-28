// Calls engine/fledge/macro_points.fdg.
#include "MacroVirtualPoints.h"
#include "MacroFlat.h"

namespace nemi::render::macro {
using namespace fledge::detail;
namespace {

::GrainShape flat(const PointShape& s) { return {s.radiusU, s.radiusN, s.radiusV, s.rotationRadians}; }

::GrainEye flat(const PointView& v) {
    ::GrainEye e{};
    e.x = v.eye.x, e.y = v.eye.y, e.z = v.eye.z;
    e.fx = v.forward.x, e.fy = v.forward.y, e.fz = v.forward.z;
    e.rx = v.right.x, e.ry = v.right.y, e.rz = v.right.z;
    e.ux = v.up.x, e.uy = v.up.y, e.uz = v.up.z;
    e.half_x = v.halfX, e.half_y = v.halfY;
    e.nearest = v.nearMetres, e.farthest = v.farMetres;
    e.pixels = v.targetPixels, e.least = v.minSpacingMetres;
    e.width = whole(v.viewportWidth), e.height = whole(v.viewportHeight);
    e.depth = whole(v.maxDepth), e.points = whole(v.maxPoints), e.looks = whole(v.maxVisitedNodes);
    e.flat = v.orthographic;
    return e;
}

} // namespace

PointShape pointShape(const Grain& grain) {
    const double r = double(grain.diameter) * .5;
    return {r, r * grain.aspect, r * grain.aspect, grain.rotationRadians};
}

uint64_t virtualPointCount(uint32_t level) { return uint64_t(nemi_fdg_macro_point_count(whole(level))); }

bool sampleVirtualPoint(const PointShape& shape, const PointCell& cell, VirtualPoint& out) {
    double p[6];
    if (!nemi_fdg_macro_point(flat(shape), whole(cell.face), whole(cell.level), whole(cell.u), whole(cell.v), {p, 6})) return false;
    out = {{p[0], p[1], p[2]}, {p[3], p[4], p[5]}};
    return true;
}

bool planVirtualPoints(const PointShape& shape, const PointView& view, VirtualPointPlan& out, std::string* error) {
    const ThreadMemory memory;
    int32_t counts[4]{};
    fl_arr_int rows{};
    const bool good = !nemi_fdg_macro_points(flat(shape), flat(view), {counts, 4}, &rows);
    if (error) *error = good ? "" : nemi_fdg_error();
    if (!good) return false;
    out = {};
    out.frontier.reserve(size_t(rows.len / 4));
    for (int64_t i = 0; i < rows.len; i += 4) {
        const int32_t* r = rows.ptr + i;
        out.frontier.push_back({uint32_t(r[0]), uint32_t(r[1]), uint32_t(r[2]), uint32_t(r[3])});
    }
    out.logicalPointsAtMaxDepth = virtualPointCount(view.maxDepth);
    out.visitedNodes = uint32_t(counts[0]);
    out.culledNodes = uint32_t(counts[1]);
    out.budgetLimited = counts[2] != 0;
    out.scaleLimited = counts[3] != 0;
    return true;
}

} // namespace nemi::render::macro
