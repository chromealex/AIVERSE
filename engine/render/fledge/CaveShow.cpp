// Calls of cave_show.fdg for engine/render/TerraWeaveCaverns*.h: what a frame may bring, how a chunk is drawn, tables of the mesh that the graphics card makes.
#include "engine/fledge/Call.h"
#include "engine/render/TerraWeaveCavernsGpuMesh.h"
#include "engine/render/TerraWeaveCavernsGpuUploadBudget.h"
#include "engine/render/TerraWeaveCavernsPresentationLeases.h"
#include "engine/render/TerraWeaveCavernsPreviewPacer.h"
#include "engine/render/TerraWeaveCavernsResident.h"

namespace nemi::terraweave::caverns {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::items;

template <class T> static fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }

// ---- how much a frame may bring

static_assert(sizeof(CaveGpuUploadStats) == sizeof(CaveLoad) && offsetof(CaveGpuUploadStats, refusedPressure) == offsetof(CaveLoad, waiting) &&
              offsetof(CaveGpuUploadStats, refusedLiveBudget) == offsetof(CaveLoad, too_many));
static CaveLoadLimits limitsOf(const CaveGpuUploadLimits& l) {
    return {l.maxSourceBytesPerFrame, l.maxShardsPerFrame, l.maxRetiredScenes, l.maxLiveSourceBytes, l.maxLiveScenes};
}
bool CaveGpuUploadBudget::admitLive(uint64_t currentBytes, size_t liveScenes, uint64_t candidateBytes) {
    const SmallMemory memory;
    return nemi_fdg_cave_has_place(items(std::span(&stats_, 1)), limitsOf(limits_), currentBytes, liveScenes, candidateBytes);
}
bool CaveGpuUploadBudget::admit(uint64_t frame, uint64_t estimatedBytes, size_t retiredScenes) {
    const SmallMemory memory;
    return nemi_fdg_cave_may_bring(items(std::span(&stats_, 1)), limitsOf(limits_), frame, estimatedBytes, retiredScenes, false);
}
bool CaveGpuUploadBudget::admitEmpty(uint64_t frame, size_t retiredScenes) {
    const SmallMemory memory;
    return nemi_fdg_cave_may_bring(items(std::span(&stats_, 1)), limitsOf(limits_), frame, 0, retiredScenes, true);
}

static CavePace paceOf(const CavePreviewPace& p) { return {p.retryFrames, p.epoch, p.lastAttempt, p.retryAfter, p.total, p.completed, p.failures}; }
bool CavePreviewPacer::mayStage(uint64_t authorEpoch, uint64_t frameSerial) const noexcept {
    const SmallMemory memory;
    return nemi_fdg_cave_may_try(paceOf(now_), authorEpoch, frameSerial);
}
void CavePreviewPacer::tried(uint64_t frameSerial, bool good) noexcept {
    const SmallMemory memory;
    const CavePace p = nemi_fdg_cave_after(paceOf(now_), frameSerial, good);
    now_ = {p.wait, p.epoch, p.last, p.again, p.all, p.done, p.failed};
}

// ---- how a chunk is drawn

static_assert(sizeof(CavePresentationSnapshot) == sizeof(CaveDrawn) && offsetof(CavePresentationSnapshot, route) == offsetof(CaveDrawn, way) &&
              offsetof(CavePresentationSnapshot, fallbackResident) == offsetof(CaveDrawn, has_plain) &&
              offsetof(CavePresentationSnapshot, strataPrepared) == offsetof(CaveDrawn, has_paged) &&
              offsetof(CavePresentationSnapshot, retirementRequested) == offsetof(CaveDrawn, goes) && offsetof(CavePresentationTicket, renderRevision) == offsetof(CaveDrawn, shown));
CavePresentationTicket CavePresentationLeases::renew(CavePresentationSnapshot& item, CavePresentationTicket ticket) {
    item.ticket.key = ticket.key;
    CaveDrawn now;
    std::memcpy(&now, &item, sizeof now);
    const SmallMemory memory;
    now = nemi_fdg_cave_begun(now, ticket.generation, ticket.sourceRevision, ticket.renderRevision);
    std::memcpy(static_cast<void*>(&item), &now, sizeof now);
    return item.ticket;
}
bool CavePresentationLeases::happened(const CavePresentationTicket& ticket, int32_t what, bool yes) {
    const auto it = items_.find(ticket.key);
    if (it == items_.end() || !(it->second.ticket == ticket)) return false;
    const SmallMemory memory;
    return nemi_fdg_cave_happened(items(std::span(&it->second, 1)), what, yes);
}

// ---- tables for a mesh that the graphics card makes

uint32_t gpuCavePrefix(const std::vector<uint32_t>& counts, std::vector<uint32_t>& offsets) {
    offsets.resize(counts.size());
    const SmallMemory memory;
    return uint32_t(nemi_fdg_cave_begins(listOf(counts), items(std::span(offsets))));
}
uint32_t gpuCaveEdgeTable(const std::vector<uint32_t>& masks, std::vector<uint32_t>& table, std::vector<uint32_t>& ids) {
    table.resize(masks.size());
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_edge_table(listOf(masks), items(std::span(table)));
    ids.assign(list.ptr, list.ptr + list.len);
    return uint32_t(ids.size());
}
size_t gpuCaveTies(const std::vector<int32_t>& edges, const std::vector<int32_t>& tris, uint32_t total) {
    const SmallMemory memory;
    return size_t(nemi_fdg_cave_between_cm(listOf(edges), items(std::span<const int32_t>(tris).first(size_t(total) * 3))));
}

// ---- ground that is cut

void cutNativeTriangles(const std::vector<CutTriangleCm>& source, double ox, double oz, float uvScale, std::vector<world::Triangle>& collision, render::Model& model) {
    const auto place = [](CutVertexCm p) {
        const auto number = [](double cm) {
            if (!std::isfinite(cm) || std::abs(cm) > 100000000.0) throw std::out_of_range("Caverns collision vertex extent");
            return Real::fromRatio(int64_t(std::llround(cm)), 100);
        };
        return Vec3{number(p.x), number(p.y), number(p.z)};
    };
    std::vector<double> places;
    places.reserve(source.size() * 9);
    collision.reserve(source.size());
    for (const auto& t : source) {
        const world::Triangle solid{place(t.a), place(t.b), place(t.c)};
        if (!world::SpatialWorld::validTriangle(solid)) throw std::invalid_argument("Caverns invalid clipped triangle");
        collision.push_back(solid);
        for (const Vec3& v : {solid.a, solid.b, solid.c}) places.insert(places.end(), {v.x.toDouble(), v.y.toDouble(), v.z.toDouble()});
    }
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_ground(listOf(places), ox, oz, uvScale);
    const uint32_t before = uint32_t(model.vertices.size());
    model.vertices.reserve(before + source.size() * 3);
    model.indices.reserve(before + source.size() * 3);
    for (uint32_t i = 0; i < source.size() * 3; ++i) {
        const float* n = list.ptr + i * 8;
        render::ModelVertex v;
        v.pos = {n[0], n[1], n[2]};
        v.nrm = {n[3], n[4], n[5]};
        v.uv = {n[6], n[7]};
        model.indices.push_back(before + i);
        model.vertices.push_back(v);
    }
}

} // namespace nemi::terraweave::caverns
