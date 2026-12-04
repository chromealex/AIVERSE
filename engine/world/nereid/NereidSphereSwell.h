#pragma once
#include "NereidSphereWater.h"
#include "NereidSwellFrame.h"

namespace aiverse::lib::nereid {
inline SwellFrame sphereSwellFrame(const WaterSphereWavesComponent& waves, Fixed seconds) {
    if (!validWaterSphereWaves(waves) || !waves.amplitude.raw) return {};
    const Fixed turns = seconds / waves.period;
    const double scale = waves.cycles.toDouble() / waves.direction.length().toDouble();
    return {float(waves.direction.x.toDouble()*scale), float(waves.direction.y.toDouble()*scale),
            float(waves.direction.z.toDouble()*scale),
            float(Fixed::fromRaw(turns.raw % Fixed::kOne).toDouble()), float(waves.amplitude.toDouble())};
}

// A completed step increments tick after sampling. Use the same fixed clock as
// the water system, including after a snapshot restore or a paused frame.
template<class Anchor>
void collectSphereSwells(const World& world, uint32_t tick, Fixed dt, size_t bodies,
                         Anchor anchor, std::vector<SwellFrame>& out) {
    out.clear();
    if (!world.countExisting<WaterSphereWavesComponent>()) return;
    const Fixed seconds = dt * Fixed::fromInt(tick ? tick - 1 : 0);
    out.resize(bodies);
    for (size_t i = 0; i < bodies; ++i) {
        const Vec3 center = anchor(int(i));
        Entity selected{};
        const WaterSphereComponent* sea = nullptr;
        world.eachExistingConst<WaterSphereComponent>([&](Entity e, const WaterSphereComponent& s) {
            if (!world.alive(e) || s.center != center || !validWaterSphere(s)) return;
            if (!sea || s.priority > sea->priority ||
                (s.priority == sea->priority && (s.surfaceRadius > sea->surfaceRadius ||
                 (s.surfaceRadius == sea->surfaceRadius && e.packed() < selected.packed())))) {
                selected = e;
                sea = &s;
            }
        });
        if (sea) {
            const auto* waves = world.tryGetConst<WaterSphereWavesComponent>(selected);
            if (waves) out[i] = sphereSwellFrame(*waves, seconds);
        }
    }
}
} // namespace aiverse::lib::nereid
