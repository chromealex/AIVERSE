#include "engine/gfx/VirtualTextureFeedback.h"
#include "engine/gfx/VirtualTextureArchiveManifest.h"
#include "engine/gfx/VirtualTexturePageTable.h"
#include "engine/gfx/VirtualTexturePhysicalMips.h"
#include "engine/gfx/VirtualTexturePrefetchWrap.h"
#include "engine/gfx/TextureMipResidency.h"
#include "engine/fledge/Call.h"
#include <array>
#include <bit>
#include <cstdio>
#include <limits>

namespace nemi::gfx {
using namespace fledge::detail;

namespace {

constexpr size_t kChanges = 512;

// Of the page that a key of virtual_pages.fdg stands for.
VirtualPageKey keyOf(int64_t key) {
    return {int(key >> 56), int(key & 0xFFFFF), int(key >> 20 & 0xFFFFF), int(key >> 40 & 0xFFFF)};
}

Items items(const std::vector<VirtualTextureVisibleRegion>& regions) {
    static_assert(sizeof(VirtualTextureVisibleRegion) == sizeof(Region) && offsetof(VirtualTextureVisibleRegion, priority) == offsetof(Region, priority) &&
                  offsetof(VirtualTextureVisibleRegion, desiredMip) == offsetof(Region, level));
    return fledge::detail::items(std::span(regions));
}

int limit(size_t n) { return int(std::min(n, kMost)); }

} // namespace

// ---- pages

struct VirtualTexturePageCache::Memory {
    fl_arr_long head;
    fl_arr_PageSlot slots;
    fl_arr_int index;
    fl_arr_long changes;

    // Fledge writes to it only in the functions that change something.
    explicit Memory(const VirtualTexturePageCache& p)
        : head{const_cast<int64_t*>(p.head_.data()), int64_t(p.head_.size())},
          slots{reinterpret_cast<::PageSlot*>(const_cast<Slot*>(p.slots_.data())), int64_t(p.slots_.size())},
          index{const_cast<int32_t*>(p.index_.data()), int64_t(p.index_.size())},
          changes{const_cast<int64_t*>(p.changes_.data()), int64_t(p.changes_.size())} {
        static_assert(sizeof(Slot) == sizeof(::PageSlot) && offsetof(Slot, lastUsed) == offsetof(::PageSlot, used) &&
                      offsetof(Slot, ready) == offsetof(::PageSlot, ready) && offsetof(Slot, pinned) == offsetof(::PageSlot, pinned));
    }
};

bool VirtualTexturePageCache::initialize(int tilesX, int tilesY, int mipLevels, int virtualLayers, int physicalSlots) {
    clear();
    if (tilesX < 1 || tilesY < 1 || tilesX > (1 << 20) || tilesY > (1 << 20) || mipLevels < 1 || mipLevels > 30 || virtualLayers < 1 ||
        virtualLayers > (1 << 16) || physicalSlots < 1 || physicalSlots > (1 << 16)) return false;
    head_[0] = tilesX;
    head_[1] = tilesY;
    head_[2] = mipLevels;
    head_[3] = virtualLayers;
    slots_.assign(size_t(physicalSlots), {});
    index_.assign(std::bit_ceil(size_t(physicalSlots) * 2), 0);
    changes_.assign(kChanges, 0);
    return true;
}

void VirtualTexturePageCache::clear() {
    slots_.clear();
    index_.clear();
    const Memory m(*this);
    nemi_fdg_pages_clear(m.head, m.slots, m.index, m.changes);
}

VirtualPageAllocation VirtualTexturePageCache::reserve(VirtualPageKey key, bool pin) {
    const Memory m(*this);
    const Allocation a = nemi_fdg_pages_reserve(m.head, m.slots, m.index, m.changes, key.mip, key.x, key.y, key.layer, pin);
    if (a.slot < 0) return {};
    return {a.slot, uint64_t(a.generation), a.ready, a.upload};
}

bool VirtualTexturePageCache::complete(VirtualPageKey key, VirtualPageAllocation a, bool ok) {
    const Memory m(*this);
    return nemi_fdg_pages_complete(m.head, m.slots, m.index, m.changes, key.mip, key.x, key.y, key.layer, a.physicalSlice, int64_t(a.generation), ok);
}

bool VirtualTexturePageCache::mark(VirtualPageKey key, int what) {
    const Memory m(*this);
    return nemi_fdg_pages_mark(m.head, m.slots, m.index, m.changes, key.mip, key.x, key.y, key.layer, what);
}

bool VirtualTexturePageCache::touch(VirtualPageKey key) { return mark(key, 0); }
bool VirtualTexturePageCache::pin(VirtualPageKey key, bool pinned) { return mark(key, pinned ? 1 : 2); }
bool VirtualTexturePageCache::evict(VirtualPageKey key) { return mark(key, 3); }

VirtualPageAllocation VirtualTexturePageCache::resolve(VirtualPageKey key) const {
    const int slot = nemi_fdg_pages_resolve({reinterpret_cast<::PageSlot*>(const_cast<Slot*>(slots_.data())), int64_t(slots_.size())},
                                            {const_cast<int32_t*>(index_.data()), int64_t(index_.size())}, key.mip, key.x, key.y, key.layer);
    if (slot < 0) return {};
    return {slot, uint64_t(slots_[size_t(slot)].generation), true, false};
}

VirtualPageAllocation VirtualTexturePageCache::resolveWithCoarseFallback(VirtualPageKey key) const {
    const Memory m(*this);
    const int slot = nemi_fdg_pages_resolve_up(m.head, m.slots, m.index, key.mip, key.x, key.y, key.layer);
    if (slot < 0) return {};
    return {slot, uint64_t(slots_[size_t(slot)].generation), true, false};
}

bool VirtualTexturePageCache::mappingChangesSince(uint64_t revision, std::vector<VirtualPageKey>& output, size_t maxKeys) const {
    output.clear();
    const Memory m(*this);
    const int count = nemi_fdg_pages_changes(m.head, m.slots, m.index, m.changes, int64_t(revision), limit(maxKeys));
    for (int i = 1; i <= count; ++i) output.push_back(keyOf(changes_[(revision + uint64_t(i)) % kChanges]));
    return count >= 0;
}

VirtualPageStats VirtualTexturePageCache::stats() const {
    VirtualPageStats s;
    s.capacity = slots_.size();
    s.evictions = uint64_t(head_[6]);
    for (const Slot& slot : slots_) {
        if (slot.key < 0) { ++s.free; continue; }
        ++(slot.ready ? s.resident : s.pending);
        if (slot.pinned) ++s.pinned;
    }
    return s;
}

size_t VirtualTexturePageTable::rebuild(const VirtualTexturePageCache& cache) {
    if (pixels_.empty() || cache.baseTilesX() != width_ || cache.baseTilesY() != height_ || cache.mipLevels() != levels_ ||
        cache.virtualLayers() != layers_) return 0;
    // The revisions of two caches may be equal by chance.
    const int64_t since = lastCache_ == &cache ? int64_t(lastRevision_) : -1;
    const VirtualTexturePageCache::Memory m(cache);
    const ThreadMemory memory;
    const int64_t changed = nemi_fdg_pages_table(m.head, m.slots, m.index, m.changes,
        {reinterpret_cast<int32_t*>(pixels_.data()), int64_t(pixels_.size() / 4)},
        {reinterpret_cast<bool*>(dirtyRows_.data()), int64_t(dirtyRows_.size())}, width_, height_, selectors_, since);
    lastCache_ = &cache;
    lastRevision_ = cache.mappingRevision();
    return size_t(changed);
}

size_t virtualTexturePhysicalMipChainBytes(int side, int mipLevels) { return size_t(nemi_fdg_page_mip_bytes(side, mipLevels)); }

bool buildVirtualTexturePhysicalMips(const void* base, size_t baseBytes, int side, int levels, bool srgb,
                                     std::vector<VirtualTextureMipLevel>& output) {
    output.clear();
    const size_t bytes = virtualTexturePhysicalMipChainBytes(side, levels);
    if (!base || !bytes || size_t(side) * size_t(side) * 4u != baseBytes) return false;
    std::vector<uint8_t> all(bytes);
    std::memcpy(all.data(), base, baseBytes);
    {
        const ThreadMemory memory;
        nemi_fdg_page_mips({all.data(), int64_t(all.size())}, side, levels, srgb);
    }
    const uint8_t* at = all.data();
    for (int level = 0; level < levels; ++level) {
        const int size = std::max(1, side >> level);
        const size_t count = size_t(size) * size_t(size) * 4u;
        output.push_back({size, size, {at, at + count}});
        at += count;
    }
    return true;
}

namespace {

constexpr int64_t kNumbers = 14; // of page_store.fdg

struct Archive {
    std::array<int64_t, kNumbers> a{};
    std::string root;

    explicit Archive(const std::filesystem::path& path) {
        const auto utf8 = path.u8string();
        root.assign(utf8.begin(), utf8.end());
    }
    fl_arr_long numbers() { return {a.data(), kNumbers}; }
    // `why` is what is wrong.
    bool done(const fl_str& why, VirtualTextureArchiveVersion& out, std::string& error) const {
        error = text(why);
        if (!error.empty()) return false;
        out.revision = uint64_t(a[0]); out.contentHash = uint64_t(a[1]);
        out.width = int(a[2]); out.height = int(a[3]);
        out.baseTilesX = int(a[4]); out.baseTilesY = int(a[5]);
        out.mipLevels = int(a[6]); out.virtualLayers = int(a[7]);
        out.pageSize = int(a[8]); out.gutter = int(a[9]);
        out.addressU = SamplerAddressMode(a[10]); out.addressV = SamplerAddressMode(a[11]);
        out.pageCount = size_t(a[12]); out.archiveBytes = size_t(a[13]);
        return true;
    }
};

int64_t budget(size_t n) { return int64_t(std::min<uint64_t>(n, std::numeric_limits<int64_t>::max())); }

} // namespace

bool VirtualTexturePageArchiveWriter::pack(const std::filesystem::path& versionsRoot, uint64_t revision,
                                           std::span<const VirtualTextureArchiveLayer> layers, const VirtualTextureArchivePackConfig& cfg,
                                           VirtualTextureArchiveVersion& out, std::string& error) {
    out = {};
    Archive p(versionsRoot);
    p.a[0] = int64_t(revision);
    p.a[8] = cfg.pageSize; p.a[9] = cfg.gutter;
    p.a[10] = int64_t(cfg.addressU); p.a[11] = int64_t(cfg.addressV);
    std::vector<int64_t> sizes;
    for (const auto& l : layers) sizes.insert(sizes.end(), {l.width, l.height, int64_t(l.rgba.size())});
    int64_t limits[] = {budget(cfg.maxArchiveBytes), budget(cfg.maxPages), budget(cfg.maxSourceBytes)};
    const auto image = [](void* from, int32_t i) -> void* {
        return const_cast<uint8_t*>((*static_cast<std::span<const VirtualTextureArchiveLayer>*>(from))[size_t(i)].rgba.data());
    };
    const ThreadMemory memory;
    if (!p.done(nemi_fdg_page_store_pack(given(p.root), p.numbers(), {sizes.data(), int64_t(sizes.size())}, {limits, 3}, {image, &layers}), out,
                error))
        return false;
    char name[48];
    std::snprintf(name, sizeof name, "v%llu-%016llx", static_cast<unsigned long long>(revision), static_cast<unsigned long long>(out.contentHash));
    out.directory = versionsRoot / name;
    return true;
}

bool importVirtualTextureArchiveManifest(std::string_view manifest, const std::filesystem::path& directory, VirtualTextureArchiveVersion& out,
                                         std::string& error, size_t maxArchiveBytes, size_t maxPages, uint64_t importedRevision) {
    out = {};
    Archive p(directory);
    p.a[0] = int64_t(importedRevision);
    int64_t limits[] = {budget(maxArchiveBytes), budget(maxPages)};
    const ThreadMemory memory;
    if (!p.done(nemi_fdg_page_store_check(given(manifest), given(p.root), p.numbers(), {limits, 2}), out, error)) return false;
    out.directory = directory;
    return true;
}

bool loadVirtualTextureArchiveManifest(const std::filesystem::path& directory, VirtualTextureArchiveVersion& out, std::string& error,
                                       size_t maxArchiveBytes, size_t maxPages, uint64_t importedRevision) {
    out = {};
    Archive p(directory);
    p.a[0] = int64_t(importedRevision);
    int64_t limits[] = {budget(maxArchiveBytes), budget(maxPages)};
    const ThreadMemory memory;
    if (!p.done(nemi_fdg_page_store_load(given(p.root), p.numbers(), {limits, 2}), out, error)) return false;
    out.directory = directory;
    return true;
}

// ---- what to load

std::vector<VirtualTexturePrefetchRequest> VirtualTexturePrefetchPlanner::plan(const std::vector<VirtualTextureVisibleRegion>& regions,
                                                                              const ExactResidentFn& exactResident) {
    stats_ = {};
    if (!initialized_) return {};
    const auto resident = [](void* fn, int64_t key) {
        const auto& f = *static_cast<const ExactResidentFn*>(fn);
        return f && f(keyOf(key));
    };
    std::array<int64_t, 7> n{};
    const ThreadMemory memory;
    const auto list = nemi_fdg_prefetch_plan(items(regions), config_.tilesX, config_.tilesY, config_.mipLevels, config_.virtualLayers,
        limit(config_.maxRegions), limit(config_.maxCandidates), limit(config_.maxExaminedPages), limit(config_.maxRequestsPerFrame),
        config_.pinCoarsest, {resident, const_cast<ExactResidentFn*>(&exactResident)}, {n.data(), int64_t(n.size())});
    stats_ = {size_t(n[0]), size_t(n[1]), size_t(n[2]), size_t(n[3]), size_t(n[4]), size_t(n[5]), n[6] != 0};
    std::vector<VirtualTexturePrefetchRequest> out;
    out.reserve(size_t(list.len));
    for (int64_t i = 0; i < list.len; ++i) {
        const Request& r = list.ptr[i];
        out.push_back({{r.level, r.x, r.y, r.layer}, r.pin, r.priority});
    }
    return out;
}

bool VirtualTextureFeedbackDecoder::decode(const TextureReadbackResult& image, std::vector<VirtualTextureVisibleRegion>& out, std::string& error) {
    out.clear();
    stats_ = {};
    if (!ready_) {
        error = "virtual texture feedback decoder was not initialized";
        return false;
    }
    if (image.format != PixelFormat::RGBA8 || image.width < 1 || image.height < 1 ||
        size_t(image.width) > config_.maxReadbackPixels / size_t(image.height) ||
        image.pixels.size() != size_t(image.width) * size_t(image.height) * 4u) {
        error = "feedback readback must be exact, bounded RGBA8 UNORM pixels";
        return false;
    }
    std::array<int64_t, 6> n{};
    const ThreadMemory memory;
    const auto list = nemi_fdg_feedback_decode(
        {reinterpret_cast<int32_t*>(const_cast<uint8_t*>(image.pixels.data())), int64_t(image.pixels.size() / 4)}, config_.tilesX,
        config_.tilesY, config_.mipLevels, config_.virtualLayers, limit(config_.maxUniquePages), limit(config_.maxVisibleRegions),
        {n.data(), int64_t(n.size())});
    stats_ = {size_t(n[0]), size_t(n[1]), size_t(n[2]), size_t(n[3]), size_t(n[4]), size_t(n[5])};
    out = copiedAs<VirtualTextureVisibleRegion>(list);
    error.clear();
    return true;
}

VirtualPageKey virtualTextureFeedbackPageAtUV(double u, double v, int mip, int layer, int tilesX, int tilesY, SamplerAddressMode addressU,
                                              SamplerAddressMode addressV) {
    const int64_t key = nemi_fdg_feedback_page_at(u, v, mip, layer, tilesX, tilesY, int(addressU), int(addressV));
    return key < 0 ? VirtualPageKey{} : keyOf(key);
}

bool normalizeWrappedVirtualTextureRegions(const std::vector<VirtualTextureVisibleRegion>& input, SamplerAddressMode addressU,
                                           SamplerAddressMode addressV, std::vector<VirtualTextureVisibleRegion>& output, size_t maxOutputRegions) {
    std::vector<VirtualTextureVisibleRegion> all;
    {
        const ThreadMemory memory;
        all = copiedAs<VirtualTextureVisibleRegion>(nemi_fdg_prefetch_wrapped(items(input), int(addressU), int(addressV), limit(maxOutputRegions)));
    }
    const bool ok = all.empty() || all.front().layer >= 0;
    if (!ok) all.clear();
    output = std::move(all);
    return ok;
}

// ---- levels of streamed textures

TextureMipRequest TextureMipResidency::claimNext() {
    if (states_.empty()) return {};
    const int next = nemi_fdg_residency_next({states_.data(), int64_t(states_.size())}, mipLevels_, layers_);
    if (next < 0) return {};
    states_[size_t(next)] = 1;
    return {next / layers_, next % layers_, generation_};
}

bool TextureMipResidency::completeMip(int mip) const {
    return mip >= 0 && mip < mipLevels_ && nemi_fdg_residency_whole({const_cast<uint8_t*>(states_.data()), int64_t(states_.size())}, mip, layers_);
}

int TextureMipResidency::finestResidentMip() const {
    return nemi_fdg_residency_finest({const_cast<uint8_t*>(states_.data()), int64_t(states_.size())}, mipLevels_, layers_);
}

} // namespace nemi::gfx
