// The C++ side of engine/fledge/ground_relief.fdg: the relief that the textures give the ground.
#include "engine/fledge/Call.h"
#include "engine/render/TerrainControlDisplacement.h"
#include "engine/render/fledge/GroundPaint.h"

namespace nemi::render {
using fledge::detail::given;
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

namespace {
// The materials as flat lists.
struct Reliefs {
    std::vector<float> most;
    std::vector<int32_t> first{0}, sizes;
    std::vector<fl_str> pictures;
    bool good = true;
    explicit Reliefs(const TerrainDisplacementAssets& a) {
        for (const auto& m : a.slots) {
            most.push_back(m.amplitudeMetres);
            for (const auto& p : m.mips) {
                good = good && p.red;
                sizes.push_back(int32_t(p.width));
                sizes.push_back(int32_t(p.height));
                pictures.push_back(p.red ? given({reinterpret_cast<const char*>(p.red->data()), p.red->size()}) : fl_str{"", 0});
            }
            first.push_back(int32_t(pictures.size()));
        }
    }
};
template <class T> auto all(const std::vector<T>& list) { return items(std::span(list)); }

struct Rings {
    std::vector<int64_t> levels;
    int64_t near[4];
    Rings(const GeometryClipmapPlan& plan, const TerrainControlWindow& w)
        : near{w.origin.x, w.origin.z, int64_t(w.side), int64_t(w.source->spacingCm())} {
        for (const auto& l : plan.active()) levels.insert(levels.end(), {l.originXcm, l.originZcm, l.spacingCm, int64_t(l.topology)});
    }
};
} // namespace

bool terrainReliefIsSame(const std::vector<uint8_t>& red, const std::vector<float>& heights, float amplitudeMetres) {
    const SmallMemory memory;
    return nemi_fdg_relief_same(given({reinterpret_cast<const char*>(red.data()), red.size()}), all(heights), amplitudeMetres);
}
bool validTerrainDisplacementAssets(const TerrainDisplacementAssets& a, const terrain::TerrainMaterialPalette& palette, bool requireDisplacement) {
    if (!a.materialAssets || !a.linearHeightSourceCertified) return false;
    int64_t known = 0;
    for (size_t i = 0; i < palette.size(); ++i)
        if (palette[i]) known |= int64_t(1) << i;
    const Reliefs r(a);
    const ThreadMemory memory;
    return r.good && nemi_fdg_relief_good(all(r.most), all(r.first), all(r.sizes), all(r.pictures), known, requireDisplacement);
}
uint32_t terrain_displacement_detail::latticeSeamDistance(const GeometryClipmapPlan& plan, uint32_t level, uint32_t x, uint32_t z) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_relief_from_edge(int32_t(plan.levels[level].topology), int32_t(plan.quarterCells), int32_t(x), int32_t(z)));
}

GeometryClipmapDisplacementLease prepareGeometryClipmapDisplacement(const GeometryClipmapPlan& plan, uint64_t observerId, const TerrainControlPbrLease& material,
                                                                    const std::shared_ptr<const TerrainDisplacementAssets>& assets,
                                                                    TerrainDisplacementSettings settings, const TerrainDisplacementResidualLease& residual) {
    validateGeometryClipmapHeightPlan(plan, kGeometryClipmapLimitCm);
    if (!observerId || !material || !material->atlas || !material->atlas->window.source || !assets || assets->materialAssets != material->assets ||
        !terrainControlPbrMatches(material, material->renderOrigin, observerId) || settings.terrainTileSpanCm <= 0 || settings.terrainTileSpanCm > 409600 ||
        !settings.seamFadeCells || settings.seamFadeCells > 8 || !std::isfinite(settings.strength) || settings.strength <= 0 || settings.strength > 1 ||
        settings.maxVertices > kGeometryClipmapMaxHeightTexels)
        return {};
    const auto& near = material->atlas->window;
    const auto& source = *near.source;
    if (near.stamp != source.stamp() || !validTerrainDisplacementAssets(*assets, source.palette())) return {};
    const std::array<float, 16> identity{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    (void)makeGeometryClipmapLevelUniforms(plan, identity, {}, 0);
    const uint32_t n = 4 * plan.quarterCells + 1;
    if (size_t(n) * n * plan.count > settings.maxVertices) return {};
    GeometryClipmapDisplacement out;
    out.plan = plan;
    out.material = material;
    out.assets = assets;
    out.terrainTileSpanCm = settings.terrainTileSpanCm;
    out.observerId = observerId;
    out.seamFadeCells = settings.seamFadeCells;
    out.strength = settings.strength;
    if (terrainDisplacementResidualMatches(residual, assets, material)) out.residual = residual;
    int32_t repeats[32] = {};
    for (size_t i = 0; i < 32; ++i)
        if (source.palette()[i]) repeats[i] = int32_t(source.palette()[i]->repeatCm);
    Rings rings(plan, near);
    const Reliefs r(*assets);
    const GroundWords w(source);
    const ThreadMemory memory;
    const auto metres = nemi_fdg_relief_metres(all(rings.levels), int32_t(plan.quarterCells), {rings.near, 4}, settings.terrainTileSpanCm, int32_t(settings.seamFadeCells),
                                               w.usual, w.keys, w.words, all(r.most), all(r.first), all(r.sizes), all(r.pictures), {repeats, 32},
                                               material->uniforms.params[0], settings.strength, {&out.maxOffsetMetres, 1});
    if (!(out.maxOffsetMetres > 0)) return {}; // nothing to see: the usual way
    out.metres = fledge::detail::copiedAs<float>(metres);
    return std::make_shared<const GeometryClipmapDisplacement>(std::move(out));
}

bool combineGeometryClipmapDisplacement(GeometryClipmapHeightBatch& batch, const GeometryClipmapDisplacement& displacement) {
    const auto& plan = batch.after.plan;
    const auto material = displacement.material.lock();
    if (plan != displacement.plan || !material || !material->atlas || !material->atlas->window.source || !displacement.assets ||
        displacement.assets->materialAssets != material->assets || displacement.terrainTileSpanCm <= 0 || displacement.terrainTileSpanCm > 409600 ||
        material->atlas->window.stamp != material->atlas->window.source->stamp() || !terrainControlPbrMatches(material, material->renderOrigin, displacement.observerId))
        return false;
    const uint32_t n = 4 * plan.quarterCells + 1;
    const size_t count = size_t(n) * n * plan.count;
    if (displacement.metres.size() != count || batch.metres.size() != count || batch.uploads.size() != plan.count || !std::isfinite(displacement.maxOffsetMetres) ||
        displacement.maxOffsetMetres <= 0 || displacement.maxOffsetMetres > 10.f)
        return false;
    for (uint32_t l = 0; l < plan.count; ++l) {
        const auto& r = batch.uploads[l];
        if (r.layer != l || r.x || r.z || r.width != n || r.height != n || r.firstTexel != size_t(l) * n * n) return false;
    }
    Rings rings(plan, material->atlas->window);
    const ThreadMemory memory;
    return nemi_fdg_relief_add(all(rings.levels), int32_t(plan.quarterCells), {rings.near, 4}, displacement.terrainTileSpanCm, all(displacement.metres),
                               displacement.maxOffsetMetres, all(batch.metres));
}
} // namespace nemi::render
