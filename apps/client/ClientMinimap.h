// The client's minimap image (CPU raster -> dynamic UI texture): Minimap.cpp, MinimapPlanet.cpp.
// Kept out of GameClient.h, which holds it through Indirect<Minimap> (build memory).
#pragma once
#include "engine/gfx/Gfx.h"
#include "engine/render/Math3D.h"
#include "engine/view/MapProjection.h"
#include "engine/view/game/PlanarMinimap.h"
#include <cstdint>
#include <string>
#include <vector>

namespace aiverse::client {

using namespace aiverse::render;
using namespace aiverse::game;

class Minimap {
public:
    void build(gfx::Device& dev, const GameState& gs, const std::string& background, const game::minimap::Layout& layout);
    void update(gfx::Device& dev, const GameState& gs, const Rules& rules, const GameScene& scene, const std::vector<uint8_t>* vision,
                const float3 (&viewQuad)[4], bool haveQuad, const std::vector<OverlayMinimapMark>* marks = nullptr);
    void release(gfx::Device& dev);
    gfx::TextureHandle texture() const { return tex_; }
    int width() const { return w_; }
    int height() const { return h_; }
    float cellsPerPixel() const { return cellsPerPx_; }
    float3 pointer(float u,float v) const { return bounds_.point(u,v); }
    // planet maps (MinimapPlanet.cpp): a globe around the camera focus, or the system seen from above
    void buildPlanet(gfx::Device& dev, const GameView& view);
    void updatePlanet(gfx::Device& dev, const GameView& view, const GameScene& scene, const Rules& rules, bool fog);
    // u, v in [0, 1] of the image -> new camera focus (globe) or focused body (system); false = outside
    bool planetPointer(GameView& view, float u, float v) const;

private:
    // planet minimap state
    bool system_ = false;
    std::vector<uint32_t> cellColor_;       // per cell of the shown body
    std::vector<int> pixelCell_;            // per pixel: cell id, -1 = space
    std::vector<float> pixelShade_;
    render::float3 lastDir_, lastFwd_;
    int body_ = -1;
    gfx::TextureHandle tex_;
    int w_ = 0, h_ = 0, gridW_ = 0, gridH_ = 0;
    float cellsPerPx_ = 1;
    ::aiverse::view::MapProjection bounds_;
    bool rectangle_ = false;
    std::vector<uint32_t> base_, pixels_;
    game::minimap::Raster raster_;   // planar maps: shared with the Studio overlay preview
};

} // namespace aiverse::client
