// Calls engine/fledge/macro_screen.fdg.
#include "MacroScreen.h"
#include "MacroFlat.h"
#include <algorithm>

namespace nemi::render::macro {
namespace {

int64_t count(uint64_t v) { return int64_t(std::min<uint64_t>(v, uint64_t(std::numeric_limits<int64_t>::max()))); }

} // namespace

::ScreenRaster flatGrid(const ScreenGrid& g) {
    ::ScreenRaster r{};
    r.count = count(g.sampleCount);
    r.width = whole(g.width), r.height = whole(g.height);
    r.columns = whole(g.columns), r.rows = whole(g.rows);
    r.step = whole(g.stridePixels), r.each = whole(g.samplesPerAxis);
    r.detail = int32_t(g.detail);
    r.limited = g.budgetLimited, r.from_zero = g.clipDepthZeroToOne, r.good = true;
    return r;
}

namespace {

::ScreenPlace flat(const ScreenLocation& p) { return {p.x, p.y, p.halfWidth, p.halfHeight}; }

} // namespace

// The rows of engine/fledge/macro_screen.fdg.
static_assert(sizeof(ScreenSurfaceVertex) == 16 * sizeof(float));
static_assert(offsetof(VisibleSurfaceSample, depth01) == 20 * sizeof(float));
static_assert(sizeof(float3) == 3 * sizeof(float));

bool makeScreenGrid(const ScreenConfig& c, ScreenGrid& out) {
    const ::ScreenRaster r = nemi_fdg_macro_raster(whole(c.width), whole(c.height), int32_t(c.detail), whole(c.samplesPerAxis), count(c.sampleBudget),
                                                   c.clipDepthZeroToOne);
    if (r.good)
        out = {uint32_t(r.width), uint32_t(r.height), uint32_t(r.columns), uint32_t(r.rows), uint32_t(r.step), uint32_t(r.each), DetailLevel(r.detail),
               uint64_t(r.count), r.limited, r.from_zero};
    return r.good;
}

bool screenLocation(const ScreenGrid& g, uint64_t sample, ScreenLocation& out) {
    const ::ScreenPlace p = nemi_fdg_macro_screen_place(flatGrid(g), count(sample));
    if (!(p.half_x > 0)) return false;
    out = {p.x, p.y, p.half_x, p.half_y};
    return true;
}

bool sampleProjectedTriangle(const ScreenGrid& g, const ScreenLocation& p, const ScreenSurfaceVertex (&v)[3], VisibleSurfaceSample& out) {
    const fledge::detail::SmallMemory memory;
    VisibleSurfaceSample s;
    s.depth01 = nemi_fdg_macro_on_triangle(flatGrid(g), flat(p), {const_cast<float*>(&v[0].position.x), 48}, {&s.position.x, 20});
    if (s.depth01 < 0) return false;
    out = s;
    return true;
}

bool makeScreenPoint(const ScreenGrid& g, const ScreenLocation& p, const VisibleSurfaceSample& s, float3 mapNormal, float height, ScreenPoint& out) {
    float r[12];
    if (!nemi_fdg_macro_screen_point(flatGrid(g), flat(p), {const_cast<float*>(&s.position.x), 20}, s.depth01, mapNormal.x, mapNormal.y, mapNormal.z, height,
                                     {r, 12}))
        return false;
    out = {{r[0], r[1], r[2]}, {r[3], r[4], r[5]}, s.uv, {r[6], r[7], r[8]}, {r[9], r[10], r[11]}, g.detail};
    return true;
}

} // namespace nemi::render::macro
