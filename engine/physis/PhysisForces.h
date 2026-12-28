// PHYSIS Stage 11: generic environmental force policy.
// No Box3D, renderer, water service, or gameplay game dependency.
// Units: positions metres, velocities metres/second, acceleration m/s^2,
// area m^2, mass kg, force Newtons; Y is up.
#pragma once
#include "PhysisStorm.h"

namespace nemi::physis {

// Optional native ECS input. The host (Physics, movement, automation) owns the
// canonical motion and writes this proxy before a PHYSIS force-sampling pass.
struct ForceReceiver {
    Vec3 position{};
    Vec3 velocity{};
    Real massKg = Real::fromInt(1);
    Real dragCoefficient = Real::fromRatio(1, 2);
    Real areaSqMeters = Real::fromInt(1);
    Real airDensity = Real::fromRatio(1225, 1000);
    Real gravityScale = Real::fromInt(1);
    bool enabled = true;
};

struct ForceResult {
    Vec3 windVelocity{};
    Vec3 gravityAcceleration{};
    Vec3 aerodynamicForce{};
    Vec3 gravityForce{}; // FULL gravity; host subtracts built-in gravity if any
    Vec3 totalForce{};
};

struct ForceOutput {
    ForceResult result{};
    std::uint64_t sampledTick = 0;
    bool valid = false;
};

// Pure policy: quadratic drag F = 0.5 * rho * Cd * A * |wind - velocity| *
// (wind - velocity), plus total environmental gravity. Optional Box3D adapter
// subtracts its world's gravity before applying force to avoid double gravity.
inline void evaluateForces(const World& world, std::span<const ForceReceiver* const> receivers, std::span<ForceResult> results) {
    const auto winds = windRows(world);
    const auto pulls = gravityRows(world);
    std::array<Vec3, kCellBlock> places, wind, gravity;
    std::array<Real, 8 * kCellBlock> bodies;
    std::array<Real, 9 * kCellBlock> loads;
    std::array<std::size_t, kCellBlock> owner;
    std::size_t many = 0;
    const auto step = [&] {
        const auto at = std::span<const Vec3>(places).first(many);
        windsWithStorms(world, winds, at, std::span(wind).first(many));
        fledge::gravityAt<Real>(pulls.view(), at, std::span(gravity).first(many));
        fledge::windLoads<Real>(std::span(loads).first(9 * many), std::span<const Real>(bodies).first(8 * many),
                                std::span<const Vec3>(wind).first(many), std::span<const Vec3>(gravity).first(many));
        for (std::size_t i = 0; i < many; ++i) {
            const Real* f = &loads[9 * i];
            results[owner[i]] = {wind[i], gravity[i], {f[0], f[1], f[2]}, {f[3], f[4], f[5]}, {f[6], f[7], f[8]}};
        }
        many = 0;
    };
    for (std::size_t i = 0; i < receivers.size(); ++i) {
        results[i] = {};
        const auto* r = receivers[i];
        if (!r || !r->enabled || r->massKg <= Real{}) continue;
        places[many] = r->position;
        const Real numbers[8] = {r->velocity.x, r->velocity.y, r->velocity.z, r->massKg, r->dragCoefficient, r->areaSqMeters, r->airDensity, r->gravityScale};
        std::copy_n(numbers, 8, &bodies[8 * many]);
        owner[many] = i;
        if (++many == kCellBlock) step();
    }
    if (many) step();
}
inline ForceResult evaluateForces(const World& world, const ForceReceiver& receiver) {
    const ForceReceiver* const one = &receiver;
    ForceResult out;
    evaluateForces(world, std::span(&one, 1), std::span(&out, 1));
    return out;
}

// This ECS system *only publishes outputs*. Never integrates movement and
// never steps Box3D; consumer physics chooses when/how to apply the result.
inline void advanceForces(World& world) {
    const auto* state = world.resourceConst<State>();
    if (!state) throw std::logic_error("PHYSIS not initialized");
    auto* outputs = world.prepareExistingWrite<ForceOutput>();
    if (!outputs) return;
    const World& read = world;
    std::vector<std::size_t> rows;
    std::vector<const ForceReceiver*> receivers;
    for (std::size_t i = 0; i < outputs->size(); ++i) {
        const Entity entity = outputs->entityAt(i);
        if (!world.alive(entity)) continue;
        world.notifyComponentChange<ForceOutput>(entity);
        rows.push_back(i);
        receivers.push_back(read.tryGetConst<ForceReceiver>(entity));
    }
    std::vector<ForceResult> results(rows.size());
    evaluateForces(read, receivers, results);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const auto* receiver = receivers[i];
        outputs->dataAt(rows[i]) = {results[i], state->tick, receiver && receiver->enabled && receiver->massKg > Real{}};
    }
}

} // namespace nemi::physis
