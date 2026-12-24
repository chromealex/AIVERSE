// Which objects of a game scene tread plants down (terrain.groundCover, docs/game-format.md § Ground cover).
#pragma once
#include "GameView.h"
#include "../../render/GroundTread.h"

namespace aiverse::game {

// Any object that stands on the ground and can move there, whoever
// steers it and whatever game it is in. `ground`: height of the ground under it; `index`: its place in the scene, the
// identity of bodies that have no entity. A hidden object leaves no trail.
inline bool treadBody(const SceneObject& o, const UnitType& type, float ground, size_t index, render::TreadBody& out) {
    if (!o.visible || o.remembered || o.blip || o.isProjectile || o.body != -1 || o.parented || type.structure || type.collider) return false;
    if (!(type.layer & kLayerGround) || !(type.speed > Real{} || o.moving || o.vehicleBody.active)) return false;
    out.radius = float(type.radius.toDouble());
    if (!(out.radius > 0)) return false;
    if (o.posed && o.poseHasY && o.poseY - ground > .25f * out.radius) return false;      // on a bridge, in the air
    out.id = o.entity.valid() ? o.entity.packed() : (uint64_t(1) << 63) | index;
    out.pos = {o.pos.x, ground, o.pos.z};
    out.height = 3 * out.radius;
    return true;
}

} // namespace aiverse::game
