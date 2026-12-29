#pragma once
// LIQUA particle zone: particles only in a cylinder around a point (the camera, a boat, a swimmer), the rest of the
// water stays NEREID's heightfield surface. Each tick the zone
//   - finds its water: the NEREID body covering its centre (highest priority) or its own `level`;
//   - gives back the particles that left it (radius + margin, or far below its floor) and counts them;
//   - fills the lattice cells that entered it (below the surface, above the zone floor and the ground) with liquid
//     at rest;
//   - moves the solver's zone boundary (Liqua.h: floor and side act as water at rest outside), so the particles
//     inside behave like part of the larger body.
// The volume must be open ("bounds": "open"). NEREID hand-over (LiquaNereid.h) skips volumes with a zone: the zone
// itself gives the volume back. Everything here is deterministic (fixed lattice, fixed loop order), so a zone that
// follows an entity is fine in lockstep; a zone that follows the local camera must live in a view-only world
// (GameLiquids.h does that for "follow": "camera").
#include "LiquaEcs.h"
#include "engine/sim/Simulation.h"
#include "engine/world/nereid/NereidWater.h"

namespace nemi::fluid {

template <class S>
struct BasicLiquaZone {
    Entity volume = kNullEntity;
    Entity water = kNullEntity;    // one NEREID body; kNullEntity = the highest-priority body covering the centre
    Entity follow = kNullEntity;   // entity with a WorldTransform the zone follows; kNullEntity = `center`
    BasicVec3<S> center{};         // world metres (y unused)
    S radius = S::fromInt(4);
    S depth = S::fromInt(2);       // metres of water below the surface that become particles
    S margin = S::fromRatio(1, 2); // metres past the radius before splashes are given back
    bool hasLevel = false;         // no NEREID body covers the centre: use `level` as the surface
    S level{};
    bool enabled = true;
    // state
    bool placed = false;           // the lattice was filled around placedCenter for placedTop/placedBottom
    BasicVec3<S> placedCenter{};
    S placedTop{}, placedBottom{};
    uint64_t spawned = 0, returned = 0;
};
using LiquaZone = BasicLiquaZone<Real>;

template <class S>
struct BasicLiquaZoneWater { bool found = false; S top{}, bottom{}; };
using LiquaZoneWater = BasicLiquaZoneWater<Real>;

// A zone's water from a surface (top) and floor (bottom), the floor raised to the zone's depth below the surface.
template <class S>
inline BasicLiquaZoneWater<S> liquaZoneWaterAt(const BasicLiquaZone<S>& z, bool found, S top, S bottom) {
    BasicLiquaZoneWater<S> w;
    if (!found && z.hasLevel) { found = true; top = z.level; bottom = z.level - z.depth; }
    if (!found) return w;
    w.found = true; w.top = top; w.bottom = bottom < top - z.depth ? top - z.depth : bottom;
    return w;
}

// The zone's water at a world point: the given body, else the highest-priority enabled body covering it, else the
// zone's own level (the floor then is the zone's depth below it).
inline LiquaZoneWater liquaZoneWater(const World* world, const LiquaZone& z, const Vec3& at) {
    if (world) {
        const lib::nereid::WaterBodyComponent* best = nullptr;
        auto consider = [&](const lib::nereid::WaterBodyComponent& b) {
            if (!lib::nereid::validWaterBody(b) || !lib::nereid::coversXZ(b, at)) return;
            if (!best || best->priority < b.priority) best = &b;
        };
        if (z.water != kNullEntity) {
            if (const auto* b = world->tryGetConst<lib::nereid::WaterBodyComponent>(z.water)) consider(*b);
        } else {
            world->eachExistingConst<lib::nereid::WaterBodyComponent>(
                [&](Entity, const lib::nereid::WaterBodyComponent& b) { consider(b); });
        }
        if (best) return liquaZoneWaterAt(z, true, best->surfaceY, best->bottomY);
    }
    return liquaZoneWaterAt(z, false, Real{}, Real{});
}

struct LiquaZoneStep { uint32_t spawned = 0, returned = 0; };

// One zone update around `center` (world metres). Call once per tick after the volume's step.
template <class S>
inline LiquaZoneStep liquaZoneUpdate(BasicLiquaSolver<S>& s, BasicLiquaZone<S>& z, const BasicVec3<S>& center,
                                     const BasicLiquaZoneWater<S>& water) {
    if (!s.configured() || !s.params().open) return {};
    const auto p = s.params();
    const size_t before = s.size();
    const bool on = z.enabled && water.found && water.bottom < water.top;   // else no water here: give everything back
    const auto step = fledge::stepLiquidZone(liquaSetup(p), s.solid(), s.rows(), {center.x, center.z, z.radius, z.margin, z.placedCenter.x, z.placedCenter.z, z.placedTop,
                                             z.placedBottom, water.top, water.bottom}, on, z.placed, spatial::kMaxGpuQueryEntries);
    s.keepFirst(step.stay);
    LiquaZoneStep out{s.put(step.added, {}, 0, p.ambientTemp), uint32_t(before - step.stay)};
    if (step.end == fledge::LiquidZoneEnd::NoRoom) {
        if (z.placedTop != water.top || z.placedBottom != water.bottom) z.placed = false;
        return out;
    }
    z.placed = on;
    if (on) {
        s.setZone(true, center.x, center.z, z.radius, water.top + p.h, water.bottom);
        z.placedCenter = center;
        z.placedTop = water.top;
        z.placedBottom = water.bottom;
    } else s.setZone(false, p.zoneX, p.zoneZ, p.zoneRadius, p.zoneTop, p.zoneBottom);
    z.spawned += out.spawned;
    z.returned += out.returned;
    return out;
}

// Once per tick after liqua.step: every enabled zone around its followed entity or its centre.
inline void stepZones(World& world) {
    world.eachExisting<LiquaZone>([&](Entity, LiquaZone& z) {
        LiquaVolume* vol = world.tryGet<LiquaVolume>(z.volume);
        if (!vol || !vol->enabled) return;
        Vec3 c = z.center;
        if (z.follow != kNullEntity)
            if (const auto* t = world.tryGetConst<WorldTransform>(z.follow)) c = t->position;
        z.center = c;
        liquaZoneUpdate(vol->solver, z, c, liquaZoneWater(&world, z, c));
    });
}

inline bool liquaVolumeHasZone(const World& world, Entity volume) {
    bool any = false;
    world.eachExistingConst<LiquaZone>([&](Entity, const LiquaZone& z) { any = any || (z.enabled && z.volume == volume); });
    return any;
}

inline void io(Archive& a, LiquaZone& z) {
    a(z.volume, z.water, z.follow, z.center, z.radius, z.depth, z.margin, z.hasLevel, z.level, z.enabled);
    a(z.placed, z.placedCenter, z.placedTop, z.placedBottom, z.spawned, z.returned);
}

// Opt-in: after install() (and after the NEREID water persistence when the zone reads NEREID bodies).
inline void installZones(Simulation& sim) {
    sim.registerPersistentComponent<LiquaZone>("liqua.zone", 1);
    // Reads the NEREID bodies and followed transforms; changes only the zone and its volume (particles are solver
    // data inside LiquaVolume, no entity is created or removed).
    sim.addSystem(SystemAccess::named("liqua.zone")
                      .read<lib::nereid::WaterBodyComponent, WorldTransform>()
                      .write<LiquaZone, LiquaVolume>()
                      .stage("simulation.fluid"),
                  [](Simulation& s) { stepZones(s.world()); });
}

} // namespace nemi::fluid
