// engine/world/PhysisNaturePresentation.h and the wind of PhysisNatureRuntimeConfig.h in Fledge: nature_view.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/PhysisNatureRuntimeConfig.h"
#include <exception>

namespace nemi::world {
using namespace fledge::detail;
namespace {
FieldGrid grid(const NaturePresentationFrame& f) {
    return {.size = f.cellSize, .x0 = f.originX, .z0 = f.originZ, .wide = f.valid ? f.width : 0, .long_ = f.valid ? f.height : 0};
}
// What the ground's function throws waits here until the Fledge call is over.
struct Asked {
    const std::function<float(float, float)>& height;
    std::exception_ptr thrown;
    static float at(void* user, float x, float z) {
        auto& a = *static_cast<Asked*>(user);
        if (a.thrown) return 0;
        try {
            return a.height(x, z);
        } catch (...) {
            a.thrown = std::current_exception();
            return 0;
        }
    }
};
} // namespace

// Calls without a Memory leave nothing.
NatureGroundSample NaturePresentationFrame::sample(float x, float z) const {
    const FieldLook s = nemi_fdg_field_look(grid(*this), items(std::span(cells)), x, z);
    return {s.fire, s.charred, s.wetness, s.snow, s.wind_x, s.wind_z, s.there != 0};
}
float NaturePresentationFrame::elevationAt(float x, float z) const {
    return nemi_fdg_field_height(grid(*this), items(std::span(cells)), x, z);
}
std::uint64_t NaturePresentationFrame::signature(float minX, float minZ, float maxX, float maxZ) const {
    return nemi_fdg_field_signature(grid(*this), items(std::span(cells)), minX, minZ, maxX, maxZ);
}
NatureGroundSample blendNatureSample(const NatureGroundSample& a, const NatureGroundSample& b, float t) {
    if (!a.valid) return b;
    if (!b.valid) return a;
    t = std::clamp(t, 0.f, 1.f);
    const auto l = [t](float x, float y) { return x + (y - x) * t; };
    return {l(a.fire, b.fire), l(a.charred, b.charred), l(a.wetness, b.wetness), l(a.snow, b.snow), l(a.windX, b.windX), l(a.windZ, b.windZ), true};
}

namespace nature_detail {
void addFlames(NaturePresentationFrame& f, const NaturePresentationPolicy& policy) {
    const FlameRules rules{.seed = f.seed, .step = policy.flameSpacingMeters, .flame = policy.flameThreshold, .smoke = policy.smokeThreshold,
                           .most = int(std::min(policy.maxFlames, 0x7fffffffu)), .places = int(std::min(policy.maxLatticeSamples, 0x7fffffffu)),
                           .tiles = policy.clusterCells, .groups = int(std::min(policy.maxClusters, 0x7fffffffu))};
    Asked asked{policy.groundHeight, nullptr};
    float step[2] = {f.flameSpacing, f.burningArea};
    const ThreadMemory memory;
    const auto points = nemi_fdg_field_flames(grid(f), items(std::span(f.cells)), rules, view(step), !policy.groundHeight, {Asked::at, &asked});
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    f.flames = copiedAs<NatureFlamePoint>(points);
    f.flameSpacing = step[0];
    f.burningArea = step[1];
    f.clusters = copiedAs<NatureFireCluster>(nemi_fdg_flame_groups(f.cellSize, rules, f.flameSpacing, points));
}
std::vector<NatureScourPoint> scourBlocks(const std::vector<ScourChange>& cells, std::int32_t cellMeters, float minX, float minZ, float maxX, float maxZ) {
    const ThreadMemory memory;
    return copiedAs<NatureScourPoint>(nemi_fdg_scoured(items(std::span(cells)), cellMeters, minX, minZ, maxX, maxZ));
}
} // namespace nature_detail

namespace nature_runtime_detail {
std::uint32_t gustPermille(float speed) { return std::uint32_t(nemi_fdg_field_gust(speed)); }
terraweave::ForestWindSample windSample(float x, float z) {
    const WindPlace w = nemi_fdg_field_wind(x, z);
    return {w.x, w.z, std::uint32_t(w.gust)};
}
void windSamples(const NaturePresentationFrame& f, double spacing, int columns, int rows, terraweave::ForestWindSample* out) {
    nemi_fdg_field_winds(grid(f), items(std::span(f.cells)), f.meanWindX, f.meanWindZ, spacing, columns, rows,
                         items(std::span(out, size_t(columns) * size_t(rows))));
}
} // namespace nature_runtime_detail
} // namespace nemi::world
