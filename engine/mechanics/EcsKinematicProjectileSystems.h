// Deterministic non-physical projectile motion for any game.
// Kinematic projectiles do not query collision or integrate rigid-body forces.
// The host resolves target lifetime and applies damage in a later system.
#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/EcsMechanicSystems.h"
#include "engine/core/Fixed.h"
#include <cstdint>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace nemi::lib::mechanics {

enum class KinematicMotionMode : uint8_t {
    TimedEndpoint, // travel completes after a fixed number of simulation ticks
    Pursuit        // move by a fixed distance each tick toward the current aim
};

struct KinematicProjectileComponent {
    Vec3 origin{}, position{}, destination{};
    Entity owner=kNullEntity;
    Entity target=kNullEntity;
    uint32_t shotId=0;
    uint32_t elapsed=0, duration=1; // also the maximum lifetime for Pursuit
    Real distancePerTick{};        // only used by Pursuit, not by TimedEndpoint
    KinematicMotionMode mode=KinematicMotionMode::TimedEndpoint;
    bool alive=true, arrived=false;
};

struct KinematicArrivalEvent {
    Entity projectile=kNullEntity, owner=kNullEntity, target=kNullEntity;
    uint32_t shotId=0;
    Vec3 position{};
};

// Pure non-physical pursuit step shared by real unit Projectile/Transform ECS
// and by the generic kinematic component. This intentionally preserves the
// engine moveTowards rounding and arrival semantics, including a moving aim.
inline bool advanceKinematicPursuit(Vec3& position,Vec3 destination,
                                   Real distancePerTick) {
    return moveTowards(position,destination,distancePerTick);
}

// No physics, raycasts or RNG. The caller resolves moving targets before each
// Pursuit step. TimedEndpoint preserves its original fixed-tick interpolation.
// The arrived bit distinguishes a hit from a projectile that merely timed out.
// In Fledge: homing_shots.fdg.
bool stepKinematicProjectile(KinematicProjectileComponent& shot);
// All shots of a pool for one tick. `gone`: the rows of those that are over, `landed`: of those that arrived now, by entity.
void flyKinematicProjectiles(std::span<KinematicProjectileComponent> shots,std::span<const Entity> owners,
                             std::vector<std::int32_t>& gone,std::vector<std::int32_t>& landed);
void inEntityOrder(std::span<const Entity> owners,std::span<std::int32_t> rows);

// Games can substitute a deterministic target resolver that returns an updated
// destination every tick. A dead target may keep its last known destination.
struct KeepKinematicDestination {
    Vec3 operator()(Simulation&,const KinematicProjectileComponent& shot) const {
        return shot.destination;
    }
};

// ArrivalSink: void(Simulation&,const KinematicArrivalEvent&).
// Events are emitted in stable Entity-index order after the ECS traversal;
// swap-removal of older shots must not reorder same-tick damage callbacks.
// Despawn is deferred. The sink decides if a stale target takes damage.
// Do not register this system and the physical flight system for the same
// projectile entity.
template<class ArrivalSink,class DestinationResolver=KeepKinematicDestination>
void addKinematicProjectileSystem(Simulation& sim,std::string name,
                                  ArrivalSink onArrival,
                                  DestinationResolver resolveDestination={}, SystemAccess callbackAccess = {}) {
    sim.addSystem(SystemAccess::named(std::move(name))
        .write<KinematicProjectileComponent>().changesStructure().hasOrderedEffects()
        .include(callbackAccess),
        [onArrival=std::move(onArrival),
         resolveDestination=std::move(resolveDestination)](Simulation& current) mutable {
            World& world=current.world();
            auto* shots=world.prepareExistingWrite<KinematicProjectileComponent>();
            if(!shots)return;
            std::vector<std::int32_t> gone,landed;
            // Without a resolver all shots go at once. With one each shot asks for its aim just before it moves.
            if constexpr(std::is_same_v<DestinationResolver,KeepKinematicDestination>) {
                flyKinematicProjectiles(world.writeColumn<KinematicProjectileComponent>()->values(),shots->owners(),gone,landed);
            } else {
                const size_t count=shots->size();
                for(size_t i=0;i<count;++i) {
                    if(!world.alive(shots->entityAt(i)))continue;
                    auto& shot=shots->dataAt(i);
                    if(!shot.alive){gone.push_back(std::int32_t(i));continue;}
                    if(shot.mode==KinematicMotionMode::Pursuit)
                        shot.destination=resolveDestination(current,shot);
                    if(!stepKinematicProjectile(shot)||shot.alive)continue;
                    if(shot.arrived)landed.push_back(std::int32_t(i));
                    gone.push_back(std::int32_t(i));
                }
                inEntityOrder(shots->owners(),landed);
            }
            // The callbacks may change the pool: take all that they need before.
            std::vector<KinematicArrivalEvent> arrivals;
            std::vector<Entity> expired;
            for(const auto row:landed) {
                const auto& shot=std::as_const(*shots).dataAt(size_t(row));
                arrivals.push_back({shots->entityAt(size_t(row)),shot.owner,shot.target,shot.shotId,shot.position});
            }
            for(const auto row:gone)expired.push_back(shots->entityAt(size_t(row)));
            for(const auto& event:arrivals)onArrival(current,event);
            for(Entity entity:expired)world.destroyLater(entity);
        });
}
} // namespace nemi::lib::mechanics
