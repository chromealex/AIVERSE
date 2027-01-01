// What of the horizon goes to the graphics card again after a change. engine/fledge/far_updates.fdg compares and packs.
#include "TerraWeaveHorizonVertexPatch.h"
#include "TerraWeaveHorizonWindCompression.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace nemi::terraweave {
namespace {
using namespace fledge::detail;

constexpr size_t kMostForests = 2u * 1024u * 1024u / sizeof(render::ModelVertex); // vertices in 2 MB
constexpr uint64_t kForestSeed = 0x544552524157494eULL;

static_assert(sizeof(HorizonAtlasUploadRect) == sizeof(FarRect) && sizeof(HorizonVertexUploadRange) == sizeof(FarRange) && sizeof(HorizonForestWindUploadRange) == sizeof(FarRange));
static_assert(sizeof(ForestWindState) == sizeof(FarWind) && offsetof(ForestWindState, branchFlexPermille) == offsetof(FarWind, flex));
static_assert(sizeof(std::pair<int64_t, int64_t>) == sizeof(FarPlace));

template <class T> Items list(const std::vector<T>& from) { return items(std::span(from)); }

template <class T> fl_arr_int words(std::span<const T> from) {
    return {reinterpret_cast<int32_t*>(const_cast<T*>(from.data())), int64_t(from.size_bytes() / 4)};
}

bool contains(const auto& outer, const auto& inner) {
    return inner.boundsMin.x >= outer.boundsMin.x && inner.boundsMin.y >= outer.boundsMin.y && inner.boundsMin.z >= outer.boundsMin.z &&
           inner.boundsMax.x <= outer.boundsMax.x && inner.boundsMax.y <= outer.boundsMax.y && inner.boundsMax.z <= outer.boundsMax.z;
}

// A model whose vertices lie alone in a buffer that can be written in place.
bool alone(const render::Model& m) {
    return m.vb.valid() && m.ib.valid() && !m.geometryPoolPage && m.gpuBaseVertex == 0 && m.gpuFirstIndex == 0 && !m.batching.allowGeometryPool;
}

const render::Primitive* forestOf(const render::Model& m) {
    if (m.meshes.size() != 1) return nullptr;
    for (const auto& p : m.meshes[0].primitives)
        if (p.material == 1) return &p;
    return nullptr;
}

bool sameParts(const render::Model& a, const render::Model& b) {
    if (a.meshes.size() != b.meshes.size() || a.nodes.size() != b.nodes.size() || a.materials.size() != b.materials.size() || !contains(a, b)) return false;
    for (size_t i = 0; i < a.meshes.size(); ++i) {
        const auto &from = a.meshes[i], &to = b.meshes[i];
        if (!contains(from, to) || !std::equal(from.primitives.begin(), from.primitives.end(), to.primitives.begin(), to.primitives.end(), [](const auto& p, const auto& q) {
                return p.firstVertex == q.firstVertex && p.vertexCount == q.vertexCount && p.firstIndex == q.firstIndex && p.indexCount == q.indexCount && p.material == q.material &&
                       contains(p, q);
            }))
            return false;
    }
    return std::equal(a.nodes.begin(), a.nodes.end(), b.nodes.begin(), [](const auto& p, const auto& q) { return p.mesh == q.mesh && p.parent == q.parent; });
}
} // namespace

// Pictures

bool horizonCanReuseHorizonLayout(const HorizonBake& a, const HorizonBake& b) {
    const auto frame = [](const HorizonBake& h) {
        return std::tie(h.originXcm, h.originZcm, h.sideCm, h.cameraXcm, h.cameraZcm, h.terrainResolution, h.terrainBeginCm, h.terrainSkirtDepthCm, h.innerTerrainLipCm,
                        h.nearOwnedQuads, h.maxNearClipTriangles, h.atlasWidth, h.atlasHeight);
    };
    return frame(a) == frame(b) && nemi_fdg_horizon_same_layout(list(a.terrainVertices), list(b.terrainVertices), list(a.nearClipRects), list(b.nearClipRects), list(a.clusters),
                                                                list(b.clusters));
}

bool horizonCanReuseModelGeometry(const HorizonBake& a, const HorizonBake& b) {
    return a.maxNearWeldSlopePermille == b.maxNearWeldSlopePermille && a.nearSeamNormalBlendPercent == b.nearSeamNormalBlendPercent &&
           a.nearWeldSlopeFallback == b.nearWeldSlopeFallback && horizonCanReuseHorizonLayout(a, b) &&
           nemi_fdg_horizon_same_ground(list(a.terrainVertices), list(b.terrainVertices), list(a.nearSeamSamples), list(b.nearSeamSamples));
}

std::optional<HorizonAtlasUploadPlan> planHorizonAtlasUpload(const HorizonBake& a, const HorizonBake& b, uint32_t tile, size_t most, uint32_t percent, bool allowTerrainVertexChanges) {
    const uint32_t side = a.atlasWidth;
    if (tile == 0 || most == 0 || most > 64 || percent == 0 || percent > 100 || side == 0 || side != a.atlasHeight || side > 2048 || side % tile ||
        a.atlasRgba.size() != size_t(side) * side * 4 || a.atlasRgba.size() != b.atlasRgba.size() ||
        !(allowTerrainVertexChanges ? horizonCanReuseHorizonLayout(a, b) : horizonCanReuseModelGeometry(a, b)))
        return std::nullopt;
    ThreadMemory memory;
    fl_arr_FarRect parts{};
    if (nemi_fdg_horizon_picture(words(std::span(a.atlasRgba)), words(std::span(b.atlasRgba)), int(side), int(tile), int(most), int(percent), &parts)) return std::nullopt;
    HorizonAtlasUploadPlan plan;
    plan.regions = copiedAs<HorizonAtlasUploadRect>(parts);
    for (const auto& r : plan.regions) plan.updatedBytes += size_t(r.width) * r.height * 4;
    plan.changedTiles = plan.updatedBytes / 4 / tile / tile;
    return plan;
}

bool applyHorizonAtlasUpload(gfx::Device& device, render::Model& resident, const HorizonBake& updated, const HorizonAtlasUploadPlan& plan) {
    if (resident.images.size() != 1) return false;
    const render::Image& image = resident.images[0];
    if (!image.tex.valid() || image.gpuCompressed || image.borrowedTexture || image.alphaCoverageMipmaps || image.width != int(updated.atlasWidth) ||
        image.height != int(updated.atlasHeight) || updated.atlasRgba.size() != size_t(updated.atlasWidth) * updated.atlasHeight * 4)
        return false;
    // All or nothing.
    for (const auto& r : plan.regions)
        if (!r.width || !r.height || r.x + r.width > updated.atlasWidth || r.y + r.height > updated.atlasHeight) return false;
    for (const auto& r : plan.regions)
        device.updateTexture(image.tex, int(r.x), int(r.y), int(r.width), int(r.height), updated.atlasRgba.data() + (size_t(r.y) * updated.atlasWidth + r.x) * 4,
                             int(updated.atlasWidth) * 4);
    return true;
}

// Ground

std::optional<HorizonVertexUploadPlan> planHorizonVertexUpload(const HorizonBake& before, const HorizonBake& after, const render::Model& resident,
                                                               std::span<const render::ModelVertex> vertices, std::span<const uint32_t> indices, const render::Model& prepared,
                                                               size_t maxRanges, uint32_t maxPercent) {
    if (maxRanges == 0 || maxRanges > 256 || maxPercent == 0 || maxPercent > 100 || !alone(resident) || vertices.empty() || vertices.size() != prepared.vertices.size() ||
        before.terrainVertices.size() > vertices.size() || vertices.size() > kMost / 15 || !sameParts(resident, prepared) || !horizonCanReuseHorizonLayout(before, after) ||
        !nemi_fdg_horizon_same_indices(view(indices), view(prepared.indices)))
        return std::nullopt;
    ThreadMemory memory;
    fl_arr_FarRange ranges{};
    if (nemi_fdg_horizon_vertices(words(vertices), words(std::span(prepared.vertices)), int(before.terrainVertices.size()), int(maxRanges), int(maxPercent), &ranges)) return std::nullopt;
    HorizonVertexUploadPlan plan;
    plan.ranges = copiedAs<HorizonVertexUploadRange>(ranges);
    for (const auto& r : plan.ranges) plan.changedVertices += r.vertexCount;
    plan.updatedBytes = plan.changedVertices * sizeof(render::ModelVertex);
    return plan;
}

bool horizonCanApplyVertexUpload(const gfx::Device& device, const render::Model& resident, const render::Model& updated, const HorizonVertexUploadPlan& plan) {
    const size_t total = updated.vertices.size();
    return total != 0 && device.canUpdateSharedBuffers() && alone(resident) &&
           std::all_of(plan.ranges.begin(), plan.ranges.end(), [&](const auto& r) { return r.vertexCount && r.firstVertex <= total && r.vertexCount <= total - r.firstVertex; });
}

bool applyHorizonVertexUpload(gfx::Device& device, render::Model& resident, const render::Model& updated, const HorizonVertexUploadPlan& plan) {
    if (!horizonCanApplyVertexUpload(device, resident, updated, plan)) return false;
    for (const auto& r : plan.ranges)
        device.updateBuffer(resident.vb, updated.vertices.data() + r.firstVertex, r.vertexCount * sizeof(render::ModelVertex), r.firstVertex * sizeof(render::ModelVertex));
    return true;
}

// Wind

uint32_t horizonSpatialWindVertexColor(int64_t x, int64_t z, uint64_t seed, bool top) { return uint32_t(nemi_fdg_far_sway_colour(x, z, seed, top)); }

uint32_t horizonFieldWindVertexColor(const ForestWindState& sample, bool canopyTop) {
    return uint32_t(nemi_fdg_horizon_wind_colour(value(sample))) | (canopyTop ? 0xff000000u : 0u);
}

HorizonForestWindOverlay captureHorizonForestWindOverlay(const HorizonBake& bake, const render::Model& prepared) {
    HorizonForestWindOverlay out;
    const render::Primitive* forest = forestOf(prepared);
    const size_t count = bake.clusters.size() * 8;
    if (!count || !forest || forest->vertexCount != count || count > kMostForests || forest->firstVertex > prepared.vertices.size() ||
        count > prepared.vertices.size() - forest->firstVertex)
        return out;
    out.firstVertex = forest->firstVertex;
    const auto first = prepared.vertices.begin() + forest->firstVertex;
    out.vertices.assign(first, first + std::ptrdiff_t(count));
    out.centersCm.reserve(bake.clusters.size());
    for (const auto& c : bake.clusters) out.centersCm.emplace_back(c.centerXcm, c.centerZcm);
    return out;
}

std::optional<HorizonForestWindUploadPlan> planHorizonForestWindUpload(std::span<const render::ModelVertex> was, std::span<const render::ModelVertex> now, size_t maxRanges,
                                                                       uint32_t fullFallbackPercent) {
    const size_t count = was.size();
    if (count == 0 || count != now.size() || count % 8 || count > kMostForests || maxRanges == 0 || maxRanges > 8 || fullFallbackPercent == 0 || fullFallbackPercent > 100)
        return std::nullopt;
    ThreadMemory memory;
    int about[2] = {};
    HorizonForestWindUploadPlan plan;
    plan.ranges = copiedAs<HorizonForestWindUploadRange>(nemi_fdg_horizon_winds(items(was), items(now), int(maxRanges), int(fullFallbackPercent), {about, 2}));
    plan.changedClusters = size_t(about[0]);
    plan.fullRangeFallback = about[1] != 0;
    for (const auto& r : plan.ranges) plan.updatedBytes += r.vertexCount * sizeof(render::ModelVertex);
    return plan;
}

bool horizonRetainedWindMirrorMatches(const render::Model& model, const HorizonForestWindOverlay& overlay) noexcept {
    if (model.vertices.empty() || model.indices.empty() || overlay.packedVertexCount || !overlay.packedVertices.empty()) return false;
    if (overlay.vertices.empty()) return overlay.centersCm.empty();
    const size_t first = overlay.firstVertex, n = overlay.vertices.size();
    return first <= model.vertices.size() && n <= model.vertices.size() - first &&
           std::memcmp(model.vertices.data() + first, overlay.vertices.data(), n * sizeof(render::ModelVertex)) == 0;
}

HorizonForestWindPatchResult applyHorizonForestWindOverlay(gfx::Device& device, render::Model& resident, HorizonForestWindOverlay& overlay, const ForestWindField* field,
                                                           const ForestWindState& fallback, uint64_t desiredRevision, size_t remainingUploadBytes,
                                                           const HorizonWindUploadPolicy& policy, bool mirrorRetainedGeometry) {
    validateHorizonWindUploadPolicy(policy);
    if (mirrorRetainedGeometry && !horizonRetainedWindMirrorMatches(resident, overlay)) return {};
    if (overlay.appliedRevision == desiredRevision) return {true, false, 0};
    const size_t count = overlay.vertices.size();
    const render::Primitive* forest = forestOf(resident);
    if (count == 0 || count != overlay.centersCm.size() * 8 || count > kMostForests || !alone(resident) || !device.canUpdateSharedBuffers() || !forest ||
        forest->firstVertex != overlay.firstVertex || forest->vertexCount != count)
        return {};

    std::vector<ForestWindState> winds;
    if (field) {
        winds.reserve(overlay.centersCm.size());
        for (const auto& [x, z] : overlay.centersCm) winds.push_back(sampleForestWindField(field, x, z, fallback));
    }
    std::vector<render::ModelVertex> next = overlay.vertices;
    {
        ThreadMemory memory;
        nemi_fdg_horizon_colour(list(next), list(overlay.centersCm), list(winds), kForestSeed);
    }
    const auto plan = planHorizonForestWindUpload(overlay.vertices, next, policy.maxSparseRanges, policy.fullFallbackPercent);
    if (!plan || plan->updatedBytes > remainingUploadBytes || plan->updatedBytes > policy.maxBytesPerUpdate) return {};
    size_t written = 0, bytes = 0;
    for (const auto& r : plan->ranges) {
        const size_t at = size_t(overlay.firstVertex) + r.firstVertex, size = r.vertexCount * sizeof(render::ModelVertex);
        // Refused: what went before has the new colours here too, and the next call sends the rest.
        if (!device.updateSharedBufferChecked(resident.vb, next.data() + r.firstVertex, size, at * sizeof(render::ModelVertex)))
            return {false, written != 0, bytes, written, plan->changedClusters, plan->fullRangeFallback};
        std::copy_n(next.begin() + r.firstVertex, r.vertexCount, overlay.vertices.begin() + r.firstVertex);
        if (mirrorRetainedGeometry) {
            std::copy_n(next.begin() + r.firstVertex, r.vertexCount, resident.vertices.begin() + std::ptrdiff_t(at));
            if (!written) resident.markGeometryChanged();
        }
        ++written;
        bytes += size;
    }
    overlay.vertices.swap(next);
    overlay.appliedRevision = desiredRevision;
    return {true, written != 0, plan->updatedBytes, written, plan->changedClusters, plan->fullRangeFallback};
}

bool compressHorizonForestWindOverlay(HorizonForestWindOverlay& overlay) {
    const size_t count = overlay.vertices.size(), size = count * sizeof(render::ModelVertex);
    if (!count || overlay.packedVertexCount || count % 8 || count != overlay.centersCm.size() * 8 || count > kMostForests) return false;
    const size_t most = size + size / 128 + 17;
    const auto room = std::make_unique_for_overwrite<uint8_t[]>(most);
    const int packed = nemi_fdg_horizon_pack(items(std::as_bytes(std::span(overlay.vertices))), items(std::span(room.get(), most)));
    if (size_t(packed) >= overlay.vertices.capacity() * sizeof(render::ModelVertex)) return false;
    overlay.packedVertices.assign(room.get(), room.get() + packed);
    overlay.packedVertexCount = count;
    std::vector<render::ModelVertex>{}.swap(overlay.vertices);
    return true;
}

bool restoreHorizonForestWindOverlay(HorizonForestWindOverlay& overlay) {
    const size_t count = overlay.packedVertexCount;
    if (!count) return false;
    if (count % 8 || count > kMostForests || count != overlay.centersCm.size() * 8 || !overlay.vertices.empty()) throw std::logic_error("TerraWeave packed wind shadow metadata");
    std::vector<render::ModelVertex> restored(count);
    if (!nemi_fdg_horizon_unpack(list(overlay.packedVertices), items(std::as_writable_bytes(std::span(restored))))) throw std::logic_error("TerraWeave packed wind shadow data");
    overlay.vertices.swap(restored);
    std::vector<uint8_t>{}.swap(overlay.packedVertices);
    overlay.packedVertexCount = 0;
    return true;
}

} // namespace nemi::terraweave
