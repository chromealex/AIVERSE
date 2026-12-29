// A tile of a large ground in Fledge: terrain_patch.fdg, sparse_ground.fdg. engine/world/TerraWeaveTerrainPatch.h, TerraWeaveSparseTerrainAuthoring.h.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveSparseTerrainAuthoring.h"

namespace nemi::terraweave {
using namespace fledge::detail;
namespace {
static_assert(sizeof(world::Triangle) == 9 * sizeof(Real));
constexpr int64_t kCollisionLimitCm = 100000000; // SpatialWorld casts rays at triangles within 1e6 m

// A function that Fledge asks. What it throws goes on after the call.
template <class Fn> struct Asked {
    const Fn& fn;
    std::exception_ptr error{};
    static int32_t ask(void* user, int64_t x, int64_t z) {
        auto& me = *static_cast<Asked*>(user);
        if (me.error) return 0;
        try { return me.fn(x, z); } catch (...) { me.error = std::current_exception(); }
        return 0;
    }
};
PatchPlace place(world::Cell cell, int32_t metres, uint32_t n) { return {.x = cell.x, .z = cell.z, .metres = metres, .count = int32_t(n)}; }
bool outside(world::Cell cell, int32_t metres) {
    const int64_t span = int64_t(metres) * 100, x = cell.x * span, z = cell.z * span;
    return x < -kCollisionLimitCm || z < -kCollisionLimitCm || x > kCollisionLimitCm - span || z > kCollisionLimitCm - span;
}
bool triangles(TerrainPatch& p, uint32_t base, uint8_t edges) {
    p.collision.resize(base ? snowNestedTriangleCount(base, p.resolution, edges) : size_t(p.resolution - 1) * (p.resolution - 1) * 2);
    const ThreadMemory memory;
    return pick<Real>(nemi_fdg_patch_triangles, nemi_fdg_patch_triangles_float)(place(p.cell, p.cellSizeMetres, p.resolution), items(std::span(p.heightsCm)), int32_t(base), edges,
                                                                                Items{p.collision.data(), 9 * p.collision.size(), sizeof(Real)});
}
} // namespace

TerrainPatch bakeEarthworksTerrainPatch(const EarthworksLayer& earth, world::Cell cell, int32_t cellSizeMetres, uint32_t resolution) {
    if (cell.y != 0 || resolution < 2 || resolution > 129 || cellSizeMetres < 16 || cellSizeMetres > 4096)
        throw std::invalid_argument("TerraWeave terrain tile extent");
    if (outside(cell, cellSizeMetres)) throw std::out_of_range("TerraWeave tile outside collision world");
    TerrainPatch out;
    out.cell = cell;
    out.resolution = resolution;
    out.cellSizeMetres = cellSizeMetres;
    out.sourceRevision = earth.revision();
    out.heightsCm.resize(size_t(resolution) * resolution);
    const PatchPlace at = place(cell, cellSizeMetres, resolution);
    struct Lines { // of the grid of `earth` that the corners need
        int64_t at[258];
        int32_t line[129], beyond[129], count = 0;
    } x, z;
    {
        const ThreadMemory memory;
        for (Lines* l : {&x, &z})
            l->count = pick<Real>(nemi_fdg_patch_lines, nemi_fdg_patch_lines_float)(at, earth.spacingCm(), l == &z, items(std::span(l->at)), items(std::span(l->line)),
                                                                                    items(std::span(l->beyond)));
    }
    std::vector<int32_t> known(size_t(x.count) * size_t(z.count));
    earth.heightsAt({x.at, size_t(x.count)}, {z.at, size_t(z.count)}, known);
    if (!nemi_fdg_patch_heights(at.count, earth.spacingCm(), x.count, items(std::span(known)), items(std::span(x.line)), items(std::span(x.beyond)),
                                items(std::span(z.line)), items(std::span(z.beyond)), items(std::span(out.heightsCm))))
        throw std::out_of_range("TerraWeave collision terrain height");
    triangles(out, 0, 0);
    return out;
}

TerrainPatch composeTerrainHeightOverlay(TerrainPatch patch, uint64_t epoch, const std::function<int32_t(int64_t, int64_t)>& offsetCm, bool snowAppearance,
                                         uint32_t snowBase, uint8_t snowEdges) {
    if (!epoch || patch.surfaceEpoch || patch.clippedSurface || patch.presentationOnly || !validTerrainPatchTopology(patch) ||
        patch.heightsCm.size() != size_t(patch.resolution) * patch.resolution || patch.cell.y != 0 || patch.cellSizeMetres < 16 || patch.cellSizeMetres > 4096)
        throw std::invalid_argument("TerraWeave height overlay needs a full substrate patch");
    if ((snowBase && (!snowAppearance || !validSnowNestedGrid(snowBase, patch.resolution, snowEdges))) || (!snowBase && snowEdges))
        throw std::invalid_argument("TerraWeave invalid nested snow topology");
    if (outside(patch.cell, patch.cellSizeMetres)) throw std::out_of_range("TerraWeave height overlay collision extent");
    if (snowAppearance) patch.snowDepthCm.resize(patch.heightsCm.size());
    {
        Asked asked{offsetCm};
        const ThreadMemory memory;
        const int32_t went = pick<Real>(nemi_fdg_patch_raise, nemi_fdg_patch_raise_float)(place(patch.cell, patch.cellSizeMetres, patch.resolution), {asked.ask, &asked},
                                                                                          items(std::span(patch.heightsCm)), items(std::span(patch.snowDepthCm)));
        if (asked.error) std::rethrow_exception(asked.error);
        if (went) throw std::out_of_range(went == 1 ? "TerraWeave snow appearance depth" : "TerraWeave derived terrain height");
    }
    if (!triangles(patch, snowBase, snowEdges)) throw std::logic_error("TerraWeave nested snow topology construction failed");
    patch.snowBaseResolution = snowBase;
    patch.snowFineEdges = snowEdges;
    patch.surfaceEpoch = epoch;
    return patch;
}

TerrainPatch bakeSparseTerrainVisual(const EarthworksLayer& ground, SparseTerrainView view, int32_t chunkMetres) {
    if (view.resolution < 2 || view.resolution > 129) throw std::invalid_argument("TerraWeave visual LOD resolution");
    TerrainPatch patch = bakeEarthworksTerrainPatch(ground, view.cell, chunkMetres, view.resolution);
    patch.presentationOnly = true;
    const auto n = [&](size_t side) { return int32_t(std::min(view.neighborResolution[side], 129u)); };
    if (!nemi_fdg_ground_stitch(items(std::span(patch.heightsCm)), int32_t(patch.resolution), n(0), n(1), n(2), n(3)))
        throw std::invalid_argument("TerraWeave mismatched LOD seam");
    triangles(patch, 0, 0);
    return patch;
}
} // namespace nemi::terraweave
