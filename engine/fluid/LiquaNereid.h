#pragma once
// LIQUA -> NEREID hand-over: particle liquid that reaches a NEREID water body (a lake, a river, the ocean) joins
// that body and leaves the particle solver. NEREID stays the owner of surface water; LIQUA only removes the
// particles below the body's surface inside its footprint and counts the volume handed over, which the water
// body's owner may use (level, flow, ripples). Opt-in: call installNereidHandover after install() and after the
// NEREID water persistence (registerNereidWaterPersistence) in Simulation::setup.
#include "LiquaEcs.h"
#include "LiquaZone.h"
#include "engine/sim/Simulation.h"
#include "engine/world/nereid/NereidWater.h"
#include <type_traits>

namespace nemi::fluid {

struct LiquaNereidLink {
    Entity volume = kNullEntity;
    Entity water = kNullEntity; // one NEREID body; kNullEntity = every enabled body
    bool enabled = true;
    uint32_t handed = 0;        // particles handed over so far
    Real handedVolume{};        // cubic metres handed over so far (from handed and the volume's spacing)
};

// Volume of n particles at the rest spacing (cubic metres), multiplied in an order that keeps Q16 precision.
template <class S>
inline S liquaParticleVolume(const BasicLiquaParams<S>& p, uint32_t n = 1) {
    const S d = p.spacing * p.h;
    return ((d * S::fromInt(n)) * d) * d;
}

// Once per tick after liqua.step. Bodies are visited in the NEREID pool's dense order (saved by the registry).
inline void handOverToNereid(World& world) {
    world.eachExisting<LiquaNereidLink>([&](Entity, LiquaNereidLink& link) {
        if (!link.enabled) return;
        LiquaVolume* vol = world.tryGet<LiquaVolume>(link.volume);
        if (!vol || !vol->solver.configured() || vol->solver.size() == 0) return;
        if (liquaVolumeHasZone(world, link.volume)) return;   // a particle zone gives its volume back itself
        fledge::LiquidWaters waters;
        const auto add = [&](const lib::nereid::WaterBodyComponent& b) {
            if (!lib::nereid::validWaterBody(b)) return;
            waters.shapes.push_back(int32_t(b.footprint));
            waters.numbers.insert(waters.numbers.end(), {b.center.x, b.center.z, b.halfExtents.x, b.halfExtents.y, b.radius, b.bottomY, b.surfaceY});
        };
        if (link.water != kNullEntity) {
            if (const auto* b = world.tryGetConst<lib::nereid::WaterBodyComponent>(link.water)) add(*b);
        } else {
            world.eachExistingConst<lib::nereid::WaterBodyComponent>([&](Entity, const lib::nereid::WaterBodyComponent& b) { add(b); });
        }
        // What is inside a footprint, at or above its floor and below its surface, leaves the solver.
        const uint32_t removed = waters.shapes.empty() ? 0 : vol->solver.drain(fledge::LiquidRegion::Waters, waters.numbers, waters.shapes);
        link.handed += removed;
        link.handedVolume = liquaParticleVolume(vol->solver.params(), link.handed);
    });
}

inline void io(Archive& a, LiquaNereidLink& l) { a(l.volume, l.water, l.enabled, l.handed, l.handedVolume); }

inline void installNereidHandover(Simulation& sim) {
    sim.registerPersistentComponent<LiquaNereidLink>("liqua.nereid", 1);
    sim.addSystem(SystemAccess::named("liqua.nereid")
        .read<LiquaZone, lib::nereid::WaterBodyComponent>().write<LiquaVolume, LiquaNereidLink>(), [](Simulation& s) { handOverToNereid(s.world()); });
}

} // namespace nemi::fluid
