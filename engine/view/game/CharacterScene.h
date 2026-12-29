// The character side of a match (map colliders, characters, their shots, loot and cars) as ordered View packets, shared by
// the first-person client (apps/actor/client.cpp) and, in a shared match, the top-down client (CharacterSceneView).
// Presentation only: it reads the match and never writes it.
#pragma once
#include "engine/actor/ActorModule.h"
#include "engine/render/GeometryScene.h"
#include "engine/view/View.h"
#include <functional>
#include <vector>

namespace nemi { class Simulation; }
namespace nemi::actor::view {
using ToScene = std::function<render::float3(Vec3)>;   // match position to the drawn scene (a floating origin, or none)

// A map collider with "yaw": the collision world holds its triangles, so it is drawn from the map as an oriented box.
struct RotatedBox { Vec3 center{}, half{}; Real yaw{}; };
std::vector<RotatedBox> rotatedBoxes(const Json& map);

constexpr render::float4 kColliderColor{0.4f, 0.46f, 0.5f, 1};
void addBox(::nemi::view::ScenePacketBatch&, const render::Mesh& cube, const world::Bounds&, render::float4 color, const ToScene&);
void addBox(::nemi::view::ScenePacketBatch&, const render::Mesh& cube, const RotatedBox&, render::float4 color, const ToScene&);

// In a shared match the terrain covers the boxes that are only a floor for the characters: they are not drawn.
bool underGround(const world::Bounds&, const std::function<float(float, float)>& groundAt);

struct VehiclePlace { render::float3 at{}; float yaw = 0; };   // in the drawn scene, yaw in turns

struct Items {
    const std::vector<Loot>& loot;
    const std::vector<Vehicle>& vehicles;
    const std::vector<Projectile>& projectiles;
    const RoundState& round;
    Real smokeRadius{};
    bool racing = false;            // each racer's car has its own colour
    uint8_t localSlot = 0;          // whose car is gold in a race
    const Simulation* match = nullptr;   // when this process runs it: car bodies lean on their suspension
    std::function<VehiclePlace(const Vehicle&)> place;   // where a car is drawn between snapshots; empty: where it is
};
void addItems(::nemi::view::ScenePacketBatch&, const render::Mesh& cube, const Items&, const ToScene&);

// The characters' side of a shared match in a client that shows the grid. Characters whose unit type has a model
// (types.*.view) are drawn by GameView as units; the others are boxes that point where they look.
class CharacterSceneView {
public:
    void init(gfx::Device&, const Json& map, const render::FileReader&);
    bool active() const { return cube_.vb.valid(); }
    void collectRetired(gfx::Device&);   // once per frame, outside a render pass
    // Between Renderer3D::beginScene and render. viewer 0 sees everything. groundAt: height of the drawn terrain.
    void draw(render::Renderer3D&, Simulation&, float alpha, uint8_t viewer, const std::function<float(float, float)>& groundAt);
    void shutdown(gfx::Device&);
private:
    render::Mesh cube_;
    render::GeometryScene geometry_;     // map "geometryScene"
    std::vector<RotatedBox> rotated_;
};
}
