// What a large ground has to do when it changes: engine/fledge/ground_tasks.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveTerrainTasks.h"
#include <array>
#include <exception>
#include <stdexcept>

namespace nemi::terraweave {
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

namespace {
fl_arr_long rects(std::span<const RectCm> list) {
    static_assert(sizeof(RectCm) == 4 * sizeof(int64_t));
    return {reinterpret_cast<int64_t*>(const_cast<RectCm*>(list.data())), int64_t(4 * list.size())};
}
void put(std::vector<int64_t>& out, world::Cell c) { out.insert(out.end(), {int64_t(c.x), int64_t(c.y), int64_t(c.z)}); }
std::vector<int64_t> rows(const TerrainTileRevisions& tiles) {
    std::vector<int64_t> out;
    out.reserve(4 * tiles.size());
    for (const auto& [cell, revision] : tiles) put(out, cell), out.push_back(int64_t(revision));
    return out;
}
world::Cell cell(const int64_t* r) { return {int32_t(r[0]), int32_t(r[1]), int32_t(r[2])}; }
} // namespace

std::vector<world::Cell> touchedTerrainTiles(std::span<const world::Cell> tiles, int32_t tileMetres, int32_t stepCm, std::span<const RectCm> list, bool edges) {
    if (tiles.empty() || list.empty()) return {};
    std::vector<int32_t> at;
    at.reserve(2 * tiles.size());
    for (const auto& c : tiles) at.insert(at.end(), {c.x, c.z});
    ThreadMemory memory;
    const auto hit = nemi_fdg_task_touched(items(std::span(at)), tileMetres, stepCm, rects(list), edges);
    std::vector<world::Cell> out;
    for (int64_t i = 0; i < hit.len; ++i) out.push_back(tiles[size_t(hit.ptr[i])]);
    return out;
}

std::vector<GrassPatch> nearestGrassPatches(const std::vector<GrassPatch>& patches, const RectCm& area, size_t most) {
    std::vector<RectCm> boxes;
    std::vector<uint64_t> keys;
    for (const auto& p : patches) boxes.push_back(p.bounds), keys.push_back(p.key);
    ThreadMemory memory;
    const auto list = nemi_fdg_task_grass(rects(boxes), items(std::span(keys)), rects({&area, 1}), int32_t(std::min(most, patches.size())));
    std::vector<GrassPatch> out;
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) out.push_back(patches[size_t(list.ptr[i])]);
    return out;
}

void replanTerrainQueue(const std::set<world::Cell>& needed, std::span<const world::Cell> resident, uint64_t revision, TerrainTileRevisions& pending,
                        TerrainTileRevisions& deferred) {
    std::vector<int64_t> want, here;
    for (const auto& c : needed) put(want, c);
    for (const auto& c : resident) put(here, c);
    const auto waiting = rows(pending), parked = rows(deferred);
    TerrainTileRevisions next, apart;
    {
        ThreadMemory memory;
        const auto list = nemi_fdg_task_queue(items(std::span(want)), items(std::span(here)), items(std::span(waiting)), items(std::span(parked)), int64_t(revision));
        for (int64_t i = 0; i < list.len; i += 5) (list.ptr[i + 4] ? apart : next).emplace(cell(list.ptr + i), uint64_t(list.ptr[i + 3]));
    }
    pending.swap(next), deferred.swap(apart);
}

void checkSnowReservations(std::span<const SnowTileReservation> tiles, uint32_t each, const world::SpatialWorld& spatial) {
    std::vector<int64_t> list;
    list.reserve(6 * tiles.size());
    for (const auto& t : tiles)
        list.insert(list.end(), {int64_t(t.firstId), int64_t(t.triangles), t.current ? int64_t(t.current->first) : -1, t.current ? int64_t(t.current->second) : 0,
                                 int64_t(t.legal), int64_t(t.needed)});
    int fault = 0;
    {
        ThreadMemory memory;
        fault = nemi_fdg_task_names(items(std::span(list)), each, {[](void* user, int64_t from) -> int64_t {
                                                                       const auto& all = static_cast<const world::SpatialWorld*>(user)->colliders();
                                                                       const auto at = all.lower_bound(uint32_t(from));
                                                                       return at == all.end() ? -1 : int64_t(at->first);
                                                                   },
                                                                   const_cast<world::SpatialWorld*>(&spatial)});
    }
    switch (fault) {
    case 0: return;
    case 1: throw std::invalid_argument("TerraWeave refined snow triangle budget");
    case 2: throw std::invalid_argument("TerraWeave invalid snow collider reservation");
    case 3: throw std::logic_error("TerraWeave changed snow collider reservation");
    case 4: throw std::invalid_argument("TerraWeave snow reservation overlaps foreign collider");
    case 5: throw std::invalid_argument("TerraWeave retained snow triangle budget");
    default: throw std::invalid_argument("TerraWeave overlapping snow collider reservations");
    }
}

std::optional<std::pair<int32_t, int32_t>> terrainTileHeights(world::Cell c, int32_t tileMetres, int32_t stepCm, size_t& remaining,
                                                              const std::function<int32_t(int64_t, int64_t)>& heightAt) {
    struct Asked {
        const std::function<int32_t(int64_t, int64_t)>& height;
        std::exception_ptr thrown;
    } asked{heightAt, {}};
    int32_t out[2];
    SmallMemory memory;
    const int64_t count = nemi_fdg_task_heights(c.x, c.z, tileMetres, stepCm, int64_t(remaining), {out, 2}, {[](void* user, int64_t x, int64_t z) -> int32_t {
                                                                                                                 auto& a = *static_cast<Asked*>(user);
                                                                                                                 if (a.thrown) return 0;
                                                                                                                 try {
                                                                                                                     return a.height(x, z);
                                                                                                                 } catch (...) {
                                                                                                                     a.thrown = std::current_exception();
                                                                                                                     return 0;
                                                                                                                 }
                                                                                                             },
                                                                                                             &asked});
    if (asked.thrown) std::rethrow_exception(asked.thrown);
    if (count < 0) return {};
    remaining -= size_t(count);
    return std::pair(out[0], out[1]);
}
render::SunVsmWorldBounds terrainTileBounds(world::Cell c, int32_t tileMetres, std::pair<int32_t, int32_t> heights, TerrainPatchRenderOriginCm origin) {
    int64_t from[] = {origin.x, origin.y, origin.z};
    float b[6];
    nemi_fdg_task_box(c.x, c.z, tileMetres, heights.first, heights.second, {from, 3}, {b, 6});
    return {{b[0], b[1], b[2]}, {b[3], b[4], b[5]}};
}

void keepTerrainChanges(std::vector<TerrainPatchDirtyRegion>& kept, std::span<const TerrainPatchDirtyRegion> more) {
    if (more.empty()) return;
    const auto rowsOf = [](std::span<const TerrainPatchDirtyRegion> list) {
        std::vector<int64_t> out;
        for (const auto& d : list) {
            put(out, d.cell);
            out.insert(out.end(), {d.bounds.minX, d.bounds.minZ, d.bounds.maxX, d.bounds.maxZ, int64_t(d.sourceRevision), int64_t(d.surfaceEpoch)});
        }
        return out;
    };
    const auto a = rowsOf(kept), b = rowsOf(more);
    ThreadMemory memory;
    const auto list = nemi_fdg_task_changes(items(std::span(a)), items(std::span(b)));
    kept.clear();
    for (int64_t i = 0; i < list.len; i += 9) {
        const int64_t* r = list.ptr + i;
        kept.push_back({cell(r), {r[3], r[4], r[5], r[6]}, uint64_t(r[7]), uint64_t(r[8])});
    }
}
} // namespace nemi::terraweave
