#include "engine/render/PrismaStore.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"

namespace nemi::render {
using namespace fledge::detail;

namespace {
constexpr size_t kHead = 4, kRow = 9, kRoom = 160, kTexture = 2;   // as in post_store.fdg

fl_arr_long all(std::span<int64_t> v) { return {v.data(), int64_t(v.size())}; }
struct Door : gfx::DeviceDoor {
    explicit Door(gfx::Device* d) : DeviceDoor(*d) {}
    operator void*() { return door(); }
};
} // namespace

std::span<int64_t> PrismaStore::rows() {
    const size_t need = kHead + (size_t(rows_[0]) + kRoom) * kRow;
    if (rows_.size() < need) rows_.resize(2 * need);
    return rows_;
}

PrismaStore::Size PrismaStore::size(int w, int h) { return nemi_fdg_store_size(Door(device_), all(rows()), w, h, true); }

PrismaStore::Size PrismaStore::known(int w, int h) { return nemi_fdg_store_size(Door(device_), all(rows()), w, h, false); }

int PrismaStore::retireOthers(const std::vector<int>& sizes) {
    return nemi_fdg_store_retire_others(Door(device_), all(rows()), {const_cast<int*>(sizes.data()), int64_t(sizes.size())});
}

PrismaTarget PrismaStore::target(Size size, int role, int w, int h, gfx::PixelFormat format, bool smooth, const char* label) {
    const int at = nemi_fdg_store_target(Door(device_), all(rows()), size, role, w, h, int(format), smooth, {label, int64_t(std::char_traits<char>::length(label))});
    return {{uint32_t(rows_[size_t(at) + kTexture])}, std::max(w, 1), std::max(h, 1), format};
}

gfx::TextureHandle PrismaStore::depth(Size size, int w, int h, bool scratch) {
    return {uint32_t(nemi_fdg_store_depth(Door(device_), all(rows()), size, w, h, scratch))};
}

bool PrismaStore::giveStorage(Size size, PrismaTarget& scene) {
    const bool has = nemi_fdg_store_storage(Door(device_), all(rows()), size);
    scene = target(size, 0, scene.w, scene.h, scene.format);
    return has;
}

bool PrismaStore::prepareOtherScene(int w, int h, gfx::PixelFormat now, gfx::PixelFormat other) {
    return nemi_fdg_store_other_scene(Door(device_), all(rows()), w, h, int(now), int(other));
}

void PrismaStore::dropOtherScenes() { nemi_fdg_store_drop_others(Door(device_), all(rows())); }

void PrismaStore::wait(gfx::TextureHandle& t) {
    if (t.valid() && device_) nemi_fdg_store_wait(Door(device_), all(rows()), int(t.id));
    t = {};
}

void PrismaStore::collect(uint64_t doneFence) { nemi_fdg_store_collect(Door(device_), all(rows()), int64_t(doneFence)); }

void PrismaStore::releaseWaiting() { nemi_fdg_store_release(Door(device_), all(rows()), false); }

void PrismaStore::releaseAll() { nemi_fdg_store_release(Door(device_), all(rows()), true); }

PrismaStore::Waiting PrismaStore::waiting() const {
    Waiting w{};
    if (device_) nemi_fdg_store_waiting(Door(device_), all(const_cast<PrismaStore*>(this)->rows_), {&w.sizes, int64_t(sizeof w / 8)});
    return w;
}

void PrismaStore::memory(std::vector<int64_t>& views, std::vector<int64_t>& owned, std::vector<int64_t>& viewOut, std::span<int64_t> out) const {
    nemi_fdg_store_memory(Door(device_), all(const_cast<PrismaStore*>(this)->rows_), all(views), all(owned), all(viewOut), all(out));
}

} // namespace nemi::render
