#include "engine/mechanics/EcsKinematicProjectileSystems.h"
#include "engine/mechanics/EcsProjectileSystems.h"
#include "engine/mechanics/TelegraphDecals.h"
#include "engine/core/Columns.h"
#include "engine/fledge/InPlace.h"
#include <cstddef>

namespace nemi::lib::mechanics {
using namespace fledge::detail;
using fledge::inPlace;
#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

namespace {
using Shot = KinematicProjectileComponent;
static_assert(sizeof(Shot) == 15 * 8 && offsetof(Shot, position) == 24 && offsetof(Shot, destination) == 48 && offsetof(Shot, elapsed) == 23 * 4 &&
              offsetof(Shot, duration) == 24 * 4 && offsetof(Shot, distancePerTick) == 13 * 8 && offsetof(Shot, mode) == 112 && offsetof(Shot, alive) == 113 &&
              offsetof(Shot, arrived) == 114 && int(KinematicMotionMode::Pursuit) == 1);
template <class T> Items seen(std::span<Shot> shots) { return {shots.data(), shots.size() * sizeof(Shot) / sizeof(T), sizeof(T)}; }
} // namespace

bool stepKinematicProjectile(Shot& shot) {
    const std::span<Shot> one(&shot, 1);
    return CALL(homing_step)(seen<Real>(one), seen<std::uint32_t>(one), seen<std::uint8_t>(one)) >= 0;
}
void flyKinematicProjectiles(std::span<Shot> shots, std::span<const Entity> owners, std::vector<std::int32_t>& gone, std::vector<std::int32_t>& landed) {
    gone.resize(shots.size());
    landed.resize(shots.size());
    std::int32_t many[2]{};
    const SmallMemory memory;
    CALL(homing_fly)(seen<Real>(shots), seen<std::uint32_t>(shots), seen<std::uint8_t>(shots), fledge::entities(owners), items(std::span(gone)), items(std::span(landed)),
                     items(std::span(many)));
    gone.resize(std::size_t(many[0]));
    landed.resize(std::size_t(many[1]));
}
void inEntityOrder(std::span<const Entity> owners, std::span<std::int32_t> list) {
    const ThreadMemory memory;
    nemi_fdg_homing_in_order(fledge::entities(owners), items(list), std::int32_t(list.size()));
}

void bounceProjectile(Vec3& velocity, Vec3 normal, Real fraction, const BounceMotionConfig& config, Real& part) {
    const Real n[8] = {velocity.x, velocity.y, velocity.z, normal.x, normal.y, normal.z, config.bounceDivisor, config.impactFractionInset};
    Real out[4];
    CALL(homing_bounce)(items(std::span(n)), value(fraction), items(std::span(out)));
    velocity = {out[0], out[1], out[2]};
    part = out[3];
}

static_assert(sizeof(DecalVertex) == sizeof(::AreaMarkPoint) && offsetof(DecalVertex, rgba) == offsetof(::AreaMarkPoint, colour));
std::vector<DecalVertex> telegraphDecal(const TelegraphView& v, float groundY, bool own, const TelegraphColors& colors, int segments) {
    if (!v.live || v.phase == AttackPhase::Idle) return {};
    const auto f = [](Real r) { return float(r.toDouble()); };
    const float n[8] = {f(v.pose.origin.x), f(v.pose.origin.y), f(v.pose.yaw), f(v.radius), f(v.inner), f(v.halfAngle), f(v.length), f(v.halfWidth)};
    const ThreadMemory memory;
    return copiedAs<DecalVertex>(nemi_fdg_area_marks(int32_t(v.shape), items(std::span(n)), groundY, float(v.progressMilli) / 1000.f,
                                                     own ? colors.ownBack : colors.enemyBack, own ? colors.ownFill : colors.enemyFill, segments));
}

} // namespace nemi::lib::mechanics
