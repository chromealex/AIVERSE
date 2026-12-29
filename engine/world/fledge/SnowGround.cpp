// Snow on flat ground in Fledge: snow_grid.fdg, snow_ground.fdg. engine/world/TerraWeaveSnowNestedGrid.h, TerraWeaveSnowRefinement.h,
// TerraWeaveSnowLattice.h, TerraWeaveSnowTrackLattice.h, TerraWeaveSnowHeightField.h, TerraWeaveSnowTerrainBinding.h.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveSnowTerrainBinding.h"

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
static_assert(sizeof(SnowGridTriangle) == sizeof(GridTriangle) && sizeof(SnowMarkedTile) == sizeof(SnowTile) && sizeof(RectCm) == sizeof(SnowRect));
static_assert(offsetof(RectCm, minZ) == offsetof(SnowRect, south) && offsetof(RectCm, maxX) == offsetof(SnowRect, east));
static_assert(sizeof(SnowTrackValue) == sizeof(SnowTrack) && offsetof(SnowTrackValue, depthCm) == offsetof(SnowTrack, depth));

SnowCells cells(const SnowHeightLattice& l, uint32_t parts) {
    return {.x = l.originX, .z = l.originZ, .width = l.width, .height = l.height, .metres = l.cellMetres, .parts = int32_t(std::min(parts, 1025u))};
}
template <class To, class List> void add(std::vector<To>& out, const List& list) {
    const size_t at = out.size();
    out.resize(at + size_t(list.len));
    if (list.len) std::memcpy(static_cast<void*>(out.data() + at), list.ptr, size_t(list.len) * sizeof(To));
}
} // namespace

uint32_t snowNestedTriangleCountLimited(uint32_t base, uint32_t fine, uint8_t edges, uint32_t maxRatio) noexcept {
    return base > 129 || fine > 129 || maxRatio > 128 ? 0 : uint32_t(nemi_fdg_snow_grid_count(int32_t(base), int32_t(fine), edges, int32_t(maxRatio)));
}
std::vector<SnowGridTriangle> snowNestedTriangles(uint32_t base, uint32_t fine, uint8_t edges, uint32_t maxRatio) {
    std::vector<SnowGridTriangle> out(snowNestedTriangleCountLimited(base, fine, edges, maxRatio));
    if (!out.empty()) nemi_fdg_snow_grid(int32_t(base), int32_t(fine), edges, int32_t(maxRatio), items(std::span(out)));
    return out;
}

bool SnowRefinementPlan::legalTile(int64_t x, int64_t z) const noexcept { return nemi_fdg_snow_tile_legal(x, z, tileMetres); }
SnowRefinedTile SnowRefinementPlan::tile(int32_t x, int32_t z) const noexcept {
    const int32_t at = nemi_fdg_snow_tile_at(items(std::span(marked)), x, z);
    return at < 0 ? SnowRefinedTile{base, 0} : SnowRefinedTile{fine, uint8_t(marked[size_t(at)].fineEdges)};
}
bool SnowRefinementPlan::valid() const noexcept {
    return tileMetres >= 16 && tileMetres <= 4096 && validSnowNestedGrid(base, fine, 0) && reservedIds >= 2 * (fine - 1) * (fine - 1) && reservedIds <= 65534 &&
           maxMarkedTiles && maxMarkedTiles <= 4096 && marked.size() <= maxMarkedTiles && nemi_fdg_snow_tiles_sound(items(std::span(marked)), tileMetres);
}
bool initSnowRefinementPlan(uint32_t base, int32_t tileMetres, SnowRefinementConfig cfg, SnowRefinementPlan& out) {
    if (base < 2 || base > 129 || cfg.factor < 2 || cfg.factor > 8) return false;
    SnowRefinementPlan next{.base = base, .fine = (base - 1) * cfg.factor + 1, .reservedIds = cfg.reservedIdsPerTile, .maxMarkedTiles = cfg.maxMarkedTiles,
                            .tileMetres = tileMetres, .marked = {}};
    if (!next.valid()) return false;
    out = std::move(next);
    return true;
}
bool markSnowRefinementRects(SnowRefinementPlan& plan, std::span<const RectCm> rects) {
    const ThreadMemory memory;
    fl_arr_SnowTile list{};
    if (nemi_fdg_snow_tiles_mark(items(std::span(plan.marked)), items(std::span(rects)), plan.tileMetres, int32_t(std::min(plan.maxMarkedTiles, 4097u)), &list)) return false;
    plan.marked.clear();
    add(plan.marked, list);
    return true;
}

int32_t SnowHeightLattice::offsetCm(int64_t xCm, int64_t zCm) const noexcept { return valid() ? nemi_fdg_snow_cover(cells(*this, 0), items(std::span(depthsCm)), xCm, zCm) : 0; }
int32_t SnowTrackLattice::offsetCm(int32_t base, int64_t xCm, int64_t zCm, int32_t cellMetres) const noexcept {
    return nemi_fdg_snow_pressed(base, items(std::span(depressions)), items(std::span(meanCorrections)), xCm, zCm, cellMetres, int32_t(std::min(subdivisions, 1025u)));
}
int32_t SnowHeightField::offsetCm(int64_t xCm, int64_t zCm) const noexcept {
    return valid() ? nemi_fdg_snow_height(cells(*this, tracks.subdivisions), items(std::span(depthsCm)), items(std::span(tracks.depressions)), items(std::span(tracks.meanCorrections)), xCm, zCm) : 0;
}
bool orderSnowTracks(std::vector<SnowTrackValue>& values) {
    const ThreadMemory memory;
    return nemi_fdg_snow_track_order(items(std::span(values)));
}

std::optional<std::vector<RectCm>> snowLatticeDirty(const SnowHeightLattice& old, const SnowHeightLattice& next) {
    if (!old.valid() || !next.valid() || !old.sameGrid(next)) return {};
    const ThreadMemory memory;
    fl_arr_SnowRect list{};
    if (nemi_fdg_snow_changed(cells(next, 0), items(std::span(old.depthsCm)), items(std::span(next.depthsCm)), &list)) return {};
    std::vector<RectCm> out;
    add(out, list);
    return out;
}
bool appendSnowTrackDirty(const SnowTrackLattice& old, const SnowTrackLattice& next, int32_t cellMetres, std::vector<RectCm>& out) {
    if (cellMetres <= 0 || old.subdivisions != next.subdivisions || next.subdivisions > 1024) return false;
    if (!next.subdivisions) return old.depressions.empty() && next.depressions.empty() && old.meanCorrections.empty() && next.meanCorrections.empty();
    const ThreadMemory memory;
    const auto changed = [&](const std::vector<SnowTrackValue>& a, const std::vector<SnowTrackValue>& b, uint32_t parts) {
        fl_arr_SnowRect list{};
        if (nemi_fdg_snow_tracks_changed(items(std::span(a)), items(std::span(b)), cellMetres, int32_t(parts), 4096 - int32_t(std::min(out.size(), size_t(4096))), &list)) return false;
        add(out, list);
        return true;
    };
    return changed(old.depressions, next.depressions, next.subdivisions) && changed(old.meanCorrections, next.meanCorrections, 1);
}

std::shared_ptr<const SnowRefinementPlan> freezeSnowRefinementPlan(const SnowHeightField& field, uint32_t base, int32_t tileMetres, SnowRefinementConfig config) {
    auto plan = std::make_shared<SnowRefinementPlan>();
    if (!field.valid() || !initSnowRefinementPlan(base, tileMetres, config, *plan)) return {};
    const auto n = field.tracks.subdivisions;
    if (field.tracks.depressions.empty()) return plan;
    if (n < 2 || n > 1024 || field.tracks.depressions.size() > physis::snowContactMaxTracks) return {};
    const ThreadMemory memory;
    fl_arr_SnowTile list{};
    if (nemi_fdg_snow_tiles_of(items(std::span(field.tracks.depressions)), field.cellMetres, int32_t(n), tileMetres, int32_t(plan->maxMarkedTiles), &list)) return {};
    add(plan->marked, list);
    return plan->valid() ? plan : nullptr;
}
} // namespace nemi::terraweave
