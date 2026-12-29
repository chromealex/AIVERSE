// Calls engine/fledge/shadow_atlas.fdg for VirtualShadowDepthAtlas.h, shadow_seek.fdg and shadow_tiles.fdg for ShadowPageCards.h.
#include "engine/render/ShadowPageCards.h"
#include "engine/render/VirtualShadowDepthAtlas.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/fledge/Call.h"
#include "engine/render/shaders/generated/page_views.h"

namespace nemi::render {
using namespace fledge::detail;

VirtualShadowAtlasLayout VirtualShadowAtlasLayout::make(int count) {
    if (count < 1 || count > kVirtualShadowMaxPhysicalPages) return {};
    const int columns = nemi_fdg_shadow_atlas_columns(count);
    return {count, columns, (count + columns - 1) / columns};
}

bool VirtualShadowAtlasCard::make(gfx::Device& device, const VirtualShadowAtlasLayout& layout, int wide, int high, int layers) {
    const std::array<fl_str, 3> texts{given(page_views::clear::kVertex), given(page_views::clear::kFragment), given(page_views::clear::kMetal)};
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_atlas_make(door.door(), items(std::span(own_)), layout.width(), layout.height(), wide, high, layers, items(std::span(texts)));
}

void VirtualShadowAtlasCard::drop(gfx::Device& device) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    nemi_fdg_shadow_atlas_drop(door.door(), items(std::span(own_)));
}

bool VirtualShadowAtlasCard::pages(gfx::Device& device, std::span<const int> slots, int columns, bool first, std::span<int> good, const std::function<bool(int)>& page) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_atlas_pages(door.door(), items(std::span(own_)), items(slots), columns, first, items(good),
        {[](void* f, int32_t i) -> bool { return (*static_cast<const std::function<bool(int)>*>(f))(i); }, const_cast<std::function<bool(int)>*>(&page)});
}

bool ShadowAskCard::make(gfx::Device& device, const char* vertex, const char* fragment, const char* metal, const char* label) {
    const std::array<fl_str, 3> texts{given(vertex), given(fragment), given(metal)};
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_seek_make(door.door(), items(std::span(own_)), items(std::span(texts)), given(label));
}

void ShadowAskCard::drop(gfx::Device& device) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    nemi_fdg_shadow_seek_drop(door.door(), items(std::span(own_)));
}

bool ShadowAskCard::ask(gfx::Device& device, gfx::TextureHandle depth, int width, int height, const void* uniforms, size_t bytes) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_seek(door.door(), items(std::span(own_)), int(depth.id), width, height, view(std::span(static_cast<const float*>(uniforms), bytes / 4)));
}

namespace {
TileSheet of(const ShadowTilesCard::Sheet& s) { return {.columns = s.columns, .width = s.width, .height = s.height, .side = s.side, .flips = s.flips}; }
} // namespace

bool ShadowTilesCard::make(gfx::Device& device, const Sheet& sheet, int pages, bool moving, int wide, int high, int layers) {
    sheet_ = sheet, written_ = {};
    const std::array<fl_str, 6> texts{given(page_views::copy::kVertex), given(page_views::copy::kFragment), given(page_views::copy::kMetal),
                                      given(page_views::merge::kVertex), given(page_views::merge::kFragment), given(page_views::merge::kMetal)};
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_tiles_make(door.door(), items(std::span(own_)), of(sheet), pages, moving, wide, high, layers, items(std::span(texts)));
}

bool ShadowTilesCard::whole() const { return nemi_fdg_shadow_tiles_whole(items(std::span(own_))); }

void ShadowTilesCard::drop(gfx::Device& device) {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    nemi_fdg_shadow_tiles_drop(door.door(), items(std::span(own_)));
}

bool ShadowTilesCard::regions(gfx::Device& device, std::span<const gfx::Rect> rects, const std::function<void(int)>& draw) {
    static_assert(sizeof(gfx::Rect) == 16);
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    return nemi_fdg_shadow_tiles_regions(door.door(), items(std::span(own_)), {const_cast<int32_t*>(&rects.data()->x), int64_t(rects.size() * 4)},
        {[](void* f, int32_t i) { (*static_cast<const std::function<void(int)>*>(f))(i); }, const_cast<std::function<void(int)>*>(&draw)});
}

bool ShadowTilesCard::tiles(gfx::Device& device, std::span<const Cell> cells, bool still, bool merge) {
    static_assert(sizeof(Cell) == 12);
    bool& written = written_[still];
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    const int answer = nemi_fdg_shadow_tiles_write(door.door(), items(std::span(own_)), of(sheet_), {const_cast<int32_t*>(&cells.data()->slot), int64_t(cells.size() * 3)}, still, merge, !written);
    if (answer & 1) written = true;   // 0 nothing to do, 1 done, 2 no pass, 3 it broke in the pass
    return answer < 2;
}

void ShadowTilesCard::bind(gfx::Device& device, int atlasSlot, int tableSlot, int uniformSlot, const void* uniforms, size_t bytes) const {
    gfx::DeviceDoor door(device);
    const ThreadMemory memory;
    nemi_fdg_shadow_tiles_bind(door.door(), items(std::span(own_)), atlasSlot, tableSlot, uniformSlot, view(std::span(static_cast<const float*>(uniforms), bytes / 4)));
}
} // namespace nemi::render
