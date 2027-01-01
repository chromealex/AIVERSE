// Calls grain_count.fdg for MacroFrustumEstimate.h.
#include "engine/fledge/Call.h"
#include "engine/render/MacroFrustumEstimate.h"
#include <vector>

namespace nemi::render::macro {
static GrainDot place(EstimatePoint p) { return {p.x, p.y, p.z}; }

GrainFrustumEstimate estimateGrainsInFrustum(std::span<const GrainEstimateTriangle> triangles, const GrainEstimateView& v) {
    std::vector<GrainFace> faces(triangles.size());
    for (size_t i = 0; i < faces.size(); ++i) {
        const auto& t = triangles[i];
        const auto rates = t.mixedSitesPerChartM2.value_or(std::array<double, 3>{});
        faces[i] = {place(t.points[0]), place(t.points[1]), place(t.points[2]), t.chartArea, t.sitesPerChartM2, rates[0], rates[1], rates[2], t.mixedSitesPerChartM2.has_value(), t.doubleSided};
    }
    const GrainCount c = nemi_fdg_grain_count({faces.data(), int64_t(faces.size())}, {place(v.eye), place(v.right), place(v.up), place(v.forward), v.tanX, v.tanY, v.nearMetres, v.farMetres, v.width, v.height});
    if (!c.good) return {};
    GrainFrustumEstimate out{true, c.chart, c.world, c.grains, c.pixels, size_t(c.faces), {}, c.ahead};
    if (c.middle >= 0) out.centreTriangle = size_t(c.middle);
    return out;
}
} // namespace nemi::render::macro
