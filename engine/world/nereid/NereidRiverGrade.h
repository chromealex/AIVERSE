// Optional deterministic water plane grade and friction-limited current.
#pragma once
#include "NereidGeometry.h"
#include <array>
namespace nemi::lib::nereid {
struct WaterRiverGradeComponent {
    Vec2 origin{};
    Vec2 risePerMetre{}; // signed dY/dX,dY/dZ; downhill is negative gradient
    Real responseSeconds=5_fx; // linear drag relaxation: v_terminal = g*S*tau
    Real maxSpeed=10_fx;
    bool automaticCurrent=true;
    bool enabled=true;
};
inline bool sameWaterRiverGrade(const WaterRiverGradeComponent& a,const WaterRiverGradeComponent& b){return a.origin==b.origin&&a.risePerMetre==b.risePerMetre&&a.responseSeconds==b.responseSeconds&&a.maxSpeed==b.maxSpeed&&a.automaticCurrent==b.automaticCurrent&&a.enabled==b.enabled;}
inline std::array<Real,6> gradeNumbers(const WaterRiverGradeComponent& g){
    return {g.origin.x,g.origin.y,g.risePerMetre.x,g.risePerMetre.y,g.responseSeconds,g.maxSpeed};
}
inline bool validWaterRiverGrade(const WaterRiverGradeComponent& g){return g.enabled&&WaterMath::goodSlope(gradeNumbers(g));}
inline Real waterGradeOffset(const WaterRiverGradeComponent& g,Vec3 position){
    Real level[]={Real{},Real{}};Vec3 still{};
    WaterMath::slope(gradeNumbers(g),{},false,false,position.x,position.z,level,still);
    return level[0];
}
inline WaterBodyComponent gradedWaterBody(const WaterBodyComponent& body,
        const WaterRiverGradeComponent* grade,Vec3 position,const WaterGeometryComponent* geometry=nullptr){
    if(!grade||!grade->enabled)return body;
    auto result=body;
    Real level[]={body.surfaceY,body.bottomY};
    const bool river=geometry&&geometry->kind==WaterGeometryKind::RiverSpline;
    WaterMath::slope(gradeNumbers(*grade),river?waterShape(*geometry):std::span<const Real>(),river,grade->automaticCurrent,position.x,position.z,level,result.flow);
    result.surfaceY=level[0];result.bottomY=level[1];
    return result;
}
inline void io(Archive& a,WaterRiverGradeComponent& g){
    a(g.origin.x,g.origin.y,g.risePerMetre.x,g.risePerMetre.y,g.responseSeconds,g.maxSpeed,g.automaticCurrent,g.enabled);
    if(!a.writing()&&g.enabled&&!validWaterRiverGrade(g))a.fail();
}
} // namespace nemi::lib::nereid
