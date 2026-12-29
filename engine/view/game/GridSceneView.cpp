#include "GridSceneView.h"
#include "engine/game/GameCore.h"
#include "engine/view/game/Game2DView.h"
#include "engine/view/game/GameLights.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>

namespace nemi::game {
using render::float3;
namespace {
GameCore& core(Simulation& sim) { return sim.module().as<GameCore>(); }
float3 toF(Vec3 v) { return {float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())}; }
}

void GridSceneView::init(gfx::Device& dev, render::RenderDeviceLifetime::Lease lease, Simulation& content, const Json& manifest,
                         const Json& map, const render::FileReader& reader) {
    auto view = std::make_unique<GameView>();
    view->setDeferredLoading(true);   // models of a type load when it is first drawn
    view->setGpuDeviceLease(std::move(lease));
    if (!view->init(dev, core(content).rules(), reader)) throw std::runtime_error("shared match: the grid view cannot start on this device");
    const auto& grid = core(content).state(content).grid;
    const Json& drawn = core(content).generatedMap() ? *core(content).generatedMap() : map;
    view->lights().configure(manifest["lighting"], map["lighting"], map["lights"]);
    view->setTiles(map["tiles"]);
    view->setWorld(drawn);
    view->setTerrainMaterial(drawn["terrainMaterial"], grid.w, grid.h);
    view->setTerrainDetail(drawn);
    view->buildTerrain(dev, grid);
    view_ = std::move(view);
    source_ = content_ = &content;
}

void GridSceneView::collectRetired() {
    if (!view_) return;
    if (view_->pendingModelRetirements() || view_->pendingRolledBackImages()) view_->collectRetiredModels();
    if (view_->pendingPaintGpuRetirements()) view_->collectRetiredPaintGpuResources();
}

void GridSceneView::present(Simulation& match, float alpha, uint8_t viewer) {
    source_ = &match;
    sceneFromSim(match, scene_, alpha, viewer);
    // The host draws the characters itself.
    const World& w = match.world();
    for (auto& o : scene_.objects)
        if (!o.isProjectile && w.has<CharacterUnit>(o.entity)) o.visible = false;
}

void GridSceneView::present(const std::vector<GridObject>& before, const std::vector<GridObject>& now, float blend, uint32_t tick, double seconds) {
    source_ = content_;
    const Rules& rules = core(*content_).rules();
    scene_.objects.clear();
    scene_.events.clear();
    scene_.tick = tick;
    scene_.seconds = seconds;
    auto old = before.begin();
    for (const GridObject& o : now) {   // both lists are in entity order
        if (!o.is(GridObject::kProjectile) && o.type >= rules.types.size()) continue;
        while (old != before.end() && old->entity.index < o.entity.index) ++old;
        SceneObject so;
        so.entity = o.entity; so.owner = o.owner;
        so.pos = toF(o.pos); so.facing = toF(o.facing);
        if (old != before.end() && old->entity == o.entity) {
            so.pos = render::lerp(toF(old->pos), so.pos, blend);
            const float3 turned = render::lerp(toF(old->facing), so.facing, blend);
            if (render::length(turned) > 0.5f) so.facing = render::normalize(turned);   // a turn round snaps
        }
        if (o.is(GridObject::kProjectile)) {
            so.isProjectile = true;
            so.firerType = o.type;
            if (o.type < rules.types.size() && o.weapon >= 0 && size_t(o.weapon) < rules.types[o.type].weapons.size()) so.shotWeapon = o.weapon;
        } else {
            so.type = o.type;
            so.hp = float(o.hp) / 255; so.build = float(o.build) / 255;
            so.moving = o.is(GridObject::kMoving); so.hasTarget = o.is(GridObject::kAttacking);
            so.target = so.pos + so.facing;
            so.action = so.moving ? kActMove : so.hasTarget ? kActAttack : kActIdle;
        }
        scene_.objects.push_back(std::move(so));
    }
}

void GridSceneView::draw(render::Renderer3D& r, double time) {
    if (view_) view_->draw(r, scene_, time, nullptr, core(*source_).state(*source_).grid);
}
void GridSceneView::drawOverlays(render::FlatDraw& over, const render::Camera& cam, float width, float height) {
    if (view_) view_->drawOverlays(over, cam, scene_, width, height);
}
float GridSceneView::heightAt(float x, float z) const {
    return view_ ? view_->heightAt(core(*source_).state(*source_).grid, x, z) : 0;
}
void GridSceneView::shutdown(gfx::Device& dev) {
    if (!view_) return;
    view_->shutdown(dev);
    view_.reset();
    scene_ = {};
    source_ = content_ = nullptr;
}
}
