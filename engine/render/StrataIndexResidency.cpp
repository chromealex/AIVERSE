// The buffers of the graphics card for the clusters that engine/fledge/strata_room.fdg wants there, and the copies into them.
#include "StrataIndexResidency.h"
#include "engine/fledge/Call.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <utility>

namespace nemi::render::strata {
using namespace fledge::detail;
namespace {
bool fail(std::string* error, const char* why) {
    if (error) *error = why;
    return false;
}
constexpr size_t kMaxBudgetBytes = 64u * 1024u * 1024u;
// Mesh pages: the vertex arena holds full 60-byte records, larger than the
// index arena for the same triangles. Bounded like any fixed GPU arena.
constexpr size_t kMaxVertexBudgetBytes = size_t(1024u) * 1024u * 1024u;
constexpr uint64_t kIndex = sizeof(uint32_t), kVertex = sizeof(ModelVertex);
static_assert(kVertex == 60 && sizeof(ClusterNode) == 28 && sizeof(ClusterBounds) == 24);

fl_arr_long longs(std::vector<int64_t>& list) { return {list.data(), int64_t(list.size())}; }
fl_arr_long longs(int64_t* list, int64_t count) { return {list, count}; }
fl_arr_u8 marks(std::vector<uint8_t>& list) { return {list.data(), int64_t(list.size())}; }

// A mesh page has the triangles of its cluster with numbers in the order of first use. While the model still has them, the page must be
// exactly that; its vertices are vouched for by the sum in the file.
bool matchesFirstUse(std::span<const uint32_t> source, const MeshPage& page) {
    return nemi_fdg_page_first_used(view(source), view(page.indices), int32_t(page.vertices.size()));
}
} // namespace

std::vector<SceneIndexBudgetGrant> apportionSceneIndexBudget(std::vector<SceneIndexBudgetRequest> requests,
                                                             uint64_t sceneBudgetBytes) {
    const size_t count = requests.size();
    std::vector<fl_str> names(count);
    std::vector<uint64_t> roots(count), most(count), bytes(count);
    std::vector<uint32_t> order(count);
    for (size_t i = 0; i < count; ++i) {
        names[i] = given(requests[i].key);
        roots[i] = requests[i].rootBytes;
        most[i] = requests[i].maxBytes;
    }
    const auto list = [&](std::vector<uint64_t>& from) { return fl_arr_u64{from.data(), int64_t(count)}; };
    const ThreadMemory memory;
    nemi_fdg_room_share({names.data(), int64_t(count)}, list(roots), list(most), sceneBudgetBytes, view(order), list(bytes));
    std::vector<SceneIndexBudgetGrant> grants;
    grants.reserve(count);
    for (size_t i = 0; i < count; ++i) grants.push_back({std::move(requests[order[i]].key), bytes[i]});
    return grants;
}

const uint32_t* IndexResidency::source(uint32_t id) const {
    const uint32_t p = room_.primitive[id];
    const auto& g = asset_->primitives[p].geometry;
    return g.indices.empty() ? nullptr : g.indices.data() + g.nodes[id - room_.first[p]].firstIndex;
}

void IndexResidency::clear() {
    diskPages_.reset();
    buffer_ = {};
    vertexBuffer_ = {};
    device_ = nullptr;
    asset_ = nullptr;
    room_ = {};
    meshMode_ = false;
    incremental_ = false;
    uploadBudget_ = 0;
    stats_ = {};
}

bool IndexResidency::initialize(gfx::Device& device, const ModelAsset& asset,
                                size_t budgetBytes, std::string* error,
                                bool preferIncremental, size_t uploadBudgetBytes,
                                std::shared_ptr<DiskIndexPages> diskPages,
                                size_t vertexBudgetBytes) {
    if (error) error->clear();
    if (device_ || asset_ || buffer_.valid())
        return fail(error, "Strata index residency is already initialized");
    if (!device.gpuHealthy() || asset.primitives.empty() ||
        !asset.skipped.empty() || budgetBytes < sizeof(uint32_t) * 3 ||
        budgetBytes > kMaxBudgetBytes)
        return fail(error, "invalid Strata index residency budget or asset");

    Room room;
    uint64_t rootsBytes = 0, all = 0;
    const ThreadMemory memory;
    for (const auto& entry : asset.primitives) {
        const auto& g = entry.geometry;
        if (!complete(g) || all + g.nodes.size() > kMost / 5) return fail(error, "invalid Strata index residency hierarchy");
        const auto begin = uint32_t(all);
        const auto primitive = uint32_t(room.first.size());
        all += g.nodes.size();
        room.first.push_back(begin);
        room.primitive.resize(all, primitive);
        room.tree.resize(all * 5);
        auto* nodes = const_cast<ClusterNode*>(g.nodes.data());
        const auto numbers = int64_t(g.nodes.size() * 7);
        int64_t bytes = 0;
        if (nemi_fdg_room_part({reinterpret_cast<int32_t*>(nodes), numbers}, {reinterpret_cast<float*>(nodes), numbers},
                               {reinterpret_cast<float*>(const_cast<ClusterBounds*>(g.bounds.data())), int64_t(g.bounds.size() * 6)},
                               view(g.roots), int32_t(begin), view(room.tree), &bytes))
            return fail(error, nemi_fdg_error());
        rootsBytes += uint64_t(bytes);
        if (rootsBytes > budgetBytes)
            return fail(error, "pinned Strata roots exceed residency budget");
        for (uint32_t root : g.roots) room.roots.push_back(begin + root);
    }
    room.first.push_back(uint32_t(all));
    room.places.resize(all * 2);
    room.wanted.resize(all);

    const auto refuse = [&](const char* why) {
        clear();
        return fail(error, why);
    };
    device_ = &device;
    asset_ = &asset;
    room_ = std::move(room);
    stats_.budgetBytes = budgetBytes;
    stats_.pinnedRootBytes = rootsBytes;
    const bool useIncremental = preferIncremental &&
        (device.info().backend == gfx::Backend::Metal ||
         device.info().backend == gfx::Backend::Vulkan) &&
        device.canUpdateSharedBuffers();
    if (diskPages && (!useIncremental || !diskPages->valid()))
        return refuse("STRATA disk stream requires ready incremental Metal/Vulkan RHI");
    const bool mesh = diskPages && diskPages->meshPages();
    if (mesh != (vertexBudgetBytes != 0))
        return refuse(mesh ? "STRATA mesh-page archive needs a vertex budget"
                           : "STRATA vertex streaming needs a mesh-page archive");
    if (mesh) {
        if (vertexBudgetBytes < kVertex * 3 || vertexBudgetBytes > kMaxVertexBudgetBytes)
            return refuse("invalid STRATA vertex residency budget");
        for (uint32_t id = 0; id < room_.size(); ++id) {
            const uint32_t p = room_.primitive[id];
            if (!(room_.tree[id * 5 + 4] = diskPages->pageVertices(p, id - room_.first[p])))
                return refuse("STRATA mesh-page archive omits a node");
        }
        uint64_t rootVertexBytes = 0;
        for (uint32_t root : room_.roots) rootVertexBytes += room_.vertices(root) * kVertex;
        if (rootVertexBytes > vertexBudgetBytes)
            return refuse("pinned Strata root vertices exceed vertex budget");
        room_.own.resize(all * 2);
        meshMode_ = true;
        stats_.meshPages = true;
        stats_.vertexBudgetBytes = vertexBudgetBytes;
    }
    diskPages_ = std::move(diskPages);
    uploadBudget_ = uploadBudgetBytes;
    // Neither mode may expose a half-uploaded resident root frontier.
    if (useIncremental ? initializeIncremental(error) : update({}, error)) return true;
    clear();
    return false;
}

// Mesh pages: vertices stream too. The full arena is reserved once; only root contents are transferred now. Vulkan Storage includes INDEX
// and VERTEX usage and uses mapped snapshot-safe versions; Metal Storage updates use ordered GPU blit commands.
bool IndexResidency::initializeIncremental(std::string* error) {
    const uint64_t capacity = stats_.budgetBytes / kIndex, vertexCapacity = stats_.vertexBudgetBytes / kVertex;
    const auto arena = [&](uint64_t bytes, const char* label) {
        gfx::BufferDesc desc{};
        desc.type = gfx::BufferType::Storage;
        desc.usage = gfx::Usage::Dynamic;
        desc.size = size_t(bytes);
        desc.label = label;
        return device_->createBuffer(desc);
    };
    const auto handle = arena(capacity * kIndex, "STRATA incremental indexed page arena");
    if (!handle.valid()) return fail(error, "STRATA incremental GPU arena creation failed");
    gfx::BufferHandle vertexHandle{};
    const auto abandon = [&](const char* why) {
        device_->destroyBuffer(handle);
        if (vertexHandle.valid()) device_->destroyBuffer(vertexHandle);
        if (error && error->empty()) *error = why;
        return false;
    };
    if (meshMode_) {
        vertexHandle = arena(vertexCapacity * kVertex, "STRATA incremental vertex page arena");
        if (!vertexHandle.valid()) return abandon("STRATA vertex arena creation failed");
    }

    uint32_t at = 0, vertexAt = 0;
    const ThreadMemory memory;
    for (uint32_t id : room_.roots) {
        const uint32_t p = room_.primitive[id], node = id - room_.first[p], count = room_.indices(id);
        const uint32_t* bytes = source(id);
        MeshPage page;
        if (meshMode_) {
            if (!diskPages_->readRoot(p, node, page, error) || page.vertices.size() != room_.vertices(id) ||
                !matchesFirstUse({bytes, count}, page))
                return abandon("STRATA pinned mesh root page is invalid");
            const auto vertices = uint32_t(page.vertices.size());
            if (vertices > vertexCapacity - vertexAt ||
                !device_->updateSharedBufferChecked(vertexHandle, page.vertices.data(), vertices * kVertex, vertexAt * kVertex))
                return abandon("STRATA root vertex page upload failed");
            for (uint32_t& index : page.indices) index += vertexAt;
            room_.own[id * 2] = vertexAt;
            room_.own[id * 2 + 1] = vertices;
            vertexAt += vertices;
            bytes = page.indices.data();
        } else if (diskPages_) {
            if (!diskPages_->readRoot(p, node, page.indices, error) || page.indices.size() != count ||
                !std::equal(page.indices.begin(), page.indices.end(), bytes))
                return abandon("STRATA pinned disk root page is invalid");
            bytes = page.indices.data();
        }
        if (count > capacity - at || !device_->updateSharedBufferChecked(handle, bytes, count * kIndex, at * kIndex)) {
            if (error) error->clear();
            return abandon("STRATA incremental root page upload failed");
        }
        room_.places[id * 2] = at;
        room_.places[id * 2 + 1] = count;
        at += count;
    }
    room_.state = copiedAs<int64_t>(nemi_fdg_room_begin(int32_t(at), int32_t(vertexAt)));
    incremental_ = true;
    buffer_ = handle;
    vertexBuffer_ = vertexHandle;
    const auto roots = uint32_t(room_.roots.size());
    stats_.activeVertexBytes = vertexAt * kVertex;
    stats_.vertexArenaBytes = meshMode_ ? vertexCapacity * kVertex : 0;
    stats_.incremental = true;
    stats_.arenaBytes = capacity * kIndex;
    stats_.activeBytes = at * kIndex;
    stats_.residentNodes = roots;
    stats_.uploads = stats_.uploadCalls = roots;
    stats_.uploadedBytes = stats_.gpuTransferBytes = stats_.activeBytes + stats_.activeVertexBytes;
    stats_.generations = 1;
    diskStats();
    return true;
}

void IndexResidency::diskStats() {
    if (!diskPages_) return;
    const auto disk = diskPages_->stats();
    stats_.diskCompletedReads = disk.completedReads;
    stats_.diskBytesRead = disk.bytesRead;
    stats_.diskFailures = disk.failedReads;
    stats_.diskPending = disk.queued;
    stats_.diskReadyBytes = disk.readyBytes;
}

bool IndexResidency::update(const std::vector<IndexDemand>& demands, std::string* error, size_t uploadAllowanceBytes) {
    if (error) error->clear();
    if (!device_ || !asset_ || !device_->gpuHealthy())
        return fail(error, "Strata residency device is unavailable");

    room_.asked.resize(demands.size());
    room_.urgent.resize(demands.size());
    room_.order.resize(demands.size());
    for (size_t i = 0; i < demands.size(); ++i) {
        const IndexDemand& d = demands[i];
        if (d.primitive >= asset_->primitives.size() || d.node >= room_.first[d.primitive + 1] - room_.first[d.primitive])
            return fail(error, "invalid Strata residency demand");
        room_.asked[i] = room_.first[d.primitive] + d.node;
        room_.urgent[i] = d.priority;
    }
    const ThreadMemory memory;
    const int32_t deferred = nemi_fdg_room_want(view(room_.tree), view(room_.roots), view(room_.asked), view(room_.urgent),
                                                int64_t(stats_.budgetBytes), int64_t(stats_.vertexBudgetBytes), view(room_.order),
                                                marks(room_.wanted));
    if (deferred < 0)
        return fail(error, deferred == -1 ? "pinned roots exceed current budget" : "invalid Strata residency demand");
    return incremental_ ? updateIncremental(uint64_t(deferred), error, uploadAllowanceBytes) : updateWhole(uint64_t(deferred), error);
}

bool IndexResidency::updateWhole(uint64_t deferred, std::string* error) {
    auto places = room_.places;
    int64_t counts[4]{};
    if (!nemi_fdg_room_pack(view(room_.tree), marks(room_.wanted), view(places), longs(counts, 4)) && buffer_.valid()) {
        stats_.deferredDemands += deferred;
        return true;
    }
    const auto [there, gone, fresh, words] = counts;
    if (words <= 0 || uint64_t(words) * kIndex > stats_.budgetBytes)
        return fail(error, "Strata residency plan exceeded budget");
    std::vector<uint32_t> packed(static_cast<size_t>(words));
    for (uint32_t id = 0; id < room_.size(); ++id)
        if (const uint32_t count = places[id * 2 + 1]) std::copy_n(source(id), count, packed.data() + places[id * 2]);

    gfx::BufferDesc desc{};
    desc.type = gfx::BufferType::Index;
    desc.usage = gfx::Usage::Immutable;
    desc.size = packed.size() * sizeof(uint32_t);
    desc.data = packed.data();
    desc.label = "STRATA budgeted immutable cluster indices";
    // Full payload upload must succeed before the active handle changes.
    // Backends retain in-flight storage after destroyBuffer; no live bytes
    // are overwritten and a failed allocation preserves the old frontier.
    const gfx::BufferHandle nextBuffer = device_->createBuffer(desc);
    if (!nextBuffer.valid()) {
        ++stats_.failedUploads;
        return fail(error, "STRATA residency RHI index upload failed");
    }
    const gfx::BufferHandle previous = std::exchange(buffer_, nextBuffer);
    room_.places = std::move(places);
    stats_.activeBytes = desc.size;
    stats_.residentNodes = uint32_t(there);
    stats_.evictions += uint64_t(gone);
    stats_.uploads += uint64_t(fresh);
    stats_.deferredDemands += deferred;
    ++stats_.generations;
    if (previous.valid()) device_->destroyBuffer(previous);
    return true;
}

bool IndexResidency::updateIncremental(uint64_t deferred, std::string* error, size_t uploadAllowanceBytes) {
    if (!buffer_.valid() || !device_->canUpdateSharedBuffers())
        return fail(error, "STRATA indexed page upload outside safe RHI epoch");
    if (diskPages_) {
        std::vector<std::pair<uint32_t, uint32_t>> pending;
        for (uint32_t id = 0; id < room_.size(); ++id)
            if (room_.wanted[id] && !room_.places[id * 2 + 1])
                pending.emplace_back(room_.primitive[id], id - room_.first[room_.primitive[id]]);
        diskPages_->retainRequested(pending);
    }

    // Pages of the file that were read. A missing one is asked for and does not hold up the frame.
    struct Pages {
        IndexResidency& of;
        std::map<uint32_t, MeshPage> read;
        int ready(uint32_t id) {
            if (!of.diskPages_ || read.count(id)) return 1;
            const uint32_t p = of.room_.primitive[id], node = id - of.room_.first[p], count = of.room_.indices(id);
            MeshPage page;
            if (!(of.meshMode_ ? of.diskPages_->ready(p, node, page) : of.diskPages_->ready(p, node, page.indices))) {
                static_cast<void>(of.diskPages_->request(p, node));
                return 0;
            }
            // The CPU index payload may be discarded after load; then only the archive checksum vouches for a page.
            const uint32_t* source = of.source(id);
            if (page.indices.size() != count || page.vertices.size() != (of.meshMode_ ? of.room_.vertices(id) : 0) ||
                (source && !(of.meshMode_ ? matchesFirstUse({source, count}, page)
                                          : std::equal(page.indices.begin(), page.indices.end(), source))))
                return 2;
            read.emplace(id, std::move(page));
            return 1;
        }
    } pages{*this, {}};

    // Work against drafts: a failed upload MUST retain the live offsets and old GPU renderable frontier, even if earlier fresh-slot writes
    // succeeded. Retired ranges come back only when the card has finished their frame.
    auto places = room_.places, own = room_.own;
    std::vector<uint32_t> jobs(room_.size());
    int64_t counts[10]{};
    const size_t allowed = std::min(uploadBudget_ ? uploadBudget_ : SIZE_MAX, uploadAllowanceBytes);
    const StrataRoom ask{int64_t(std::min<uint64_t>(allowed, INT64_MAX)), int64_t(device_->frameSerial()),
                         int64_t(device_->completedFrameSerial()), int32_t(stats_.budgetBytes / kIndex),
                         int32_t(stats_.vertexBudgetBytes / kVertex)};
    auto state = copiedAs<int64_t>(nemi_fdg_room_plan(
        view(room_.tree), view(room_.order), marks(room_.wanted), ask, longs(room_.state),
        {[](void* x, int32_t id) -> int32_t { return static_cast<Pages*>(x)->ready(uint32_t(id)); }, &pages}, view(places), view(own),
        view(jobs), longs(counts, 10)));
    const auto [end, evicted, bandwidth, fences, disk, bytes, count, active, activeVertices, there] = counts;
    if (end == 1) { // an unknown serial can never be proven completed
        ++stats_.fenceReuseDeferrals;
        stats_.deferredDemands += deferred + 1;
        return true;
    }
    if (end == 2)
        return fail(error, meshMode_ ? "STRATA mesh page differs from retained CPU hierarchy"
                                     : "STRATA disk page differs from retained CPU source");
    jobs.resize(size_t(count));

    // Only newly allocated, non-overlapping pages are written. No pointer
    // referenced by the current or previous draw can be modified in place.
    // A rejected update can leave bytes in UNUSED ranges but never publishes
    // their addresses as drawable geometry.
    for (const uint32_t id : jobs) {
        const uint32_t* indices = diskPages_ ? nullptr : source(id);
        if (diskPages_) {
            MeshPage& page = pages.read.at(id);
            if (meshMode_) { // vertices first: the indices of this page only point to records of the same transaction
                const size_t size = page.vertices.size() * kVertex;
                if (!device_->updateSharedBufferChecked(vertexBuffer_, page.vertices.data(), size, own[id * 2] * kVertex)) {
                    ++stats_.failedUploads;
                    return fail(error, "STRATA incremental vertex page upload rejected by RHI");
                }
                stats_.gpuTransferBytes += size;
                for (uint32_t& index : page.indices) index += own[id * 2];
            }
            indices = page.indices.data();
        }
        const size_t size = room_.indices(id) * kIndex;
        if (!device_->updateSharedBufferChecked(buffer_, indices, size, places[id * 2] * kIndex)) {
            ++stats_.failedUploads;
            return fail(error, "STRATA incremental page upload rejected by RHI");
        }
        stats_.gpuTransferBytes += size;
    }
    room_.places = std::move(places);
    room_.own = std::move(own);
    room_.state = std::move(state);
    // Only after all GPU writes and the residency table are published can
    // verified disk pages be removed from the bounded staging cache.
    if (diskPages_)
        for (const uint32_t id : jobs) diskPages_->consume(room_.primitive[id], id - room_.first[room_.primitive[id]]);

    stats_.activeBytes = uint64_t(active);
    stats_.activeVertexBytes = uint64_t(activeVertices);
    stats_.residentNodes = uint32_t(there);
    stats_.evictions += uint64_t(evicted);
    stats_.uploads += uint64_t(count);
    stats_.uploadedBytes += uint64_t(bytes);
    stats_.uploadCalls += uint64_t(count);
    stats_.uploadBudgetDeferrals += uint64_t(bandwidth);
    stats_.fenceReuseDeferrals += uint64_t(fences);
    stats_.deferredDemands += deferred + uint64_t(bandwidth + fences + disk);
    diskStats();
    // No generation increment: the exact GPU RHI buffer HANDLE is stable.
    // Vulkan may internally version the mapped storage for GPU safety.
    return true;
}

IndexSpan IndexResidency::span(uint32_t primitive, uint32_t node) const {
    if (!valid() || primitive >= asset_->primitives.size() || node >= room_.first[primitive + 1] - room_.first[primitive]) return {};
    const size_t at = size_t(room_.first[primitive] + node) * 2;
    return {room_.places[at], room_.places[at + 1]};
}

VertexSpan IndexResidency::vertexSpan(uint32_t primitive, uint32_t node) const {
    if (!meshMode_ || !valid() || primitive >= asset_->primitives.size() ||
        node >= room_.first[primitive + 1] - room_.first[primitive]) return {};
    const size_t at = size_t(room_.first[primitive] + node) * 2;
    return {room_.own[at], room_.own[at + 1]};
}

void IndexResidency::shutdown(gfx::Device& device) {
    if (device_ && device_ != &device) return;
    if (buffer_.valid()) device.destroyBuffer(buffer_);
    if (vertexBuffer_.valid()) device.destroyBuffer(vertexBuffer_);
    clear();
}
} // namespace nemi::render::strata
