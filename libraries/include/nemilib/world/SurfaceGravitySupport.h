// Read-only PHYSIS support policy for any surface locomotion consumer.
// Does not integrate movement, provide adhesion or resolve collisions.
#pragma once
#include "engine/core/FixedMath.h"
#include "engine/fledge/InPlace.h"
#include "engine/fledge/PlanetSites.h"
#include "engine/world/WorldProcessSurfaceFrame.h"
#include "engine/physis/PhysisGravity.h"
#include <array>
#include <optional>

namespace nemi::lib::worldprocess {
enum class GravitySupportStatus { Supported, Airborne, WeakGravity, Outward, TooSteep };
struct GravitySupportSettings {
    Real groundTolerance=Real::fromRatio(1,8); // metres
    Real minimumGravity=Real::fromRatio(1,20); // m/s^2
    Real minimumInwardCosine=Real::fromRatio(1,2); // <=60 degrees to inward terrain normal
};
inline bool valid(const GravitySupportSettings& settings){
    return settings.groundTolerance>=Real{}&&settings.groundTolerance<=Real::fromInt(2)&&
        settings.minimumGravity>Real{}&&settings.minimumGravity<=Real::fromInt(200)&&
        settings.minimumInwardCosine>Real{}&&settings.minimumInwardCosine<=Real::fromInt(1);
}
struct GravitySupportSample {
    int body=-1,cell=-1;
    Vec3 acceleration{},normal{},tangentAcceleration{};
    Real signedClearance{},inwardAcceleration{};
    GravitySupportStatus status=GravitySupportStatus::Airborne;
    bool supported()const{return status==GravitySupportStatus::Supported;}
};
// Read canonical terrain slope, NOT radial up alone. The optional normal
// for a planar host must come from its existing ground/collision owner.
// In Fledge: planet_sites.fdg. No implicit PHYSIS field creation or movement-layer switch.
inline std::optional<GravitySupportSample> classifyGravitySupport(
        Vec3 acceleration,Vec3 outwardNormal,Real signedClearance,
        GravitySupportSettings settings={}){
    const std::array<Real,3> rules{settings.groundTolerance,settings.minimumGravity,settings.minimumInwardCosine};
    fledge::Room<Real,7> told;
    const auto status=fledge::holdOnGround<Real>(fledge::inPlace<const Real,3>(acceleration),fledge::inPlace<const Real,3>(outwardNormal),signedClearance,rules,std::span<Real,7>(told.data(),7));
    if(status<0)return {};
    GravitySupportSample sample;
    sample.acceleration=acceleration;sample.normal={told[0],told[1],told[2]};sample.tangentAcceleration={told[3],told[4],told[5]};
    sample.inwardAcceleration=told[6];sample.signedClearance=signedClearance;sample.status=GravitySupportStatus(status);
    return sample;
}
inline std::optional<GravitySupportSample> samplePlanetGravitySupport(
        const World& world,const game::Surface& surface,Vec3 position,
        GravitySupportSettings settings={}){
    const auto frame=surfaceFrame(&surface,position);
    if(!frame)return {};
    int face=0;Real a{},b{};
    surface.cubeOf(frame->body).faceFromDir(position-game::Surface::anchor(frame->body),face,a,b);
    const auto normal=surface.faceNormal(frame->body,face,a,b);
    auto sample=classifyGravitySupport(physis::gravityAt(world,position),normal,
        surface.altitude(position)-surface.heightAt(position),settings);
    if(sample){sample->body=frame->body;sample->cell=frame->cell;}
    return sample;
}
} // namespace nemi::lib::worldprocess
