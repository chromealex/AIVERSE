// Matter of the map section "heat" in the game view (docs/heat.md). sceneFromSim copies the fields that changed, GameView makes their skin
// (render::HeatSurface) and draws it in the main pass. Presentation only.
#pragma once
#include "engine/render/HeatSurface.h"
#include <vector>

namespace aiverse { class World; }
namespace aiverse::game {

struct HeatSceneFrame {
    struct Volume {
        heat::HeatField field;
        render::float3 corner;
        uint32_t entity = 0, version = 0, serial = 0;      // serial: grows with every copy
        uint64_t tick = 0;
    };
    std::vector<Volume> volumes;
    uint32_t serial = 0;
};
// Copies a field when its shape changed, else a few times a second for the colour of hot matter.
void heatFromWorld(const World& world, uint64_t tick, HeatSceneFrame& out);

class GameHeatView {
public:
    void draw(render::Renderer3D& r, gfx::Device& device, const HeatSceneFrame& frame);
    void shutdown();

private:
    struct Skin { render::HeatMeshes meshes; uint32_t serial = 0; };
    std::vector<Skin> skins_;
    gfx::Device* device_ = nullptr;
};

} // namespace aiverse::game
