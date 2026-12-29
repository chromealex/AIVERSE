// engine/world/NereidFlowMap.h in Fledge: flow_map.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/NereidFlowMap.h"

namespace nemi::world {
using namespace fledge::detail;
namespace {
FlowGrid grid(const NereidFlowMap& m) { return {.x = m.minX, .z = m.minZ, .cell = m.cellMetres, .width = int32_t(m.width), .height = int32_t(m.height)}; }
} // namespace

render::float4 NereidFlowMap::sample(double x, double z) const {
    render::float4 out{};
    if (empty() || !std::isfinite(x) || !std::isfinite(z)) return out;
    nemi_fdg_flow_sample(grid(*this), Items{const_cast<render::float4*>(texels.data()), 4 * texels.size(), sizeof(float)}, x, z, Items{&out, 4, sizeof(float)});
    return out;
}

std::optional<NereidFlowBounds> nereidFlowBounds(const NereidFlowMapSource& src, const NereidFlowMapOptions& options) {
    using namespace lib::nereid;
    if (!src.body.enabled || !validWaterBody(src.body)) return std::nullopt;
    NereidFlowBounds b;
    if (src.geometry && src.geometry->enabled) {
        if (!validWaterGeometry(*src.geometry)) return std::nullopt;
        b = {INFINITY, INFINITY, -INFINITY, -INFINITY};
        for (const auto& p : src.geometry->points) {
            const double r = src.geometry->kind == WaterGeometryKind::RiverSpline ? p.halfWidth.toDouble() : 0;
            const double x = p.x.toDouble(), z = p.z.toDouble();
            b = {std::min(b.minX, x - r), std::min(b.minZ, z - r), std::max(b.maxX, x + r), std::max(b.maxZ, z + r)};
        }
    } else if (src.body.footprint == WaterFootprint::Infinite) {
        if (!options.infinitePatch) return std::nullopt;
        b = *options.infinitePatch;
    } else {
        const bool box = src.body.footprint == WaterFootprint::Box;
        const double x = src.body.center.x.toDouble(), z = src.body.center.z.toDouble();
        const double rx = (box ? src.body.halfExtents.x : src.body.radius).toDouble(), rz = (box ? src.body.halfExtents.y : src.body.radius).toDouble();
        b = {x - rx, z - rz, x + rx, z + rz};
    }
    const auto far = [](double v) { return !(std::abs(v) <= 1e10); };
    if (far(b.minX) || far(b.minZ) || far(b.maxX) || far(b.maxZ) || b.maxX <= b.minX || b.maxZ <= b.minZ) throw std::invalid_argument("NEREID flow-map bounds");
    return b;
}

Vec3 nereidSurfaceCurrentAt(const NereidFlowMapSource& src, Vec3 point) {
    using namespace lib::nereid;
    const auto local = gradedWaterBody(src.body, src.grade, point, src.geometry);
    point.y = local.surfaceY - Real::fromRatio(1, 10);
    const auto ordinary = waterCurrentWithVortices(local, src.geometry, src.currents, src.vortices, point);
    return src.resolve ? src.resolve(point, ordinary) : ordinary;
}

NereidFlowMap buildNereidFlowMap(const NereidFlowMapSource& src, const NereidFlowMapOptions& options) {
    using namespace lib::nereid;
    if (!std::isfinite(options.cellMetres) || options.cellMetres <= 0 || options.cellMetres > 10000 || options.maxDimension < 2 || options.maxDimension > 1024 ||
        options.maxTexels < 4 || options.maxTexels > 1048576 || !std::isfinite(src.rapidStrength) || src.rapidStrength < 0 || src.rapidStrength > 1 ||
        !std::isfinite(src.rapidThreshold) || src.rapidThreshold < 0 || src.rapidThreshold > 100)
        throw std::invalid_argument("NEREID flow-map budget/style");
    const auto b = nereidFlowBounds(src, options);
    if (!b) return {};
    NereidFlowMap out;
    const FlowGrid g = nemi_fdg_flow_grid(b->minX, b->minZ, b->maxX, b->maxZ, options.cellMetres, int32_t(options.maxDimension), int64_t(options.maxTexels));
    out.minX = g.x;
    out.minZ = g.z;
    out.cellMetres = g.cell;
    out.width = uint32_t(g.width);
    out.height = uint32_t(g.height);

    using Numbers = std::span<const Real>;
    const auto& body = src.body;
    const Real base[] = {body.flow.x, body.flow.y, body.flow.z, body.surfaceY};
    const bool river = src.geometry && src.geometry->kind == WaterGeometryKind::RiverSpline, slope = src.grade && src.grade->enabled;
    const Numbers nodes = river ? waterShape(*src.geometry) : Numbers();
    std::array<Real, 6> grade{};
    if (slope) grade = gradeNumbers(*src.grade);
    const bool runs = river && src.geometry->enabled && src.currents && src.currents->enabled;
    struct Cell {
        Vec3 at, flow;
    };
    static_assert(sizeof(Cell) == 6 * sizeof(Real));
    std::vector<Cell> cells(size_t(out.width) * out.height);
    const Items six{cells.data(), 6 * cells.size(), sizeof(Real)};
    out.texels.resize(cells.size());
    const ThreadMemory memory;
    pick<Real>(nemi_fdg_flow_cells, nemi_fdg_flow_cells_float)(g, items(std::span(base)), items(slope ? Numbers(grade) : Numbers()), items(nodes), river,
        slope && src.grade->automaticCurrent, items(nodes), items(runs ? currentNumbers(*src.currents) : Numbers()), value(runs ? src.currents->bankFade : Real{}),
        items(src.vortices && src.vortices->enabled ? vortexNumbers(*src.vortices) : Numbers()), six);
    if (src.resolve)
        for (auto& c : cells) c.flow = src.resolve(c.at, c.flow);
    pick<Real>(nemi_fdg_flow_texels, nemi_fdg_flow_texels_float)(six, src.rapidStrength, src.rapidThreshold, Items{out.texels.data(), 4 * out.texels.size(), sizeof(float)});
    return out;
}
} // namespace nemi::world
