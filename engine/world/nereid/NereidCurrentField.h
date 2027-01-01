// NEREID — deterministic, game-independent spatial currents along rivers.
// Optional ECS field on the water body; no PHYSIS/Box3D/render dependency.
// WaterBody.flow remains the base current and is not mutated.
#pragma once
#include "NereidGeometry.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::lib::nereid {

// One control per RiverSpline point. Speed follows the local river tangent;
// lateral flows toward the right bank (signed), shear varies across width.
struct WaterCurrentNode {
    Real downstream=0_fx;   // m/s relative to WaterBody.flow
    Real lateral=0_fx;      // m/s toward right bank
    Real shear=0_fx;        // signed bank-to-bank downstream variation
};
struct WaterCurrentFieldComponent {
    std::vector<WaterCurrentNode> nodes;
    Real bankFade=Real::fromRatio(1,4); // 0..1 fraction of bank strip
    bool enabled=true;
};

inline std::span<const Real> currentNumbers(const WaterCurrentFieldComponent& field) {
    static_assert(sizeof(WaterCurrentNode)==3*sizeof(Real));
    return {reinterpret_cast<const Real*>(field.nodes.data()),field.nodes.size()*3};
}
inline bool validWaterCurrentField(const WaterCurrentFieldComponent& field,
                                   const WaterGeometryComponent* geometry) {
    return field.enabled && geometry && geometry->enabled &&
        geometry->kind==WaterGeometryKind::RiverSpline &&
        WaterMath::goodCurrent(waterShape(*geometry),currentNumbers(field),field.bankFade);
}

// Pure fixed-point computation shared by reference and indexed sampling.
// Select closest segment with stable first-segment tie breaking.
// Degenerate segments are ignored; invalid field falls back to base flow.
inline Vec3 waterCurrentAt(const WaterBodyComponent& body,
                          const WaterGeometryComponent* geometry,
                          const WaterCurrentFieldComponent* field,
                          Vec3 position) {
    if(!field || !field->enabled || !geometry || !geometry->enabled ||
       geometry->kind!=WaterGeometryKind::RiverSpline)return body.flow;
    Vec3 flow=body.flow;
    WaterMath::current(flow,waterShape(*geometry),
        currentNumbers(*field),field->bankFade,position.x,position.z);
    return flow;
}

inline void io(Archive& a,WaterCurrentNode& node) {
    a(node.downstream,node.lateral,node.shear);
}
inline void io(Archive& a,WaterCurrentFieldComponent& field) {
    a(field.bankFade,field.enabled);
    const uint32_t count=a.count(field.nodes.size());
    if(count>kMaxWaterGeometryPoints) {a.fail();return;}
    if(!a.writing())field.nodes.assign(count,{});
    for(uint32_t i=0;i<count && a.ok();++i)a(field.nodes[i]);
}
} // namespace nemi::lib::nereid
