// What finds, draws and copies pages of shadows on the graphics card, called from engine/fledge/shadow_seek.fdg and shadow_tiles.fdg.
#pragma once
#include "engine/gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <functional>
#include <span>

namespace nemi::render {

// A draw over the picture that writes the pages it needs, inside of a VirtualTextureFeedbackPass.
class ShadowAskCard {
public:
    bool make(gfx::Device& device, const char* vertex, const char* fragment, const char* metal, const char* label);
    void drop(gfx::Device& device);
    bool ask(gfx::Device& device, gfx::TextureHandle depth, int width, int height, const void* uniforms, size_t bytes);
private:
    std::array<uint32_t, 4> own_{};
};

// The atlases of SunVirtualShadows.h and the target in which pages are drawn side by side.
class ShadowTilesCard {
public:
    struct Sheet { int columns = 0, width = 0, height = 0, side = 0; bool flips = false; };   // side: of the target for regions
    struct Cell { int slot, x, y; };                                                      // pages from below in that target, -1: none
    // False if something fails that others need; what is there then stays until drop(). whole(): the rest is there too.
    bool make(gfx::Device& device, const Sheet& sheet, int pages, bool moving, int wide, int high, int layers);
    bool whole() const;
    void drop(gfx::Device& device);
    // One checked pass with a viewport for each region. False if it cannot be begun.
    bool regions(gfx::Device& device, std::span<const gfx::Rect> rects, const std::function<void(int)>& draw);
    // Copies cells to their slots; `merge`: what is nearer of them and the casters that stay.
    bool tiles(gfx::Device& device, std::span<const Cell> cells, bool still, bool merge);
    void bind(gfx::Device& device, int atlasSlot, int tableSlot, int uniformSlot, const void* uniforms, size_t bytes) const;
    gfx::TextureHandle atlas() const { return {own_[0]}; }
    gfx::TextureHandle table() const { return {own_[3]}; }
private:
    std::array<uint32_t, 11> own_{};
    Sheet sheet_;
    std::array<bool, 2> written_{};   // the atlas that is read, that of what stays
};
} // namespace nemi::render
