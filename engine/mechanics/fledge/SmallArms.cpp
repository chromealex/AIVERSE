// Kicks, spread and projectiles: small_arms.fdg.
#include "engine/fledge/Call.h"
#include "engine/mechanics/Weapons.h"
#include <array>

namespace nemi::lib::mechanics {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

bool stepRecoil(const RecoilConfig& c, RecoilState& s, bool fired) {
    static_assert(sizeof(RecoilState) == 2 * sizeof(Real) && sizeof(RecoilConfig) == 4 * sizeof(Real));
    return CALL(weapon_kicked)(items(std::span(&s.yaw, 2)), items(std::span(&c.yawImpulse, 4)), fired);
}

std::optional<Vec2> sampleSpread(Random& rng, Real halfAngle) {
    std::array<uint64_t, 2> chance{rng.state(), rng.increment()};
    std::array<Real, 2> out;
    if (!CALL(weapon_spread)(items(std::span(chance)), value(halfAngle), items(std::span(out)))) return {};
    rng.restore(chance[0], chance[1]);
    return Vec2{out[0], out[1]};
}

ProjectileStep stepProjectile(const ProjectileConfig& c, ProjectileState& state, const world::SpatialWorld& world, Real dt) {
    static_assert(sizeof(Vec3) == 3 * sizeof(Real));
    std::array<Real, 6> n{state.position.x, state.position.y, state.position.z, state.velocity.x, state.velocity.y, state.velocity.z};
    struct Ask {
        const world::SpatialWorld& world;
        const Vec3 from;
        const Real radius;
        std::array<Real, 7> ray{};
        uint32_t collider = 0;
    } ask{world, state.position, c.radius};
    const auto cast = [](void* to) -> bool {
        auto& a = *static_cast<Ask*>(to);
        const auto hit = a.world.cast(a.from, {a.ray[0], a.ray[1], a.ray[2]}, {a.radius, a.radius, a.radius});
        if (!hit.hit) return false;
        a.collider = hit.id;
        a.ray = {hit.fraction, hit.normal.x, hit.normal.y, hit.normal.z};
        return true;
    };
    const SmallMemory memory;
    const ::ShotFlight told = CALL(weapon_flown)(items(std::span(n)), items(std::span(&c.gravity, 3)), {.age = state.age, .bounces = state.bounces, .alive = state.alive}, c.lifetime, c.maxBounces, value(dt),
                                                 items(std::span(ask.ray)), {cast, &ask});
    if (!told.taken) return {};
    state = {{n[0], n[1], n[2]}, {n[3], n[4], n[5]}, uint32_t(told.shot.age), uint32_t(told.shot.bounces), told.shot.alive};
    if (!told.hit) return {true, {}};
    const auto& r = ask.ray;
    return {true, ProjectileImpact{ask.collider, {r[4], r[5], r[6]}, {r[1], r[2], r[3]}, told.bounced}};
}

} // namespace nemi::lib::mechanics
