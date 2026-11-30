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
    if(profile.mode!=MaterialMode::Granular||!validMaterialProfile(profile))return false;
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

bool buildReliefMesh(const Patch& p,const MaterialProfile& profile,
                     const NormalHeightTile& tile,const SurfaceUv& mapping,
                     const Region& region,const SurfaceBudget& budget,
                     ReliefMesh& out,std::string* error) {
    const auto fail=[&](const char* why){if(error)*error=why;return false;};
    const float pitch=reliefCellMetres(profile,tile);
    if(!validatePatch(p)||!(pitch>0)||p.profile.cellMetres!=pitch||
       p.profile.maxHeight!=0||p.profile.maxDiameter!=pitch||
       p.maxSurfaceDisplacementMetres<profile.maxDisplacementMetres||
       !validateSurfaceUv(profile,mapping)||!regionValid(p,region)||
       region.detailLevel()!=DetailLevel::Macro3||profile.maxDetail<3)
        return fail("invalid MACRO relief mesh source or tier");
    const uint64_t stride=uint64_t(region.side)+1;
    const uint64_t verts=stride*stride,indices=region.grainCount()*6;
    if(verts>budget.maxVertices||indices>budget.maxIndices||
       verts>hardCandidates||indices>uint64_t(hardCandidates)*6)
        return fail("MACRO relief mesh budget exhausted");

    ReliefMesh mesh;
    mesh.vertices.reserve(size_t(verts));mesh.indices.reserve(size_t(indices));
    const auto first=mapped(mapping,double(region.u)*pitch,double(region.v)*pitch);
    const auto firstWrapped=UvDouble{first.u-std::floor(first.u),first.v-std::floor(first.v)};
    for(uint32_t y=0;y<=region.side;++y)for(uint32_t x=0;x<=region.side;++x){
        const double u=double(region.u+x)*pitch,v=double(region.v+y)*pitch;
        ReliefSample centre,left,right,down,up;
        if(!boundedSample(p,tile,mapping,u,v,centre)||
           !boundedSample(p,tile,mapping,u-pitch,v,left)||
           !boundedSample(p,tile,mapping,u+pitch,v,right)||
           !boundedSample(p,tile,mapping,u,v-pitch,down)||
           !boundedSample(p,tile,mapping,u,v+pitch,up))
            return fail("invalid MACRO relief sample");
        const float3 geometry=normalize(float3{(left.heightMetres-right.heightMetres)/(2*pitch),
                                               1,
                                               (down.heightMetres-up.heightMetres)/(2*pitch)});
        const double du=double(x)*pitch,dv=double(y)*pitch;
        const float2 uv{float(firstWrapped.u+du*mapping.uPerU+dv*mapping.uPerV),
                        float(firstWrapped.v+du*mapping.vPerU+dv*mapping.vPerV)};
        mesh.vertices.push_back({{float(u),centre.heightMetres,float(v)},
                                 geometry,centre.tangentNormal,uv});
    }
    const uint32_t row=region.side+1;
    for(uint32_t y=0;y<region.side;++y)for(uint32_t x=0;x<region.side;++x){
        const uint32_t a=y*row+x,b=a+1,c=a+row,d=c+1;
        // U cross V points along the patch surface normal in world space.
        mesh.indices.insert(mesh.indices.end(),{a,b,c,b,d,c});
    }
    out=std::move(mesh);if(error)error->clear();return true;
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
