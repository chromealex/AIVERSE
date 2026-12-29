#include "GlobalGeometryPool.h"
#include "GeometryPoolEligibility.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <mutex>
#include <set>
#include <vector>

namespace nemi::render {

// Pages intentionally have no GPU destructor. The last pooled Model OR
// auxiliary index-span owner explicitly releases the buffer while the
// gfx::Device is still alive. In-flight RHI uses survive backend destruction
// via its deferred device release contract.
struct GeometryPoolPage {
    gfx::BufferHandle buffer;
    PoolRoom room{};
    size_t modelOwners = 0; // spans also own shared_ptr, so use explicit model count
    // Pairs of vertices and triangles that models gave back, to be used in place
    // again. No concurrent RHI calls: owned by poolMutex, with bounded retention.
    std::vector<PoolHole> retired;
    // Default (non-recycling) mode: released pairs that may later become the
    // topmost allocation. They are never reused in place; once their retire
    // fence has completed and they sit exactly at both bump pointers, the
    // pointers are rolled back (LIFO tail reclamation).
    std::vector<PoolHole> tailPending;
    // Auxiliary Strata indices share this exact buffer and the same
    // vertex-from-start / index-from-end free-space invariant.
    std::vector<PoolHole> retiredIndices;
    size_t liveAuxiliarySpans = 0;
    size_t liveAuxiliaryBytes = 0;
    uint64_t recycledAuxiliaryUploads = 0;
    uint64_t recycledUploads = 0;

    size_t occupied() const { return size_t(room.vertices + (room.size - room.triangles)); }
    // Return the topmost released vertex/index pair(s) to the bump pointers.
    // Pairs below a live allocation (or below auxiliary index spans) stay pending.
    void reclaimCompletedTail(uint64_t completed) {
        room.holes = int32_t(retired.size());
        room.waiting = int32_t(tailPending.size());
        room = nemi_fdg_pool_settle(room, fledge::detail::items(std::span(tailPending)), fledge::detail::items(std::span(retired)), completed);
        retired.resize(size_t(room.holes));
        tailPending.resize(size_t(room.waiting));
    }
};
namespace {
std::atomic<bool> poolEnabled{true};
std::mutex poolMutex;
std::map<gfx::Device*, std::vector<std::weak_ptr<GeometryPoolPage>>> pools;
// The room in a page is shared out in engine/fledge/pool_page.fdg.
using fledge::detail::items;
constexpr size_t kMaxRetiredPairsPerPage = 256;
bool recyclingEnabled() {
    static const bool requested = [] {
        const char* value = std::getenv("NEMI_GEOMETRY_POOL_RECYCLE");
        return value && std::strcmp(value, "1") == 0;
    }();
    return requested;
}
// -1 inherits the one-time environment setting; editor/native hosts may
// override it before asset (re)upload without mutating existing pooled data.
std::atomic<int> rigidLodPoolingOverride{-1};
bool rigidLodPoolAllowed() {
    static const bool envEnabled = [] {
        const char* value = std::getenv("NEMI_GEOMETRY_POOL_RIGID_LOD");
        return value && std::strcmp(value, "1") == 0;
    }();
    const int overrideValue = rigidLodPoolingOverride.load(std::memory_order_relaxed);
    return overrideValue < 0 ? envEnabled : overrideValue != 0;
}
int doneHoles(const std::vector<PoolHole>& list, uint64_t completed) { return nemi_fdg_pool_done_count(items(std::span(list)), completed); }

PoolHole takeHole(std::vector<PoolHole>& list, int at) {
    const PoolHole hole = list[size_t(at)];
    list[size_t(at)] = list.back();
    list.pop_back();
    return hole;
}

// Forgets a page that nobody has any more; the caller destroys its buffer outside of the lock.
gfx::BufferHandle orphaned(gfx::Device& dev, const std::shared_ptr<GeometryPoolPage>& page) {
    if (page.use_count() != 1) return {};
    if (const auto it = pools.find(&dev); it != pools.end()) {
        std::erase_if(it->second, [&](const std::weak_ptr<GeometryPoolPage>& weak) {
            const auto live = weak.lock();
            return !live || live.get() == page.get();
        });
        if (it->second.empty()) pools.erase(it);
    }
    return page->buffer;
}
bool disabled() {
    if (const char* safe = std::getenv("NEMI_RENDER_SAFE"); safe && std::string(safe) == "1") return true;
    const char* e = std::getenv("NEMI_GEOMETRY_POOL");
    return !poolEnabled.load(std::memory_order_relaxed) ||
           (e && (std::string(e) == "off" || std::string(e) == "0"));
}
} // namespace
GeometryPoolStats geometryPoolStats(gfx::Device& dev) {
    GeometryPoolStats stats;
    std::lock_guard lock(poolMutex);
    const auto iter = pools.find(&dev);
    if (iter == pools.end()) return stats;
    const uint64_t completed = dev.completedFrameSerial();
    for (const auto& weak : iter->second) {
        const auto page = weak.lock();
        if (!page) continue;
        ++stats.pages;
        stats.allocatedBytes += size_t(page->room.size);
        stats.occupiedBytes += page->occupied();
        stats.liveModels += page->modelOwners;
        stats.retiredPairs += page->retired.size();
        stats.recycledUploads += page->recycledUploads;
        stats.auxiliaryIndexSpans += page->liveAuxiliarySpans;
        stats.auxiliaryIndexBytes += page->liveAuxiliaryBytes;
        stats.retiredAuxiliarySpans += page->retiredIndices.size();
        stats.recycledAuxiliaryUploads += page->recycledAuxiliaryUploads;
        if (completed != 0 && dev.gpuHealthy()) {
            stats.reusablePairs += size_t(doneHoles(page->retired, completed));
            if (recyclingEnabled()) stats.reusableAuxiliarySpans += size_t(doneHoles(page->retiredIndices, completed));
        }
    }
    return stats;
}

GeometryPoolReferencedStats geometryPoolReferencedStats(
        gfx::Device& dev,std::span<const Model* const> models) {
    GeometryPoolReferencedStats result;
    std::set<const Model*> distinctModels;
    std::set<const GeometryPoolPage*> requested;
    for(const Model* model:models) {
        if(!model || !model->geometryPoolPage ||
           !distinctModels.insert(model).second)continue;
        requested.insert(model->geometryPoolPage.get());
    }
    std::set<const GeometryPoolPage*> matched;
    {
        std::lock_guard lock(poolMutex);
        const auto it=pools.find(&dev);
        if(it==pools.end())return {};
        for(const auto& weak:it->second) {
            const auto page=weak.lock();
            if(!page || !requested.contains(page.get()) ||
               !matched.insert(page.get()).second)continue;
            ++result.uniquePages;
            result.allocatedBytes+=size_t(page->room.size);
            result.occupiedBytes+=page->occupied();
        }
    }
    for(const Model* model:distinctModels)
        if(model->geometryPoolPage &&
           matched.contains(model->geometryPoolPage.get()))
            ++result.referenceModels;
    // Count each device page once even when many native hosts share it.
    // The page metadata describes allocator bytes, never driver VRAM.
    return result;
}

GeometryPoolReferencedStats geometryPoolPageReferencedStats(
        gfx::Device& dev,std::span<const GeometryPoolPageReference> references) {
    GeometryPoolReferencedStats result;
    std::map<GeometryPoolPageReference,size_t,std::owner_less<GeometryPoolPageReference>> counts;
    for(const auto& reference:references)
        if(!reference.expired())++counts[reference];
    std::lock_guard lock(poolMutex);
    const auto it=pools.find(&dev);
    if(it==pools.end())return result;
    for(const auto& weak:it->second) {
        const auto page=weak.lock();
        if(!page)continue;
        const auto found=counts.find(GeometryPoolPageReference(page));
        if(found==counts.end())continue;
        ++result.uniquePages;
        result.referenceModels+=found->second;
        result.allocatedBytes+=size_t(page->room.size);
        result.occupiedBytes+=page->occupied();
        counts.erase(found); // each registered page is charged once
    }
    return result;
}

bool globalGeometryPoolingEnabled() { return !disabled(); }
void setGlobalGeometryPoolingEnabled(bool enabled) { poolEnabled.store(enabled, std::memory_order_relaxed); }
bool rigidLodGeometryPoolingEnabled() { return rigidLodPoolAllowed(); }
void setRigidLodGeometryPoolingEnabled(bool enabled) {
    rigidLodPoolingOverride.store(enabled ? 1 : 0, std::memory_order_relaxed);
}

const char* geometryPoolAdmissionName(GeometryPoolAdmissionReason reason) {
    switch (reason) {
    case GeometryPoolAdmissionReason::Eligible: return "eligible for shared geometry upload";
    case GeometryPoolAdmissionReason::Disabled: return "geometry pooling disabled";
    case GeometryPoolAdmissionReason::UnsupportedBackend: return "backend has no compatible shared indexed MDI buffers";
    case GeometryPoolAdmissionReason::EmptyGeometry: return "model has no CPU vertex/index data";
    case GeometryPoolAdmissionReason::DedicatedAsset: return "asset explicitly requests dedicated buffers";
    case GeometryPoolAdmissionReason::UnsafeGeometry: return "model is not rigid geometry-pool eligible";
    case GeometryPoolAdmissionReason::Oversized: return "model exceeds 16 MiB pool upload limit";
    }
    return "unknown geometry pool admission";
}

RigidGeometryPoolBlock rigidGeometryPoolBlock(const Model& model, bool allowRigidLods) {
    if (model.geometry) return RigidGeometryPoolBlock::ClusterGeometry;
    if (!model.skins.empty()) return RigidGeometryPoolBlock::Skin;
    if (!model.clips.empty()) return RigidGeometryPoolBlock::AnimationClips;
    if (!model.variants.empty()) return RigidGeometryPoolBlock::MaterialVariants;
    if (model.morphTex.valid()) return RigidGeometryPoolBlock::MorphTexture;
    std::vector<int32_t> meshes;
    std::vector<PoolCoarser> coarser;
    std::vector<uint8_t> parts;
    meshes.reserve(3 * model.meshes.size());
    for (const MeshDef& mesh : model.meshes) {
        meshes.insert(meshes.end(), {mesh.deformable, int32_t(mesh.lods.size()), int32_t(mesh.primitives.size())});
        for (const ModelLod& level : mesh.lods) coarser.push_back({level.mesh, level.maxPixels});
        for (const Primitive& p : mesh.primitives) parts.push_back(uint8_t((p.morphTargets != 0) | !p.jointPalette.empty() << 1 | !p.variantMaterial.empty() << 2));
    }
    return RigidGeometryPoolBlock(nemi_fdg_pool_blocked(items(std::span(meshes)), items(std::span(coarser)), items(std::span(parts)), allowRigidLods));
}

GeometryPoolAdmission geometryPoolAdmission(gfx::Device& dev, const Model& model) {
    if (disabled()) return {GeometryPoolAdmissionReason::Disabled};
    // PHYSIS/Geometry: dynamic CPU-authored vertices require dedicated GPU buffers.
    if (!model.batching.allowGeometryPool)
        return {GeometryPoolAdmissionReason::DedicatedAsset};
    if (!dev.supportsMultiDrawIndirect() || !dev.canUpdateSharedBuffers())
        return {GeometryPoolAdmissionReason::UnsupportedBackend};
    if (model.vertices.empty() || model.indices.empty())
        return {GeometryPoolAdmissionReason::EmptyGeometry};
    using PoolPolicy = Model::Batching::GeometryPoolPolicy;
    const PoolPolicy policy = model.batching.geometryPoolPolicy;
    if (policy == PoolPolicy::Dedicated)
        return {GeometryPoolAdmissionReason::DedicatedAsset};
    const bool allowRigidLods = policy == PoolPolicy::AllowRigidLods ||
        (policy == PoolPolicy::Inherit && rigidLodPoolAllowed());
    const RigidGeometryPoolBlock block = rigidGeometryPoolBlock(model, allowRigidLods);
    if (block != RigidGeometryPoolBlock::None)
        return {GeometryPoolAdmissionReason::UnsafeGeometry, block};
    if (!nemi_fdg_pool_small_enough(int64_t(model.vertices.size()), sizeof(ModelVertex), int64_t(model.indices.size())))
        return {GeometryPoolAdmissionReason::Oversized};
    return {};
}

bool uploadModelToGeometryPool(gfx::Device& dev, Model& m) {
    // This prediction is the authoritative CPU admission check. GPU buffer
    // creation may still fail, in which case uploadModel uses dedicated VB/IB.
    if (!geometryPoolAdmission(dev, m).eligible()) return false;
    const size_t vertexBytes = m.vertices.size() * sizeof(ModelVertex);
    const size_t indexBytes = m.indices.size() * sizeof(uint32_t);

    std::unique_lock lock(poolMutex);
    auto& pages = pools[&dev];
    std::shared_ptr<GeometryPoolPage> target;
    bool newPage = false;
    int selectedPair = -1;
    const uint64_t fence = dev.gpuHealthy() ? dev.completedFrameSerial() : 0;
    const uint64_t completed = recyclingEnabled() ? fence : 0;
    // Fence-completed topmost releases go back to the bump pointers first.
    if (fence != 0)
        for (const auto& weak : pages)
            if (auto page = weak.lock()) page->reclaimCompletedTail(fence);
    // Try completed, whole vertex/index pairs first. No split/coalescing of
    // mixed geometry allocations: it must never overwrite a live neighbor.
    if (completed != 0) {
        for (auto it = pages.begin(); it != pages.end(); ++it) {
            auto page = it->lock();
            if (!page) continue;
            selectedPair = nemi_fdg_pool_hole(items(std::span(page->retired)), int64_t(vertexBytes), int64_t(indexBytes), completed);
            if (selectedPair >= 0) target = std::move(page);
            if (target) break;
        }
    }
    if (!target) for (auto it = pages.begin(); it != pages.end();) {
        auto page = it->lock();
        if (!page) { it = pages.erase(it); continue; }
        if (!target && nemi_fdg_pool_fits(page->room.vertices, page->room.triangles, int64_t(vertexBytes), int64_t(indexBytes)))
            target = std::move(page);
        ++it;
    }
    if (!target) {
        const int64_t capacity = nemi_fdg_pool_page_size(int64_t(vertexBytes + indexBytes));
        gfx::BufferDesc desc;
        desc.type = gfx::BufferType::Storage; // usable as vertex + index on all RHI backends
        desc.usage = gfx::Usage::Dynamic;
        desc.size = size_t(capacity);
        desc.label = "Nemi global rigid geometry page";
        const gfx::BufferHandle buffer = dev.createBuffer(desc);
        if (!buffer.valid()) return false;
        target = std::make_shared<GeometryPoolPage>();
        target->buffer = buffer;
        target->room.size = target->room.triangles = capacity;
        newPage = true; // publish only after both writes succeed
    }
    // Vertex base is measured in 60-byte vertices; index base in uint32s.
    const bool reusePair = selectedPair >= 0;
    const size_t vbOffset = size_t(reusePair ? target->retired[size_t(selectedPair)].vertex : target->room.vertices);
    const size_t ibOffset = size_t(reusePair ? target->retired[size_t(selectedPair)].triangle : target->room.triangles - int64_t(indexBytes));
    const bool offsetsValid =
        vbOffset / sizeof(ModelVertex) <= std::numeric_limits<uint32_t>::max() &&
        ibOffset / sizeof(uint32_t) <= std::numeric_limits<uint32_t>::max();
    // Failed writes remain outside committed ranges. The first successful
    // copy may occupy an unused slot if the second fails; it is not exposed
    // to any Model and may safely be overwritten by a future upload.
    const bool uploaded = offsetsValid &&
        dev.updateSharedBufferChecked(target->buffer, m.vertices.data(),
                                      vertexBytes, vbOffset) &&
        dev.updateSharedBufferChecked(target->buffer, m.indices.data(),
                                      indexBytes, ibOffset);
    if (!uploaded) {
        if (newPage) {
            const gfx::BufferHandle doomed = target->buffer;
            if (pages.empty()) pools.erase(&dev);
            lock.unlock();
            dev.destroyBuffer(doomed);
        }
        return false;
    }
    // The model owns the *entire* reserved pair, not merely the uploaded
    // prefix. A smaller successor must return the original extents on release,
    // otherwise every recycle generation silently loses the unused tails.
    uint32_t reservedVertices = uint32_t(vertexBytes);
    uint32_t reservedIndices = uint32_t(indexBytes);
    if (reusePair) {
        const PoolHole previous = takeHole(target->retired, selectedPair);
        reservedVertices = uint32_t(previous.vertex_bytes);
        reservedIndices = uint32_t(previous.triangle_bytes);
        ++target->recycledUploads;
    } else {
        target->room.vertices += int64_t(vertexBytes);
        target->room.triangles = int64_t(ibOffset);
    }
    if (newPage) pages.push_back(target);
    m.geometryPoolPage = target;
    m.vb = target->buffer;
    m.ib = target->buffer;
    m.gpuBaseVertex = uint32_t(vbOffset / sizeof(ModelVertex));
    m.gpuFirstIndex = uint32_t(ibOffset / sizeof(uint32_t));
    m.gpuPoolVertexBytes = reservedVertices;
    m.gpuPoolIndexBytes = reservedIndices;
    ++target->modelOwners;
    return true;
}


bool auxiliaryGeometryIndicesValidFor(const GeometryPoolIndexSpan& span,
                                      const Model& source) {
    return span.valid() &&
           span.source == &source &&
           span.sourceRevision == source.geometryRevision &&
           span.page == source.geometryPoolPage &&
           span.buffer == source.ib && span.buffer == source.vb &&
           span.sourceVb == source.vb && span.sourceIb == source.ib &&
           span.sourceBaseVertex == source.gpuBaseVertex &&
           span.sourceFirstIndex == source.gpuFirstIndex &&
           span.reservedBytes >= size_t(span.indexCount) * sizeof(uint32_t);
}

bool uploadAuxiliaryGeometryIndices(gfx::Device& dev, const Model& source,
                                    const uint32_t* indices, size_t count,
                                    GeometryPoolIndexSpan& out) {
    // No caller-provided buffer is replaced in place while the GPU may use it.
    // Never make a second source geometry pool on an admission miss.
    if (out.valid() || out.page || disabled() || !dev.gpuHealthy() ||
        !dev.canUpdateSharedBuffers() || !dev.supportsMultiDrawIndirect() ||
        !indices || !count || !nemi_fdg_pool_small_enough(0, 1, int64_t(count)) ||
        !source.geometryPoolPage || !source.vb.valid() ||
        source.vb != source.ib || !source.geometryRevision ||
        !source.gpuPoolVertexBytes || !source.gpuPoolIndexBytes ||
        source.gpuPoolVertexBytes % sizeof(ModelVertex) ||
        source.gpuBaseVertex > uint32_t(std::numeric_limits<int32_t>::max()))
        return false;
    const size_t sourceVertexCapacity =
        source.gpuPoolVertexBytes / sizeof(ModelVertex);
    if (!nemi_fdg_pool_corners_good(items(std::span(indices, count)), int64_t(sourceVertexCapacity))) return false;
    const size_t bytes = count * sizeof(uint32_t);

    std::lock_guard lock(poolMutex);
    const auto entry = pools.find(&dev);
    if (entry == pools.end()) return false;
    auto page = source.geometryPoolPage;
    // Reject stale page handles and models uploaded using another device.
    if (!page || page->buffer != source.vb) return false;
    bool registered = false;
    for (const auto& weak : entry->second) {
        auto check = weak.lock();
        if (check && check.get() == page.get()) {
            registered = true;
            break;
        }
    }
    if (!registered) return false;

    size_t offset = 0, reserved = bytes;
    const uint64_t completed = recyclingEnabled() && dev.gpuHealthy()
        ? dev.completedFrameSerial() : 0;
    const int recycled = nemi_fdg_pool_hole(items(std::span(page->retiredIndices)), 0, int64_t(bytes), completed);
    if (recycled >= 0) {
        offset = size_t(page->retiredIndices[size_t(recycled)].triangle);
        reserved = size_t(page->retiredIndices[size_t(recycled)].triangle_bytes);
    } else {
        if (!nemi_fdg_pool_fits(page->room.vertices, page->room.triangles, 0, int64_t(bytes))) return false;
        offset = size_t(page->room.triangles) - bytes;
    }
    if (offset % sizeof(uint32_t) ||
        offset / sizeof(uint32_t) > std::numeric_limits<uint32_t>::max() ||
        reserved > std::numeric_limits<uint32_t>::max())
        return false;
    // No page metadata is committed before the checked RHI copy succeeds.
    // Failure leaves the gap or retired span unavailable to new readers.
    if (!dev.updateSharedBufferChecked(page->buffer, indices, bytes, offset))
        return false;
    if (recycled >= 0) {
        takeHole(page->retiredIndices, recycled);
        ++page->recycledAuxiliaryUploads;
    } else {
        page->room.triangles = int64_t(offset);
    }
    ++page->liveAuxiliarySpans;
    page->liveAuxiliaryBytes += reserved;
    out.buffer = page->buffer;
    out.firstIndex = uint32_t(offset / sizeof(uint32_t));
    out.indexCount = uint32_t(count);
    out.reservedBytes = uint32_t(reserved);
    out.source = &source;
    out.sourceRevision = source.geometryRevision;
    out.sourceVb = source.vb;
    out.sourceIb = source.ib;
    out.sourceBaseVertex = source.gpuBaseVertex;
    out.sourceFirstIndex = source.gpuFirstIndex;
    out.page = std::move(page);
    return true;
}

void releaseAuxiliaryGeometryIndices(gfx::Device& dev,
                                     GeometryPoolIndexSpan& span) {
    gfx::BufferHandle orphan{};
    {
        std::lock_guard lock(poolMutex);
        if (!span.page) {
            span = GeometryPoolIndexSpan{};
            return;
        }
        auto page = std::move(span.page);
        if (page->liveAuxiliarySpans) --page->liveAuxiliarySpans;
        if (page->liveAuxiliaryBytes >= span.reservedBytes)
            page->liveAuxiliaryBytes -= span.reservedBytes;
        if (recyclingEnabled() && page->retiredIndices.size() <
                kMaxRetiredPairsPerPage && dev.gpuHealthy()) {
            const uint64_t retire = dev.frameSerial();
            if (retire != 0) {
                page->retiredIndices.push_back({0, int64_t(span.firstIndex) * 4, retire, 0, int64_t(span.reservedBytes)});
            }
        }
        orphan = orphaned(dev, page);
        span = GeometryPoolIndexSpan{};
    }
    // gfx::Device is responsible for retaining in-flight uses of destroyed
    // storage buffers; no page is ever recycled before completedFrameSerial.
    if (orphan.valid()) dev.destroyBuffer(orphan);
}

void releaseModelGeometryPool(gfx::Device& dev, Model& m) {
    // Upload, stats and model teardown share one ownership boundary.
    // Without this lock, two last owners can both observe use_count()==2,
    // reset concurrently and leave the GPU buffer permanently allocated.
    gfx::BufferHandle orphan{};
    {
        std::lock_guard lock(poolMutex);
        if (!m.geometryPoolPage) return;
        const std::shared_ptr<GeometryPoolPage> page =
            std::move(m.geometryPoolPage);
        if (page->modelOwners) --page->modelOwners;
        if (page.use_count() > 1 && recyclingEnabled() &&
            m.gpuPoolVertexBytes && m.gpuPoolIndexBytes &&
            page->retired.size() < kMaxRetiredPairsPerPage) {
            const uint64_t retireFrame = dev.frameSerial();
            if (retireFrame != 0) {
                // Copy byte offsets BEFORE clearing the Model allocation.
                // The new owner must wait for this GPU frame to complete.
                page->retired.push_back({int64_t(m.gpuBaseVertex) * int64_t(sizeof(ModelVertex)), int64_t(m.gpuFirstIndex) * 4, retireFrame,
                    m.gpuPoolVertexBytes, m.gpuPoolIndexBytes});
            }
        } else if (page.use_count() > 1 && !recyclingEnabled() &&
                   m.gpuPoolVertexBytes && m.gpuPoolIndexBytes) {
            // Default mode: never reuse in place, but remember the pair so a
            // later upload can return it to the bump pointers once its
            // retire fence completed and it is the topmost allocation.
            // frameSerial()==0 means no fence info: keep the old behaviour.
            const uint64_t retireFrame = dev.frameSerial();
            if (retireFrame != 0) {
                auto& pending = page->tailPending;
                if (pending.size() >= kMaxRetiredPairsPerPage)
                    pending.erase(pending.begin()); // drop the oldest
                pending.push_back({int64_t(m.gpuBaseVertex) * int64_t(sizeof(ModelVertex)), int64_t(m.gpuFirstIndex) * 4, retireFrame,
                    m.gpuPoolVertexBytes, m.gpuPoolIndexBytes});
            }
        }
        orphan = orphaned(dev, page);
    }
    // Release GPU buffers outside the pool mutex. The expired weak entry
    // has already been retired; a concurrent upload can never reuse it.
    // RHI destroy is responsible for retaining in-flight GPU uses.
    if (orphan.valid()) dev.destroyBuffer(orphan);
    m.gpuBaseVertex = m.gpuFirstIndex = 0;
    m.gpuPoolVertexBytes = m.gpuPoolIndexBytes = 0;
}
} // namespace nemi::render
