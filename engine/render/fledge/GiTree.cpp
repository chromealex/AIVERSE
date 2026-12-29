// Calls gi_tree.fdg for GiGpuBvh.h, GiGpuBvhValidator.h, GiGpuCasterRefitTopology.h, GiChunkedGeometry.h and GiGpuChunkBvhCache.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/GiGpuCasterRefitTopology.h"
#include "engine/render/GiGpuChunkBvhCache.h"
#include "engine/render/GiGpuResidencyPlanner.h"
#include <cmath>
#include <cstddef>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(GiGpuBvhTri) == sizeof(GiTri) && offsetof(GiGpuBvhTri, albedo) == offsetof(GiTri, color));
static_assert(sizeof(GiGpuBvhNode) == sizeof(GiNode) && offsetof(GiGpuBvhNode, meta) == offsetof(GiNode, left));
static_assert(sizeof(GiBounds) == sizeof(GiBox) && sizeof(GiGpuCasterRefitLevel) == sizeof(GiRow));

static float4 wide(float3 v) { return {v.x, v.y, v.z, 0}; }
static bool finite(float3 v) { return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z); }
static bool colour(float3 c) { return finite(c) && c.x >= 0 && c.y >= 0 && c.z >= 0 && c.x <= 10000 && c.y <= 10000 && c.z <= 10000; }

void GiGpuBvh::makeNodes(std::vector<uint32_t>* sourceOrder) {
    const ThreadMemory memory;
    if (sourceOrder) sourceOrder->resize(triangles.size());
    nodes = copiedAs<GiGpuBvhNode>(nemi_fdg_gi_tree(listAs<fl_arr_GiTri>(triangles), sourceOrder ? listAs<fl_arr_int>(*sourceOrder) : fl_arr_int{}));
}

GiGpuBvh GiGpuBvh::build(const GiChunkedGeometrySnapshot& snapshot) {
    if (snapshot.triangleCount() > kMaxTriangles) throw std::invalid_argument("GPU GI BVH triangle budget exceeded");
    GiGpuBvh result;
    result.triangles.reserve(snapshot.triangleCount());
    snapshot.forEachTriangle([&](const StaticShadowGeometry::Triangle& t, float3 color) {
        if (!finite(t.a) || !finite(t.b) || !finite(t.c) || !colour(color)) throw std::invalid_argument("invalid triangle in GPU GI BVH");
        result.triangles.push_back({wide(t.a), wide(t.b), wide(t.c), wide(color)});
    });
    result.makeNodes(nullptr);
    return result;
}

GiGpuBvh GiGpuBvh::fromPackedTriangles(std::vector<GiGpuBvhTri> packed) {
    if (packed.size() > kMaxTriangles) throw std::invalid_argument("GPU GI packed BVH triangle budget exceeded");
    GiGpuBvh result;
    result.triangles = std::move(packed);
    result.makeNodes(nullptr);
    return result;
}

GiGpuBvh GiGpuBvh::fromPackedTrianglesWithSourceOrder(std::vector<GiGpuBvhTri> packed, std::vector<uint32_t>& sourceOrder) {
    if (packed.size() > kMaxPagedTriangles) throw std::invalid_argument("GPU GI reference triangle budget exceeded");
    GiGpuBvh result;
    result.triangles = std::move(packed);
    result.makeNodes(&sourceOrder);
    return result;
}

static GiGpuBvh::RayHit found(const GiHit& h) {
    if (h.nodes < 0) throw std::runtime_error("GPU GI BVH stack overflow");
    return {h.distance, back(h.normal), back(h.color), uint32_t(h.tris), uint32_t(h.nodes)};
}

GiGpuBvh::RayHit GiGpuBvh::trace(float3 origin, float3 dir, float limit) const {
    std::array<int32_t, kGpuStackCapacity> stack;
    return found(nemi_fdg_gi_trace(listAs<fl_arr_GiNode>(nodes), listAs<fl_arr_GiTri>(triangles), v3(origin), v3(dir), limit, items(std::span(stack))));
}

GiGpuBvh::RayHit GiGpuBvh::traceWith(float3 origin, float3 dir, float limit, float padding, void* user, float (*adjust)(void*, int32_t, float, float, float)) const {
    std::array<int32_t, kGpuStackCapacity> stack;
    return found(nemi_fdg_gi_trace_skin(listAs<fl_arr_GiNode>(nodes), listAs<fl_arr_GiTri>(triangles), v3(origin), v3(dir), limit, padding, items(std::span(stack)), {adjust, user}));
}

GiGpuBvhValidation giValidateGpuBvh(const GiGpuBvh& bvh, size_t maxTriangles) {
    static constexpr const char* why[] = {nullptr,
                                          "invalid GPU GI packet capacity",
                                          "nonempty GPU GI packet requires root and triangle data",
                                          "GPU GI packet physical capacity exceeded",
                                          "GPU GI BVH child index outside node storage",
                                          "GPU GI BVH traversal exceeds 64-level stack",
                                          "GPU GI BVH cycle",
                                          "GPU GI BVH has invalid node bounds",
                                          "GPU GI BVH leaf triangle range invalid",
                                          "GPU GI BVH leaf contains invalid triangle",
                                          "GPU GI BVH self-cycle",
                                          "GPU GI BVH child AABB escapes parent"};
    const ThreadMemory memory;
    const GiCheck c = nemi_fdg_gi_check(listAs<fl_arr_GiNode>(bvh.nodes), listAs<fl_arr_GiTri>(bvh.triangles), int32_t(std::min(maxTriangles, kMost)));
    return {c.fault == 0, why[c.fault], size_t(c.nodes), size_t(c.tris), size_t(c.deep)};
}

bool makeGiGpuCasterRefitTopology(size_t triangleCount, GiGpuCasterRefitTopology& out) {
    if (!triangleCount || triangleCount > GiGpuBvh::kMaxPagedTriangles) return false;
    const ThreadMemory memory;
    std::vector<GiGpuCasterRefitLevel> levels(GiGpuBvh::kGpuStackCapacity);
    GiGpuCasterRefitTopology next;
    next.nodes = copiedAs<GiGpuBvhNode>(nemi_fdg_gi_shape(int32_t(triangleCount), listAs<fl_arr_GiRow>(levels)));
    for (const auto& l : levels)
        if (l.count) next.levels.push_back(l);
    next.triangleCount = uint32_t(triangleCount);
    out = std::move(next);
    return true;
}

bool giGpuCasterTriangleFinite(const GiGpuBvhTri& t) noexcept { return nemi_fdg_gi_good_tri(value(t)); }

bool refitGiGpuCasterCpuReference(std::span<const GiGpuBvhTri> triangles, GiGpuBvh& out) {
    GiGpuCasterRefitTopology topology;
    if (!makeGiGpuCasterRefitTopology(triangles.size(), topology)) return false;
    for (const auto& t : triangles)
        if (!giGpuCasterTriangleFinite(t)) return false;
    GiGpuBvh next;
    next.nodes = std::move(topology.nodes);
    next.triangles.assign(triangles.begin(), triangles.end());
    nemi_fdg_gi_refit(listAs<fl_arr_GiNode>(next.nodes), listAs<fl_arr_GiTri>(next.triangles));
    const auto checked = giValidateGpuBvh(next, GiGpuBvh::kMaxPagedTriangles);
    if (!checked.valid || checked.referencedTriangles != triangles.size()) return false;
    out = std::move(next);
    return true;
}

// ---- pieces of a world
void GiChunkedGeometrySnapshot::rebuild() {
    static_assert(sizeof(Node) == sizeof(GiNode) && offsetof(Node, left) == offsetof(GiNode, left));
    const ThreadMemory memory;
    boxes_.clear();
    for (const auto& c : chunks_) boxes_.push_back(c.bounds);
    order_.resize(chunks_.size());
    nodes_ = copiedAs<Node>(nemi_fdg_gi_over(listAs<fl_arr_GiBox>(boxes_), list(order_)));
}

float GiChunkedGeometrySnapshot::distance(float3 origin, float3 direction, float limit, float3* normal, float3* albedo, QueryStats* stats) const {
    struct Ray {
        const std::vector<Chunk>& chunks;
        float3 origin, direction, normal, albedo;
        bool shaded;
    } ray{chunks_, origin, direction, {}, {}, normal || albedo};
    const GiWay way = nemi_fdg_gi_walk(listAs<fl_arr_GiNode>(nodes_), list(order_), listAs<fl_arr_GiBox>(boxes_), v3(origin), v3(direction), limit,
                                       {[](void* x, int32_t at, float most) {
                                            Ray& r = *static_cast<Ray*>(x);
                                            const auto& geometry = *r.chunks[size_t(at)].geometry;
                                            if (!r.shaded) return geometry.distance(r.origin, r.direction, most);
                                            float3 n, a;
                                            const float hit = geometry.distance(r.origin, r.direction, most, &n, &a);
                                            if (hit < most) r.normal = n, r.albedo = a;
                                            return hit;
                                        }, &ray});
    if (normal) *normal = ray.normal;
    if (albedo) *albedo = ray.albedo;
    if (stats) *stats = {uint32_t(way.nodes), uint32_t(way.pieces)};
    return way.distance;
}

void GiChunkedGeometryBuilder::replace(uint64_t id, std::vector<StaticShadowGeometry::Triangle> triangles, std::vector<float3> albedos) {
    if (triangles.empty()) {
        chunks_.erase(id);
        return;
    }
    if (triangles.size() > 1000000u) throw std::invalid_argument("GI geometry chunk triangle budget exceeded");
    for (const auto& v : albedos)
        if (!colour(v)) throw std::invalid_argument("invalid GI geometry chunk albedo");
    GiBounds bounds{{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
    for (const auto& t : triangles) {
        if (!finite(t.a) || !finite(t.b) || !finite(t.c) || (!albedos.empty() && t.surface >= albedos.size())) throw std::invalid_argument("invalid GI triangle");
        bounds = {min3(bounds.min, min3(t.a, min3(t.b, t.c))), max3(bounds.max, max3(t.a, max3(t.b, t.c)))};
    }
    // Built before it is stored: a failure leaves the old chunk as it is.
    auto geometry = std::make_shared<StaticShadowGeometry>();
    geometry->triangles = std::move(triangles);
    geometry->albedos = std::move(albedos);
    geometry->build();
    const uint32_t count = uint32_t(geometry->triangles.size());
    chunks_[id] = {id, bounds, std::move(geometry), count};
}

GiGpuChunkBvhCache::Stats GiGpuChunkBvhCache::refresh(const GiChunkedGeometrySnapshot& snapshot, size_t maxTriangles) {
    if (!maxTriangles || maxTriangles > GiGpuBvh::kMaxPagedTriangles || snapshot.triangleCount() > maxTriangles)
        throw std::invalid_argument("GPU GI combined chunk triangle budget exceeded");
    std::map<uint64_t, std::shared_ptr<const Entry>> next;
    Stats stats;
    snapshot.forEachChunkShared([&](uint64_t id, GiBounds bounds, const std::shared_ptr<const StaticShadowGeometry>& geometry) {
        const auto old = entries_.find(id);
        if (old != entries_.end() && old->second->source == geometry) {
            next.emplace(id, old->second);
            ++stats.reused;
            return;
        }
        if (geometry->triangles.size() > GiGpuBvh::kMaxTriangles) throw std::invalid_argument("GPU GI individual chunk BLAS budget exceeded");
        std::vector<GiGpuBvhTri> packed;
        packed.reserve(geometry->triangles.size());
        for (const auto& t : geometry->triangles)
            packed.push_back({wide(t.a), wide(t.b), wide(t.c), wide(t.surface < geometry->albedos.size() ? geometry->albedos[t.surface] : float3{})});
        next.emplace(id, std::make_shared<const Entry>(Entry{geometry, bounds, GiGpuBvh::fromPackedTriangles(std::move(packed))}));
        ++stats.rebuilt;
    });
    for (const auto& [id, entry] : entries_) stats.removed += !next.contains(id);
    stats.chunks = next.size();
    stats.triangles = snapshot.triangleCount();
    entries_.swap(next);
    return stats;
}

GiGpuBvh GiGpuChunkBvhCache::pack() const {
    std::vector<const Entry*> parts;
    std::vector<GiBounds> boxes;
    size_t triangles = 0, nodes = 0;
    for (const auto& [id, entry] : entries_) {
        if (entry->blas.nodes.empty()) continue;
        parts.push_back(entry.get());
        boxes.push_back(entry->bounds);
        triangles += entry->blas.triangles.size();
        nodes += entry->blas.nodes.size();
    }
    GiGpuBvh result;
    if (parts.empty()) return result;
    if (triangles > GiGpuBvh::kMaxTriangles) throw std::invalid_argument("GPU GI packed chunk triangle budget exceeded");
    const ThreadMemory memory;
    std::vector<int32_t> roots;
    size_t next = 2 * parts.size() - 1;
    for (const Entry* part : parts) roots.push_back(int32_t(next)), next += part->blas.nodes.size();
    result.triangles.reserve(triangles);
    result.nodes.reserve(next);
    result.nodes = copiedAs<GiGpuBvhNode>(nemi_fdg_gi_above(listAs<fl_arr_GiBox>(boxes), list(roots)));
    result.nodes.resize(next);
    for (size_t i = 0; i < parts.size(); ++i) {
        const auto& blas = parts[i]->blas;
        nemi_fdg_gi_settle(listAs<fl_arr_GiNode>(blas.nodes), roots[i], int32_t(result.triangles.size()), listAs<fl_arr_GiNode>(result.nodes));
        result.triangles.insert(result.triangles.end(), blas.triangles.begin(), blas.triangles.end());
    }
    return result;
}

GiGpuResidencyPlan GiGpuResidencyPlanner::plan(const GiChunkedGeometrySnapshot& full, float3 volumeOrigin, float spacing, int nx, int ny, int nz, float traceDistance,
                                               float maximumMovingLightRadius, size_t maxTriangles) {
    const GiBox reach = nemi_fdg_gi_reach({v3(volumeOrigin), spacing, nx, ny, nz, 0, 0, 0}, traceDistance, maximumMovingLightRadius);
    if (reach.low.x > reach.high.x || maxTriangles == 0 || maxTriangles > GiGpuBvh::kMaxTriangles) throw std::invalid_argument("invalid GPU GI resident clip volume");
    if (!finite(back(reach.low)) || !finite(back(reach.high))) throw std::invalid_argument("GPU GI resident clip volume overflow");
    GiGpuResidencyPlan out;
    out.sourceChunks = full.chunkCount();
    out.sourceTriangles = full.triangleCount();
    std::vector<int32_t> near(full.chunkCount());
    nemi_fdg_gi_touched(listAs<fl_arr_GiBox>(full.boxes()), reach, list(near));
    size_t at = 0;
    auto chosen = full.filteredChunks([&](uint64_t, GiBounds, uint32_t triangles) {
        const bool in = near[at++] != 0;
        ++(in ? out.relevantChunks : out.excludedRemoteChunks);
        (in ? out.relevantTriangles : out.excludedRemoteTriangles) += triangles;
        return in;
    });
    // Too much: the caller keeps its fenced atlas, hides it while it is old and may try again with a coarser scene or on the CPU.
    out.exceededBudget = out.relevantTriangles > maxTriangles;
    if (out.exceededBudget) return out;
    out.selected = std::make_shared<const GiChunkedGeometrySnapshot>(std::move(chosen));
    out.admitted = true;
    return out;
}
} // namespace nemi::render
