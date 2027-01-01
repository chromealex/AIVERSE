// NEREID Stage 34 — optional deterministic vortex and eddy currents.
// Same fixed-point water-body ECS source; no GPU, PHYSIS or game coupling.
#pragma once
#include "NereidCurrentField.h"
#include <algorithm>
#include <cstddef>
#include <vector>

namespace nemi::lib::nereid {

// Horizontal X/Z centre and finite radius in metres. Positive circulation
// rotates counterclockwise in X/Z, positive radial pushes outward.
struct WaterVortex {
    Vec2 center{};
    Real radius=5_fx;
    Real circulation=2_fx;
    Real radial=0_fx;
};
struct WaterVortexFieldComponent {
    std::vector<WaterVortex> vortices;
    bool enabled=true;
};
inline constexpr size_t kMaxWaterVortices=16;
inline std::span<const Real> vortexNumbers(const WaterVortexFieldComponent& field) {
    static_assert(sizeof(WaterVortex)==5*sizeof(Real));
    return {reinterpret_cast<const Real*>(field.vortices.data()),field.vortices.size()*5};
}
inline bool validWaterVortexField(const WaterVortexFieldComponent& field) {
    return field.enabled && WaterMath::goodEddies(vortexNumbers(field));
}
// Unified resolved local flow used by both water samplers and presentation.
// River profile is optional; vortices may be attached to any footprint.
inline Vec3 waterCurrentWithVortices(
        const WaterBodyComponent& body,
        const WaterGeometryComponent* geometry,
        const WaterCurrentFieldComponent* current,
        const WaterVortexFieldComponent* vortices,
        Vec3 position) {
    const bool river=current && current->enabled && geometry && geometry->enabled &&
        geometry->kind==WaterGeometryKind::RiverSpline;
    Vec3 flow=body.flow;
    if(!river && (!vortices || !vortices->enabled)) { // most waters
        flow.x=fxClamp(flow.x,-1000_fx,1000_fx);
        flow.z=fxClamp(flow.z,-1000_fx,1000_fx);
        return flow;
    }
    using Numbers=std::span<const Real>;
    WaterMath::flowAt(flow,river?waterShape(*geometry):Numbers(),river?currentNumbers(*current):Numbers(),
        river?current->bankFade:Real{},vortices && vortices->enabled?vortexNumbers(*vortices):Numbers(),position.x,position.z);
    return flow;
}
// Local velocity due to a spatially bounded vortex field. The resolved
// water body still owns base flow; this is an additive optional component.
inline Vec3 waterVortexVelocity(const WaterVortexFieldComponent* field,
                               Vec3 point) {
    return waterCurrentWithVortices({},nullptr,nullptr,field,point);
}
inline void io(Archive& a,WaterVortex& v) {
    a(v.center.x,v.center.y,v.radius,v.circulation,v.radial);
}
inline void io(Archive& a,WaterVortexFieldComponent& f) {
    a(f.enabled);
    const uint32_t count=a.count(f.vortices.size());
    if(count>kMaxWaterVortices){a.fail();return;}
    if(!a.writing())f.vortices.assign(count,{});
    for(uint32_t i=0;i<count && a.ok();++i)a(f.vortices[i]);
}
} // namespace nemi::lib::nereid
