// Calls of engine/fledge/cave_plan.fdg for the lists that engine/world/TerraWeaveCaverns*.h keep: a list goes there and the new one comes back. What is not
// allowed is said here.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveCavernsChartPreview.h"
#include "engine/world/TerraWeaveCavernsColliderLeases.h"
#include "engine/world/TerraWeaveCavernsDirtyQueue.h"
#include "engine/world/TerraWeaveCavernsEcsCommand.h"
#include "engine/world/TerraWeaveCavernsMultiNav.h"
#include "engine/world/TerraWeaveCavernsNavigationInvalidation.h"
#include "engine/world/TerraWeaveCavernsPlanetRegion.h"
#include "engine/world/TerraWeaveCavernsSeamGate.h"
#include "engine/world/TerraWeaveCavernsWorldResidency.h"
#include <exception>

namespace nemi::terraweave::caverns {
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;
using fledge::detail::items;

static_assert(sizeof(CaveChunkSlot) == sizeof(CaveSlot) && offsetof(CaveChunkSlot, lod) == offsetof(CaveSlot, detail) && offsetof(CaveChunkSlot, held) == offsetof(CaveSlot, held));
static_assert(sizeof(CaveDirtyChunk) == sizeof(CaveDirty) && offsetof(CaveDirtyChunk, serial) == offsetof(CaveDirty, order));
static_assert(sizeof(CaveRebuildRequest) == sizeof(CaveRepair) && offsetof(CaveRebuildRequest, sourceRevision) == offsetof(CaveRepair, revision) &&
              offsetof(CaveRebuildRequest, spacingCm) == offsetof(CaveRepair, size));
static_assert(sizeof(CaveFaceMark) == sizeof(CaveFace) && offsetof(CaveFaceMark, firstRevision) == offsetof(CaveFace, one) &&
              offsetof(CaveFaceMark, spacingCm) == offsetof(CaveFace, size));
static_assert(sizeof(ColliderLease) == sizeof(CaveLent) && offsetof(ColliderLease, token) == offsetof(CaveLent, token));
static_assert(sizeof(ChunkKey3) == sizeof(CavePoint) && sizeof(CaveDirtyBounds) == sizeof(CaveBox) && sizeof(CaveDistanceLodSettings) == sizeof(CaveFar));
static_assert(offsetof(CaveDistanceLodSettings, maxLod) == offsetof(CaveFar, most));

template <class To, class From> static To as(const From& v) {
    static_assert(sizeof(To) == sizeof(From));
    To out;
    std::memcpy(static_cast<void*>(&out), &v, sizeof(To));
    return out;
}
template <class T> static fledge::detail::Items listOf(const std::vector<T>& list) { return items(std::span<const T>(list)); }
template <class T, class List> static std::vector<T> copied(const List& list, int64_t from = 0) {
    static_assert(sizeof(T) == sizeof(*list.ptr));
    std::vector<T> out(size_t(list.len - from));
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), list.ptr + from, out.size() * sizeof(T));
    return out;
}
static CavePoint keyOf(ChunkKey3 k) { return {k.x, k.y, k.z}; }
static CavePoint keyOf(CaveShardKey k) { return {k.x, k.y, k.z}; }
static fledge::detail::Items one(uint64_t& n) { return items(std::span<uint64_t>(&n, 1)); }
static CaveStream streamOf(const StreamSettings& s) {
    return {int32_t(s.radiusXZ), int32_t(s.radiusY), int32_t(s.maxResident), int32_t(s.maxBuildsPerPump), int32_t(s.maxRetiresPerPump)};
}
static bool isFar(ChunkKey3 k) { return std::max({std::abs(k.x), std::abs(k.y), std::abs(k.z)}) > kLimitCm; }

// ---- chunks around somebody

void CaveStreamPlanner::setSourceRevision(uint64_t revision) {
    if (revision == sourceRevision_) return;
    sourceRevision_ = revision;
    const SmallMemory memory;
    nemi_fdg_cave_renew(items(std::span(items_)), revision, -1, one(nextGeneration_));
}
void CaveStreamPlanner::setVisualLod(uint32_t lod) {
    if (lod > 8) throw std::invalid_argument("Caverns visual LOD");
    lod_ = lod;
    const SmallMemory memory;
    nemi_fdg_cave_renew(items(std::span(items_)), sourceRevision_, int32_t(lod), one(nextGeneration_));
}
enum Told { Done, Failed, Asked };
enum State { Ready = 1, Coming = 2, Going = 4 };
bool CaveStreamPlanner::accept(StreamRequest r, uint64_t revision) {
    if (r.action != StreamAction::Build || revision != sourceRevision_) return false;
    const SmallMemory memory;
    return nemi_fdg_cave_answer(items(std::span(items_)), {keyOf(r.key), r.generation, revision, int32_t(r.lod), Coming, 0}, Done, one(nextGeneration_)) == -2;
}
std::vector<StreamRequest> CaveStreamPlanner::pump() {
    const ThreadMemory memory;
    int32_t orders = 0;
    const auto all = nemi_fdg_cave_stream(listOf(items_), streamOf(config_), keyOf(center_), sourceRevision_, int32_t(lod_), one(nextGeneration_),
                                          items(std::span<int32_t>(&orders, 1)));
    std::vector<StreamRequest> out;
    for (int32_t i = 0; i < orders; ++i) {
        const CaveSlot& s = all.ptr[i];
        out.push_back({s.state == Going ? StreamAction::Retire : StreamAction::Build, {s.key.x, s.key.y, s.key.z}, s.order, uint32_t(s.detail)});
    }
    items_ = copied<CaveChunkSlot>(all, orders);
    return out;
}

const CaveChunkSlot* CaveWorldResidency::slot(ChunkKey3 key) const {
    const auto it = std::lower_bound(items_.begin(), items_.end(), key, [](const CaveChunkSlot& s, ChunkKey3 k) { return KeyLess{}(s.key, k); });
    return it != items_.end() && it->key == key ? &*it : nullptr;
}
void CaveWorldResidency::renew() {
    const SmallMemory memory;
    nemi_fdg_cave_renew(items(std::span(items_)), revision_, -1, one(nextGeneration_));
}
void CaveWorldResidency::sourceRevision(uint64_t revision) {
    if (!revision) throw std::invalid_argument("Caverns residency revision");
    if (revision == revision_) return;
    revision_ = revision;
    renew();
}
void CaveWorldResidency::setExplicitVisualDemand(std::optional<std::set<ChunkKey3, KeyLess>> demand) {
    if (demand && (demand->empty() || demand->size() > settings_.maxResident)) throw std::invalid_argument("Caverns explicit demand budget");
    if (!leases_.empty()) throw std::logic_error("Caverns explicit visual demand cannot override leases");
    explicitDemand_.clear();
    if (demand) explicitDemand_.assign(demand->begin(), demand->end());
    explicitLods_.clear();
    renew();
}
void CaveWorldResidency::setExplicitVisualLods(std::map<ChunkKey3, uint32_t, KeyLess> lods) {
    if (explicitDemand_.empty() || lods.size() != explicitDemand_.size()) throw std::invalid_argument("Caverns explicit LOD coverage");
    std::vector<int32_t> next;
    for (const auto& [key, lod] : lods) {
        if (key != explicitDemand_[next.size()] || lod > 4) throw std::invalid_argument("Caverns explicit LOD key or level");
        next.push_back(int32_t(lod));
    }
    explicitLods_ = std::move(next);
    renew();
}
void CaveWorldResidency::visualLod(uint32_t lod) {
    if (lod > 8) throw std::invalid_argument("Caverns stream LOD");
    if (lod_ == lod) return;
    lod_ = lod;
    renew();
}
uint64_t CaveWorldResidency::pin(ChunkKey3 key, CaveLeasePurpose purpose) {
    if (isFar(key)) throw std::out_of_range("Caverns residency pin bounds");
    if (!revision_) throw std::logic_error("Caverns pin before revision");
    if (!slot(key) && items_.size() >= settings_.maxResident) throw std::length_error("Caverns pinned residency capacity exhausted");
    {
        const ThreadMemory memory;
        items_ = copied<CaveChunkSlot>(nemi_fdg_cave_hold(items(std::span(items_)), keyOf(key), revision_, int32_t(lod_), one(nextGeneration_)));
    }
    leases_.push_back({++nextLease_, key, purpose});
    return nextLease_;
}
bool CaveWorldResidency::unpin(ChunkKey3 key, uint64_t leaseId) {
    const auto it = std::find_if(leases_.begin(), leases_.end(), [&](const Lease& l) { return l.id == leaseId && l.key == key; });
    if (it == leases_.end()) return false;
    leases_.erase(it);
    const SmallMemory memory;
    nemi_fdg_cave_let_go(items(std::span(items_)), keyOf(key));
    return true;
}
std::vector<CaveResidencyTicket> CaveWorldResidency::pump() {
    if (!revision_) return {};
    const ThreadMemory memory;
    int32_t orders = 0;
    const auto all =
        nemi_fdg_cave_keep(items(std::span(items_)), streamOf(settings_), keyOf(center_), revision_, int32_t(lod_), as<CaveFar>(distanceLod_), adaptiveLod_,
                           listOf(explicitDemand_), listOf(explicitLods_), one(nextGeneration_), items(std::span<int32_t>(&orders, 1)));
    if (orders < 0) throw std::length_error("Caverns pinned residency budget");
    std::vector<CaveResidencyTicket> out;
    for (int32_t i = 0; i < orders; ++i) {
        const CaveSlot& s = all.ptr[i];
        out.push_back({s.state == Going ? CaveResidencyAction::Retire : CaveResidencyAction::Build, {s.key.x, s.key.y, s.key.z}, s.order, s.revision, uint32_t(s.detail)});
    }
    items_ = copied<CaveChunkSlot>(all, orders);
    return out;
}
int32_t CaveWorldResidency::answer(const CaveResidencyTicket& t, int32_t what) const {
    if (t.sourceRevision != revision_) return -1;
    const SmallMemory memory;
    return nemi_fdg_cave_answer(items(std::span(items_)),
                                {keyOf(t.key), t.generation, t.sourceRevision, int32_t(t.lod), t.action == CaveResidencyAction::Build ? Coming : Going, 0}, what,
                                one(nextGeneration_));
}
bool CaveWorldResidency::current(CaveResidencyTicket ticket) const { return answer(ticket, Asked) == -2; }
bool CaveWorldResidency::fail(CaveResidencyTicket ticket) { return answer(ticket, Failed) == -2; }
bool CaveWorldResidency::acknowledge(CaveResidencyTicket ticket) {
    const int32_t at = answer(ticket, Done);
    if (at >= 0) items_.erase(items_.begin() + at);
    return at != -1;
}
CaveResidencyStats CaveWorldResidency::stats() const {
    int32_t n[4]{};
    const SmallMemory memory;
    nemi_fdg_cave_counted(listOf(items_), items(std::span<int32_t>(n)));
    return {items_.size(), size_t(n[0]), size_t(n[1]), size_t(n[2]), size_t(n[3]), revision_};
}

void validateCaveDistanceLod(CaveDistanceLodSettings c) {
    if (c.maxLod > 4 || c.hysteresisChunks > 4) throw std::invalid_argument("Caverns distance LOD limits");
    const SmallMemory memory;
    if (!nemi_fdg_cave_far(as<CaveFar>(c))) throw std::invalid_argument("Caverns distance LOD cutoffs");
}
uint32_t caveDistanceLod(uint64_t distance, uint32_t prior, CaveDistanceLodSettings settings) {
    validateCaveDistanceLod(settings);
    const SmallMemory memory;
    return uint32_t(nemi_fdg_cave_detail(as<CaveFar>(settings), int64_t(std::min<uint64_t>(distance, INT64_MAX)), prior));
}
std::map<ChunkKey3, uint32_t, KeyLess> caveChartPreviewLods(const std::set<ChunkKey3, KeyLess>& keys, const std::set<ChunkKey3, KeyLess>& exact, ChunkKey3 camera,
                                                            const std::map<ChunkKey3, uint32_t, KeyLess>& previous) {
    const std::vector<ChunkKey3> list(keys.begin(), keys.end());
    std::vector<uint8_t> isExact;
    std::vector<int32_t> now;
    for (const ChunkKey3& key : list) {
        const auto before = previous.find(key);
        isExact.push_back(exact.contains(key));
        now.push_back(before == previous.end() ? -1 : int32_t(before->second));
    }
    const ThreadMemory memory;
    const auto lods = nemi_fdg_cave_details(listOf(list), listOf(isExact), keyOf(camera), listOf(now));
    std::map<ChunkKey3, uint32_t, KeyLess> out;
    for (size_t i = 0; i < list.size(); ++i) out.emplace_hint(out.end(), list[i], uint32_t(lods.ptr[i]));
    return out;
}

// ---- what an edit touches

CaveDirtyBounds bothBounds(const CaveDirtyBounds& a, const CaveDirtyBounds& b) {
    const SmallMemory memory;
    return as<CaveDirtyBounds>(nemi_fdg_cave_both(as<CaveBox>(a), as<CaveBox>(b)));
}
CaveDirtyBounds dirtyBoundsForStamp(CaveSphereStamp stamp, int32_t haloCm) {
    if (stamp.radiusCm < 1 || haloCm < 0 || haloCm > 100000) throw std::invalid_argument("Caverns dirty brush settings");
    const SmallMemory memory;
    return as<CaveDirtyBounds>(nemi_fdg_cave_around({.id = stamp.id, .x = stamp.center.x, .y = stamp.center.y, .z = stamp.center.z, .radius = stamp.radiusCm, .fill = false}, haloCm));
}
static bool isEmpty(const CaveDirtyBounds& b) { return b.maxX <= b.minX || b.maxY <= b.minY || b.maxZ <= b.minZ; }
static void checkRegion(const CaveDirtyBounds& b, uint32_t resolution, int32_t spacingCm, size_t most) {
    if (!resolution || resolution > 128 || spacingCm < 1 || most == 0 || isEmpty(b)) throw std::invalid_argument("Caverns invalid dirty region");
}
std::vector<ChunkKey3> dirtyCaveChunks(CaveDirtyBounds b, uint32_t resolution, int32_t spacingCm, size_t maxChunks) {
    checkRegion(b, resolution, spacingCm, maxChunks);
    const ThreadMemory memory;
    auto out = copied<ChunkKey3>(nemi_fdg_cave_touched(as<CaveBox>(b), int64_t(resolution) * spacingCm, int32_t(std::min<size_t>(maxChunks, INT32_MAX))));
    if (out.empty()) throw std::length_error("Caverns dirty chunk budget");
    return out;
}
void CaveDirtyQueue::enqueue(CaveDirtyBounds bounds, uint32_t resolution, int32_t spacingCm, uint64_t sourceRevision) {
    if (!sourceRevision) throw std::invalid_argument("Caverns dirty revision");
    checkRegion(bounds, resolution, spacingCm, limit_);
    const ThreadMemory memory;
    auto next = copied<CaveDirtyChunk>(nemi_fdg_cave_mark(listOf(dirty_), as<CaveBox>(bounds), int64_t(resolution) * spacingCm, sourceRevision, int32_t(limit_), one(serial_)));
    if (next.empty()) throw std::length_error("Caverns dirty queue exhausted");
    dirty_ = std::move(next);
}
bool CaveDirtyQueue::acknowledge(CaveDirtyChunk item) {
    const SmallMemory memory;
    const int32_t at = nemi_fdg_cave_marked(listOf(dirty_), as<CaveDirty>(item));
    if (at >= 0) dirty_.erase(dirty_.begin() + at);
    return at >= 0;
}

static bool cellsOf(const CaveDirtyBounds& b, const CaveCells& grid, int32_t halo, int32_t by, int32_t (&out)[6]) {
    const SmallMemory memory;
    return nemi_fdg_cave_box_cells(as<CaveBox>(b), grid, halo, by, items(std::span<int32_t>(out)));
}
static bool cellsOf(const CaveDirtyBounds& b, const CaveGraphGrid& g, int32_t halo, int32_t by, int32_t (&out)[6]) {
    if (halo < 0 || halo > 8 || g.cellCm < 1 || !g.width || !g.height || !g.depth) throw std::invalid_argument("Caverns graph invalidation projection");
    return cellsOf(b, CaveCells{g.origin.x, g.origin.y, g.origin.z, int32_t(g.width), int32_t(g.height), int32_t(g.depth), g.cellCm}, halo, by, out);
}
std::optional<CaveGraphDirtyRange> caveGraphDirtyRange(CaveDirtyBounds b, const CaveGraphGrid& grid, int32_t haloCells) {
    int32_t r[6]{};
    if (!cellsOf(b, grid, haloCells, 1, r)) return {};
    return CaveGraphDirtyRange{{r[0], r[2], r[4]}, {r[1], r[3], r[5]}};
}
std::optional<CaveClusterDirtyRange> caveHpaDirtyClusters(CaveDirtyBounds b, const CaveGraphGrid& grid, uint32_t clusterCells, int32_t haloCells) {
    if (!clusterCells || clusterCells > 64) throw std::invalid_argument("Caverns HPA cluster dimension");
    int32_t r[6]{};
    if (!cellsOf(b, grid, haloCells, int32_t(clusterCells), r)) return {};
    return CaveClusterDirtyRange{{r[0], r[2], r[4]}, {r[1], r[3], r[5]}};
}
bool markCaveNativeNavDirty(nav::Mesh& mesh, const CaveNavConfig& cfg, CaveDirtyBounds bounds, int32_t haloColumns) {
    validateCaveNav(cfg);
    if (haloColumns < 0 || haloColumns > 8) throw std::invalid_argument("Caverns native nav halo");
    bounds.minY = 0, bounds.maxY = 1; // columns go all the way up
    int32_t r[6]{};
    if (!cellsOf(bounds, CaveCells{cfg.originXcm, 0, cfg.originZcm, cfg.width, 1, cfg.depth, cfg.columnCm}, haloColumns, 1, r)) return false;
    mesh.markDirty(r[0], r[4], r[1], r[5]);
    return true;
}

// ---- groups that are shown together, numbers that are lent

struct CaveShardCalls {
    using Group = CaveShardRegistry::Group;
    static_assert(sizeof(Group) == sizeof(CaveGroup) && offsetof(Group, publishedGeneration) == offsetof(CaveGroup, shown) && offsetof(Group, state) == offsetof(CaveGroup, state));
};
void CaveShardRegistry::invalidate(CaveShardKey shard) {
    const ThreadMemory memory;
    groups_ = copied<Group>(nemi_fdg_cave_change(items(std::span(groups_)), keyOf(shard), one(next_)));
}
void CaveShardRegistry::upsert(ChunkKey3 key, uint64_t sourceRevision) {
    if (!sourceRevision) throw std::invalid_argument("Caverns zero source revision");
    const auto [it, isNew] = chunks_.try_emplace(key, sourceRevision);
    if (!isNew && it->second == sourceRevision) return;
    it->second = sourceRevision;
    invalidate(caveShardFor(key, config_));
}
void CaveShardRegistry::erase(ChunkKey3 key) {
    if (chunks_.erase(key)) invalidate(caveShardFor(key, config_));
}
std::vector<ChunkKey3> CaveShardRegistry::chunksOf(CaveShardKey shard) const {
    std::vector<ChunkKey3> out;
    const int64_t n = config_.chunksPerAxis;
    for (int64_t x = 0; x < n; ++x)
        for (int64_t y = 0; y < n; ++y)
            for (int64_t z = 0; z < n; ++z)
                if (const ChunkKey3 key{shard.x * n + x, shard.y * n + y, shard.z * n + z}; chunks_.contains(key)) out.push_back(key);
    return out;
}
std::vector<CaveShardBuild> CaveShardRegistry::pump(uint32_t maxCount) {
    if (!maxCount || maxCount > config_.maxPending) throw std::invalid_argument("Caverns shard pump budget");
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_send(items(std::span(groups_)), int32_t(maxCount));
    std::vector<CaveShardBuild> out;
    for (int64_t i = 0; i < list.len; ++i) {
        const Group& g = groups_[size_t(list.ptr[i])];
        out.push_back({g.key, g.generation, chunksOf(g.key)});
    }
    return out;
}
bool CaveShardRegistry::answer(const CaveShardBuild& req, bool done) {
    const SmallMemory memory;
    const int32_t at = nemi_fdg_cave_sent(items(std::span(groups_)), keyOf(req.shard), req.generation, done, done && chunksOf(req.shard).empty());
    if (at >= 0) groups_.erase(groups_.begin() + at);
    return at != -1;
}
size_t CaveShardRegistry::dirtyShards() const {
    const SmallMemory memory;
    return size_t(nemi_fdg_cave_old_groups(listOf(groups_)));
}

std::optional<ColliderLease> CaveColliderLeasePool::reserve(uint32_t count) {
    if (count == 0 || count > count_) return {};
    const SmallMemory memory;
    const int64_t first = nemi_fdg_cave_room(listOf(live_), first_, count_, count);
    if (first < 0) return {};
    const ColliderLease out{uint32_t(first), count, ++nextToken_};
    live_.insert(std::upper_bound(live_.begin(), live_.end(), out, [](const auto& a, const auto& b) { return a.first < b.first; }), out);
    return out;
}

// ---- faces between chunks

static std::vector<CaveShown> shownOf(const std::map<ChunkKey3, CaveCertifiedChunk, KeyLess>& chunks) {
    std::vector<CaveShown> out;
    out.reserve(chunks.size());
    for (const auto& [key, c] : chunks) out.push_back({keyOf(key), c.sourceRevision, c.renderRevision, int32_t(c.resolution), c.spacingCm});
    return out;
}
CaveSeamGateStats CaveSeamPublicationGate::analyze() {
    const std::vector<CaveShown> shown = shownOf(chunks_);
    std::vector<const CaveCertifiedChunk*> chunks;
    for (const auto& [key, chunk] : chunks_) chunks.push_back(&chunk);
    faces_.clear();
    std::vector<int32_t> pairs, fits;
    {
        const ThreadMemory memory;
        pairs = copied<int32_t>(nemi_fdg_cave_pairs(listOf(shown)));
    }
    for (size_t k = 0; k < pairs.size(); k += 3) {
        const CaveCertifiedChunk &a = *chunks[size_t(pairs[k])], &b = *chunks[size_t(pairs[k + 2])];
        const auto r = resolveCaveFaceLod({&a.mesh, a.resolution, a.spacingCm, &b.mesh, b.resolution, b.spacingCm});
        fits.insert(fits.end(), {int32_t(r.decision), int32_t(r.commonResolution), r.commonSpacingCm});
    }
    const ThreadMemory memory;
    faces_ = copied<CaveFaceMark>(nemi_fdg_cave_faces(listOf(shown), listOf(pairs), listOf(fits)));
    int32_t n[3]{};
    auto next = copied<CaveRebuildRequest>(nemi_fdg_cave_repairs(listOf(shown), listOf(faces_), listOf(pending_), one(serial_), items(std::span<int32_t>(n))));
    if (n[2]) throw std::invalid_argument("Caverns fallback LOD budget");
    pending_ = std::move(next);
    return {size_t(n[0]), size_t(n[1]), pending_.size()};
}
std::vector<CaveRebuildRequest> CaveSeamPublicationGate::requests(size_t budget) const {
    if (!budget || budget > maxChunks_) throw std::invalid_argument("Caverns seam request budget");
    const ThreadMemory memory;
    return copied<CaveRebuildRequest>(nemi_fdg_cave_oldest(listOf(pending_), int32_t(budget)));
}
void CaveSeamPublicationGate::invalidate(ChunkKey3 key) {
    const ThreadMemory memory;
    faces_ = copied<CaveFaceMark>(nemi_fdg_cave_without(listOf(faces_), keyOf(key)));
}
bool CaveSeamPublicationGate::accept(const CaveRebuildRequest& request, CaveCertifiedChunk rebuilt) {
    const auto it = pendingAt(request.key);
    if (it == pending_.end() || it->requestSerial != request.requestSerial || it->sourceRevision != request.sourceRevision || rebuilt.mesh.key != request.key ||
        rebuilt.sourceRevision != request.sourceRevision || rebuilt.resolution != request.resolution || rebuilt.spacingCm != request.spacingCm || !rebuilt.renderRevision)
        return false;
    pending_.erase(it);
    invalidate(request.key);
    chunks_.insert_or_assign(request.key, std::move(rebuilt));
    return true;
}
bool CaveSeamPublicationGate::canPublish(ChunkKey3 key, uint64_t renderRevision) const {
    // Only the chunk and the six around it matter.
    std::map<ChunkKey3, CaveCertifiedChunk, KeyLess>::const_iterator it;
    std::vector<CaveShown> shown;
    constexpr ChunkKey3 near[]{{-1, 0, 0}, {0, -1, 0}, {0, 0, -1}, {0, 0, 0}, {0, 0, 1}, {0, 1, 0}, {1, 0, 0}};
    for (const ChunkKey3& d : near)
        if (it = chunks_.find({key.x + d.x, key.y + d.y, key.z + d.z}); it != chunks_.end())
            shown.push_back({keyOf(it->first), it->second.sourceRevision, it->second.renderRevision, int32_t(it->second.resolution), it->second.spacingCm});
    const SmallMemory memory;
    return nemi_fdg_cave_may_show(listOf(shown), listOf(faces_), listOf(pending_), keyOf(key), renderRevision);
}

// ---- shafts and balls that people make

static void complain(int32_t wrong, const char* what) {
    if (wrong == 2) throw std::out_of_range("TerraWeave Caverns point outside world bounds");
    if (wrong) throw std::invalid_argument(what);
}
static bool isMode(CaveStampMode m) { return m == CaveStampMode::Carve || m == CaveStampMode::Fill; }
void checkCaveShapes(const std::vector<Entrance>& entrances, const std::vector<CaveSphereStamp>& stamps, bool sorted, uint64_t below) {
    if (!std::all_of(stamps.begin(), stamps.end(), [](const auto& s) { return isMode(s.mode); })) complain(1, "Caverns stamp mode");
    const SmallMemory memory;
    complain(nemi_fdg_cave_check(listOf(entrances), listOf(stamps), sorted, below), "Caverns stamp or entrance invalid, duplicate or out of order");
}
void sortCaveShapes(std::vector<Entrance>& entrances, std::vector<CaveSphereStamp>& stamps) {
    const ThreadMemory memory;
    nemi_fdg_cave_settle(items(std::span(entrances)), items(std::span(stamps)));
}
bool caveShapesInChart(const std::vector<Entrance>& entrances, const std::vector<CaveSphereStamp>& stamps, int64_t halfCm) {
    const SmallMemory memory;
    return nemi_fdg_cave_in_chart(listOf(entrances), listOf(stamps), halfCm);
}
bool applyCaveStampEdits(std::vector<CaveSphereStamp>& stamps, const std::vector<CaveStampEdit>& edits, int32_t haloCm, uint64_t& nextId, CaveDirtyBounds& bounds) {
    std::vector<CaveEdit> list;
    for (const CaveStampEdit& e : edits) {
        if (e.kind != CaveStampEditKind::Remove && !isMode(e.stamp.mode)) complain(1, "Caverns invalid brush");
        const CaveSphereStamp& s = e.stamp;
        list.push_back({int32_t(e.kind), {.id = s.id, .x = s.center.x, .y = s.center.y, .z = s.center.z, .radius = s.radiusCm, .fill = s.mode == CaveStampMode::Fill}});
    }
    int64_t box[8]{};
    uint64_t next = nextId;
    const ThreadMemory memory;
    const auto out = nemi_fdg_cave_edit(listOf(stamps), listOf(list), haloCm, one(next), items(std::span<int64_t>(box)));
    complain(int32_t(box[7]), "Caverns edit of a stamp that is wrong, unknown or edited twice");
    if (!box[6]) return false;
    stamps = copied<CaveSphereStamp>(out);
    nextId = next;
    std::memcpy(static_cast<void*>(&bounds), box, sizeof bounds);
    return true;
}
std::optional<CaveStampCommand> decodeCaveStampCommand(const Command& input, uint16_t commandType) {
    if (input.type != commandType || input.args.size() != 10) return {};
    const std::vector<int64_t> numbers(input.args.begin(), input.args.end());
    CaveStampCommand out;
    const SmallMemory memory;
    const CaveEdit e = nemi_fdg_cave_read(listOf(numbers), one(out.expectedRevision));
    if (e.kind < 0) return {};
    out.edits.push_back({CaveStampEditKind(e.kind), as<CaveSphereStamp>(e.ball)});
    return out;
}

// ---- columns of air

void CaveNavSource::sampleFloors(int32_t x, int32_t z, std::vector<int64_t>& floors) const {
    struct Column {
        const Density& density;
        PointCm at;
        std::exception_ptr error{};
        static int64_t look(void* host, int64_t y) {
            Column& c = *static_cast<Column*>(host);
            if (c.error) return 0;
            try { return c.density({c.at.x, y, c.at.z}); } catch (...) { c.error = std::current_exception(); }
            return 0;
        }
    } column{density_, {cfg_.originXcm + int64_t(x) * cfg_.columnCm + cfg_.columnCm / 2, 0, cfg_.originZcm + int64_t(z) * cfg_.columnCm + cfg_.columnCm / 2}};
    const int64_t ground = height_(column.at.x, column.at.z);
    const CaveForm form{.seed = caves_.seed, .bottom = caves_.minYcm, .top = caves_.maxYcm, .cell = caves_.cellCm, .tunnel = caves_.tunnelRadiusCm,
                        .chamber = caves_.chamberRadiusCm, .tunnels = int32_t(caves_.tunnelChance), .chambers = int32_t(caves_.chamberChance)};
    const ThreadMemory memory;
    const auto list = nemi_fdg_cave_pieces(form, listOf(entrances_), column.at.x, column.at.z, cfg_.minYcm, cfg_.maxYcm, cfg_.verticalStepCm, cfg_.agentHeightCm,
                                           int32_t(cfg_.maxSpansPerColumn), ground, bool(density_), {Column::look, &column});
    if (column.error) std::rethrow_exception(column.error);
    floors.assign(list.ptr, list.ptr + list.len);
    if (floors.size() > cfg_.maxSpansPerColumn) throw std::length_error("Caverns nav spans budget exceeded");
}

} // namespace nemi::terraweave::caverns
