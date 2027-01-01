// Calls gi_pages.fdg for GiGpuPagedBvhArena.h and GiGpuSparsePatch.h.
#include "engine/render/fledge/LitScene.h"
#include "engine/render/GiGpuPagedBvhArena.h"
#include <cstddef>

namespace nemi::render {
using namespace lit;

static_assert(sizeof(GiGpuPagedBvhArena::Span) == sizeof(GiSpan));

GiGpuPagedBvhArena::GiGpuPagedBvhArena(uint32_t triangleLimit, uint32_t nodeLimit) : triangleLimit_(triangleLimit), nodeLimit_(nodeLimit) {
    if (!triangleLimit_ || triangleLimit_ > kExpandedTriangleLimit || nodeLimit_ <= kTlasCapacity ||
        nodeLimit_ > (triangleLimit_ <= kTriangleLimit ? kNodeLimit : kExpandedNodeLimit))
        throw std::invalid_argument("invalid GI paged BLAS address budget");
}

const GiGpuPagedBvhArena::Page* GiGpuPagedBvhArena::findPage(uint64_t id) const {
    const auto it = std::lower_bound(state_.pages.begin(), state_.pages.end(), id, [](const auto& p, uint64_t key) { return p.first < key; });
    return it != state_.pages.end() && it->first == id ? &it->second : nullptr;
}

GiGpuPagedBvhArena::Plan GiGpuPagedBvhArena::plan(const GiChunkedGeometrySnapshot& snapshot, const GiGpuChunkBvhCache& blasCache) const {
    if (snapshot.triangleCount() > triangleLimit_ || snapshot.chunkCount() > kMaxChunks) throw std::invalid_argument("GI GPU paged source limit exceeded");
    std::vector<GiPiece> pieces;
    std::vector<const GiGpuBvh*> trees;
    std::vector<std::shared_ptr<const StaticShadowGeometry>> sources;
    std::vector<GiBounds> boxes;
    Plan out;
    snapshot.forEachChunkShared([&](uint64_t id, GiBounds bounds, const std::shared_ptr<const StaticShadowGeometry>& source) {
        const GiGpuBvh* tree = blasCache.chunkBvh(id);
        if (!tree || blasCache.chunkSource(id) != source) throw std::invalid_argument("GI GPU page missing or stale cached chunk BLAS");
        if (tree->nodes.empty()) return; // nothing that casts a shadow
        const Page* page = findPage(id);
        pieces.push_back({int64_t(id), v3(bounds.min), v3(bounds.max), int32_t(tree->triangles.size()), int32_t(tree->nodes.size()), page && page->source == source});
        trees.push_back(tree);
        sources.push_back(source);
        boxes.push_back(bounds);
        out.stats.relevantTriangles += tree->triangles.size();
    });
    std::vector<GiPage> old;
    for (const auto& [id, p] : state_.pages)
        old.push_back({int64_t(id), v3(p.bounds.min), v3(p.bounds.max), int32_t(p.triangles.first), int32_t(p.triangles.capacity), int32_t(p.nodes.first),
                       int32_t(p.nodes.capacity), int32_t(p.triangleCount), int32_t(p.nodeCount), 0});
    State& next = out.next;
    next.freeTriangles = state_.freeTriangles;
    next.freeNodes = state_.freeNodes;
    next.freeTriangles.resize(state_.freeTriangles.size() + old.size() + pieces.size() + 1);
    next.freeNodes.resize(state_.freeNodes.size() + old.size() + pieces.size() + 1);
    std::vector<GiPage> pages(pieces.size());
    GiLayout told{};
    told.tri_end = int32_t(state_.triangleEnd);
    told.node_end = int32_t(state_.nodeEnd);
    told.free_tris = int32_t(state_.freeTriangles.size());
    told.free_nodes = int32_t(state_.freeNodes.size());
    const ThreadMemory memory;
    const GiLayout now = nemi_fdg_gi_plan(list(old), list(pieces), told, listAs<fl_arr_GiSpan>(next.freeTriangles), listAs<fl_arr_GiSpan>(next.freeNodes),
                                          int32_t(triangleLimit_), int32_t(nodeLimit_), list(pages));
    if (now.fault) throw std::runtime_error("GI GPU physical page slots exhausted");
    next.freeTriangles.resize(size_t(now.free_tris));
    next.freeNodes.resize(size_t(now.free_nodes));
    next.triangleEnd = uint32_t(now.tri_end);
    next.nodeEnd = uint32_t(now.node_end);
    if (!now.compacted) next.triangles = state_.triangles, next.nodes = state_.nodes;
    next.triangles.resize(next.triangleEnd);
    next.nodes.resize(next.nodeEnd); // the first are kept for the tree above the pieces
    std::vector<int32_t> roots;
    for (size_t i = 0; i < pages.size(); ++i) {
        const GiPage& p = pages[i];
        if (p.written) nemi_fdg_gi_put(p, listAs<fl_arr_GiTri>(trees[i]->triangles), listAs<fl_arr_GiNode>(trees[i]->nodes), listAs<fl_arr_GiTri>(next.triangles), listAs<fl_arr_GiNode>(next.nodes));
        roots.push_back(p.node_first);
        next.pages.push_back({uint64_t(p.id), {{uint32_t(p.tri_first), uint32_t(p.tri_room)}, {uint32_t(p.node_first), uint32_t(p.node_room)}, uint32_t(p.tris), uint32_t(p.nodes),
                                               {back(p.low), back(p.high)}, std::move(sources[i])}});
    }
    const auto above = nemi_fdg_gi_above(listAs<fl_arr_GiBox>(boxes), list(roots));
    if (above.len) std::memcpy(static_cast<void*>(next.nodes.data()), above.ptr, size_t(above.len) * sizeof(GiNode));
    auto& stats = out.stats;
    stats.reused = size_t(now.reused), stats.rewritten = size_t(now.written), stats.relocated = size_t(now.relocated);
    stats.added = size_t(now.added), stats.removed = size_t(now.removed), stats.compacted = now.compacted != 0;
    stats.tlasNodes = size_t(above.len);
    stats.suballocatedPages = next.pages.size();
    stats.physicalTriangles = next.triangleEnd;
    stats.physicalNodes = next.nodeEnd;
    for (const auto& s : next.freeTriangles) stats.freeTriangleSlots += s.capacity;
    for (const auto& s : next.freeNodes) stats.freeNodeSlots += s.capacity;
    if (!pages.empty()) out.packet.triangles = next.triangles, out.packet.nodes = next.nodes;
    out.accepted = true;
    return out;
}

size_t giGpuGrowCapacity(size_t oldCapacity, size_t required, size_t maximum) {
    if (!maximum || required > maximum || oldCapacity > maximum || maximum > kMost) throw std::invalid_argument("GI GPU buffer capacity out of range");
    return size_t(nemi_fdg_gi_grow(int32_t(oldCapacity), int32_t(required), int32_t(maximum)));
}

GiGpuPatchPlan giGpuPlanWords(const void* previous, size_t previousCount, const void* next, size_t nextCount, size_t wordsEach, bool newlyAllocated, size_t maxRanges) {
    std::vector<GiRow> rows(std::min(std::max<size_t>(maxRanges, 1), nextCount + 1));
    const auto words = [&](const void* from, size_t count) { return fl_arr_int{const_cast<int32_t*>(static_cast<const int32_t*>(from)), int64_t(count * wordsEach)}; };
    const GiPatch p = nemi_fdg_gi_patch(words(previous, previousCount), words(next, nextCount), int32_t(wordsEach), newlyAllocated, list(rows));
    GiGpuPatchPlan plan;
    plan.full = p.full || (newlyAllocated && nextCount);
    plan.changed = size_t(p.changed);
    plan.elements = size_t(p.items);
    for (int32_t i = 0; i < p.parts; ++i) plan.ranges.push_back({size_t(rows[size_t(i)].first), size_t(rows[size_t(i)].count)});
    return plan;
}
} // namespace nemi::render
