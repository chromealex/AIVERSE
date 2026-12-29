// Calls luma_send.fdg and shadow_packet.fdg for LumaWeave{TextureRetirement,ShadowGpuPacket,ShadowGpuUpload,ShadowDiagnostics,PagedGeometryUpload}.h.
#include "LampMaps.h"
#include "engine/render/LumaWeavePagedGeometryUpload.h"
#include "engine/render/LumaWeaveShadowDiagnostics.h"
#include "engine/render/LumaWeaveTextureRetirement.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include <algorithm>
#include <bit>
#include <optional>

namespace nemi::render {
using namespace fledge::detail;

namespace {
int64_t most(uint64_t n) { return int64_t(std::min<uint64_t>(n, INT64_MAX)); }
int32_t id(auto handle) { return int32_t(handle.id); }
template<class Array, class T> Array listAs(const std::vector<T>& from) {
    static_assert(sizeof(T) == sizeof(*Array{}.ptr));
    return {reinterpret_cast<decltype(Array{}.ptr)>(const_cast<T*>(from.data())), int64_t(from.size())};
}
template<class T> fl_arr_u8 bytes(const T* from, size_t count) { return {reinterpret_cast<uint8_t*>(const_cast<T*>(from)), int64_t(count * sizeof(T))}; }
template<class T> fl_arr_int words(const std::vector<T>& from) { return {reinterpret_cast<int32_t*>(const_cast<T*>(from.data())), int64_t(from.size() * sizeof(T) / 4)}; }
} // namespace

// ---- pictures that wait

size_t LumaWeaveTextureRetirement::free(uint64_t completedFence, std::array<gfx::TextureHandle, kMaxPending>& gone) {
    const auto n = size_t(nemi_fdg_luma_freed(items(std::span(textures_)), items(std::span(fences_)), int32_t(count_), most(completedFence), items(std::span(gone))));
    count_ -= n;
    return n;
}
void LumaWeaveGraphicsUseGate::markUsed(uint64_t submittedFence) { used_ = nemi_fdg_luma_used(used_, most(submittedFence)); }

// ---- the packet with the maps of lamps

static_assert(sizeof(ShadowVisibilityStamp) == sizeof(ShadowStamp) && offsetof(ShadowVisibilityStamp, sourceRevision) == offsetof(ShadowStamp, source));
static_assert(sizeof(LumaShadowSourcePolicy) == sizeof(ShadowPolicy) && offsetof(LumaShadowSourcePolicy, mode) == offsetof(ShadowPolicy, mode));
static_assert(sizeof(LocalShadowSampleUniforms) == 26 * sizeof(vec4) && sizeof(LumaVsmGpuSource) == sizeof(ShadowRow));

namespace {
template<class T> fl_arr_vec4 rows(std::vector<T>& from) { return {reinterpret_cast<vec4*>(from.data()), int64_t(from.size() * sizeof(T) / sizeof(vec4))}; }
fl_arr_ivec4 rows(LumaVsmGpuHeader& h) { return {reinterpret_cast<ivec4*>(&h), 3}; }
} // namespace

bool LumaVsmGpuPacket::matches(const LumaGpuInputPacket& p, uint64_t geometry, uint64_t fence) const {
    if (!stamp.valid() || stamp.sourceRevision != p.sourceRevision || stamp.geometryRevision != geometry || stamp.frameFence != fence ||
        clusterGeneration != p.clusterGeneration || !binding.valid() || binding.split() || binding.frameFence != fence)
        return false;
    const GivenLampMaps live(binding.frame);
    const ThreadMemory memory;
    return nemi_fdg_shadow_packet_fits(listAs<fl_arr_LumaRow>(p.lights), listAs<fl_arr_ShadowPolicy>(p.shadowSources), items(std::span(live.maps)), layout(binding), value(stamp),
                                       rows(const_cast<LumaVsmGpuHeader&>(header)), listAs<fl_arr_ShadowRow>(sources), rows(const_cast<std::vector<LocalShadowSampleUniforms>&>(maps)));
}

std::vector<uint8_t> LumaVsmGpuPacket::serialize() const {
    std::vector<uint8_t> data;
    if (bytes() > kLumaVsmMaxPacketBytes || sources.empty() || maps.empty()) return data;
    data.reserve(bytes());
    const auto add = [&](const auto* from, size_t n) { data.insert(data.end(), reinterpret_cast<const uint8_t*>(from), reinterpret_cast<const uint8_t*>(from + n)); };
    add(&header, 1), add(sources.data(), sources.size()), add(maps.data(), maps.size());
    return data;
}

bool packLumaVsmGpuPacket(const LumaWeaveRegistry& certifiedSources, const LumaGpuInputPacket& current, const LocalShadowRasterBank::Binding& binding,
                          const LocalShadowProjectionSet& projections, ShadowVisibilityStamp stamp, LumaVsmGpuPacket& out) {
    out = {};
    const auto& lamps = certifiedSources.lights();
    const size_t n = current.lights.size();
    if (!stamp.valid() || certifiedSources.revision() != stamp.sourceRevision || current.sourceRevision != stamp.sourceRevision || !current.clusterGeneration ||
        !binding.valid() || binding.split() || binding.frameFence != stamp.frameFence || binding.frame.maps != projections.frame.maps || !projections.valid() ||
        n != lamps.size() || current.shadowSources.size() != n || n > LumaWeaveRegistry::kMaxSources)
        return false;
    try {
        LumaVsmGpuPacket next;
        next.stamp = stamp, next.clusterGeneration = current.clusterGeneration, next.binding = binding;
        next.sources.resize(n), next.maps.resize(size_t(kLocalShadowLayers));
        const GivenLampMaps now(projections);
        int32_t count;
        {
            const ThreadMemory memory;
            count = nemi_fdg_shadow_packet_make(listAs<fl_arr_SceneLamp>(lamps), listAs<fl_arr_LumaRow>(current.lights), listAs<fl_arr_ShadowPolicy>(current.shadowSources),
                                                items(std::span(now.maps)), items(std::span(now.views)), layout(binding), value(stamp), rows(next.header),
                                                listAs<fl_arr_ShadowRow>(next.sources), rows(next.maps));
        }
        if (count < 0) return false;
        next.maps.resize(size_t(count));
        if (!next.matches(current, stamp.geometryRevision, stamp.frameFence)) return false;
        out = std::move(next);
        return true;
    } catch (...) {
        return false;
    }
}

// ---- its way to the card

namespace {
struct Room { // LumaVsmGpuUpload asks the ledger of the device
    std::shared_ptr<gfx::GpuAllocationBudget>& budget;
    gfx::Device& device;
    template<class Function> operator Function() const {
        return {[](void* p, int64_t bytes, bool take) -> bool {
                    auto& r = *static_cast<Room*>(p);
                    if (take) {
                        if (!r.budget) r.budget = r.device.acquireGpuAllocationBudget();
                        return r.budget && r.budget->reserve(size_t(bytes));
                    }
                    if (r.budget) r.budget->retire(size_t(bytes), 0);
                    return true;
                },
                const_cast<Room*>(this)};
    }
};
} // namespace

bool LumaVsmGpuUpload::publish(gfx::Device& d, const LumaVsmGpuPacket& packet, const LumaGpuInputPacket& sources, uint64_t geometry, bool diagnostics) {
    current_ = {};
    const uint64_t fence = d.gpuSubmissionFence();
    gfx::DeviceDoor door(d);
    if ((device_ && device_ != &d) || !nemi_fdg_shadow_maps_can(door.door(), most(lastFence_)) || !packet.matches(sources, geometry, fence)) return false;
    collect(d);
    const auto& b = packet.binding;
    ShadowSent sent;
    try {
        const ThreadMemory memory;
        sent = nemi_fdg_shadow_maps_send(door.door(), items(std::span(slots_)), Room{budget_, d}, id(b.atlas), id(b.table), b.layout.width(), b.layout.height(), kLocalShadowTiles,
                                         bytes(sources.cells.data(), sources.cells.size()), bytes(sources.candidateIndices.data(), sources.candidateIndices.size()),
                                         bytes(&packet.header, 1), bytes(packet.sources.data(), packet.sources.size()), bytes(packet.maps.data(), packet.maps.size()), diagnostics);
    } catch (...) {
        return false;
    }
    if (sent.begun) device_ = &d;
    if (sent.made) lastFence_ = fence;
    if (!sent.buffer) return false;
    current_ = {{uint32_t(sent.buffer)}, b.atlas, b.table, packet.stamp, packet.clusterGeneration, uint32_t(packet.sources.size()), uint32_t(packet.maps.size()),
                packet.bytes(), uint32_t(sent.words), uint32_t(sent.counts)};
    return true;
}
void LumaVsmGpuUpload::collect(gfx::Device& d) {
    if (device_ != &d) return;
    gfx::DeviceDoor door(d);
    if (nemi_fdg_shadow_maps_collect(door.door(), items(std::span(slots_)), Room{budget_, d}, most(d.gpuCompletedFence()), id(current_.sidecar))) current_ = {};
}
bool LumaVsmGpuUpload::canRelease() const {
    return !device_ || nemi_fdg_shadow_maps_free(items(std::span(const_cast<std::array<int64_t, kSlots * 3>&>(slots_))), most(device_->gpuCompletedFence()));
}
bool LumaVsmGpuUpload::shutdown() {
    if (!canRelease()) return false;
    if (device_) collect(*device_);
    current_ = {}, budget_.reset(), device_ = nullptr, lastFence_ = 0;
    return true;
}

// ---- what the shader counts

static_assert(sizeof(LumaVsmCounterReport) == sizeof(ShadowCounts) && offsetof(LumaVsmCounterReport, counters) == offsetof(ShadowCounts, hits) &&
              offsetof(LumaVsmCounterReport, available) == offsetof(ShadowCounts, known));

struct LumaVsmCounterReadbacks::Waiting {
    gfx::DeviceDoor door;
    std::array<int64_t, 3> tickets{};
    std::array<LumaVsmCounterReport, 3> reports{};
    explicit Waiting(gfx::Device& d) : door(d) {}
};
LumaVsmCounterReadbacks::LumaVsmCounterReadbacks() = default;
LumaVsmCounterReadbacks::~LumaVsmCounterReadbacks() = default;
LumaVsmCounterReadbacks::LumaVsmCounterReadbacks(LumaVsmCounterReadbacks&&) noexcept = default;
LumaVsmCounterReadbacks& LumaVsmCounterReadbacks::operator=(LumaVsmCounterReadbacks&&) noexcept = default;

bool LumaVsmCounterReadbacks::queue(gfx::Device& d, const LumaVsmGpuBinding& binding, uint64_t serial, uint64_t maxEvaluations) {
    collect(d);
    if (!binding.valid()) return false;
    if (!waiting_ || &waiting_->door.device() != &d) waiting_ = std::make_unique<Waiting>(d);
    LumaVsmCounterReport report;
    report.stamp = binding.stamp, report.serial = serial, report.maximumEvaluations = maxEvaluations;
    auto& w = *waiting_;
    const int how = nemi_fdg_shadow_counts_ask(w.door.door(), items(std::span(w.tickets)), items(std::span(w.reports)), id(binding.sidecar), int32_t(binding.counterWord), value(report));
    dropped_ += how == 2;
    return how == 1;
}
void LumaVsmCounterReadbacks::collect(const gfx::Device& d) {
    if (!waiting_) return;
    auto& w = *waiting_;
    const ThreadMemory memory;
    nemi_fdg_shadow_counts_collect(w.door.door(), items(std::span(w.tickets)), items(std::span(w.reports)), items(std::span(&latest_, 1)), most(d.gpuCompletedFence()));
}
void LumaVsmCounterReadbacks::clear() { waiting_.reset(), latest_ = {}, dropped_ = 0; }

// ---- the tree of triangles

namespace {
constexpr int32_t kMostTris = int32_t(GiGpuBvh::kMaxPagedTriangles), kMostNodes = int32_t(LumaGpuAlphaPacket::kMaxPhysicalNodes);
bool drawsHere(gfx::Device& d) { return d.info().backend == gfx::Backend::Metal || d.info().backend == gfx::Backend::Vulkan; }
void follow(GiGpuBvh& tree, std::span<const GiGpuBvhNode> more) { tree.nodes.insert(tree.nodes.end(), more.begin(), more.end()); }
struct Still { // a const function of the caller, false if it throws
    const std::function<bool()>& ask;
    template<class Function> operator Function() const {
        return {[](void* p) -> bool {
                    const auto& f = static_cast<const Still*>(p)->ask;
                    try {
                        return !f || f();
                    } catch (...) {
                        return false;
                    }
                },
                const_cast<Still*>(this)};
    }
};
struct Encode {
    void* user;
    bool (*encode)(void*, int32_t, int32_t, int32_t);
    template<class Function> operator Function() const {
        return {[](void* p, int32_t tri, int32_t node, int32_t status) -> bool {
                    const auto& e = *static_cast<const Encode*>(p);
                    try {
                        return e.encode(e.user, tri, node, status);
                    } catch (...) {
                        return false;
                    }
                },
                const_cast<Encode*>(this)};
    }
};
} // namespace

size_t LumaWeavePagedGeometryUpload::residentCapacityBytes() const noexcept { return size_t(nemi_fdg_paged_room(items(std::span(const_cast<std::array<Slot, 2>&>(slots_))))); }

bool LumaWeavePagedGeometryUpload::publish(gfx::Device& dev, const GiGpuBvh& bvh) {
    return giValidateGpuBvh(bvh, GiGpuBvh::kMaxPagedTriangles).valid && publishPhysical(dev, bvh);
}
bool LumaWeavePagedGeometryUpload::publishAlpha(gfx::Device& dev, LumaGpuAlphaPacket&& alpha) {
    if (alpha.tail_.empty() || alpha.bvh_.triangles.empty() || alpha.bvh_.nodes.empty()) return false;
    try {
        GiGpuBvh all = std::move(alpha.bvh_);
        follow(all, alpha.tail_);
        return publishPhysical(dev, all);
    } catch (const std::exception&) {
        return false;
    }
}
bool LumaWeavePagedGeometryUpload::publishRelief(gfx::Device& dev, LumaGpuReliefPacket&& relief) {
    if (!drawsHere(dev) || relief.nodes_.empty() || relief.nodes_[0].meta[0] != LumaGpuReliefPacket::kMagic || relief.bvh_.triangles.empty() || relief.bvh_.nodes.empty())
        return false;
    try {
        GiGpuBvh all = std::move(relief.bvh_);
        follow(all, relief.nodes_);
        return publishPhysical(dev, all);
    } catch (const std::exception&) {
        return false;
    }
}
bool LumaWeavePagedGeometryUpload::publishTerrainRelief(gfx::Device& dev, const LumaGpuTerrainReliefNativePacket& terrain, uint64_t sceneToken, uint64_t revision) {
    if (terrain.fixed() || terrain.logicalNodes() == 0 || terrain.triangleCount() != terrain.triangles().size() || !drawsHere(dev) ||
        !terrain.current(dev, sceneToken, revision) || !giValidateGpuBvh(terrain.geometry_, GiGpuBvh::kMaxPagedTriangles).valid)
        return false;
    try {
        GiGpuBvh all = terrain.geometry_;
        follow(all, terrain.nodes_);
        return publishPhysical(dev, all, [&] { return terrain.current(dev, sceneToken, revision); });
    } catch (const std::exception&) {
        return false;
    }
}

bool LumaWeavePagedGeometryUpload::publishPhysical(gfx::Device& dev, const GiGpuBvh& bvh, const std::function<bool()>& current) {
    static_assert(sizeof(Slot) == sizeof(PagedSlot) && offsetof(Slot, gpuRefit) == offsetof(PagedSlot, gpu) && offsetof(Slot, status) == offsetof(PagedSlot, state));
    static_assert(sizeof(Stats) == sizeof(PagedStats) && offsetof(Stats, gpuRefit) == offsetof(PagedStats, gpu) && offsetof(Stats, residentCapacityBytes) == offsetof(PagedStats, room));
    if ((device_ && device_ != &dev) || bvh.triangles.size() > size_t(kMostTris) || bvh.nodes.size() > size_t(kMostNodes)) return false;
    auto& next = packets_[active_ == 0 ? 1 : 0];
    int how;
    try {
        next.triangles.reserve(bvh.triangles.size()), next.nodes.reserve(bvh.nodes.size()); // so that keeping the new ones cannot fail after they were sent
        gfx::DeviceDoor door(dev);
        const ThreadMemory memory;
        how = nemi_fdg_paged_send(door.door(), items(std::span(slots_)), {&active_, 1}, items(std::span(&stats_, 1)), words(bvh.triangles), words(bvh.nodes), words(packets_[0].triangles),
                                  words(packets_[0].nodes), words(packets_[1].triangles), words(packets_[1].nodes), kMostTris, kMostNodes, Still{current});
    } catch (const std::exception&) {
        return false;
    }
    if (slots_[0].tri.valid() || slots_[1].tri.valid()) device_ = &dev;
    if (how == 2) next = bvh;
    return how != 0;
}
bool LumaWeavePagedGeometryUpload::publishMade(gfx::Device& dev, size_t triangles, size_t nodes, size_t extraNodes, void* user, bool (*encode)(void*, int32_t, int32_t, int32_t)) {
    if (device_ && device_ != &dev) return false;
    const size_t next = active_ == 0 ? 1 : 0;
    gfx::DeviceDoor door(dev);
    bool ok;
    {
        const ThreadMemory memory;
        ok = nemi_fdg_paged_make(door.door(), items(std::span(slots_)), {&active_, 1}, items(std::span(&stats_, 1)), most(triangles), most(nodes), most(extraNodes), kMostTris, kMostNodes,
                                 Encode{user, encode});
    }
    if (slots_[0].tri.valid() || slots_[1].tri.valid()) device_ = &dev;
    if (!slots_[next].valid) packets_[next] = {}; // kernels wrote over it
    return ok;
}
void LumaWeavePagedGeometryUpload::markRead(gfx::Device& dev) noexcept {
    if (!ready() || device_ != &dev) return;
    gfx::DeviceDoor door(dev);
    nemi_fdg_paged_read(door.door(), items(std::span(slots_)), active_);
}
bool LumaWeavePagedGeometryUpload::shutdown() {
    if (device_) {
        gfx::DeviceDoor door(*device_);
        const ThreadMemory memory;
        if (!nemi_fdg_paged_stop(door.door(), items(std::span(slots_)))) return false;
    }
    slots_ = {}, packets_ = {}, device_ = nullptr, active_ = -1, stats_ = {};
    return true;
}

} // namespace nemi::render
