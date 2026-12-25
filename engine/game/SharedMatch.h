// What a client that does not run the simulation needs of the grid side of a shared match: to draw it and to predict its
// own character against it (engine/net/authority/Session.h, engine/view/game/GridSceneView.h). docs/game-format.md.
#pragma once
#include "engine/core/Archive.h"
#include "engine/core/ECS.h"
#include "engine/sim/HostSystems.h"
#include <cstdint>
#include <vector>

namespace aiverse { class Simulation; }
namespace aiverse::game {
// A copy of one unit, building or projectile at a tick. Never simulation state.
struct GridObject {
    enum Flags : uint8_t { kProjectile = 1, kMoving = 2, kAttacking = 4, kSolid = 8, kAllFlags = 15 };
    Entity entity;
    uint16_t type = 0xffff;       // projectiles: type of the unit that fired it, 0xffff = unknown
    uint8_t owner = 0, flags = 0;
    int8_t weapon = -1;           // projectiles: weapon of `type`
    uint8_t hp = 255, build = 255;   // shares of 255
    Vec3 pos{}, facing{};
    GridBody body{};              // with kSolid
    bool is(Flags f) const { return (flags & f) != 0; }
    bool operator==(const GridObject&) const = default;
    friend void io(Archive& a, GridObject& o) {
        a(o.entity.index, o.entity.gen, o.type, o.owner, o.flags, o.weapon, o.hp, o.build, o.pos, o.facing);
        if (o.is(kSolid)) a(o.body);
    }
};
// The grid objects near `center` that player `viewer` may see (own, allied, or in its sight), in entity order and at most
// `limit` of them. Characters are not among them. Empty outside a shared match.
std::vector<GridObject> gridObjects(Simulation&, uint8_t viewer, Vec3 center, Real radius, size_t limit);
}
