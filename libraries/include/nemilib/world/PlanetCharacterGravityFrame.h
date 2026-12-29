// Canonical orientation for existing character/collision owners. No movement
// integration or additional gravity field; the caller owns heading continuity.
#pragma once
#include "engine/fledge/InPlace.h"
#include "engine/fledge/PlanetSteps.h"
#include <array>
#include "SurfaceGravitySupport.h"
#include "engine/core/FixedQuaternion.h"
#include <string_view>

namespace nemi::lib::worldprocess {
struct PlanetCharacterGravityFrame {
    int body=-1;
    Vec3 acceleration{},up{};
    Real magnitude{};
    FixedQuaternion rotation{};
    bool allowGround=false;
};
inline std::optional<PlanetCharacterGravityFrame> planetCharacterGravityFrame(
        const World& world,const game::Surface& surface,Vec3 position,
        std::string_view body,Vec3 forward,Real minimumGravity=Real::fromRatio(1,20)){
    if(!fledge::soundWay<Real>(fledge::inPlace<const Real,3>(forward),minimumGravity))return {};
    const auto frame=surfaceFrame(&surface,position);
    if(!frame||surface.bodies[size_t(frame->body)].id!=body)return {};
    PlanetCharacterGravityFrame out;
    out.body=frame->body;out.acceleration=physis::gravityAt(world,position);
    // Even weak nonzero gravity uses its actual direction whenever Fixed
    // normalization is reliable. Near-zero uses radial orientation only.
    const std::array<Real,9> axes{frame->east.x,frame->east.y,frame->east.z,frame->up.x,frame->up.y,frame->up.z,
        frame->south.x,frame->south.y,frame->south.z};
    std::array<Real,7> stand;
    const int holds=fledge::upright<Real>(fledge::inPlace<const Real,3>(out.acceleration),axes,
        fledge::inPlace<const Real,3>(forward),minimumGravity,stand);
    if(holds<0)return {};
    out.up={stand[0],stand[1],stand[2]};out.magnitude=stand[6];out.allowGround=holds==1;
    const auto q=fxQuaternionLookRotation({stand[3],stand[4],stand[5]},out.up);
    if(!q)return {};
    out.rotation=*q;return out;
}
} // namespace nemi::lib::worldprocess
