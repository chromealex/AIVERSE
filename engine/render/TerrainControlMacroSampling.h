// Screen-driven MACRO candidate sampling on existing terrain triangles.
// Reuses canonical MACRO grids, projection, normal relief and appearance.
// No mesh or point-cloud allocation; never a GPU visibility certificate.
#pragma once
#include "engine/render/GeometryClipmapSurfaceSource.h"
#include "engine/render/MacroScreen.h"
#include "engine/render/MacroAppearance.h"
#include "engine/render/MacroComposite.h"

namespace aiverse::render {
struct TerrainMacroTextureTap {
    uint32_t slot=0;
    float2 uv{},dx{},dy{}; // actual wrapped-repeat sampling coordinates/gradients
};
struct TerrainMacroTextureSample {
    float3 baseLinear{},normal{0,0,1}; // existing material owner, tangent-space normal
    float height01=0.5f;
};
struct TerrainMacroCandidate {
    macro::VisibleSurfaceSample surface;
    macro::ScreenPoint point;
    float3 baseLinear{};
    uint32_t controlWord=0;
    uint32_t evaluatedBands=0;
    bool precisionLimited=false,analyticHit=false;
    // Mixed/detiled samples do not have one meaningful texture UV.
    std::optional<float2> singleMaterialUv;
};

// Use actual native target extent and the canonical sample budget, not
// triangle count or texture size. Material cap may further limit a sample.
inline bool makeTerrainMacroScreenGrid(const TerrainControlPbrLease& material,
        macro::ScreenConfig config,macro::ScreenGrid& out) {
    if(!material||!material->assets||!material->assets->macroPalette)return false;
    uint8_t cap=0;
    for(const auto& slot:material->assets->macroPalette->slots)
        if(slot&&slot->profile.mode!=macro::MaterialMode::Off)
            cap=std::max(cap,slot->profile.maxDetail);
    cap=std::min(cap,material->macroDetailCap);
    if(uint8_t(config.detail)>3)return false;
    config.detail=static_cast<macro::DetailLevel>(std::min(uint8_t(config.detail),cap));
    return macro::makeScreenGrid(config,out);
}

namespace terrain_macro_detail {
inline bool unit(float3 v,float3& out) {
    const double n=std::sqrt(double(v.x)*v.x+double(v.y)*v.y+double(v.z)*v.z);
    if(!(n>1e-12)||!std::isfinite(n))return false;
    out=v*float(1/n);return true;
}
inline bool validTextureSample(const TerrainMacroTextureSample& s) {
    return std::isfinite(s.baseLinear.x)&&std::isfinite(s.baseLinear.y)&&std::isfinite(s.baseLinear.z)&&
        s.baseLinear.x>=0&&s.baseLinear.y>=0&&s.baseLinear.z>=0&&
        s.baseLinear.x<=1&&s.baseLinear.y<=1&&s.baseLinear.z<=1&&
        std::isfinite(s.height01)&&s.height01>=0&&s.height01<=1&&
        s.normal.z>=0&&std::abs(dot(s.normal,s.normal)-1.f)<1e-3f;
}
inline float3 turnNormal(float3 n,uint32_t turn) {
    const auto xy=terrain_displacement_detail::quarterTurn(n.x,n.y,turn);
    return {float(xy[0]),float(xy[1]),n.z};
}
inline double footprint(const macro::VisibleSurfaceSample& s,const macro::ScreenLocation& p) {
    return std::max(double(length(s.dPositionDx))*2*p.halfWidth,
                    double(length(s.dPositionDy))*2*p.halfHeight);
}
struct SlotResult {
    float3 base{},unrefinedBase{},normal{0,0,1};
    std::optional<float2> singleUv;
    float height01=0,relief=0;
    uint8_t detail=0;
    uint32_t bands=0;
    bool precisionLimited=false;
};

// Resolve the SAME control rotation/scale and four detile anchors as the
// existing PBR path. TextureSample is supplied by the actual asset owner;
// do not substitute a guessed color or read back a GPU texture.
template<class Sample>
bool sampleSlot(const TerrainControlPbrView& material,const terrain::TerrainMaterialPalette& palette,
        terrain::TerrainControlFields f,uint32_t slot,const macro::VisibleSurfaceSample& surface,
        const macro::ScreenLocation& location,uint8_t requestedDetail,bool baseDisplaced,
        Sample& textureSample,SlotResult& out) {
    using namespace terrain_displacement_detail;
    const auto& mp=*material.assets->macroPalette;
    const auto& profile=mp.slots[slot];
    const auto uv=terrainControlUvTransform(palette[slot]->repeatCm,f.rotation,f.scale,
        material.renderOrigin.x,material.renderOrigin.z);
    const auto transform=[&](float3 v){
        return std::array<double,2>{uv.rowX[0]*v.x+uv.rowX[1]*v.z,uv.rowZ[0]*v.x+uv.rowZ[1]*v.z};
    };
    const auto p=transform(surface.position),gx=transform(surface.dPositionDx),gy=transform(surface.dPositionDy);
    const double localX=uv.detilePhase[0]+p[0],localZ=uv.detilePhase[1]+p[1];
    // This reference does not claim matching the coarse far-material
    // branch or its filtered VT sample. Use only the fully detailed route.
    if(!std::isfinite(localX)||!std::isfinite(localZ)||std::abs(localX)>1024||std::abs(localZ)>1024||
       std::hypot(gx[0],gx[1])>1||std::hypot(gy[0],gy[1])>1)return false;
    const auto ax=int32_t(std::floor(localX/4)),az=int32_t(std::floor(localZ/4));
    const double x=localX-4.0*ax,z=localZ-4.0*az;
    const double sx=smooth(x/4),sz=smooth(z/4);
    const uint8_t detail=profile&&profile->profile.mode!=macro::MaterialMode::Off?
        std::min(requestedDetail,profile->profile.maxDetail):0;
    SlotResult result;result.normal={0,0,0};result.detail=detail;
    const double fp=footprint(surface,location);
    const double scale=std::exp2((3.0-double(f.scale))*.5);
    for(uint32_t i=0;i<4;++i){
        const int cx=int(i&1),cz=int(i>>1);
        const double w=f.noDetile?(i==0?1.0:0.0):(cx?sx:1-sx)*(cz?sz:1-sz);
        if(w<=0)continue;
        const uint32_t hash=f.noDetile?0:terrainControlDetileHash(uv.detilePatch[0]+ax+cx,
                                                                uv.detilePatch[1]+az+cz,slot);
        const uint32_t turn=hash&3u;
        auto at=quarterTurn(x-cx*4.0,z-cz*4.0,turn);
        at[0]+=double((hash>>8)&255u)/256.0;at[1]+=double((hash>>16)&255u)/256.0;
        const auto dx=quarterTurn(gx[0],gx[1],turn),dy=quarterTurn(gy[0],gy[1],turn);
        const TerrainMacroTextureTap tap{slot,{float(at[0]),float(at[1])},
            {float(dx[0]),float(dx[1])},{float(dy[0]),float(dy[1])}};
        if(f.noDetile)result.singleUv=tap.uv;
        TerrainMacroTextureSample tex;
        if(!textureSample(tap,tex)||!validTextureSample(tex))return false;
        float3 n=tex.normal;
        if(detail&&profile->relief){
            macro::ReliefSample relief;
            if(!macro::sampleNormalHeight(*profile->relief,tap.uv,relief)||
               std::abs(relief.heightMetres)>profile->profile.maxDisplacementMetres)return false;
            const double pitch=double(profile->profile.tileMetresU)*scale/
                std::max(profile->relief->width,profile->relief->height);
            const float fade=float(1.0-smooth((fp/pitch-.25)/.75));
            if(!unit(n*(1-fade)+relief.tangentNormal*fade,n))return false;
            // Do not add a second material-height field over the already
            // displaced base unless a future residual-frequency contract exists.
            if(!baseDisplaced&&detail>=2)
                result.relief+=float(w)*std::clamp(float(relief.heightMetres*scale)*fade,
                    -profile->profile.maxDisplacementMetres,profile->profile.maxDisplacementMetres);
        }
        result.base=result.base+tex.baseLinear*float(w);
        result.height01+=tex.height01*float(w);
        result.normal=result.normal+turnNormal(n,(4u-turn)&3u)*float(w);
    }
    const double angle=double(f.rotation)*6.2831853071795864769/16.0;
    const auto n=result.normal;
    if(!unit({float(std::cos(angle)*n.x+std::sin(angle)*n.y),
              float(-std::sin(angle)*n.x+std::cos(angle)*n.y),n.z},result.normal))return false;
    result.height01=std::clamp(result.height01,0.f,1.f);
    result.base={std::clamp(result.base.x,0.f,1.f),std::clamp(result.base.y,0.f,1.f),
                 std::clamp(result.base.z,0.f,1.f)};
    result.unrefinedBase=result.base;
    if(detail&&profile->profile.appearance.strength>0){
        macro::AppearanceSample a;
        a.baseLinear=result.base;a.domainKey=profile->domainKey;
        a.uMetres=double(material.renderOrigin.x-mp.chartXcm)*.01+surface.position.x;
        a.vMetres=double(material.renderOrigin.z-mp.chartZcm)*.01+surface.position.z;
        a.footprintMetres=fp;a.detail=static_cast<macro::DetailLevel>(detail);
        macro::AppearanceResult appearance;
        if(!macro::evaluateAppearance(profile->profile,a,appearance))return false;
        result.base=appearance.baseLinear;result.bands=appearance.evaluatedBands;
        result.precisionLimited=appearance.precisionLimited;
    }
    out=result;return true;
}
} // namespace terrain_macro_detail

// One candidate on an already selected triangle. This does not select a
// frontmost surface or authorize writing depth: native replay must include
// every occluder. Host passes actual texture samples from the same material
// asset publication. No caller-owned output is modified on refusal.
template<class Sample>
bool sampleTerrainMacroCandidate(const TerrainControlPbrLease& material,
        const GeometryClipmapGpuLease& geometry,const GeometryClipmapSurfaceTriangle& triangle,const std::array<float,16>& vp,
        const macro::ScreenGrid& grid,uint64_t sampleId,
        Sample&& textureSample,TerrainMacroCandidate& out,
        std::optional<float3> towardEye={}) {
    using namespace terrain_macro_detail;
    if(!geometry||!material||!material->assets||!material->assets->macroPalette||!material->atlas||
       geometry->observerId!=material->atlas->observerId||
       (geometry->displacement&&geometry->displacement->material.lock()!=material)||
       !material->atlas->window.source||!material->macroDetailCap||
       grid.detail==macro::DetailLevel::Base||uint8_t(grid.detail)>3||
       !terrainControlPbrMatches(material,material->renderOrigin,material->atlas->observerId))return false;
    const bool baseDisplaced=bool(geometry->displacement);
    const auto& near=material->atlas->window;
    const auto& source=*near.source;
    if(near.stamp!=source.stamp())return false;
    macro::ScreenLocation location;
    if(!macro::screenLocation(grid,sampleId,location))return false;
    // UVs in this projection are just a continuous world-XZ chart; resolve
    // actual control/material UVs only AFTER perspective sample interpolation.
    std::array<std::array<float,2>,3> chart{};
    for(size_t i=0;i<3;++i){
        const auto p=geometryClipmapSurfacePosition(triangle.vertices[i],material->renderOrigin);
        chart[i]={p[0],p[2]};
    }
    macro::ScreenSurfaceVertex vertices[3];
    macro::VisibleSurfaceSample surface;
    if(!geometryClipmapProjectedTriangle(triangle,material->renderOrigin,vp,chart,vertices)||
       !macro::sampleProjectedTriangle(grid,location,vertices,surface))return false;
    const double wx=double(material->renderOrigin.x)+double(surface.position.x)*100.0,
                 wz=double(material->renderOrigin.z)+double(surface.position.z)*100.0;
    if(!std::isfinite(wx)||!std::isfinite(wz)||wx< -terrain::kTerrainControlWorldLimitCm||
       wx>=terrain::kTerrainControlWorldLimitCm||wz< -terrain::kTerrainControlWorldLimitCm||
       wz>=terrain::kTerrainControlWorldLimitCm)return false;
    const auto cell=source.cellAt(int64_t(std::floor(wx)),int64_t(std::floor(wz)));
    if(cell.x<near.origin.x||cell.z<near.origin.z||int64_t(cell.x)>=int64_t(near.origin.x)+near.side||
       int64_t(cell.z)>=int64_t(near.origin.z)+near.side)return false;
    const auto word=source.wordAt(cell);const auto f=terrain::unpackTerrainControl(word);
    const uint8_t requested=std::min(uint8_t(grid.detail),material->macroDetailCap);
    SlotResult a,b;const uint32_t primary=f.blend==255?f.overlay:f.base;
    if(!sampleSlot(*material,source.palette(),f,primary,surface,location,requested,baseDisplaced,textureSample,a))
        return false;
    uint8_t detail=a.detail;float3 normal=a.normal,base=a.base;float relief=a.relief;
    uint32_t bands=a.bands;bool precision=a.precisionLimited;
    const bool mixed=f.blend>0&&f.blend<255&&f.base!=f.overlay;
    if(mixed){
        if(!sampleSlot(*material,source.palette(),f,f.overlay,surface,location,requested,
                       baseDisplaced,textureSample,b))return false;
        const float w=terrainControlHeightBlend(float(f.blend)/255.f,a.height01,b.height01,material->uniforms.params[0]);
        if(!unit(a.normal*(1-w)+b.normal*w,normal))return false;
        base=a.base*(1-w)+b.base*w;relief=a.relief*(1-w)+b.relief*w;
        detail=std::max(a.detail,b.detail);bands+=b.bands;precision|=b.precisionLimited;
    }
    if(!detail)return false;
    auto capped=grid;capped.detail=static_cast<macro::DetailLevel>(detail);
    TerrainMacroCandidate next;next.surface=surface;next.controlWord=word;next.baseLinear=base;
    next.evaluatedBands=bands;next.precisionLimited=precision;
    if(!macro::makeScreenPoint(capped,location,surface,normal,relief,next.point))return false;
    if(!mixed&&a.singleUv)next.singleMaterialUv=a.singleUv;
    next.point.uv=next.singleMaterialUv.value_or(float2{});

    // Canonical analytical composite ray only for an unambiguous single
    // flat metric chart. Mixed/detiled/scaled/sloped charts keep the bounded
    // continuous candidate; do not guess a grain depth or sum two ray hits.
    const auto& profile=material->assets->macroPalette->slots[primary];
    if(detail==3&&!mixed&&!baseDisplaced&&towardEye&&profile&&profile->relief&&f.noDetile&&
       f.rotation==0&&f.scale==3&&surface.normal.y>0.99999f&&
       profile->profile.mode==macro::MaterialMode::Granular){
        float3 toward;
        if(unit(*towardEye,toward)){
            macro::ReliefRay ray;
            ray.u=wx/(100.0*profile->profile.tileMetresU);
            ray.v=wz/(100.0*profile->profile.tileMetresV);
            ray.toward={dot(toward,surface.tangent),dot(toward,surface.bitangent),dot(toward,surface.normal)};
            ray.footprintMetres=footprint(surface,location);
            ray.maxRayMetres=profile->profile.maxDisplacementMetres*2.0;
            const auto hit=macro::intersectCompositeRelief(profile->profile,*profile->relief,ray);
            if(hit.surface==macro::CompositeSurface::Grain&&!hit.grainBudgetLimited){
                float3 n;
                const auto g=hit.grain.normal;
                if(unit(surface.tangent*g.x+surface.bitangent*g.y+surface.normal*g.z,n)){
                    next.point.position=surface.position+toward*float(hit.rayMetres);
                    next.point.normal=n;next.analyticHit=true;
                    macro::AppearanceSample grain;
                    grain.baseLinear=a.unrefinedBase;grain.domainKey=profile->domainKey;
                    const auto& chart=*material->assets->macroPalette;
                    grain.uMetres=double(material->renderOrigin.x-chart.chartXcm)*.01+surface.position.x;
                    grain.vMetres=double(material->renderOrigin.z-chart.chartZcm)*.01+surface.position.z;
                    grain.footprintMetres=ray.footprintMetres;grain.detail=macro::DetailLevel::Macro3;
                    macro::AppearanceResult appearance;
                    if(!macro::evaluateGrainAppearance(profile->profile,grain,hit.grain,appearance))return false;
                    next.baseLinear=appearance.baseLinear;next.evaluatedBands=appearance.evaluatedBands;
                    next.precisionLimited|=appearance.precisionLimited;
                }
            }
        }
    }
    out=next;return true;
}
} // namespace aiverse::render
