// Read-only signed horizontal clearance for native authoring/presentation.
// Does not replace authoritative coversWaterBody or change water schemas.
#pragma once
#include "NereidGeometry.h"
#include <optional>

namespace nemi::lib::nereid {
inline std::optional<Real> waterFootprintDistance(
        const WaterBodyComponent& body,const WaterGeometryComponent* geometry,Vec2 point) {
    if(!body.enabled||body.surfaceY<=body.bottomY)return std::nullopt;
    if(geometry&&geometry->enabled) {
        Real out{};
        if(geometry->kind>WaterGeometryKind::RiverSpline ||
           !WaterMath::bank(waterShape(*geometry),geometry->kind==WaterGeometryKind::RiverSpline,point.x,point.y,out))return std::nullopt;
        return out;
    }
    const Vec2 delta=point-Vec2{body.center.x,body.center.z};
    switch(body.footprint) {
        case WaterFootprint::Infinite:return -1000000000_fx;
        case WaterFootprint::Disc:
            if(body.radius<=0_fx)return std::nullopt;
            return delta.length()-body.radius;
        case WaterFootprint::Box: {
            if(body.halfExtents.x<=0_fx||body.halfExtents.y<=0_fx)return std::nullopt;
            return WaterMath::boxBank(delta.x,delta.y,body.halfExtents.x,body.halfExtents.y);
        }
        default:return std::nullopt;
    }
}
} // namespace nemi::lib::nereid
