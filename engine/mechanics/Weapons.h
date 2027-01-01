#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/core/FixedMath.h"
#include "engine/core/Random.h"
#include "engine/mechanics/world/SpatialWorld.h"
#include <optional>
namespace nemi::lib::mechanics {
struct RecoilConfig {Real yawImpulse=Real::fromRatio(1,1000),pitchImpulse=Real::fromRatio(1,100),recovery=Real::fromRatio(1,1000),maximum=Real::fromRatio(1,8);};
struct RecoilState {Real yaw{},pitch{};};
// The rules are in Fledge (engine/fledge/small_arms.fdg).
bool stepRecoil(const RecoilConfig& c,RecoilState& s,bool fired);
std::optional<Vec2> sampleSpread(Random& rng,Real halfAngle);
struct ProjectileConfig {Real gravity=20_fx,radius=Real::fromRatio(1,20),retention=Real::fromRatio(3,4);uint32_t lifetime=600,maxBounces=0;};
struct ProjectileState {Vec3 position{},velocity{};uint32_t age=0,bounces=0;bool alive=true;};
struct ProjectileImpact {uint32_t collider=0;Vec3 point{},normal{};bool bounced=false;};
struct ProjectileStep {bool accepted=false;std::optional<ProjectileImpact> impact;};
ProjectileStep stepProjectile(const ProjectileConfig& c,ProjectileState& state,const world::SpatialWorld& world,Real dt);
// At most one impact per tick; unspent travel after a ricochet is discarded deliberately.
// Damage, ownership, ammo/cooldowns and spawn commands stay with the existing combat owner.
}
