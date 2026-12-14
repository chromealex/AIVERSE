// ColliderShape: the collision shape of one entity, as an ECS component. A vertical circle (trunk, post, rock) or a
// horizontal capsule (log, fence, wall) around the entity's Transform position, with a height above it. For units of
// any number whose size varies per entity (a seeded forest, rubble, props), where a per-type move.radius does not fit
// and map "collider" circles (Colliders.h) cannot follow entities created at run time.
//
// Data, not a solver: who collides with it is up to the caller. Queries go through the unit hash of GameState
// (colliders on units are found like any unit); nearestColliderGap() / forEachColliderNear() give the horizontal gap
// from a point to the shape's edge.
//
// GPU-TWIN: exempt — per-query gap of a handful of shapes found through the unit hash (control-rate lookups, no bulk work).
//
// Persistent: registerColliderShape(sim) once from the game's setup (idempotent) puts it into saves.
#pragma once
#include "../core/Archive.h"
#include "../core/ECS.h"
#include "../core/Fixed.h"
#include "../sim/CommonComponents.h"
#include "../sim/Simulation.h"
#include "MapGrid.h"

namespace aiverse::game {

struct ColliderShape {
    enum Kind : uint8_t { Circle = 0, Capsule = 1 };
    Kind kind = Circle;
    Real radius{};        // metres: circle radius, capsule radius
    Real halfLength{};    // capsule: half length of its segment through the Transform position
    Vec2 dir{Real::fromInt(1), Real{}};   // capsule: unit direction of the segment in (x, z)
    Real height{};        // metres above Transform.pos.y the shape reaches (0: not given)
    uint8_t layer = 1;    // bit mask, matched against the query's layers
    friend void io(Archive& a, ColliderShape& c) {
        using aiverse::io;
        io(a, c.kind); io(a, c.radius); io(a, c.halfLength); io(a, c.dir); io(a, c.height); io(a, c.layer);
    }
};

// Horizontal distance from p to the edge of the shape at `at` (negative inside).
inline Real colliderGap(const ColliderShape& c, Vec3 at, Vec3 p) {
    Vec2 d{p.x - at.x, p.z - at.z};
    if (c.kind == ColliderShape::Capsule) {
        const Real t = fxClamp(d.x * c.dir.x + d.y * c.dir.y, -c.halfLength, c.halfLength);
        d = d - c.dir * t;
    }
    return d.length() - c.radius;
}

// Furthest a shape reaches from its entity's position: the hash query widens by this.
inline Real colliderReach(const ColliderShape& c) { return c.radius + (c.kind == ColliderShape::Capsule ? c.halfLength : Real{}); }

// Every collider (on a unit in `hash`) of `layers` whose edge comes within `reach` of p: fn(entity, shape, transform,
// gap). `maxExtent` = the largest colliderReach of the shapes that may be met (the hash holds unit positions only).
template <class Fn>
void forEachColliderNear(const World& world, const SpatialHash& hash, Vec3 p, Real reach, Real maxExtent, uint8_t layers, Fn&& fn) {
    hash.query(p, reach + maxExtent + Real::fromInt(1), [&](Entity e) {
        const auto* c = world.tryGetConst<ColliderShape>(e);
        const auto* t = world.tryGetConst<Transform>(e);
        if (!c || !t || !(c->layer & layers)) return;
        const Real gap = colliderGap(*c, t->pos, p);
        if (gap <= reach) fn(e, *c, *t, gap);
    });
}

// Gap from p to the nearest collider edge within `reach` (`reach` when there is none).
inline Real nearestColliderGap(const World& world, const SpatialHash& hash, Vec3 p, Real reach, Real maxExtent, uint8_t layers = 0xFF) {
    Real best = reach;
    forEachColliderNear(world, hash, p, reach, maxExtent, layers, [&](Entity, const ColliderShape&, const Transform&, Real gap) { best = fxMin(best, gap); });
    return best;
}

// Saves carry ColliderShape once a game uses it (call from setup; idempotent).
inline void registerColliderShape(Simulation& sim) {
    PersistentEcsRegistry::ComponentValue probe;
    if (!sim.persistentEcs().componentDefault("game.collider_shape", probe))
        sim.registerPersistentComponent<ColliderShape>("game.collider_shape", 1);
}

}  // namespace aiverse::game
