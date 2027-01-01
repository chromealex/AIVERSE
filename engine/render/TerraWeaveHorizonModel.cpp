// The ground and the forests near the horizon. engine/fledge/far_ground.fdg cuts, sews and makes the triangles.
#include "TerraWeaveHorizonModel.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace nemi::terraweave {
namespace {
using namespace fledge::detail;

static_assert(sizeof(HorizonTerrainVertex) == sizeof(FarPoint) && offsetof(HorizonTerrainVertex, slopeXPermille) == offsetof(FarPoint, slope_x));
static_assert(sizeof(RectCm) == sizeof(FarBox) && offsetof(RectCm, maxX) == offsetof(FarBox, x1) && offsetof(RectCm, minZ) == offsetof(FarBox, z0));
static_assert(sizeof(HorizonClipTriangle) == sizeof(FarPiece) && offsetof(HorizonClipTriangle, corners) == offsetof(FarPiece, x0) &&
              offsetof(HorizonClipTriangle, sourceHalf) == offsetof(FarPiece, half));
static_assert(sizeof(HorizonBake::NearSeamSample) == sizeof(FarSeam) && offsetof(HorizonBake::NearSeamSample, nearNormalValid) == offsetof(FarSeam, sloped));
static_assert(sizeof(HorizonCluster) == sizeof(FarForest) && offsetof(HorizonCluster, atlasSize) == offsetof(FarForest, size) &&
              offsetof(HorizonCluster, coverage) == offsetof(FarForest, cover));

template <class T> Items list(const std::vector<T>& from) { return items(std::span(from)); }

std::optional<HorizonTerrainClipPlan> cut(const HorizonBake& b) {
    HorizonTerrainClipPlan plan;
    if (!b.maxNearClipTriangles || b.nearClipRects.empty() || b.terrainVertices.empty()) return plan;
    const size_t n = b.terrainResolution;
    if (n == 0 || n > 96) return std::nullopt;
    plan.touchedQuads.resize(n * n);
    ThreadMemory memory;
    fl_arr_FarPiece pieces{};
    if (nemi_fdg_far_plan(list(b.terrainVertices), int(n), list(b.nearOwnedQuads), list(b.nearClipRects),
                                          int(std::min<uint32_t>(b.maxNearClipTriangles, 1u << 24)), list(plan.touchedQuads), &pieces))
        return std::nullopt;
    plan.triangles = copiedAs<HorizonClipTriangle>(pieces);
    return plan;
}
} // namespace

std::optional<HorizonTerrainClipPlan> planHorizonNearGroundClipping(const HorizonBake& bake) { return cut(bake); }

void populateHorizonNearSeamSamples(HorizonBake& bake, const HorizonSurfaceSources* source) {
    bake.nearSeamSamples.clear();
    bake.continuousNearNormalSamples = bake.localFallbackNearNormalSamples = 0;
    bake.nearNormalProvenanceAvailable = bake.nearWeldSlopeFallback = false;
    if (!source || (!source->nearGroundHeightAtCm && !source->nearGroundHeightAtQ16Cm) || bake.nearClipRects.empty() || !bake.maxNearClipTriangles) return;
    const auto plan = cut(bake);
    if (!plan) return;
    std::vector<FarAsk> corners;
    {
        ThreadMemory memory;
        fl_arr_FarAsk found{};
        if (nemi_fdg_far_corners(list(plan->triangles), list(bake.nearClipRects), &found)) return;
        corners.assign(found.ptr, found.ptr + found.len);
    }
    std::vector<HorizonBake::NearSeamSample> seam;
    seam.reserve(corners.size());
    size_t smooth = 0, local = 0;
    const auto& fine = source->nearGroundHeightAtQ16Cm;
    for (const FarAsk& at : corners) {
        const auto height = fine ? fine(at.near_x, at.near_z) : source->nearGroundHeightAtCm(at.whole_x, at.whole_z);
        if (!height || *height < -kWorldLimitCm || *height > kWorldLimitCm) return;
        HorizonBake::NearSeamSample s{at.x, at.z, *height};
        if (source->nearGroundContinuousSlopeAtQ16Cm)
            if (const auto slope = source->nearGroundContinuousSlopeAtQ16Cm(at.near_x, at.near_z)) {
                std::tie(s.nearSlopeXPermille, s.nearSlopeZPermille) = *slope;
                s.nearNormalValid = true;
                ++smooth;
            }
        if (fine && !s.nearNormalValid && at.x1 > at.x0 && at.z1 > at.z0) {
            // The ground beside has a step or is not loaded: the slopes of this piece alone.
            const auto x0 = fine(at.x0, at.near_z), x1 = fine(at.x1, at.near_z), z0 = fine(at.near_x, at.z0), z1 = fine(at.near_x, at.z1);
            if (x0 && x1 && z0 && z1) {
                s.nearSlopeXPermille = nemi_fdg_far_slope(*x0, *x1, at.x1 - at.x0);
                s.nearSlopeZPermille = nemi_fdg_far_slope(*z0, *z1, at.z1 - at.z0);
                s.nearNormalValid = true;
                ++local;
            }
        }
        seam.push_back(s);
    }
    bake.nearNormalProvenanceAvailable = true;
    if (bake.maxNearWeldSlopePermille && !seam.empty()) {
        ThreadMemory memory;
        const int most = int(std::min<uint32_t>(bake.maxNearWeldSlopePermille, 0x7fffffffu));
        if (!nemi_fdg_far_fits(list(bake.terrainVertices), int(bake.terrainResolution), list(plan->triangles), list(seam), most)) {
            bake.nearWeldSlopeFallback = true;
            return;
        }
    }
    bake.continuousNearNormalSamples = smooth;
    bake.localFallbackNearNormalSamples = local;
    bake.nearSeamSamples = std::move(seam);
}

std::unique_ptr<render::Model> makeHorizonModel(const HorizonBake& b, HorizonModelBuildStats* stats, bool lumaForestCasters) {
    if (b.atlasWidth == 0 || b.atlasWidth != b.atlasHeight || b.atlasRgba.size() != size_t(b.atlasWidth) * b.atlasHeight * 4)
        throw std::invalid_argument("TerraWeave Horizon invalid RGBA atlas");
    const size_t n = b.terrainVertices.empty() ? 0 : b.terrainResolution;
    if (!b.terrainVertices.empty() && (n > 16384 || b.terrainVertices.size() != (n + 1) * (n + 1))) throw std::invalid_argument("TerraWeave Horizon terrain samples");
    if (!b.terrainVertices.empty() && !b.nearOwnedQuads.empty() && b.nearOwnedQuads.size() != n * n)
        throw std::invalid_argument("TerraWeave Horizon near terrain ownership grid");

    auto model = std::make_unique<render::Model>();
    model->path = "terraweave/horizon";
    model->batching.autoLod = false;
    model->batching.allowGeometryPool = false; // ranges of the vertices change later

    render::Material ground;
    ground.name = "TerraWeave Horizon Terrain";
    ground.shading = render::ShadingModel::Pbr;
    ground.baseColor = {1, 1, 1, 1};
    ground.roughness = 1.0f;
    ground.castShadow = false;
    model->materials.push_back(ground);

    render::Material forest;
    forest.name = "TerraWeave Horizon Forest Cluster";
    forest.shading = render::ShadingModel::Unlit;
    forest.baseColor = {1, 1, 1, 1};
    forest.baseTex = 0;
    forest.alpha = render::AlphaMode::Mask;
    forest.alphaCutoff = 0.5f;
    forest.vertexColors = false; // they say how the wind moves the cards
    forest.doubleSided = true;
    forest.castShadow = lumaForestCasters;
    forest.receiveShadow = false;
    forest.roughness = 1.0f;
    model->materials.push_back(forest);

    render::Image atlas;
    atlas.name = "terraweave/horizon_clusters_rgba8";
    atlas.width = int(b.atlasWidth);
    atlas.height = int(b.atlasHeight);
    atlas.repeat = false;
    atlas.nearest = false;
    atlas.preserveAlphaCoverage = lumaForestCasters; // else the backend makes the smaller pictures
    atlas.retainAlphaVisibility = lumaForestCasters;
    atlas.rgba = b.atlasRgba;
    model->images.push_back(std::move(atlas));

    std::optional<HorizonTerrainClipPlan> plan;
    if (!b.terrainVertices.empty()) plan = cut(b);
    const bool fine = plan && !plan->touchedQuads.empty();
    static const HorizonTerrainClipPlan whole;
    const HorizonTerrainClipPlan& pieces = fine ? *plan : whole;

    const size_t corners = pieces.triangles.size() * 3;
    model->vertices.resize(b.terrainVertices.size() + corners + 4 * (n + 1) + 1024 + b.clusters.size() * 8);
    model->indices.resize(6 * n * n + corners + 24 * n + 3072 + b.clusters.size() * 12);
    if (std::max(model->vertices.size(), model->indices.size()) > kMost) throw std::invalid_argument("TerraWeave Horizon too large");
    FarGround g{};
    g.x = b.originXcm, g.z = b.originZcm, g.eye_x = b.cameraXcm, g.eye_z = b.cameraZcm, g.begins = b.terrainBeginCm;
    g.skirt = b.terrainSkirtDepthCm, g.lip = b.innerTerrainLipCm, g.smooth = int(std::min(b.nearSeamNormalBlendPercent, 0x7fffffffu));
    g.picture = int(b.atlasWidth), g.cut = fine;
    FarMade made;
    {
        ThreadMemory memory;
        made = nemi_fdg_far_model(g, list(b.terrainVertices), int(n), list(b.nearOwnedQuads), list(pieces.touchedQuads), list(pieces.triangles), list(b.nearSeamSamples),
                                  list(b.clusters), list(model->vertices), view(model->indices));
    }
    model->vertices.resize(size_t(made.vertices));
    model->indices.resize(size_t(made.indices));
    if (stats && !b.terrainVertices.empty()) {
        stats->nearWeldSlopeFallback = b.nearWeldSlopeFallback;
        stats->clipBudgetFallback = !plan && b.maxNearClipTriangles && !b.nearClipRects.empty();
        stats->clippedTriangles = plan ? plan->triangles.size() : 0;
        stats->clippedQuads = plan ? size_t(std::count(plan->touchedQuads.begin(), plan->touchedQuads.end(), uint8_t(1))) : 0;
        stats->weldedVertices += size_t(made.sewn);
        stats->maxWeldHeightDeltaCm = std::max(stats->maxWeldHeightDeltaCm, made.moved);
        stats->smoothedNearNormals += size_t(made.smoothed);
        stats->matchedAuthoredNearNormals += size_t(made.matched);
    }

    render::MeshDef mesh;
    mesh.name = "TerraWeave Horizon Combined";
    const auto part = [&](int material, int vertex, int vertices, int index, int indices) {
        if (!indices) return;
        render::Primitive p;
        p.material = material;
        p.firstVertex = uint32_t(vertex), p.vertexCount = uint32_t(vertices);
        p.firstIndex = uint32_t(index), p.indexCount = uint32_t(indices);
        mesh.primitives.push_back(p);
    };
    part(0, 0, made.ground_vertices, 0, made.ground_indices);
    part(1, made.ground_vertices, made.vertices - made.ground_vertices, made.ground_indices, made.indices - made.ground_indices);
    if (mesh.primitives.empty()) return {};
    model->meshes.push_back(std::move(mesh));
    render::Node root;
    root.name = "TerraWeave Horizon Combined";
    root.mesh = 0;
    model->nodes.push_back(std::move(root));
    model->finalize();
    return model;
}

} // namespace nemi::terraweave
