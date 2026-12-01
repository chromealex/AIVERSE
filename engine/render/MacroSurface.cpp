#include "MacroSurface.h"
#include <algorithm>
#include <cmath>
#include <utility>

namespace aiverse::render::macro {
namespace {

constexpr uint32_t hardCandidates=1u<<20;

bool tileShape(const NormalHeightTile& tile) {
    if(tile.width<2||tile.height<2||tile.width>maxNormalTileSide||
       tile.height>maxNormalTileSide)return false;
    const size_t count=size_t(tile.width)*tile.height;
    return tile.heights.size()==count&&tile.normals.size()==count;
}
bool regionValid(const Patch& p,const Region& r) {
    return r.side>0&&!(r.side&(r.side-1))&&r.side<=p.sideCells&&
        r.u<=p.sideCells-r.side&&r.v<=p.sideCells-r.side&&
        r.u%r.side==0&&r.v%r.side==0;
}
struct UvDouble {double u,v;};
UvDouble mapped(const SurfaceUv& map,double u,double v) {
    return {map.originU+u*map.uPerU+v*map.uPerV,
            map.originV+u*map.vPerU+v*map.vPerV};
}
float2 periodic(UvDouble uv) {
    return {float(uv.u-std::floor(uv.u)),float(uv.v-std::floor(uv.v))};
}
bool boundedSample(const Patch& p,const NormalHeightTile& tile,const SurfaceUv& map,
                   double u,double v,ReliefSample& out) {
    return sampleNormalHeight(tile,periodic(mapped(map,u,v)),out)&&
           std::abs(out.heightMetres)<=p.maxSurfaceDisplacementMetres;
}
}

float reliefCellMetres(const MaterialProfile& profile,const NormalHeightTile& tile) {
    if((profile.mode!=MaterialMode::Normal&&profile.mode!=MaterialMode::NormalHeight)||
       !validMaterialProfile(profile)||!tileShape(tile)||
       (profile.mode==MaterialMode::NormalHeight)!=tile.explicitHeight)return 0;
    const float pitch=std::min(profile.tileMetresU/float(tile.width),
                               profile.tileMetresV/float(tile.height));
    return pitch>=1e-6f&&pitch<=1e3f?pitch:0;
}

bool configureReliefPatch(const MaterialProfile& profile,const NormalHeightTile& tile,
                          Patch& patch) {
    const float pitch=reliefCellMetres(profile,tile);
    if(!(pitch>0))return false;
    Patch next=patch;
    next.profile=profile.grain;
    next.profile.cellMetres=pitch;
    next.profile.minDiameter=next.profile.maxDiameter=pitch;
    next.profile.maxHeight=0;next.profile.minAspect=1;
    if(fibreLayout(next.profile.layoutVersion)||analyticOnlyLayout(next.profile.layoutVersion))next.profile.layoutVersion=1; // height cells are not discrete solids
    next.maxSurfaceDisplacementMetres=profile.maxDisplacementMetres;
    if(!validatePatch(next))return false;
    patch=next;return true;
}

bool validateSurfaceUv(const MaterialProfile& profile,const SurfaceUv& m) {
    if(profile.mode==MaterialMode::Off||!validMaterialProfile(profile)||
       !std::isfinite(m.originU)||!std::isfinite(m.originV)||
       m.originU<0||m.originU>=1||m.originV<0||m.originV>=1)return false;
    // The normal integration assumed orthogonal metric texture axes.
    // Accept rotation/reflection in the patch plane, but not skew or an
    // unaccounted scale that would make reconstructed heights meaningless.
    const double a=m.uPerU*profile.tileMetresU,b=m.vPerU*profile.tileMetresV;
    const double c=m.uPerV*profile.tileMetresU,d=m.vPerV*profile.tileMetresV;
    return std::isfinite(a)&&std::isfinite(b)&&std::isfinite(c)&&std::isfinite(d)&&
        std::abs(a*a+b*b-1)<1e-3&&std::abs(c*c+d*d-1)<1e-3&&
        std::abs(a*c+b*d)<1e-3;
}

float3 surfaceToWorld(const Patch& p,float3 local) {
    return p.origin+p.axisU*local.x+cross(p.axisU,p.axisV)*local.y+p.axisV*local.z;
}

bool configureGranularPatch(const MaterialProfile& profile,Patch& patch) {
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile)||analyticOnlyLayout(profile.grain.layoutVersion))return false;
    Patch next=patch;next.profile=profile.grain;
    next.maxSurfaceDisplacementMetres=profile.maxDisplacementMetres;
    if(!validatePatch(next))return false;
    patch=next;return true;
}

GrainSampleStatus sampleMaterialGrain(const MaterialProfile& profile,
        const Patch& patch,uint32_t u,uint32_t v,const NormalHeightTile& tile,
        float2 uv,MaterialGrainSample& out) {
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile)||
       patch.profile!=profile.grain||patch.maxSurfaceDisplacementMetres<profile.maxDisplacementMetres)
        return GrainSampleStatus::Invalid;
    Grain grain;
    if(!sampleGrain(patch,u,v,grain))return GrainSampleStatus::Invalid;
    if(grain.variation>=profile.density)return GrainSampleStatus::Absent;
    ReliefSample surface;
    if(!sampleNormalHeight(tile,uv,surface)||
       std::abs(surface.heightMetres)>patch.maxSurfaceDisplacementMetres)
        return GrainSampleStatus::Invalid;
    grain.localCentre.y+=surface.heightMetres;
    out={grain,surface.tangentNormal};
    return GrainSampleStatus::Present;
}

bool buildReliefCells(const Patch& p,const MaterialProfile& profile,
                      const NormalHeightTile& tile,const SurfaceUv& mapping,
                      const Region& region,const SurfaceBudget& budget,
                      std::vector<ReliefCell>& out,std::string* error) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    const float pitch=reliefCellMetres(profile,tile);
    const auto detail=region.detailLevel();
    if(!validatePatch(p)||!(pitch>0)||p.profile.cellMetres!=pitch||
       p.profile.maxHeight!=0||p.profile.maxDiameter!=pitch||
       p.maxSurfaceDisplacementMetres<profile.maxDisplacementMetres||
       !validateSurfaceUv(profile,mapping)||!regionValid(p,region)||
       detail==DetailLevel::Base||detail==DetailLevel::Invalid||
       uint8_t(detail)>profile.maxDetail)
        return fail("invalid MACRO relief cell source or tier");
    const uint64_t count=region.grainCount();
    if(count>budget.maxReliefCells||count>hardCandidates)
        return fail("MACRO relief cell budget exhausted");
    std::vector<ReliefCell> cells;cells.reserve(size_t(count));
    for(uint32_t y=0;y<region.side;++y)for(uint32_t x=0;x<region.side;++x){
        ReliefCell cell;cell.u=region.u+x;cell.v=region.v+y;
        for(uint32_t i=0;i<4;++i){
            ReliefSample sample;
            const double u=double(cell.u+(i&1))*pitch;
            const double v=double(cell.v+(i>>1))*pitch;
            if(!boundedSample(p,tile,mapping,u,v,sample))
                return fail("invalid MACRO relief corner sample");
            cell.heights[i]=sample.heightMetres;
        }
        const double u=(double(cell.u)+.5)*pitch,v=(double(cell.v)+.5)*pitch;
        ReliefSample centre;
        if(!boundedSample(p,tile,mapping,u,v,centre))
            return fail("invalid MACRO relief centre sample");
        cell.textureNormal=centre.tangentNormal;
        cell.uvCentre=periodic(mapped(mapping,u,v));
        cells.push_back(cell);
    }
    out=std::move(cells);if(error)error->clear();return true;
}

bool buildGranularRegion(const Patch& p,const MaterialProfile& profile,
                         const NormalHeightTile& tile,const SurfaceUv& mapping,
                         const Region& region,const SurfaceBudget& budget,
                         std::vector<SurfaceGrain>& out,std::string* error) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    const auto detail=region.detailLevel();
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile)||
       !validatePatch(p)||p.profile!=profile.grain||
       p.maxSurfaceDisplacementMetres<profile.maxDisplacementMetres||
       !tileShape(tile)||!validateSurfaceUv(profile,mapping)||!regionValid(p,region)||
       detail==DetailLevel::Base||detail==DetailLevel::Invalid||
       uint8_t(detail)>profile.maxDetail)
        return fail("invalid MACRO granular region source or tier");
    const uint64_t count=region.grainCount();
    if(count>budget.maxGrainCandidates||count>hardCandidates)
        return fail("MACRO granular candidate budget exhausted");
    std::vector<SurfaceGrain> next;
    next.reserve(size_t(count));
    for(uint32_t y=0;y<region.side;++y)for(uint32_t x=0;x<region.side;++x){
        const uint32_t u=region.u+x,v=region.v+y;
        Grain base;
        if(!sampleGrain(p,u,v,base))return fail("invalid MACRO grain cell");
        // Use the canonical chart mapping of the sampled grain centre, not
        // its cell centre and not camera-dependent world coordinates.
        const float2 uv=periodic(mapped(mapping,base.localCentre.x,base.localCentre.z));
        MaterialGrainSample sample;
        const auto status=sampleMaterialGrain(profile,p,u,v,tile,uv,sample);
        if(status==GrainSampleStatus::Invalid)return fail("invalid MACRO material grain");
        if(status==GrainSampleStatus::Present)
            next.push_back({sample.grain,sample.tangentNormal,uv});
    }
    out=std::move(next);if(error)error->clear();return true;
}

} // namespace aiverse::render::macro
