#pragma once
// CPU reference for the union of the normal-derived substrate and anchored
// analytical ellipsoids. One nearest positive hit, never additive depth.
#include "MacroAnalytic.h"
#include "MacroReliefRay.h"

namespace aiverse::render::macro {

enum class CompositeSurface : uint8_t { Base, Substrate, Grain };
struct CompositeReliefHit {
    CompositeSurface surface=CompositeSurface::Base;
    ReliefRayStatus substrateStatus=ReliefRayStatus::Miss;
    ReliefRayHit substrate{};
    AnalyticHit grain{};
    bool grainBudgetLimited=false;
    double rayMetres=0;
};

// Tile heights retain the authored displacement range. A grain's centre
// samples that same faded height field, and its upper radius is reduced
// only where necessary to respect the total displacement bound.
// The canonical site normal rotates the seeded grain out of the chart plane.
// The depth envelope limits vertical extent and lateral travel stays bounded.
// On an incomplete substrate trace use the base, and on an incomplete
// candidate window use the complete substrate (never a partial winner).
inline CompositeReliefHit intersectCompositeRelief(const MaterialProfile& p,
        const NormalHeightTile& tile,const ReliefRay& ray) {
    CompositeReliefHit result;
    if(p.mode!=MaterialMode::Granular||!validMaterialProfile(p)||
       !std::isfinite(ray.footprintMetres)||ray.footprintMetres<0){
        result.substrateStatus=ReliefRayStatus::Invalid;return result;
    }
    ReliefRay query=ray;
    // Match the conservative shader chart precision floor for the composite
    // path; the standalone continuous CPU oracle still uses double precision.
    query.footprintMetres=std::max(query.footprintMetres,
        std::max(std::abs(ray.u*p.tileMetresU),std::abs(ray.v*p.tileMetresV))*0.0000002384185791015625);
    const bool grains=analyticSurfaceEnabled(p);
    const double grainCell=grains?double(p.grain.cellMetres):0.;
    result.substrateStatus=intersectContinuousRelief(p,tile,query,result.substrate,grainCell);
    if(result.substrateStatus==ReliefRayStatus::Invalid||
       result.substrateStatus==ReliefRayStatus::BudgetLimited)return result;
    if(result.substrateStatus==ReliefRayStatus::Hit){
        result.surface=CompositeSurface::Substrate;result.rayMetres=result.substrate.rayMetres;
    }
    if(!grains||ray.toward.z<=grainViewCutoff(p.grain.layoutVersion))return result;
    const double cell=p.grain.cellMetres;
    const double lu=ray.u*p.tileMetresU/cell,lv=ray.v*p.tileMetresV/cell;
    if(!std::isfinite(lu)||!std::isfinite(lv)||
       std::max(std::abs(lu),std::abs(lv))>=1048576.0||
       std::max(std::abs(ray.u*tile.width),std::abs(ray.v*tile.height))>=1048576.0)return result;
    const double sx=double(tile.width)/p.tileMetresU,sy=double(tile.height)/p.tileMetresV;
    const double t=std::clamp((query.footprintMetres*std::max(sx,sy)-.25)/.75,0.,1.);
    const float fade=float(boundedReliefHeightFade(1.-t*t*(3.-2.*t),
        double(ray.toward.x),double(ray.toward.y),double(ray.toward.z),
        double(p.maxDisplacementMetres),sx,sy,grainCell,p.grain.layoutVersion==10&&p.heightTex>=0));
    AnalyticSample sample;
    sample.lattice={float(lu),float(lv)};
    sample.toward=ray.toward;
    sample.footprintCells=float(query.footprintMetres/cell);
    sample.maxRayCells=float(ray.maxRayMetres/cell);
    const float limit=p.maxDisplacementMetres/p.grain.cellMetres;
    const auto anchor=[&](int32_t u,int32_t v,float ju,float jv,float& z,float3& support){
        z=0;
        const double cu=(double(u)+ju)*cell/p.tileMetresU;
        const double cv=(double(v)+jv)*cell/p.tileMetresV;
        if(std::max(std::abs(cu*tile.width),std::abs(cv*tile.height))>=1048576.0)return false;
        ReliefSample centre;
        if(!sampleNormalHeight(tile,{float(relief_ray_detail::wrap(cu)),float(relief_ray_detail::wrap(cv))},centre)||
           std::abs(centre.heightMetres)>p.maxDisplacementMetres*(1.f+1e-6f))return false;
        support=centre.tangentNormal;
        z=std::clamp(float(centre.heightMetres/cell)*fade,-limit,limit);
        return true;
    };
    bool complete=true;
    const auto hit=intersectAnalyticGrainsAnchored(p,sample,true,float(result.rayMetres/cell),fade,anchor,complete);
    if(!complete){result.grainBudgetLimited=true;return result;}
    if(hit.hit){
        result.surface=CompositeSurface::Grain;result.grain=hit;
        result.rayMetres=double(hit.rayCells)*cell;
    }
    return result;
}

} // namespace aiverse::render::macro
