#pragma once
// CPU numerical oracle for MACRO's bounded directional grain visibility.
// Same canonical sites, radii, height fade and clipping as the live view
// intersections. Does not trace terrain/substrate, scene geometry or AO.
#include "MacroAnalytic.h"

namespace aiverse::render::macro {
constexpr uint32_t maxMicroShadowCandidates=32;
constexpr float microShadowRangeCells=3.f,microShadowBiasCells=.002f;

struct MicroShadowReceiver {
    float rayCells=0.f; // positive primary ray distance from base chart
    bool grainHit=false;
    int32_t cellU=0,cellV=0;
};
struct MicroShadowResult {
    float visibility=1.f;
    uint32_t candidates=0;
    bool complete=true;
};

// Intersect the actual upper grain solid with a bounded positive light
// segment, in normalized ellipsoid coordinates. Unlike a primary exit,
// a light ray may enter through a side or start inside another grain.
inline bool microShadowGrainEntry(float3 q,float3 d,float limit,uint32_t seed,
        int32_t u,int32_t v,uint8_t layout,float& entry,float* chord=nullptr) noexcept {
    const auto finite=[](float x){return std::isfinite(x);};
    if(!finite(limit)||limit<=microShadowBiasCells||!finite(d.z))return false;
    if(crystalLayout(layout)){
        CrystalInterval hit;
        const auto variation=crystalVariation(analyticRandom(seed,u,v,12),analyticRandom(seed,u,v,13));
        if(!intersectCrystalShape(layout,q,d,microShadowBiasCells,limit,variation,false,hit))return false;
        entry=hit.lo;if(chord)*chord=(hit.hi-hit.lo)*length(d);return true;
    }
    const float a=dot(d,d),b=dot(q,d),c=dot(q,q)-1.f,disc=b*b-a*c;
    if(!finite(a)||!finite(b)||!finite(disc)||a<=0.f||disc<=0.f)return false;
    const float root=std::sqrt(disc);
    float lo=std::max(microShadowBiasCells,(-b-root)/a);
    float hi=std::min(limit,(-b+root)/a);
    if(d.z>1e-8f)lo=std::max(lo,-q.z/d.z);
    else if(d.z < -1e-8f)hi=std::min(hi,-q.z/d.z);
    else if(q.z<=0.f)return false;
    if(!finite(lo)||!finite(hi)||lo>=hi)return false;
    if(facetedLayout(layout))for(uint32_t plane=0;plane<analyticFacetCount;++plane){
        const auto n=analyticFacetNormal(plane);
        const float distance=analyticFacetOffset(seed,u,v,plane)-dot(n,q),speed=dot(n,d);
        if(!finite(distance)||!finite(speed))return false;
        if(std::abs(speed)<=1e-8f){
            if(distance<0.f)return false;
        }else{
            const float t=distance/speed;
            if(!finite(t))return false;
            if(speed>0.f)hi=std::min(hi,t);else lo=std::max(lo,t);
        }
        if(lo>=hi)return false;
    }
    bool inner=false;
    if(poreLayout(layout)&&!poreSolidInterval(q,d,lo,hi,false,inner))return false;
    entry=lo;if(chord)*chord=(hi-lo)*std::sqrt(a);return true;
}

template<class Anchor>
inline MicroShadowResult evaluateMicroShadow(const MaterialProfile& p,const AnalyticSample& s,
        const MicroShadowReceiver& receiver,float3 light,bool composite,float substrateFade,Anchor&& anchor) {
    MicroShadowResult result;
    const auto finite=[](float x){return std::isfinite(x);};
    if(!analyticSurfaceEnabled(p)||p.grain.microShadowStrength<=0.f)return result;
    if(!finite(s.lattice.x)||!finite(s.lattice.y)||
       std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))>=1048576.f||
       !finite(s.footprintCells)||s.footprintCells<0.f||
       !finite(s.toward.x)||!finite(s.toward.y)||!finite(s.toward.z)||
       std::abs(dot(s.toward,s.toward)-1.f)>1e-3f||
       !finite(receiver.rayCells)||receiver.rayCells<0.f||
       !finite(light.x)||!finite(light.y)||!finite(light.z)){
        result.complete=false;return result;
    }
    if(s.toward.z<=grainViewCutoff(p.grain.layoutVersion))return result;
    const float lightLen=length(light);
    if(!finite(lightLen)||lightLen<=1e-6f){result.complete=false;return result;}
    light=light*(1.f/lightLen);
    const float angle=analyticSmooth(.12f,.25f,light.z);
    if(angle<=0.f)return result;
    if(composite&&(!finite(substrateFade)||substrateFade<0.f||substrateFade>1.f)){
        result.complete=false;return result;
    }
    const float cell=p.grain.cellMetres;
    const float fp=std::max({s.footprintCells,
        std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))*0.0000002384185791015625f,1e-8f});
    const auto layout=p.grain.layoutVersion;
    const float total=p.maxDisplacementMetres/cell;
    const float fade=analyticGrainVisibility(.5f*grainMaximumTransverseMetres(p.grain)/cell,fp,s.toward.z,layout,composite&&p.heightTex>=0);
    const float baseH0=std::min(p.grain.maxHeight,p.maxDisplacementMetres)/cell*fade;
    const float hScale=denseGrainHeightScale(layout,s.toward,baseH0,composite?total*substrateFade:0.f);
    const float baseH=baseH0*hScale;
    if(baseH<=1e-6f)return result;
    const float ceiling=composite?std::min(total,total*substrateFade+baseH):baseH;
    const float floorU=std::floor(s.lattice.x),floorV=std::floor(s.lattice.y);
    float3 start={s.lattice.x-floorU+s.toward.x*receiver.rayCells,
                  s.lattice.y-floorV+s.toward.y*receiver.rayCells,
                  s.toward.z*receiver.rayCells};
    if(!finite(start.x)||!finite(start.y)||!finite(start.z)||
       std::max(std::abs(start.x),std::abs(start.y))>64.f){
        result.complete=false;return result;
    }
    const float limit=std::min(microShadowRangeCells,(ceiling-start.z)/light.z);
    if(limit<=microShadowBiasCells)return result;
    const float shiftU=std::floor(start.x),shiftV=std::floor(start.y);
    const int32_t iu=int32_t(floorU)+int32_t(shiftU),iv=int32_t(floorV)+int32_t(shiftV);
    start.x-=shiftU;start.y-=shiftV;
    GrainCandidateWindow window;
    if(!compositeGrainWindow({start.x,start.y},{light.x*limit,light.y*limit},window,layout==10?1.f:.5f)||
       uint32_t(window.maxU-window.minU+1)*uint32_t(window.maxV-window.minV+1)>(layout==10?maxCompositeGrainCandidates:maxMicroShadowCandidates)){
        result.complete=false;return result;
    }
    const uint32_t seed=appearanceSeed(p.grain.seed,0);
    float occlusion=0.f;
    for(int32_t v=window.minV;v<=window.maxV;++v)
    for(int32_t u=window.minU;u<=window.maxU;++u){
        ++result.candidates;
        const int32_t x=iu+u,y=iv+v;
        if(receiver.grainHit&&x==receiver.cellU&&y==receiver.cellV)continue;
        if(p.density<1.f&&analyticRandom(seed,x,y,0)>=p.density)continue;
        const auto geometry=analyticMaterialGrain(p.grain,seed,x,y);
        const auto& site=geometry.site;
        const float ru=geometry.radius,rv=geometry.minorRadius;
        if(ru<=1e-6f||rv<=1e-6f)continue;
        const float visibleRadius=grainVisibilityRadius(p.grain.layoutVersion,rv);
        const float grainFade=analyticGrainVisibility(visibleRadius,fp,s.toward.z,layout,composite&&p.heightTex>=0);
        if(grainFade<=0.f)continue;
        float z=0.f;
        float3 support{0,0,1};
        bool valid=true;
        if constexpr(std::is_invocable_r_v<bool,Anchor,int32_t,int32_t,float,float,float&,float3&>)
            valid=anchor(x,y,site.jitter.x,site.jitter.y,z,support);
        else if(composite&&substrateFade>0.f)valid=anchor(x,y,site.jitter.x,site.jitter.y,z);
        if(!valid||!finite(z)||(composite&&std::abs(z)>total)){
            result.complete=false;return result;
        }
        const float variedH=std::min(p.grain.maxHeight,p.maxDisplacementMetres)/cell*grainFade*site.heightScale*hScale;
        const float h=composite?std::min(variedH,total-z):variedH;
        if(h<=1e-6f||z+h<=start.z)continue;
        const float dx=start.x-float(u)-site.jitter.x,dy=start.y-float(v)-site.jitter.y;
        const auto axis=site.axis;
        const GrainSupportFrame frame(support,std::max(ru,rv),h,layout);
        const auto local=frame.toLocal({dx,dy,start.z-z}),travel=frame.toLocal(light);
        const float3 q={(local.x*axis.x+local.y*axis.y)/ru,(-local.x*axis.y+local.y*axis.x)/rv,local.z/h};
        const float3 d={(travel.x*axis.x+travel.y*axis.y)/ru,(-travel.x*axis.y+travel.y*axis.x)/rv,travel.z/h};
        float entry=0.f,chord=0.f;
        if(microShadowGrainEntry(q,d,limit,seed,x,y,p.grain.layoutVersion,entry,&chord)){
            const float weight=grainFade*analyticGrainEdgeWeight(chord,visibleRadius,fp)*
                (1.f-analyticSmooth(2.5f,microShadowRangeCells,entry));
            occlusion=std::max(occlusion,weight);
        }
    }
    // Strongest filtered blocker; do not let a nearly tangent nearest hit
    // suppress a fully covered farther one. No additive darkening or AO.
    result.visibility=1.f-p.grain.microShadowStrength*angle*occlusion;
    return result;
}

inline MicroShadowResult evaluateStandaloneMicroShadow(const MaterialProfile& p,const AnalyticSample& s,
        const MicroShadowReceiver& receiver,float3 light){
    return evaluateMicroShadow(p,s,receiver,light,false,0.f,
        [](int32_t,int32_t,float,float,float& z){z=0.f;return true;});
}
} // namespace aiverse::render::macro
