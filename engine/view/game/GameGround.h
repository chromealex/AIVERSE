// Soft ground and soft bodies of the map section "ground" in the game view (docs/soft-ground.md). sceneFromSim copies what changed,
// GameView makes the changed tiles again and draws them in the main pass. Presentation only.
#pragma once
#include "engine/render/GroundSurface.h"
#include <vector>

namespace aiverse { class World; }
namespace aiverse::game {

struct GroundSceneFrame {
    struct Field { ground::GroundField field; render::float3 corner; uint32_t entity = 0; };
    struct Body { ground::SoftBody body; render::float3 corner; uint32_t entity = 0; };
    std::vector<Field> fields;
    std::vector<Body> bodies;
};
void groundFromWorld(const World& world, GroundSceneFrame& out);

class GameGroundView {
public:
    void draw(render::Renderer3D& r, gfx::Device& device, const GroundSceneFrame& frame);
    void shutdown();

private:
    struct Skin { render::Mesh mesh; uint32_t version = 0, entity = 0; };
    struct Land { render::GroundMeshes meshes; uint32_t entity = 0, version = 0; };
    std::vector<Land> lands_;
    std::vector<Skin> skins_;
    gfx::Device* device_ = nullptr;
};

} // namespace aiverse::game
