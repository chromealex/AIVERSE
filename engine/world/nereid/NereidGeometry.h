// Nemi NEREID -- deterministic optional geometry for ECS water bodies.
// Pure geometry policy: no unit map, rendering, floating point or global cache.
#pragma once
#include "NereidWater.h"
#include "engine/fledge/Water.h"
#include <cstddef>
#include <span>
#include <vector>

namespace nemi::lib::nereid {

enum class WaterGeometryKind : uint8_t { Polygon=0, RiverSpline=1 };

// Polygon: x/z vertices, halfWidth ignored; first/last are implicitly joined.
// RiverSpline: centerline nodes, with interpolated halfWidth (metres).
struct WaterGeometryPoint {
    Real x{}, z{}, halfWidth{};
};
struct WaterGeometryComponent {
    WaterGeometryKind kind=WaterGeometryKind::Polygon;
    std::vector<WaterGeometryPoint> points;
    bool enabled=true; // false => use WaterBodyComponent's original footprint
};
inline constexpr size_t kMaxWaterGeometryPoints=256;

// The rules of water are written in Fledge (engine/fledge/water.fdg).
using WaterMath=fledge::WaterRules<Real>;
inline std::span<const Real> waterShape(const WaterGeometryComponent& geometry) {
    static_assert(sizeof(WaterGeometryPoint)==3*sizeof(Real));
    return {reinterpret_cast<const Real*>(geometry.points.data()),geometry.points.size()*3};
}

inline bool validWaterGeometry(const WaterGeometryComponent& geometry) {
    return geometry.kind<=WaterGeometryKind::RiverSpline &&
        WaterMath::goodShape(waterShape(geometry),geometry.kind==WaterGeometryKind::RiverSpline);
}

inline bool pointInWaterPolygon(const WaterGeometryComponent& geometry,Vec2 point) {
    return geometry.kind==WaterGeometryKind::Polygon &&
        WaterMath::covers(waterShape(geometry),false,point.x,point.y);
}

inline bool pointInWaterRiver(const WaterGeometryComponent& geometry,Vec2 point) {
    return geometry.kind==WaterGeometryKind::RiverSpline &&
        WaterMath::covers(waterShape(geometry),true,point.x,point.y);
}

inline bool coversWaterGeometry(const WaterGeometryComponent& geometry,Vec3 point) {
    if(!geometry.enabled)return false;
    if(geometry.kind==WaterGeometryKind::Polygon)
        return pointInWaterPolygon(geometry,point.xz());
    if(geometry.kind==WaterGeometryKind::RiverSpline)
        return pointInWaterRiver(geometry,point.xz());
    return false;
}

// An attached and enabled geometry overrides only the footprint, not height,
// priority, body identity or currents. Invalid geometry covers nothing.
// Without an enabled geometry, v1 Infinite/Box/Disc behavior is unchanged.
inline bool coversWaterBody(const WaterBodyComponent& body,
                            const WaterGeometryComponent* geometry,
                            Vec3 point) {
    if(!body.enabled || body.surfaceY<=body.bottomY)return false;
    if(geometry && geometry->enabled)return coversWaterGeometry(*geometry,point);
    return coversXZ(body,point);
}

// Archive intentionally bounds hostile/corrupted lengths before allocating.
// A missing geometry component on old v1 saves is supported by the ECS schema.
inline void io(Archive& a,WaterGeometryPoint& point) {
    a(point.x,point.z,point.halfWidth);
}
inline void io(Archive& a,WaterGeometryComponent& geometry) {
    a(geometry.kind,geometry.enabled);
    const uint32_t n=a.count(geometry.points.size());
    if(n>kMaxWaterGeometryPoints) {a.fail();return;}
    if(!a.writing())geometry.points.assign(n,WaterGeometryPoint{});
    for(uint32_t i=0;i<n && a.ok();++i)a(geometry.points[i]);
}

} // namespace nemi::lib::nereid
