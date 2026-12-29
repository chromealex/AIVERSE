// Opt-in PHYSIS consumers. The owning host supplies authoritative positions,
// frame, and unit conversion; this adapter never creates gravity fields.
#pragma once
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/world/GranularEcs.h"
#include "engine/world/MorphEcs.h"
#include "engine/physis/PhysisGravity.h"
#include <optional>
#include <utility>

namespace nemi::lib::worldprocess {
struct GravitySample {
    Vec3 acceleration{}; // PHYSIS coordinate frame, m/s^2
    Vec3 local{};        // east/up/south axes of the supplied local frame
};
// physisPositionMeters must be expressed in exactly the same coordinates
// as the PHYSIS GravityField centers. Do not use a render/orbit position.
inline GravitySample sampleGravity(const World& world,const SurfaceFrame& frame,
                                    Vec3 physisPositionMeters){
    const auto gravity=physis::gravityAt(world,physisPositionMeters);
    return {gravity,frame.localVector(gravity)};
}
inline bool validLocalGravity(Vec3 g){
    // PHYSIS caps components at 200; any unit-basis projection is <= 600.
    constexpr auto cap=Real::fromInt(600);
    return g.x>=-cap&&g.x<=cap&&g.y>=-cap&&g.y<=cap&&g.z>=-cap&&g.z<=cap;
}
// MORPH is a local quantized deformation solver, not Newtonian integration.
// Host provides the conversion from m/s^2 to authored impulse per tick,
// accounting for its units and tick rate; never double-apply rigid gravity.
// For rotated rigid bodies use their actual local frame, not terrain axes.
inline std::optional<morph::Force> morphGravityForce(Entity node,Vec3 local,
                                                     Real impulseScale){
    if(!node.valid()||!validLocalGravity(local)||impulseScale<Real{}||
       impulseScale>Real::fromInt(1000))return {};
    morph::Force force{node,(local.x*impulseScale).toInt(),
        (local.y*impulseScale).toInt(),(local.z*impulseScale).toInt(),true};
    if(!morph::valid(force))return {};
    return force;
}
// GRANULAR's legacy field is a 2D vertical section: +x east, +row down.
// Quantize the in-plane acceleration to the dominant cardinal direction.
// No motion below the dead zone. The out-of-plane component is not simulated.
enum class GravityAxis {None,Down,Up,Left,Right};
inline std::optional<GravityAxis> granularGravityAxis(Vec3 local,
        Real deadZone=Real::fromRatio(1,100)){
    if(!validLocalGravity(local)||deadZone<Real{})return {};
    const auto x=fxAbs(local.x),y=fxAbs(local.y);
    if(fxMax(x,y)<=deadZone)return GravityAxis::None;
    if(y>=x)return local.y < Real{}?GravityAxis::Down:GravityAxis::Up;
    return local.x < Real{}?GravityAxis::Left:GravityAxis::Right;
}
static_assert(int(GravityAxis::None)==int(granular::Way::None)&&int(GravityAxis::Down)==int(granular::Way::Down)&&
              int(GravityAxis::Up)==int(granular::Way::Up)&&int(GravityAxis::Left)==int(granular::Way::Left)&&
              int(GravityAxis::Right)==int(granular::Way::Right));
inline std::optional<granular::Way> granularWay(Vec3 local){
    const auto axis=granularGravityAxis(local);
    if(!axis)return {};
    return granular::Way(*axis);
}
// The original field's dimensions, obstacles and source coordinates stay
// unchanged. This is directional 2D settlement, not continuous acceleration.
inline bool settleWithGravity(granular::Field& field,uint32_t tick,Vec3 local){
    if(!field.enabled)return granular::settle(field,tick);
    const auto way=granularWay(local);
    return way&&granular::settle(field,tick,nullptr,*way);
}
// Resolver: optional<Vec3>(const World&, Entity), in the field's local frame.
// Unknown placement fails the entire staged tick without committing sources.
template<class Resolver>
inline bool advanceGranularWithGravity(World& world,uint32_t tick,
                                       const Resolver& resolver){
    return granular::advance(world,tick,[&](const World& read,Entity e)->std::optional<granular::Way>{
        const auto local=resolver(read,e);
        if(!local)return {};
        return granularWay(*local);
    });
}
// Register INSTEAD OF the legacy granular::install; never install both.
template<class Resolver>
inline void installGranularWithGravity(Simulation& sim,SystemAccess resolverAccess,Resolver resolver){
    granular::registerPersistence(sim);
    sim.addSystem(SystemAccess::named(resolverAccess.name)
        .read<granular::Source>()
        .write<granular::Field>()
        .include(resolverAccess).stage("granular"), [resolver=std::move(resolver)](Simulation& s){
        (void)advanceGranularWithGravity(s.world(),s.tick(),resolver);
    });
}
} // namespace nemi::lib::worldprocess
