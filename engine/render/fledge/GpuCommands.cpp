// C++ side of draw_commands.fdg, draw_hiding.fdg and gpu_owned.fdg: the rows of the owners.
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/depth_levels.h"
#include "engine/compute/shaders/generated/scene_draws.h"
#include "engine/compute/shaders/generated/scene_occlusion.h"
#include "engine/fledge/Call.h"
#include "engine/render/GpuResourceRetirement.h"
#include "engine/render/GpuSceneCulling.h"
#include "engine/render/GpuSceneDrawCommands.h"
#include "engine/render/GpuTwoPassOcclusion.h"
#include <cstdlib>

namespace nemi::render {
namespace {

template<size_t N> fl_arr_long row(const std::array<int64_t, N>& r) { return {const_cast<int64_t*>(r.data()), int64_t(N)}; }
template<class T> fl_arr_u32 words(std::span<const T> v) {
    static_assert(sizeof(T) % 4 == 0);
    return {const_cast<uint32_t*>(reinterpret_cast<const uint32_t*>(v.data())), int64_t(v.size_bytes() / 4)};
}
template<class T> fl_arr_u32 words(const std::vector<T>& v) { return words(std::span<const T>(v)); }
fl_arr_f32 camera(const mat4& m) { return {const_cast<float*>(m.m), 16}; }
void* pass(const compute::Kernel& k) { return const_cast<compute::Kernel*>(&k); }

struct Door : gfx::DeviceDoor {
    explicit Door(const gfx::Device& d) : DeviceDoor(const_cast<gfx::Device&>(d)) {}
    operator void*() { return door(); }
};

} // namespace

// ---- memory of owners

uint64_t GpuOwnedMemoryCounter::saturatingAdd(uint64_t a, uint64_t b) {
    if ((a | b) >> 63) return a > UINT64_MAX - b ? UINT64_MAX : a + b;
    return uint64_t(nemi_fdg_memory_sum(int64_t(a), int64_t(b)));
}

uint64_t GpuOwnedMemoryStats::knownBytes() const { return GpuOwnedMemoryCounter::saturatingAdd(textureKnownBytes, bufferKnownBytes); }

GpuOwnedMemoryStats GpuOwnedMemoryCounter::stats() const {
    Door door(device_);
    std::vector<int32_t> textures = textures_, buffers = buffers_;
    const auto m = nemi_fdg_memory_owned(door, {textures.data(), int64_t(textures.size())}, {buffers.data(), int64_t(buffers.size())});
    GpuOwnedMemoryStats s;
    s.textureKnownBytes = uint64_t(m.texture_bytes), s.bufferKnownBytes = uint64_t(m.buffer_bytes);
    s.textures = size_t(m.textures), s.buffers = size_t(m.buffers);
    s.unknownTextures = size_t(m.unknown_textures), s.unknownBuffers = size_t(m.unknown_buffers);
    s.multiVersionBuffers = size_t(m.many_versions);
    return s;
}

// ---- what the camera sees

bool GpuSceneCulling::dispatch(gfx::Device& device, gfx::BufferHandle scene, uint32_t objectSlots, uint64_t frameIndex, const mat4& viewProj) {
    Door door(device);
    const compute::Kernel seen = compute::scene_draws::seen();
    return nemi_fdg_scene_see(door, row(row_), pass(seen), int32_t(scene.id), objectSlots, int64_t(frameIndex), camera(viewProj));
}

gfx::BufferHandle GpuSceneCulling::visibility(uint64_t frameIndex) const { return {uint32_t(nemi_fdg_scene_seen(row(row_), int64_t(frameIndex)))}; }

GpuOwnedMemoryStats GpuSceneCulling::ownedGpuMemoryStats(const gfx::Device& dev) const {
    GpuOwnedMemoryCounter counter(dev);
    for (size_t i = 1; i < row_.size(); i += 2) counter.buffer({uint32_t(row_[i])});
    return counter.stats();
}

void GpuSceneCulling::release(gfx::Device& device) {
    Door door(device);
    nemi_fdg_scene_release_seen(door, row(row_));
}

// ---- commands that the card writes

bool GpuDrawPolicy::requested(const char* value) { return nemi_fdg_draws_asked(fledge::detail::given(value ? value : "")); }
bool GpuDrawPolicy::enabled(const char* value) { return nemi_fdg_draws_on(fledge::detail::given(value ? value : "")); }

const GpuDrawPolicy& GpuDrawPolicy::current() {
    static const GpuDrawPolicy p{enabled(std::getenv("NEMI_GPU_AUTHORED_DRAWS")), enabled(std::getenv("NEMI_GPU_ICB_LOD")),
                                 enabled(std::getenv("NEMI_GPU_TWO_PASS_HIZ")), requested(std::getenv("NEMI_GPU_AUTHORED_DRAWS"))};
    return p;
}

bool GpuDrawPolicy::available(const gfx::Device& d) const {
    Door door(d);
    return nemi_fdg_draws_available(door, authored, explicitAuthored);
}

bool GpuSceneDrawCommands::prepare(gfx::Device& device, const std::vector<GpuPrimitiveDrawRecord>& records, const mat4& viewProjection,
                                   uint64_t frameSerial, size_t* submissionOut, uint32_t viewportWidth, uint32_t viewportHeight,
                                   std::span<const GpuLodLevel> levels) {
    Door door(device);
    const compute::Kernel choose = compute::scene_draws::choose();
    const int64_t place = nemi_fdg_draws_begin(door, row(owner_), pass(choose), words(records), words(levels), int64_t(frameSerial));
    if (place < 0) return false;
    auto& pool = slots_[frameSerial % slots_.size()];
    if (size_t(place) >= pool.size()) pool.resize(size_t(place) + 1);
    Slot& slot = pool[size_t(place)];
    slot.runs.reset();
    if (slot.lastRecords.size() < records.size()) slot.lastRecords.resize(records.size());
    if (slot.lastLevels.size() < levels.size()) slot.lastLevels.resize(levels.size());
    static const bool compact = GpuDrawPolicy::requested(std::getenv("NEMI_GPU_COMPACT_DRAW_RECORDS"));
    DrawnView view{};
    view.width = int32_t(viewportWidth), view.height = int32_t(viewportHeight), view.compact = compact;
    if (!nemi_fdg_draws_write(door, row(owner_), row(slot.row), words(records), words(slot.lastRecords), words(levels), words(slot.lastLevels),
                              camera(viewProjection), view)) return false;
    if (submissionOut) *submissionOut = size_t(place);
    return true;
}

const GpuSceneDrawCommands::Slot* GpuSceneDrawCommands::find(uint64_t frame, size_t submission) const {
    const auto& pool = slots_[frame % slots_.size()];
    return submission < pool.size() && nemi_fdg_draws_current(row(owner_), int64_t(frame), int64_t(submission)) ? &pool[submission] : nullptr;
}

GpuLodRuns* GpuSceneDrawCommands::lodRuns(uint64_t frame, size_t submission) {
    const Slot* slot = find(frame, submission);
    return slot ? &const_cast<Slot*>(slot)->runs : nullptr;
}

bool GpuSceneDrawCommands::compactedReady(uint64_t frame, size_t submission) const {
    const Slot* slot = find(frame, submission);
    return slot && slot->row[11] && slot->row[8] && slot->row[2] && slot->row[3];
}

gfx::BufferHandle GpuSceneDrawCommands::compacted(uint64_t frame, size_t submission) const {
    const Slot* slot = find(frame, submission);
    return slot ? slot->buffer(2) : gfx::BufferHandle{};
}

gfx::BufferHandle GpuSceneDrawCommands::visibleCount(uint64_t frame, size_t submission) const {
    const Slot* slot = find(frame, submission);
    return slot ? slot->buffer(3) : gfx::BufferHandle{};
}

GpuSceneDrawCommands::UploadStats GpuSceneDrawCommands::uploadStats(uint64_t frame, size_t submission) const {
    const Slot* slot = find(frame, submission);
    return slot ? UploadStats{uint32_t(slot->row[12]), uint32_t(slot->row[13]), size_t(slot->row[14])} : UploadStats{};
}

gfx::BufferHandle GpuSceneDrawCommands::input(uint64_t frame, size_t submission, size_t count) const {
    const Slot* slot = find(frame, submission);
    return slot && size_t(slot->row[8]) == count ? slot->buffer(0) : gfx::BufferHandle{};
}

gfx::BufferHandle GpuSceneDrawCommands::output(uint64_t frame, size_t submission) const {
    const Slot* slot = find(frame, submission);
    return slot && slot->row[8] ? slot->buffer(1) : gfx::BufferHandle{};
}

GpuOwnedMemoryStats GpuSceneDrawCommands::ownedGpuMemoryStats(const gfx::Device& dev) const {
    GpuOwnedMemoryCounter counter(dev);
    for (const auto& pool : slots_)
        for (const Slot& slot : pool)
            for (int i = 0; i < 4; ++i) counter.buffer(slot.buffer(i));
    return counter.stats();
}

void GpuSceneDrawCommands::release(gfx::Device& device) {
    Door door(device);
    for (auto& pool : slots_) {
        for (Slot& slot : pool) {
            if (slot.runs.pipeline.valid()) device.destroyCompute(slot.runs.pipeline);
            nemi_fdg_draws_release_place(door, row(slot.row));
        }
        pool.clear();
    }
    nemi_fdg_draws_release(door, row(owner_));
}

// ---- hidden draws

uint32_t GpuTwoPassOcclusion::packable(size_t count) { return uint32_t(nemi_fdg_hiding_packable(int64_t(count))); }
bool GpuTwoPassOcclusion::packed(uint32_t slot) const { return nemi_fdg_hiding_packed(row(row_), slot) >= 0; }

bool GpuTwoPassOcclusion::drawPacked(gfx::Device& d, gfx::BufferHandle args, uint32_t slot) const {
    const int64_t at = nemi_fdg_hiding_packed(row(row_), slot);
    return at >= 0 && gfx::drawMetalIndirectInstances(d, args, size_t(at), size_t(at) + 32, 32 * 144);
}

bool GpuTwoPassOcclusion::begin(gfx::Device& d, const GpuSceneDrawCommands& commands, size_t submission, size_t count, const mat4& vp,
                                uint32_t width, uint32_t height, std::span<const float> instances) {
    Door door(d);
    const compute::Kernel reduce = compute::depth_levels::farthest(), plain = compute::scene_occlusion::split(),
                          packed = compute::scene_occlusion::splitPacked();
    const uint64_t frame = d.frameSerial();
    HidingPass p{};
    p.frame = int64_t(frame), p.count = int64_t(count);
    p.input = int32_t(commands.input(frame, submission, count).id), p.original = int32_t(commands.output(frame, submission).id);
    p.width = int32_t(width), p.height = int32_t(height);
    return nemi_fdg_hiding_begin(door, row(row_), row(levels_), row(waiting_), pass(reduce), pass(plain), pass(packed),
                                 {cameras_.data(), int64_t(cameras_.size())}, camera(vp), p, fledge::detail::view(instances));
}

gfx::BufferHandle GpuTwoPassOcclusion::early() const { return {uint32_t(nemi_fdg_hiding_early(row(row_)))}; }

GpuTwoPassOcclusion::Debug GpuTwoPassOcclusion::debug() const {
    return {{uint32_t(row_[2])}, {uint32_t(row_[3])}, uint32_t(row_[9]), uint64_t(row_[8])};
}

gfx::BufferHandle GpuTwoPassOcclusion::finish(gfx::Device& d, gfx::TextureHandle depth) {
    Door door(d);
    return {uint32_t(nemi_fdg_hiding_finish(door, row(row_), row(levels_), {cameras_.data(), int64_t(cameras_.size())}, int32_t(depth.id)))};
}

GpuOwnedMemoryStats GpuTwoPassOcclusion::memory(const gfx::Device& d) const {
    GpuOwnedMemoryCounter counter(d);
    counter.buffer({uint32_t(row_[2])}), counter.buffer({uint32_t(row_[3])});
    for (size_t i = 0; i < size_t(levels_[2]); ++i) counter.texture({uint32_t(levels_[3 + i])});
    return counter.stats();
}

void GpuTwoPassOcclusion::releaseAfterIdle(gfx::Device& d) {
    Door door(d);
    nemi_fdg_hiding_release(door, row(row_), row(levels_), row(waiting_));
}

// ---- things that wait for the card

namespace {
constexpr size_t kRow = 5;
// Never destroyed: what a bundle holds may call a device that is gone.
std::vector<std::function<void()>>& orphans() {
    static auto* sink = new std::vector<std::function<void()>>();
    return *sink;
}
int64_t name(const gfx::Device& d) { return int64_t(reinterpret_cast<intptr_t>(&d)); }
} // namespace

void GpuResourceRetirement::enqueue(gfx::Device& device, Kind kind, uint32_t handle, uint64_t bytes, std::function<void()> cleanup) {
    if (!bytes && (kind == Kind::Buffer || kind == Kind::Texture)) {
        Door door(device);
        bytes = uint64_t(nemi_fdg_retired_bytes(door, int32_t(kind), int32_t(handle)));
    }
    rows_.insert(rows_.end(), {name(device), int64_t(device.gpuSubmissionFence()), int64_t(kind), int64_t(handle), int64_t(bytes)});
    cleanups_.push_back(std::move(cleanup));
}

size_t GpuResourceRetirement::releaseReady(gfx::Device& device, uint64_t completed, bool idle) {
    if (rows_.empty()) return 0;
    std::vector<int32_t> ready(cleanups_.size());
    Door door(device);
    ready.resize(size_t(nemi_fdg_retired_release(door, {rows_.data(), int64_t(rows_.size())}, name(device), int64_t(completed), idle,
                                                 {ready.data(), int64_t(ready.size())})));
    std::vector<std::function<void()>> ends;   // called last, for they may retire more
    std::vector<bool> gone(cleanups_.size());
    for (const int32_t i : ready) {
        gone[size_t(i)] = true;
        if (cleanups_[size_t(i)]) ends.push_back(std::move(cleanups_[size_t(i)]));
    }
    size_t kept = 0;
    for (size_t i = 0; i < gone.size(); ++i) {
        if (gone[i]) continue;
        if (kept != i) {
            std::copy_n(rows_.begin() + ptrdiff_t(i * kRow), kRow, rows_.begin() + ptrdiff_t(kept * kRow));
            cleanups_[kept] = std::move(cleanups_[i]);
        }
        ++kept;
    }
    rows_.resize(kept * kRow), cleanups_.resize(kept);
    for (auto& end : ends) end();
    return ready.size();
}

size_t GpuResourceRetirement::collect(gfx::Device& device) {
    if (!device.gpuHealthy()) { abandonDevice(device); return 0; }
    const uint64_t completed = device.gpuCompletedFence();
    return completed ? releaseReady(device, completed, false) : 0;
}

size_t GpuResourceRetirement::drainAfterGpuIdle(gfx::Device& device) {
    if (!device.gpuHealthy()) { abandonDevice(device); return 0; }
    return releaseReady(device, 0, true);
}

size_t GpuResourceRetirement::abandonDevice(gfx::Device& device) {
    size_t n = 0;
    for (size_t i = 0; i < cleanups_.size();) {
        if (rows_[i * kRow] != name(device)) { ++i; continue; }
        if (cleanups_[i]) orphans().push_back(std::move(cleanups_[i])), ++abandonedBundles_;
        else ++abandonedHandles_;
        rows_.erase(rows_.begin() + ptrdiff_t(i * kRow), rows_.begin() + ptrdiff_t((i + 1) * kRow));
        cleanups_.erase(cleanups_.begin() + ptrdiff_t(i));
        ++n;
    }
    return n;
}

void GpuResourceRetirement::abandonAll() {
    for (auto& end : cleanups_) if (end) orphans().push_back(std::move(end));
    rows_.clear(), cleanups_.clear();
}

GpuResourceRetirement::Stats GpuResourceRetirement::stats(const gfx::Device& device) const {
    int64_t n[12];
    nemi_fdg_retired_count({const_cast<int64_t*>(rows_.data()), int64_t(rows_.size())}, name(device), {n, 12});
    Stats s;
    s.pipelines = size_t(n[0]), s.computes = size_t(n[1]), s.buffers = size_t(n[2]), s.textures = size_t(n[3]);
    s.shaders = size_t(n[4]), s.bundles = size_t(n[5]), s.fenced = size_t(n[6]), s.unfenced = size_t(n[7]);
    s.knownPendingBytes = uint64_t(n[8]);
    s.buffersWithoutByteEstimate = size_t(n[9]), s.texturesWithoutByteEstimate = size_t(n[10]), s.bundlesWithoutByteEstimate = size_t(n[11]);
    s.completedFence = device.gpuCompletedFence();
    s.abandonedHandles = abandonedHandles_, s.abandonedBundles = abandonedBundles_;
    return s;
}

} // namespace nemi::render
