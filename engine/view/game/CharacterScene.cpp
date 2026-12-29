#include "CharacterScene.h"
#include "GameView.h"
#include "engine/game/GameCore.h"
#include "engine/game/GameState.h"
#include "engine/platform/Platform.h"
#include "engine/render/Renderer3D.h"
#include "engine/view/VehicleBodyPresentation.h"
#include <cmath>
#include <cstdio>

namespace nemi::actor::view {
using render::float3;
using render::float4;
using render::mat4;
using ::nemi::view::MeshObject;
using ::nemi::view::ScenePacketBatch;
namespace {
constexpr float kTurn = 6.28318530718f;
float number(Real v) { return float(v.toDouble()); }
float3 plain(Vec3 v) { return {number(v.x), number(v.y), number(v.z)}; }
void add(ScenePacketBatch& out, const render::Mesh& cube, const mat4& world, float4 color) {
    MeshObject item;
    item.mesh = &cube; item.world = world; item.color = color;
    out.add(std::move(item));
}
}

std::vector<RotatedBox> rotatedBoxes(const Json& map) {
    std::vector<RotatedBox> out;
    for (const auto& b : map["colliders"].items())
        if (b.has("yaw")) out.push_back({world::worldVector(b["center"], 100000_fx), world::worldVector(b["half"], 100000_fx), b["yaw"].fx()});
    return out;
}
bool underGround(const world::Bounds& b, const std::function<float(float, float)>& groundAt) {
    return number(b.max.y) <= groundAt(number((b.min.x + b.max.x) / 2), number((b.min.z + b.max.z) / 2)) + 0.02f;
}
// Positions become floats only after `at` moved them near the observer.
void addBox(ScenePacketBatch& out, const render::Mesh& cube, const world::Bounds& b, float4 color, const ToScene& at) {
    add(out, cube, mat4::translate(at({(b.min.x + b.max.x) / 2, b.min.y, (b.min.z + b.max.z) / 2})) * mat4::scale(plain(b.max - b.min)), color);
}
void addBox(ScenePacketBatch& out, const render::Mesh& cube, const RotatedBox& b, float4 color, const ToScene& at) {
    add(out, cube, mat4::translate(at(b.center - Vec3{{}, b.half.y, {}})) * mat4::rotateY(number(b.yaw) * kTurn) * mat4::scale(plain(b.half * 2_fx)), color);
}

void addItems(ScenePacketBatch& out, const render::Mesh& cube, const Items& items, const ToScene& at) {
    const auto box = [&](Vec3 pos, float3 size, float4 color) { add(out, cube, mat4::translate(at(pos)) * mat4::scale(size), color); };
    for (const auto& l : items.loot) box(l.pos, {0.35f, 0.35f, 0.35f}, {0.9f, 0.75f, 0.15f, 1});
    for (const auto& v : items.vehicles) {
        if (v.health <= 0) continue;
        // Oriented car body; in a race each racer's car has its own colour (own car: gold).
        float4 color{0.2f, 0.5f, 0.25f, 1};
        if (items.racing) {
            static const float4 palette[8] = {{0.85f, 0.2f, 0.2f, 1}, {0.2f, 0.45f, 0.9f, 1}, {0.25f, 0.75f, 0.35f, 1}, {0.9f, 0.55f, 0.15f, 1},
                                              {0.65f, 0.3f, 0.85f, 1}, {0.2f, 0.75f, 0.8f, 1}, {0.85f, 0.85f, 0.85f, 1}, {0.35f, 0.35f, 0.4f, 1}};
            color = v.driver == items.localSlot ? float4{0.95f, 0.78f, 0.2f, 1} : palette[(v.driver + 7) % 8];
        }
        const VehiclePlace shown = items.place ? items.place(v) : VehiclePlace{at(v.pos), number(v.yaw)};
        const float3 ground = shown.at;
        const float yaw = shown.yaw * kTurn;
        const float3 forward{std::sin(yaw), 0, std::cos(yaw)};
        // V1 suspension (VehicleBodyPresentation.h): where the match runs here the typed vehicle's body pitches, rolls
        // and drops, and each wheel follows its spring (kerbs included via the step telemetry). A remote client's
        // snapshot carries no body state: the body stays level there (docs/fps.md).
        ::nemi::view::VehicleBodyPose body;
        const vehicles::VehicleType* type = nullptr;
        if (items.match) {
            const Simulation& sim = *items.match;
            const auto& game = host(sim);
            const Entity e = game.vehicleEntity(sim, v.id);
            if (const auto* drive = e.valid() ? vehicles::driveOf(sim.world(), e) : nullptr)
                if ((type = game.vehicleType(drive->type))) {
                    const auto* t = game.vehicleTelemetry(e);
                    body = t ? ::nemi::view::vehicleBodyPose(type->def, drive->controller, *t) : ::nemi::view::vehicleBodyPose(type->def, drive->controller);
                }
        }
        const mat4 frame = ::nemi::view::vehicleBodyFrame(body, ground, forward, 1);
        // suspended types: a narrower body above the wheels so the wheels show beside it; others keep the plain box
        add(out, cube, body.active ? frame * mat4::translate(ground) * mat4::rotateY(yaw) * mat4::translate({0, 0.45f, 0}) * mat4::scale({1.5f, 0.95f, 4})
                                   : mat4::translate(ground) * mat4::rotateY(yaw) * mat4::scale({2, 1.4f, 4}), color);
        if (body.active && type) for (uint8_t i = 0; i < body.wheels; ++i) {
            // wheel: a dark box at its hub (radius above the ground, rest place + spring lift), oriented with the body
            const auto& wd = type->def.wheeled.wheels[i];
            const float r = number(wd.radius);
            const auto hub = ::nemi::view::vehicleWheelHub(body, i, ground, forward, 1, {number(wd.offset.x), r, number(wd.offset.z)});
            const mat4 tilt = frame * mat4::rotateY(yaw);
            add(out, cube, mat4::translate(hub) * mat4::translate(-tilt.transformPoint({0, 0, 0})) * tilt * mat4::translate({0, -r, 0}) * mat4::scale({0.3f, 2 * r, 2 * r}),
                {0.08f, 0.08f, 0.09f, 1});
        }
    }
    for (const auto& p : items.projectiles) {
        if (p.kind == 4) {
            const float r = number(items.smokeRadius);
            box(p.pos - Vec3{{}, items.smokeRadius, {}}, {r * 2, r * 2, r * 2}, {0.65f, 0.68f, 0.7f, 1});
        } else box(p.pos, {0.15f, 0.15f, 0.15f}, p.kind ? float4{0.2f, 0.3f, 0.15f, 1} : float4{1, 0.8f, 0.2f, 1});
    }
    if (items.round.planted) box(items.round.bombPos, {0.4f, 0.3f, 0.3f}, {1, 0.2f, 0.1f, 1});
}

void CharacterSceneView::init(gfx::Device& dev, const Json& map, const render::FileReader& reader) {
    shutdown(dev);
    render::MeshBuilder builder;
    builder.color(render::rgba(255, 255, 255)).box({0, 0.5f, 0}, {1, 1, 1});
    cube_ = builder.upload(dev);
    rotated_ = rotatedBoxes(map);
    if (const auto file = map.getStr("geometryScene"); !file.empty()) {
        std::string text;
        if (!reader(file, text)) throw std::runtime_error("geometryScene: file not found: " + file);
        geometry_.load(dev, Json::parse(text), reader);
    }
}
void CharacterSceneView::collectRetired(gfx::Device& dev) {
    if (geometry_.pendingGpuRetirements()) (void)geometry_.collectRetired(dev);
}
void CharacterSceneView::shutdown(gfx::Device& dev) {
    if (!active()) return;
    geometry_.shutdown(dev);
    dev.destroyBuffer(cube_.vb);
    dev.destroyBuffer(cube_.ib);
    cube_ = {};
    rotated_.clear();
}

void CharacterSceneView::draw(render::Renderer3D& r, Simulation& sim, float alpha, uint8_t viewer, const std::function<float(float, float)>& groundAt) {
    const ActorHost* game = tryHost(sim);
    auto* core = sim.module().getIf<game::GameCore>();
    if (!active() || !game || !core || !core->hasGrid()) return;
    const World& w = sim.world();
    const auto& grid = core->state(sim).grid;
    const auto* vision = viewer ? &game::sideOf<game::SideVision>(w, viewer).cells : nullptr;
    const auto seen = [&](Vec3 p) {
        const int x = int(p.x.floorInt()), z = int(p.z.floorInt());
        return !vision || (grid.inside(x, z) && (*vision)[size_t(grid.index(x, z))] == 2);
    };
    const ToScene at = plain;
    ScenePacketBatch out;

    geometry_.draw(r);
    for (const auto& [id, collider] : game->collision().colliders()) {
        if (id >= kRotatedColliderBase && (id >= kGridColliderBase || !rotated_.empty())) continue;   // the grid's buildings; drawn below
        if (!underGround(collider.bounds, groundAt)) addBox(out, cube_, collider.bounds, kColliderColor, at);
    }
    for (const auto& b : rotated_) addBox(out, cube_, b, kColliderColor, at);

    w.eachExistingConst<game::CharacterUnit>([&](Entity e, const game::CharacterUnit& unit) {
        const auto* transform = w.tryGetConst<Transform>(e);
        const auto* body = w.tryGetConst<game::Unit>(e);
        if (!transform || !body || core->rules().types[body->type].view.isObject() || unit.slot > game->characterCount(sim)) return;
        const auto c = game->character(std::as_const(sim), unit.slot);
        if (c.health <= 0 || c.vehicle || !(unit.slot == viewer || (viewer && sim.allied(unit.slot, viewer)) || seen(c.pos))) return;
        const Vec3 back = transform->prevPos - transform->pos;
        const float3 pos = plain(c.pos) + plain({back.x, {}, back.z}) * (1 - alpha);
        const float height = number(stanceHeight(c, game->config().motor));
        const mat4 frame = mat4::translate(pos) * mat4::rotateY(number(c.yaw) * kTurn);
        const float4 color = game::GameView::playerColor(unit.slot);
        add(out, cube_, frame * mat4::scale({0.6f, height * 0.78f, 0.4f}), color);
        add(out, cube_, frame * mat4::translate({0, height * 0.8f, 0}) * mat4::scale({0.3f, height * 0.2f, 0.3f}), {0.85f, 0.7f, 0.55f, 1});
        add(out, cube_, frame * mat4::translate({0.22f, height * 0.6f, 0.45f}) * mat4::scale({0.1f, 0.12f, 0.8f}), {0.12f, 0.13f, 0.15f, 1});
    });

    const auto visible = [&](auto objects) { std::erase_if(objects, [&](const auto& o) { return !seen(o.pos); }); return objects; };
    const auto loot = visible(game->loot(sim));
    const auto cars = visible(game->vehicles(sim));
    const auto shots = visible(game->projectiles(sim));
    addItems(out, cube_, {loot, cars, shots, game->state(std::as_const(sim)).match, game->config().systems.smokeRadius, game->racing(), viewer, &sim, {}}, at);
    for (const auto& packet : out.packets()) ::nemi::View::submitMesh(r, std::get<MeshObject>(packet));
}
}
