// Calls engine/fledge/lamp_cells.fdg.
#include "engine/render/LumaWeaveClusters.h"
#include "engine/fledge/Call.h"
#include <bit>
#include <limits>

namespace nemi::render {
using namespace fledge::detail;
namespace {

static_assert(sizeof(LumaLight) == sizeof(SceneLamp) && offsetof(LumaLight, importanceBias) == offsetof(SceneLamp, weight) &&
              offsetof(LumaLight, shadowMode) == offsetof(SceneLamp, shadow_kind));
static_assert(sizeof(LumaLightEdit) == sizeof(LampEdit) && offsetof(LumaLightEdit, affectGi) == offsetof(LampEdit, indirect));
static_assert(int(LumaLightKind::Point) == 0 && int(LumaLightKind::Spot) == 1 && int(LumaLightKind::Sphere) == 2 && int(LumaLightKind::Tube) == 3);
static_assert(int(ShadowVisibilityMode::Off) == 4);

SceneLamp flat(const LumaLight& l) { return std::bit_cast<SceneLamp>(l); }
Items lamps(const std::vector<LumaLight>& l) { return items(std::span(l)); }

LampGrid flat(const LumaClusterConfig& c) {
    LampGrid g{};
    g.origin = {c.origin.x, c.origin.y, c.origin.z};
    g.size = {c.cellSize.x, c.cellSize.y, c.cellSize.z};
    g.most = int32_t(std::min(c.maxFastReferences, size_t(std::numeric_limits<int32_t>::max())));
    g.x = c.nx, g.y = c.ny, g.z = c.nz;
    g.most_in_cell = int32_t(std::min(c.maxFastPerCell, uint32_t(std::numeric_limits<int32_t>::max())));
    g.closed = c.bounded;
    return g;
}

} // namespace

LumaLightBounds lumaLightBounds(const LumaLight& light) { return std::bit_cast<LumaLightBounds>(nemi_fdg_lamp_box(flat(light))); }
bool lumaSameLight(const LumaLight& a, const LumaLight& b) { return nemi_fdg_lamp_same(flat(a), flat(b)); }
bool lumaValidLight(const LumaLight& light) { return nemi_fdg_lamp_good(flat(light)); }

LumaPublishResult LumaWeaveRegistry::publish(std::vector<LumaLight> next) {
    if (next.size() > kMaxSources) throw std::length_error("LumaWeave light count exceeds 4096");
    const SmallMemory memory;
    LumaPublishResult out;
    out.revision = revision_;
    out.edits.resize(lights_.size() + next.size());
    const LampChanges c = nemi_fdg_lamp_change(lamps(lights_), lamps(next), items(std::span(out.edits)));
    if (c.code) throw std::invalid_argument(c.code == 3 ? "duplicate LumaWeave stable source ID" : "invalid LumaWeave source");
    out.inserted = size_t(c.added), out.removed = size_t(c.removed), out.updated = size_t(c.changed);
    out.edits.resize(out.inserted + out.removed + out.updated);
    if (!out.edits.empty()) {
        if (revision_ == std::numeric_limits<uint64_t>::max()) throw std::overflow_error("LumaWeave revision exhausted");
        lights_.swap(next); // atomic source publication after all validation
        out.changed = true;
        out.revision = ++revision_;
    }
    return out;
}

LumaClusterBuildStats LumaWeaveClusters::rebuild(const LumaWeaveRegistry& sources, LumaClusterConfig config) {
    static_assert(sizeof(Cell) == sizeof(LampCell) && offsetof(Cell, overflow) == offsetof(LampCell, full));
    const LampGrid g = flat(config);
    if (!nemi_fdg_lamp_good_grid(g)) throw std::invalid_argument("invalid LumaWeave cluster budget/volume");
    if (buildGeneration_ == std::numeric_limits<uint64_t>::max()) throw std::overflow_error("LumaWeave cluster build generation exhausted");
    const ThreadMemory memory;
    std::vector<Cell> next(size_t(g.x) * size_t(g.y) * size_t(g.z));
    LampStats s{};
    const fl_arr_u32 list = nemi_fdg_lamp_cells(g, lamps(sources.lights()), items(std::span(next)), {&s, 1});
    if (!list.ptr && s.lamps) throw std::runtime_error(nemi_fdg_error());
    fast_.assign(list.ptr, list.ptr + list.len);
    cells_.swap(next);
    config_ = config;
    bounded_ = s.closed;
    revision_ = sources.revision();
    ++buildGeneration_;
    LumaClusterBuildStats stats;
    stats.clusters = cells_.size(), stats.sources = sources.lights().size();
    stats.occupied = size_t(s.occupied), stats.overflows = size_t(s.full);
    stats.references = fast_.size(), stats.spatialTests = size_t(s.tests);
    stats.maxCellLights = size_t(s.most);
    stats.bounded = bounded_;
    stats.registryRevision = revision_;
    return stats;
}

LumaClusterCsrPacket LumaWeaveClusters::exportCsr(const LumaWeaveRegistry& registry) const {
    if (!ready() || registry.revision() != revision_) throw std::logic_error("cannot export stale/unconfigured LumaWeave clusters");
    LumaClusterCsrPacket result;
    result.config = config_;
    result.sourceRevision = revision_;
    result.buildGeneration = buildGeneration_;
    result.bounded = bounded_;
    result.indices = fast_;
    result.cells.reserve(cells_.size());
    for (const Cell& c : cells_) result.cells.push_back({c.first, c.count, c.total, c.overflow ? 1u : 0u});
    return result;
}

LumaClusterConfig lumaFitClusterConfig(const LumaWeaveRegistry& sources, float targetCell, uint32_t maxFastPerCell) {
    const SmallMemory memory;
    const LampGrid g = nemi_fdg_lamp_fitted(lamps(sources.lights()), targetCell, int32_t(maxFastPerCell));
    if (g.x < 1) throw std::invalid_argument("LumaWeave sources span too large a volume for the cluster grid");
    LumaClusterConfig config;
    config.origin = {g.origin.x, g.origin.y, g.origin.z};
    config.cellSize = {g.size.x, g.size.y, g.size.z};
    config.nx = g.x, config.ny = g.y, config.nz = g.z;
    config.maxFastPerCell = maxFastPerCell;
    config.maxFastReferences = LumaWeaveClusters::kMaxCells * maxFastPerCell;
    config.bounded = true;
    return config;
}

} // namespace nemi::render
