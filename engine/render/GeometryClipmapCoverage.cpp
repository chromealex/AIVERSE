// Which tiles of the ground the squares around the eye draw: engine/fledge/ground_cover.fdg.
#include "GeometryClipmapOccluderTriangles.h"
#include "GroundCalls.h"
#include <algorithm>
#include <cmath>

namespace nemi::render {
namespace {

static_assert(sizeof(GeometryClipmapBoundaryPoint) == sizeof(EdgePoint) && offsetof(GeometryClipmapBoundaryPoint, heightCm) == offsetof(EdgePoint, height));
static_assert(sizeof(GeometryClipmapBlockDraw) == sizeof(BlockDraw) && offsetof(GeometryClipmapBlockDraw, maxHeightCm) == offsetof(BlockDraw, high));
static_assert(sizeof(GeometryClipmapTransitionVertex) == sizeof(SeamVertex) && offsetof(GeometryClipmapTransitionVertex, heightMetres) == offsetof(SeamVertex, height));
static_assert(sizeof(GeometryClipmapSeamPoint) == sizeof(SeamPoint) && offsetof(GeometryClipmapSeamPoint, heightMetres) == offsetof(SeamPoint, height));
static_assert(sizeof(GeometryClipmapTileKey) == 2 * sizeof(int32_t));
static_assert(int(GeometryClipmapSurfaceKind::Empty) == 1 && int(GeometryClipmapSurfaceKind::Heightfield) == 2);
static_assert(int(GeometryClipmapRouteReason::Selected) == 0 && int(GeometryClipmapRouteReason::StaleHeight) == 3 &&
              int(GeometryClipmapRouteReason::Cost) == 10);

int32_t whole(uint32_t v) { return int32_t(std::min(v, uint32_t(kMost))); }

// The tiles with their edges in one row.
struct Tiles {
    std::vector<GroundTile> tiles;
    std::vector<GeometryClipmapBoundaryPoint> points;

    Tiles(std::span<const GeometryClipmapCoverageTile> roster, GeometryClipmapHeightStamp stamp) {
        if (roster.size() > 65536) roster = roster.first(65537); // too many whatever they are
        size_t count = 0;
        for (const auto& t : roster)
            for (const auto& e : t.edges) count += e.size() > 1025 ? 0 : e.size(); // such an edge fits nothing
        points.reserve(count);
        tiles.reserve(roster.size());
        for (const auto& t : roster) {
            int32_t first[4], length[4];
            for (size_t side = 0; side < 4; ++side) {
                const auto e = t.edges[side].size() > 1025 ? std::span<const GeometryClipmapBoundaryPoint>{} : t.edges[side];
                first[side] = int32_t(points.size());
                length[side] = int32_t(e.size());
                points.insert(points.end(), e.begin(), e.end());
            }
            tiles.push_back({t.triangles, t.drawCalls, t.key.x, t.key.z, value(first), value(length), uint8_t(t.kind),
                             t.ready && t.stamp == stamp && t.kind != GeometryClipmapSurfaceKind::Unknown});
        }
    }
};

CoverLimits limits(const GeometryClipmapRouteSettings& s, int64_t span) {
    CoverLimits out{};
    out.tiles = s.maxTiles;
    out.blocks = 1;
    out.triangles = s.maxTrianglePermille;
    out.draws = s.maxDrawPermille;
    out.span = span;
    out.always = s.mode == GeometryClipmapRouteMode::PreferClipmap;
    return out;
}

bool known(GeometryClipmapRouteMode mode) { return mode == GeometryClipmapRouteMode::Auto || mode == GeometryClipmapRouteMode::PreferClipmap; }

} // namespace

uint64_t geometryClipmapTriangleCount(const GeometryClipmapPlan& p) {
    validateGeometryClipmapQuarter(p.quarterCells);
    if (!p.count || p.count > kGeometryClipmapMaxLevels) throw std::invalid_argument("GeometryClipmap coverage count");
    return uint64_t(nemi_fdg_clipmap_count(int32_t(p.quarterCells), int32_t(p.count)));
}

bool clipmap_coverage_detail::validProfile(std::span<const GeometryClipmapBoundaryPoint> edge, int64_t lo, int64_t hi) {
    return nemi_fdg_clipmap_good_edge(items(edge), lo, hi);
}

bool geometryClipmapBoundaryMatches(const GeometryClipmapLevel& outer, GeometryClipmapSide side, int64_t lo, int64_t hi,
                                    std::span<const GeometryClipmapBoundaryPoint> edge, const GeometryClipmapHeightAt& sample) {
    const SmallMemory memory;
    Asker asker{nullptr, &sample, nullptr, {}};
    const bool same = nemi_fdg_clipmap_edge_matches(asker.ask(), value(outer), int32_t(side), lo, hi, items(edge));
    asker.settle();
    return same;
}

GeometryClipmapCoveragePlan planGeometryClipmapCoverage(const GeometryClipmapHeightWindow& window, GeometryClipmapHeightStamp current,
                                                        uint64_t coverageVersion, int64_t tileSpanCm,
                                                        std::span<const GeometryClipmapCoverageTile> roster, const GeometryClipmapHeightAt& sample,
                                                        GeometryClipmapRouteSettings settings) {
    GeometryClipmapCoveragePlan out;
    out.window = window;
    out.coverageVersion = coverageVersion;
    out.tileSpanCm = tileSpanCm;
    if (settings.mode == GeometryClipmapRouteMode::Disabled) return out;
    if (!known(settings.mode)) throw std::invalid_argument("GeometryClipmap route mode");
    const ThreadMemory memory;
    Asker asker{nullptr, &sample, nullptr, {}};
    Tiles tiles(roster, current);
    std::vector<GeometryClipmapTileKey> keys(roster.size());
    std::array<int64_t, 5> stats{};
    int32_t reason = 0;
    const int32_t error = nemi_fdg_clipmap_cover(asker.ask(), rings(window.plan), whole(window.plan.quarterCells), items(std::span(tiles.tiles)),
                                                items(std::span(tiles.points)), limits(settings, tileSpanCm), coverageVersion != 0,
                                                current.epoch && window.stamp == current, {reinterpret_cast<int32_t*>(keys.data()), int64_t(keys.size() * 2)},
                                                {stats.data(), int64_t(stats.size())}, &reason);
    asker.settle();
    check(error);
    out.reason = GeometryClipmapRouteReason(reason);
    if (out.selected()) {
        keys.resize(size_t(stats[0]));
        out.suppressed = std::move(keys);
    }
    out.fallbackTriangles = uint64_t(stats[1]);
    out.fallbackDrawCalls = uint64_t(stats[2]);
    out.clipmapTriangles = uint64_t(stats[3]);
    out.clipmapDrawCalls = uint64_t(stats[4]);
    return out;
}

GeometryClipmapTransitionVertex geometryClipmapTransitionVertex(GeometryClipmapSeamPoint p) {
    const SmallMemory memory;
    SeamVertex out;
    check(nemi_fdg_clipmap_seam_vertex({p.x, p.z, p.heightMetres}, &out));
    return value(out);
}

namespace clipmap_transition_detail {

bool splitTriangle(const std::array<GeometryClipmapSeamPoint, 3>& original, const std::array<std::vector<GeometryClipmapSeamPoint>, 3>& inserted,
                   std::vector<std::array<GeometryClipmapSeamPoint, 3>>& out, size_t maxTriangles) {
    const ThreadMemory memory;
    std::vector<GeometryClipmapSeamPoint> points;
    std::array<uint32_t, 4> starts{};
    for (size_t e = 0; e < 3; ++e) {
        points.insert(points.end(), inserted[e].begin(), inserted[e].end());
        starts[e + 1] = uint32_t(points.size());
    }
    const fl_arr_SeamPoint made = nemi_fdg_clipmap_split(items(std::span(original)), items(std::span(points)), view(std::span<const uint32_t>(starts)),
                                                         int32_t(std::min(maxTriangles, kMost)));
    out.resize(size_t(made.len) / 3);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), made.ptr, size_t(made.len) * sizeof(SeamPoint));
    return !out.empty();
}

MorphHeightSample vertexMorphHeight(const GeometryClipmapPlan& p, uint32_t level, GeometryClipmapVertex v, int64_t span, float morphCells,
                                    const LevelHeightAt& sample) {
    const SmallMemory memory;
    Asker asker{nullptr, nullptr, &sample, {}};
    MorphHeight out;
    const int32_t error = nemi_fdg_clipmap_morph(asker.ask(), {}, 0, rings(p), whole(p.quarterCells), whole(level), v.x, v.z, span, morphCells, &out);
    asker.settle();
    check(error);
    return {out.height, out.sure};
}

MorphHeightSample vertexMorphHeight(const GeometryClipmapPlan& p, uint32_t level, GeometryClipmapVertex v, int64_t span, float morphCells,
                                    GeometryClipmapHeightPages& pages) {
    (void)pages.stamp();
    const SmallMemory memory;
    GroundMemory g(pages);
    MorphHeight out;
    const int32_t error = nemi_fdg_clipmap_morph(g.asker.ask(), g.pages, g.limit, rings(p), whole(p.quarterCells), whole(level),
                                                v.x, v.z, span, morphCells, &out);
    g.asker.settle();
    check(error);
    return {out.height, out.sure};
}

float maskedVertexHeight(const GeometryClipmapPlan& p, uint32_t level, GeometryClipmapVertex v, int64_t span, float morphCells,
                         const GeometryClipmapHeightAt& sample) {
    const SmallMemory memory;
    Asker asker{nullptr, &sample, nullptr, {}};
    MorphHeight out;
    const int32_t error = nemi_fdg_clipmap_morph(asker.ask(), {}, 0, rings(p), whole(p.quarterCells), whole(level), v.x, v.z, span, morphCells, &out);
    asker.settle();
    check(error);
    return out.height;
}

} // namespace clipmap_transition_detail

GeometryClipmapMaskedPlan planGeometryClipmapMaskedCoverage(const GeometryClipmapBlockTemplates& mesh, const GeometryClipmapHeightWindow& window,
                                                            GeometryClipmapHeightStamp current, uint64_t coverageVersion, int64_t tileSpanCm,
                                                            std::span<const GeometryClipmapCoverageTile> roster, const GeometryClipmapHeightAt& sample,
                                                            GeometryClipmapMaskedSettings settings) {
    GeometryClipmapMaskedPlan out;
    out.window = window;
    out.coverageVersion = coverageVersion;
    out.tileSpanCm = tileSpanCm;
    if (settings.route.mode == GeometryClipmapRouteMode::Disabled) return out;
    if (!known(settings.route.mode)) throw std::invalid_argument("GeometryClipmap masked settings");
    CoverLimits most = limits(settings.route, tileSpanCm);
    most.blocks = settings.maxBlocks;
    most.delta = settings.transition.maxHeightDeltaCm;
    most.split = whole(settings.transition.maxTransitionTriangles);
    most.cells = settings.transition.morphCells;
    most.mend = settings.transition.enabled;
    const ThreadMemory memory;
    Asker asker{nullptr, &sample, nullptr, {}};
    Tiles tiles(roster, current);
    std::vector<GeometryClipmapTileKey> keys(roster.size());
    const size_t room = std::min<size_t>(settings.maxBlocks, mesh.blocks(GeometryClipmapTopology::Centre).size() * kGeometryClipmapMaxLevels);
    const auto blocks = std::make_unique_for_overwrite<GeometryClipmapBlockDraw[]>(room);
    std::array<int64_t, 9> stats{};
    fl_arr_SeamVertex seams{};
    const int32_t error = nemi_fdg_clipmap_mask(asker.ask(), rings(window.plan), whole(window.plan.quarterCells), view(mesh.indices()), items(mesh.blocks()),
                                               view(mesh.starts()), int32_t(mesh.quarterCells()), items(std::span(tiles.tiles)), items(std::span(tiles.points)),
                                               most, coverageVersion != 0, current.epoch && window.stamp == current,
                                               {reinterpret_cast<int32_t*>(keys.data()), int64_t(keys.size() * 2)}, items(std::span(blocks.get(), room)),
                                               {stats.data(), int64_t(stats.size())}, &seams);
    asker.settle();
    check(error);
    out.reason = GeometryClipmapRouteReason(stats[0]);
    out.morphCells = stats[8] == 1 ? settings.transition.morphCells : 0.f;
    out.fallbackTriangles = uint64_t(stats[4]);
    out.fallbackDrawCalls = uint64_t(stats[5]);
    out.clipmapTriangles = uint64_t(stats[6]);
    out.clipmapDrawCalls = uint64_t(stats[7]);
    if (!out.selected()) return out;
    keys.resize(size_t(stats[1]));
    out.suppressed = std::move(keys);
    out.blocks.assign(blocks.get(), blocks.get() + stats[2]);
    out.transitionBlocks = uint64_t(stats[3]);
    out.transition.vertices = copiedAs<GeometryClipmapTransitionVertex>(seams);
    out.transition.indices.resize(out.transition.vertices.size());
    for (size_t i = 0; i < out.transition.indices.size(); ++i) out.transition.indices[i] = uint32_t(i);
    return out;
}

bool validGeometryClipmapBakedMorphSettings(const GeometryClipmapPlan& p, GeometryClipmapBakedMorphSettings settings) {
    return p.count > 1 && p.count <= kGeometryClipmapMaxLevels && p.quarterCells >= 4 && p.quarterCells <= 64 && settings.morphCells > 0.f &&
           settings.morphCells <= float(p.quarterCells - 1) && settings.tileSpanCm > 0 && settings.tileSpanCm <= 409600;
}

bool geometryClipmapBakedMorphMatches(const GeometryClipmapBakedMorph& baked, const GeometryClipmapHeightWindow& window,
                                      GeometryClipmapBakedMorphSettings settings) {
    const auto& p = window.plan;
    if (!baked.source || baked.window != window || baked.settings != settings || !validGeometryClipmapBakedMorphSettings(p, settings)) return false;
    const size_t n = 4 * p.quarterCells + 1;
    return baked.metres.size() == n * n * p.count;
}

float geometryClipmapBakedMorphHeight(const GeometryClipmapBakedMorph& baked, uint32_t level, int64_t x, int64_t z) {
    const auto& p = baked.window.plan;
    if (level >= p.count) throw std::out_of_range("GeometryClipmap baked morph level");
    const auto& l = p.levels[level];
    if (x < l.originXcm || x > l.originXcm + l.extentCm || z < l.originZcm || z > l.originZcm + l.extentCm)
        throw std::out_of_range("GeometryClipmap baked morph coverage");
    const uint32_t n = 4 * p.quarterCells + 1;
    return baked.metres.at((size_t(level) * n + geometryClipmapHeightTexel(z, l.spacingCm, n)) * n + geometryClipmapHeightTexel(x, l.spacingCm, n));
}

GeometryClipmapBakedMorphLease bakeGeometryClipmapMorph(GeometryClipmapHeightPages& pages, GeometryClipmapHeightBatch& batch,
                                                        GeometryClipmapBakedMorphSettings settings) {
    try {
        const auto& p = batch.after.plan;
        if (!validGeometryClipmapBakedMorphSettings(p, settings) || batch.before || pages.stamp() != batch.after.stamp) return {};
        validateGeometryClipmapHeightPlan(p, pages.worldLimitCm());
        const uint32_t n = 4 * p.quarterCells + 1;
        const size_t count = size_t(n) * n * p.count;
        if (count > kGeometryClipmapMaxHeightTexels || batch.metres.size() != count || batch.uploads.size() != p.count) return {};
        for (uint32_t level = 0; level < p.count; ++level) {
            const auto& r = batch.uploads[level];
            if (r.layer != level || r.x || r.z || r.width != n || r.height != n || r.firstTexel != size_t(level) * n * n) return {};
        }
        GeometryClipmapBakedMorph next;
        next.window = batch.after;
        next.settings = settings;
        next.source = &pages;
        next.metres.resize(count);
        const ThreadMemory memory;
        GroundMemory g(pages);
        std::array<uint32_t, 2> ends{};
        bool made = false;
        const int32_t error = nemi_fdg_clipmap_bake(g.asker.ask(), g.pages, g.limit, rings(p), int32_t(p.quarterCells),
                                                   settings.tileSpanCm, settings.morphCells, view(std::span<const float>(next.metres)),
                                                   view(std::span<const uint32_t>(ends)), &made);
        g.asker.settle();
        if (error || !made || pages.stamp() != batch.after.stamp) return {};
        next.minHeightCm = int32_t(ends[0]);
        next.maxHeightCm = int32_t(ends[1]);
        auto result = std::make_shared<const GeometryClipmapBakedMorph>(std::move(next));
        batch.metres = result->metres;
        return result;
    } catch (const std::logic_error&) {
        return {};
    }
}

std::optional<std::vector<GeometryClipmapOccluderTriangle>> extractGeometryClipmapMaskedOccluders(
    GeometryClipmapHeightPages& pages, const GeometryClipmapBlockTemplates& mesh, const GeometryClipmapHeightWindow& window,
    const GeometryClipmapMaskedPlan& mask, GeometryClipmapRenderOriginCm origin, size_t maxTriangles, std::span<const float> displacement,
    const GeometryClipmapBakedMorph* baked) {
    try {
        const auto& p = window.plan;
        if (!maxTriangles || maxTriangles > kGeometryClipmapOccluderExpandedLimit || !mask.selected() || !window.stamp.epoch || mask.window != window ||
            pages.stamp() != window.stamp || !mask.coverageVersion || mesh.quarterCells() != p.quarterCells || mask.tileSpanCm <= 0 ||
            mask.tileSpanCm > 409600 || !(mask.morphCells >= 0 && mask.morphCells <= float(p.quarterCells - 1)) ||
            (!mask.transition.empty() && mask.morphCells != 0.f) || (!displacement.empty() && !mask.transition.empty()) || !mask.clipmapTriangles ||
            mask.clipmapTriangles > maxTriangles || mask.suppressed.empty() || mask.suppressed.size() > maxTriangles || mask.blocks.size() > maxTriangles ||
            std::adjacent_find(mask.suppressed.begin(), mask.suppressed.end(), std::greater_equal{}) != mask.suppressed.end() ||
            mask.transition.indices.size() % 3 || mask.transition.indices.size() / 3 > maxTriangles || mask.transition.vertices.size() > 3 * maxTriangles ||
            mask.transition.empty() != mask.transition.vertices.empty())
            return {};
        validateGeometryClipmapHeightPlan(p, pages.worldLimitCm());
        const uint32_t n = 4 * p.quarterCells + 1;
        if (!displacement.empty() && displacement.size() != size_t(n) * n * p.count) return {};
        if (baked && (!displacement.empty() || !mask.transition.empty() || baked->source != &pages ||
                      !geometryClipmapBakedMorphMatches(*baked, window, {mask.morphCells, mask.tileSpanCm})))
            return {};
        // Displaced draws always use morph zero.
        const float cells = displacement.empty() && !baked ? mask.morphCells : 0.f;
        std::vector<GeometryClipmapOccluderTriangle> out(size_t(mask.clipmapTriangles));
        const ThreadMemory memory;
        GroundMemory g(pages);
        int32_t made = 0;
        const int32_t error = nemi_fdg_clipmap_triangles(
            g.asker.ask(), g.pages, g.limit, rings(p), int32_t(p.quarterCells), view(mesh.indices()), items(mesh.blocks()),
            view(mesh.starts()), {reinterpret_cast<int32_t*>(const_cast<GeometryClipmapTileKey*>(mask.suppressed.data())), int64_t(mask.suppressed.size() * 2)},
            items(std::span(mask.blocks)), items(std::span(mask.transition.vertices)), view(std::span<const uint32_t>(mask.transition.indices)),
            mask.tileSpanCm, cells, origin.x, origin.y, origin.z, view(displacement), baked ? view(std::span<const float>(baked->metres)) : fl_arr_f32{},
            int32_t(out.size()), {reinterpret_cast<float*>(out.data()), int64_t(out.size() * 9)}, &made);
        g.asker.settle();
        if (error || made < 0 || pages.stamp() != window.stamp) return {};
        return out;
    } catch (const std::logic_error&) {
        return {};
    }
}

} // namespace nemi::render
