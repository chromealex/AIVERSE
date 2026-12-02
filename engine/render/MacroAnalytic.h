#pragma once
#include <type_traits>
// First live meshless granular surface path: analytical hits in the source
// triangle's raster footprint. No new mesh, topology or persistent points.
#include "MacroAppearanceShared.h"
#include "MacroReliefVisibility.h"
#include "MacroCrystal.h"
#include "Math3D.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>

namespace aiverse::render::macro {

// Conservative admission for the bounded candidate window and view-angle cap.
// Layouts 1..4 retain the original half-cell radius/height envelope.
// Layout 10 permits a one-cell radius and caps its swept ray explicitly.
inline bool analyticSurfaceEnabled(const MaterialProfile& p) noexcept {
    return p.mode==MaterialMode::Granular&&validMaterialProfile(p)&&p.maxDetail>=3&&
           p.density>0&&p.grain.maxHeight>0&&
           p.grain.maxDiameter<=(p.grain.layoutVersion==10?2.f:1.f)*p.grain.cellMetres&&
           std::min(p.grain.maxHeight,p.maxDisplacementMetres)<=(p.grain.layoutVersion==10?2.f:.5f)*p.grain.cellMetres;
}
inline bool equivalentAnalyticSurface(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=analyticSurfaceEnabled(a),y=analyticSurfaceEnabled(b);
    return x==y&&(!x||(a.grain==b.grain&&a.density==b.density&&
                       a.tileMetresU==b.tileMetresU&&a.tileMetresV==b.tileMetresV&&
                       a.maxDisplacementMetres==b.maxDisplacementMetres));
}
// The continuous height permutation has its own admission and texture binding.
// This profile-only predicate also prevents unsupported ICB/material batching.
inline bool heightReliefProfileEnabled(const MaterialProfile& p) noexcept {
    return (p.mode==MaterialMode::NormalHeight||p.mode==MaterialMode::Normal||p.mode==MaterialMode::Granular)&&
           p.maxDetail>=2&&validMaterialProfile(p);
}
inline bool equivalentHeightReliefProfile(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=heightReliefProfileEnabled(a),y=heightReliefProfileEnabled(b);
    return x==y&&(!x||(a.mode==b.mode&&(a.heightTex>=0)==(b.heightTex>=0)&&a.tileMetresU==b.tileMetresU&&a.tileMetresV==b.tileMetresV&&
        a.maxDisplacementMetres==b.maxDisplacementMetres&&a.maxDetail==b.maxDetail&&a.fineRelief==b.fineRelief&&
        (a.fineRelief.amplitudeMetres==0.f||a.grain.seed==b.grain.seed)));
}
inline bool fusedMacroEnabled(const MaterialProfile& p) noexcept {
    return appearanceEnabled(p)||analyticSurfaceEnabled(p)||heightReliefProfileEnabled(p);
}

// Extends the appearance U6 prefix without altering its legacy 48B ABI.
// GPU parameters use physical metres; local intersections use cell units.
struct alignas(16) AnalyticGpuParams {
    AppearanceGpuParams appearance;
    float grain[4]{}; // granular: cell, minDiameter, maxDiameter, height limit; relief: [0] derived RG16 flag, [3] bound
    float shape[4]{}; // minAspect, density, depthZeroToOne, combined displacement bound in metres
    float view[4]{};  // unit toward-camera direction, orthographic flag
    float pigment[4]{}; // grainMix, grainTint, microShadowStrength, reserved
};
static_assert(sizeof(AnalyticGpuParams)==112&&alignof(AnalyticGpuParams)==16);

inline bool packAnalyticGpu(const MaterialProfile& p,float3 towardCamera,
                            bool orthographic,bool depthZeroToOne,
                            AnalyticGpuParams& out) noexcept {
    if(!analyticSurfaceEnabled(p)||!std::isfinite(towardCamera.x)||
       !std::isfinite(towardCamera.y)||!std::isfinite(towardCamera.z)||
       std::abs(dot(towardCamera,towardCamera)-1.f)>1e-3f)return false;
    AnalyticGpuParams q;
    if(!packAppearanceGpu(p,0,q.appearance)){
        q.appearance.metric[0]=p.tileMetresU;q.appearance.metric[1]=p.tileMetresV;
        q.appearance.keys[0]=appearanceSeed(p.grain.seed,0);
        q.appearance.keys[2]=p.maxDetail;
    }
    // The existing U6 reserved word carries the opt-in geometry algorithm.
    // Low byte is the geometry layout; preserve independent coating bytes.
    q.appearance.keys[3]=(q.appearance.keys[3]&0xffffff00u)|(p.grain.layoutVersion>=2?p.grain.layoutVersion:0u);
    q.grain[0]=p.grain.cellMetres;q.grain[1]=p.grain.minDiameter;
    q.grain[2]=p.grain.maxDiameter;
    q.grain[3]=std::min(p.grain.maxHeight,p.maxDisplacementMetres);
    q.shape[0]=p.grain.minAspect;q.shape[1]=p.density;q.shape[2]=depthZeroToOne?1.f:0.f;
    q.view[0]=towardCamera.x;q.view[1]=towardCamera.y;q.view[2]=towardCamera.z;
    q.view[3]=orthographic?1.f:0.f;
    q.pigment[0]=p.appearance.grainMix;q.pigment[1]=p.appearance.grainTint;
    q.pigment[2]=p.grain.microShadowStrength;
    out=q;return true;
}

struct AnalyticSample {
    float2 lattice{}; // canonical unwrapped metric UV divided by cell metres
    float3 toward{0,0,1}; // unit (U,V,N) ray from base surface toward camera
    float footprintCells=0;
    float maxRayCells=1e6f;
    std::array<uint32_t,2> originCell{}; // modulo 2^32, local lattice retains its precision
};
struct AnalyticHit {
    bool hit=false;
    float rayCells=0; // positive displacement along ray, in cell units
    float3 normal{0,0,1};
    float visibility=0;
    int32_t cellU=0,cellV=0;
    // Grain-centre-relative projected coordinates, in metres. The physical
    // pigment is evaluated here, not at the original chart's absolute UV.
    float2 localMetres{};
    float localFootprintMetres=0;
};

inline float analyticRandom(uint32_t seed,int32_t u,int32_t v,uint32_t ch) {
    return float(appearanceLatticeHash(seed,uint32_t(u),uint32_t(v),ch)>>8)*(1.f/16777215.f);
}
struct AnalyticGrainSite {
    float2 jitter{},axis{1,0};
    float heightScale=1.f;
};
// Stable canonical cell and hash channels; no screen/view dependence.
// Wider stratified jitter is not Poisson disk and may allow neighbours
// to overlap. The nearest positive union hit resolves overlap.
inline AnalyticGrainSite analyticGrainSite(uint32_t seed,int32_t u,int32_t v,uint8_t layout) {
    AnalyticGrainSite site;
    if(layout>=2){
        site.jitter={.08f+.84f*analyticRandom(seed,u,v,1),.08f+.84f*analyticRandom(seed,u,v,2)};
        site.heightScale=.55f+.45f*analyticRandom(seed,u,v,5);
        if(fibreLayout(layout))site.axis=layout==5?float2{1,0}:float2{0,1};
        else {
            const float angle=6.28318530718f*analyticRandom(seed,u,v,6);
            site.axis={std::cos(angle),std::sin(angle)};
        }
    }else{
        site.jitter={.35f+.3f*analyticRandom(seed,u,v,1),.35f+.3f*analyticRandom(seed,u,v,2)};
    }
    return site;
}
// One material geometry source for both the primary and secondary rays.
struct AnalyticMaterialGrain {
    AnalyticGrainSite site{};
    float radius=0.f,minorRadius=0.f;
};
inline AnalyticMaterialGrain analyticMaterialGrain(const GrainProfile& p,uint32_t seed,int32_t u,int32_t v) {
    auto site=analyticGrainSite(seed,u,v,p.layoutVersion);
    float t=analyticRandom(seed,u,v,3);
    if(p.layoutVersion>=4)t=t*(2.f-t);
    const float radius=.5f*(p.minDiameter+(p.maxDiameter-p.minDiameter)*t)/p.cellMetres;
    const float minor=radius*(p.minAspect+(grainAspectUpper(p)-p.minAspect)*analyticRandom(seed,u,v,4));
    if(p.layoutVersion>=4&&p.layoutVersion<10){
        // The entire rotated ellipse fits inside its canonical cell. Facet
        // clipping can only remove volume; it cannot reintroduce overlap.
        const float ax=site.axis.x,ay=site.axis.y;
        const float rx=radius*ax,ry=radius*ay,mx=minor*ax,my=minor*ay;
        const float ex=std::min(.5f,std::sqrt(rx*rx+my*my));
        const float ey=std::min(.5f,std::sqrt(ry*ry+mx*mx));
        site.jitter={ex+(1.f-2.f*ex)*analyticRandom(seed,u,v,1),
                     ey+(1.f-2.f*ey)*analyticRandom(seed,u,v,2)};
    }
    return {site,radius,minor};
}
inline float analyticSmooth(float a,float b,float v) {
    const float t=std::clamp((v-a)/(b-a),0.f,1.f);return t*t*(3.f-2.f*t);
}

// Resolution uses the actual minor diameter rather than the material's
// largest possible grain. The latter remains a conservative admission bound.
inline float grainViewCutoff(uint8_t layout) noexcept {return layout==10?.015f:.2f;}
inline float analyticGrainVisibility(float minorRadius,float footprintCells,float viewCosine,
        uint8_t layout=1,bool authoredSubstrate=false) noexcept {
    const float pixels=2.f*minorRadius/std::max(footprintCells,1e-8f);
    if(layout==10)return analyticSmooth(.45f,3.f,pixels)*analyticSmooth(.015f,.12f,viewCosine);
    // Footprint already includes foreshortening. Preserve resolved rounded
    // inclusions on a continuous authored bed up to its positive-ray cutoff.
    if(authoredSubstrate&&layout==2)return analyticSmooth(.45f,3.f,pixels)*analyticSmooth(.2f,.28f,viewCosine);
    return analyticSmooth(2.f,8.f,pixels)*reliefViewAngleFade(viewCosine);
}
// A finite positive ray through the overlapping bed must fit the whole
// swept cell window. Scale heights rather than truncating a winning ray.
// Substrate travel has already been bounded by its own fade.
inline float denseGrainHeightScale(uint8_t layout,float3 dir,float heightCells,
        float substrateEnvelopeCells) noexcept {
    if(layout!=10||heightCells<=0.f)return 1.f;
    const float travel=std::abs(dir.x)+std::abs(dir.y);
    // Substrate travel is capped at eight cells. A dense projected disc
    // needs a one-cell margin on each side. At nine total Manhattan cells
    // the two integer span lengths sum to at most 16: at most 8*8 tests.
    const float cellBudget=substrateEnvelopeCells>0.f?9.f:8.f;
    const float cap=cellBudget*dir.z/std::max(travel,1e-8f);
    return std::clamp((cap-substrateEnvelopeCells)/heightCells,0.f,1.f);
}
// One-sided analytic edge prefilter from the clipped normalized ray chord.
// This is a conservative shading attenuation, not exact pixel coverage.
// The primary ray still writes only its actual nearest geometric depth.
inline float analyticGrainEdgeWeight(float chord,float minorRadius,float footprintCells) noexcept {
    const float width=std::sqrt(std::min(1.f,2.f*std::max(footprintCells,1e-8f)/
        std::max(minorRadius,1e-8f)));
    return analyticSmooth(0.f,width,chord);
}

// Each layout 3 grain is the intersection of its original unit sphere
// and five independently offset half-spaces. The convex shape is contained
// in the ellipsoid, so existing metric, swept radius and height caps hold.
// The exit plane supplies its actual gradient (not a painted normal).
constexpr uint32_t analyticFacetCount=5;
inline float3 analyticFacetNormal(uint32_t plane) noexcept {
    switch(plane){
        case 0:return {.8f,0,.6f};
        case 1:return {-.8f,0,.6f};
        case 2:return {0,.8f,.6f};
        case 3:return {0,-.8f,.6f};
        default:return {0,0,1};
    }
}
inline float analyticFacetOffset(uint32_t seed,int32_t u,int32_t v,uint32_t plane) noexcept {
    return plane==4?.72f+.24f*analyticRandom(seed,u,v,11):
        .68f+.24f*analyticRandom(seed,u,v,7+plane);
}
struct AnalyticFacetExit {
    float ray=0;
    float3 gradient{};
    bool facet=false;
    float chord=0.f; // normalized upper-half interval length
};
inline bool intersectFacetedUnitSphere(float3 q,float3 d,uint32_t seed,int32_t u,int32_t v,
        AnalyticFacetExit& out) noexcept {
    const auto finite=[](float x){return std::isfinite(x);};
    const float a=dot(d,d),b=dot(q,d),c=dot(q,q)-1.f,disc=b*b-a*c;
    if(!finite(a)||!finite(b)||!finite(disc)||a<=0||disc<0)return false;
    const float root=std::sqrt(disc);
    float lo=(-b-root)/a,hi=(-b+root)/a;
    if(!finite(lo)||!finite(hi))return false;
    float3 gradient{};
    bool facet=false;
    for(uint32_t plane=0;plane<analyticFacetCount;++plane){
        const auto n=analyticFacetNormal(plane);
        const float distance=analyticFacetOffset(seed,u,v,plane)-dot(n,q);
        const float speed=dot(n,d);
        if(!finite(distance)||!finite(speed))return false;
        if(std::abs(speed)<=1e-8f){
            if(distance<0)return false;
        }else{
            const float t=distance/speed;
            if(!finite(t))return false;
            if(speed>0&&t<hi){hi=t;gradient=n;facet=true;}
            else if(speed<0)lo=std::max(lo,t);
        }
        if(lo>hi)return false;
    }
    const auto l=q+d*hi;
    // The base or substrate covers the lower hemisphere.
    if(!finite(l.x)||!finite(l.y)||!finite(l.z)||l.z<0||hi<0)return false;
    if(!facet)gradient=l;
    const float upperLo=d.z>0.f?std::max(lo,-q.z/d.z):lo;
    out={hi,gradient,facet,std::max(0.f,hi-upperLo)*std::sqrt(a)};return true;
}

// Subtract a central open elliptical cylinder from a closed upper
// ellipsoid ray interval. Keep the nearest-to-eye (last) solid piece for
// primary rays or the first piece for light rays. A through cavity reveals
// the existing base/substrate, never moves depth behind source coverage.
inline bool poreSolidInterval(float3 q,float3 d,float& lo,float& hi,
        bool last,bool& cavityExit) noexcept {
    cavityExit=false;
    const auto finite=[](float v){return std::isfinite(v);};
    if(!finite(lo)||!finite(hi)||!(hi>lo))return false;
    const float a=d.x*d.x+d.y*d.y,b=q.x*d.x+q.y*d.y;
    const float c=q.x*q.x+q.y*q.y-poreRadiusRatio*poreRadiusRatio;
    if(!finite(a)||!finite(b)||!finite(c))return false;
    if(a==0.f)return c>=0.f; // vertical ray inside the bore sees no rim
    const float disc=b*b-a*c;
    if(!finite(disc))return false;
    if(disc<=0.f)return true; // tangent has zero removed interval
    const float root=std::sqrt(disc),qr=-b-std::copysign(root,b);
    float h0=qr/a,h1=qr==0.f?(-b+root)/a:c/qr;
    if(!finite(h0)||!finite(h1))return false;
    const float holeLo=std::min(h0,h1),holeHi=std::max(h0,h1);
    if(holeHi<=lo||holeLo>=hi)return true;
    const bool left=holeLo>lo,right=holeHi<hi;
    if(last&&right){lo=holeHi;return true;}
    if(left){hi=holeLo;cavityExit=true;return true;}
    if(right){lo=holeHi;return true;}
    return false;
}
inline bool intersectPoreUnitSphere(float3 q,float3 d,AnalyticFacetExit& out) noexcept {
    const auto finite=[](float v){return std::isfinite(v);};
    const float a=dot(d,d),b=dot(q,d),c=dot(q,q)-1.f,disc=b*b-a*c;
    if(!finite(a)||!finite(b)||!finite(disc)||a<=0.f||disc<=0.f)return false;
    const float root=std::sqrt(disc);
    float lo=std::max(0.f,(-b-root)/a),hi=(-b+root)/a;
    if(d.z>1e-8f)lo=std::max(lo,-q.z/d.z);
    else if(d.z < -1e-8f)hi=std::min(hi,-q.z/d.z);
    else if(q.z<=0.f)return false;
    bool inner=false;
    if(!poreSolidInterval(q,d,lo,hi,true,inner))return false;
    const auto l=q+d*hi;
    if(!finite(l.x)||!finite(l.y)||!finite(l.z)||l.z<0.f)return false;
    const float3 gradient=inner?float3{-l.x,-l.y,0.f}:l;
    out={hi,gradient,false,(hi-lo)*std::sqrt(a)};return true;
}
inline float grainVisibilityRadius(uint8_t layout,float radius) noexcept {
    return radius*(poreLayout(layout)?poreRimWidthRatio:layout==9?snowflakeFeatureRatio:1.f);
}

// CPU numerical reference of the live shader's bounded local grain
// intersections. Returns a base miss on unsupported angle/precision/size.
// Candidate IDs are material lattice cells, not pixels or source triangles.
constexpr uint32_t maxCompositeGrainCandidates=64;
struct GrainCandidateWindow {
    int32_t minU=-1,maxU=1,minV=-1,maxV=1;
};
// Cover the entire swept positive ray interval plus the maximum grain
// radius (<= .5 cell). Reject the whole window before any integer cast
// or candidate evaluation when it cannot fit the fixed budget.
inline bool compositeGrainWindow(float2 frac,float2 displacement,GrainCandidateWindow& out,float radius=.5f) {
    if(!std::isfinite(frac.x)||!std::isfinite(frac.y)||
       frac.x<0||frac.x>=1||frac.y<0||frac.y>=1||
       !std::isfinite(displacement.x)||!std::isfinite(displacement.y)||
       std::abs(displacement.x)>64.f||std::abs(displacement.y)>64.f||
       !std::isfinite(radius)||radius<0.f||radius>1.f)return false;
    const float eu=frac.x+displacement.x,ev=frac.y+displacement.y;
    GrainCandidateWindow q{int32_t(std::floor(std::min(frac.x,eu)-radius)),
        int32_t(std::floor(std::max(frac.x,eu)+radius)),
        int32_t(std::floor(std::min(frac.y,ev)-radius)),
        int32_t(std::floor(std::max(frac.y,ev)+radius))};
    const uint32_t count=uint32_t(q.maxU-q.minU+1)*uint32_t(q.maxV-q.minV+1);
    if(count>maxCompositeGrainCandidates)return false;
    out=q;return true;
}

// Same ellipsoid and stable cell identity for standalone and anchored
// grains. The callback receives the canonical cell and within-cell jitter;
// returns the signed substrate centre height in cell units. On incomplete
// sampling no partially evaluated candidate set may escape.
inline float3 boundedGrainSupport(float3 normal,float h) {
    const float xy=std::hypot(normal.x,normal.y);
    if(xy*xy<.000032f||normal.z<=0.f)return {0,0,1};
    const float sine=std::min({xy,.8f,.20f/std::max(h,1e-6f)});
    return {normal.x*sine/xy,normal.y*sine/xy,std::sqrt(std::max(0.f,1.f-sine*sine))};
}
inline float3 rotateGrainSupport(float3 point,float3 normal,float sign){
    const float3 k{-normal.y*sign,normal.x*sign,0};
    const auto c=cross(k,point);
    return point+c+cross(k,c)*(1.f/(1.f+normal.z));
}

struct GrainSupportFrame {
    float3 support;
    float horizontal,vertical;

    GrainSupportFrame(float3 normal,float radius,float height,uint8_t layout):
        support(boundedGrainSupport(normal,height)) {
        const float sine=std::hypot(support.x,support.y);
        const bool prism=crystalLayout(layout);
        const float width=prism?radius+height*sine:std::max(radius,std::hypot(radius*support.z,height*sine));
        const float depth=prism?radius*sine+height*support.z:std::hypot(radius*sine,height*support.z);
        horizontal=std::min(1.f,radius/std::max(width,1e-8f));
        vertical=std::min(1.f,height/std::max(depth,1e-8f));
    }
    float3 toLocal(float3 p) const {
        return rotateGrainSupport({p.x/horizontal,p.y/horizontal,p.z/vertical},support,-1);
    }
    float3 toChartNormal(float3 n) const {
        n=rotateGrainSupport(n,support,1);
        n={n.x/horizontal,n.y/horizontal,n.z/vertical};
        return normalize(n);
    }
};

template<class Anchor>
inline AnalyticHit intersectAnalyticGrainsAnchored(const MaterialProfile& p,const AnalyticSample& s,
        bool composite,float substrateRayCells,float substrateFade,Anchor&& anchor,bool& complete) {
    complete=true;
    AnalyticHit best;
    const auto finite=[](float v){return std::isfinite(v);};
    if(!analyticSurfaceEnabled(p)||!finite(s.lattice.x)||!finite(s.lattice.y)||
       std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))>=1048576.f||
       !finite(s.footprintCells)||s.footprintCells<0||!finite(s.maxRayCells)||s.maxRayCells<=0||
       !finite(s.toward.x)||!finite(s.toward.y)||!finite(s.toward.z)||
       std::abs(dot(s.toward,s.toward)-1.f)>1e-3f||s.toward.z<=grainViewCutoff(p.grain.layoutVersion))return best;
    const float cell=p.grain.cellMetres;
    const float fp=std::max({s.footprintCells,
        std::max(std::abs(s.lattice.x),std::abs(s.lattice.y))*0.0000002384185791015625f,1e-8f});
    const auto layout=p.grain.layoutVersion;
    if(composite&&(!finite(substrateFade)||substrateFade<0.f||substrateFade>1.f)){
        complete=false;return {};
    }
    const float total=p.maxDisplacementMetres/cell;
    const float fade=analyticGrainVisibility(.5f*grainMaximumTransverseMetres(p.grain)/cell,fp,s.toward.z,layout,composite&&p.heightTex>=0);
    const float baseH0=std::min(p.grain.maxHeight,p.maxDisplacementMetres)/cell*fade;
    const float hScale=denseGrainHeightScale(layout,s.toward,baseH0,composite?total*substrateFade:0.f);
    const float baseH=baseH0*hScale;
    const float radius=layout==10?1.f:.5f;
    if(baseH<=1e-6f)return best;
    const int32_t iu=int32_t(std::floor(s.lattice.x)),iv=int32_t(std::floor(s.lattice.y));
    const float fu=s.lattice.x-float(iu),fv=s.lattice.y-float(iv);
    const uint32_t seed=appearanceSeed(p.grain.seed,0);
    GrainCandidateWindow window;
    if(composite){
        // Bound by the actually visible height envelope, not the unfaded
        // authored displacement cap. At unresolved height texels, grains
        // still need only their own short ray interval.
        const float reachable=std::min(total,total*substrateFade+baseH);
        const float limit=std::min(s.maxRayCells,reachable/s.toward.z);
        if(!compositeGrainWindow({fu,fv},{s.toward.x*limit,s.toward.y*limit},window,radius)){
            complete=false;return {};
        }
    }else if(p.grain.layoutVersion>=2||s.toward.z<.6f){
        // Wider jitter must not assume a fixed +/-1 index stencil.
        const float limit=std::min(s.maxRayCells,baseH/s.toward.z);
        if(!compositeGrainWindow({fu,fv},{s.toward.x*limit,s.toward.y*limit},window,radius)){
            complete=false;return {};
        }
    }
    for(int32_t v=window.minV;v<=window.maxV;++v)
    for(int32_t u=window.minU;u<=window.maxU;++u){
        const int32_t x=std::bit_cast<int32_t>(uint32_t(iu+u)+s.originCell[0]);
        const int32_t y=std::bit_cast<int32_t>(uint32_t(iv+v)+s.originCell[1]);
        if(p.density<1.f&&analyticRandom(seed,x,y,0)>=p.density)continue;
        const auto geometry=analyticMaterialGrain(p.grain,seed,x,y);
        const auto& site=geometry.site;
        const float radius=geometry.radius,rv=geometry.minorRadius;
        if(radius<=1e-6f||rv<=1e-6f)continue;
        const float visibleRadius=grainVisibilityRadius(p.grain.layoutVersion,rv);
        const float grainFade=analyticGrainVisibility(visibleRadius,fp,s.toward.z,layout,composite&&p.heightTex>=0);
        if(grainFade<=0.f)continue;
        const float jx=site.jitter.x,jy=site.jitter.y;
        const float cx=float(u)+jx-fu,cy=float(v)+jy-fv;
        float z=0;
        float3 support{0,0,1};
        bool valid=true;
        if constexpr(std::is_invocable_r_v<bool,Anchor,int32_t,int32_t,float,float,float&,float3&>)
            valid=anchor(x,y,jx,jy,z,support);
        else if(composite)valid=anchor(x,y,jx,jy,z);
        if(!valid||!finite(z)||(composite&&std::abs(z)>total)){
            complete=false;return {};
        }
        const float variedH=std::min(p.grain.maxHeight,p.maxDisplacementMetres)/cell*grainFade*site.heightScale*hScale;
        const float h=composite?std::min(variedH,total-z):variedH;
        if(h<=1e-6f||z+h<=0)continue;
        const GrainSupportFrame frame(support,std::max(radius,rv),h,layout);
        const float below=std::max(radius,rv)*std::hypot(frame.support.x,frame.support.y)*frame.vertical;
        const float originRay=(z-below)/s.toward.z;
        if(originRay>=s.maxRayCells)continue;
        const auto local=frame.toLocal({s.toward.x*originRay-cx,s.toward.y*originRay-cy,-below});
        const auto travel=frame.toLocal(s.toward);
        const auto axis=site.axis;
        const float3 q{(local.x*axis.x+local.y*axis.y)/radius,(-local.x*axis.y+local.y*axis.x)/rv,local.z/h};
        const float3 d{(travel.x*axis.x+travel.y*axis.y)/radius,(-travel.x*axis.y+travel.y*axis.x)/rv,travel.z/h};
        float localT=0, chord=0;
        AnalyticFacetExit clipped;
        if(facetedLayout(p.grain.layoutVersion)){
            if(!intersectFacetedUnitSphere(q,d,seed,x,y,clipped))continue;
            localT=clipped.ray;chord=clipped.chord;
        }else if(poreLayout(p.grain.layoutVersion)){
            if(!intersectPoreUnitSphere(q,d,clipped))continue;
            localT=clipped.ray;chord=clipped.chord;
        }else if(crystalLayout(p.grain.layoutVersion)){
            const auto variation=crystalVariation(analyticRandom(seed,x,y,12),analyticRandom(seed,x,y,13));
            CrystalInterval hit;
            if(!intersectCrystalShape(p.grain.layoutVersion,q,d,0.f,1e20f,variation,true,hit))continue;
            clipped.gradient=hit.exitNormal;localT=hit.hi;
            chord=(hit.hi-hit.lo)*length(d);
        }else{
            const float a=dot(d,d),b=dot(q,d),c=dot(q,q)-1.f,disc=b*b-a*c;
            if(!finite(disc)||disc<0||a<=0)continue;
            const float root=std::sqrt(disc);
            localT=(-b+root)/a;
            chord=std::max(0.f,localT-std::max(0.f,(-b-root)/a))*std::sqrt(a);
        }
        const float t=originRay+localT;
        if(!finite(t)||t<=std::max(best.rayCells,substrateRayCells)||t>=s.maxRayCells)continue;
        if(composite&&t*s.toward.z>total*(1.f+1e-6f))continue;
        const float3 l=q+d*localT;
        const auto gradient=(facetedLayout(p.grain.layoutVersion)||analyticOnlyLayout(p.grain.layoutVersion))?clipped.gradient:l;
        float3 n=normalize(float3{gradient.x/radius,gradient.y/rv,gradient.z/h});
        if(p.grain.layoutVersion>=2){
            const auto axis=site.axis;
            n=normalize(float3{axis.x*n.x-axis.y*n.y,axis.y*n.x+axis.x*n.y,n.z});
        }
        if(l.z<0)continue;
        n=frame.toChartNormal(n);
        if(n.z<0)continue;
        const float visibility=grainFade*analyticGrainEdgeWeight(chord,visibleRadius,fp);
        if(visibility<=0.f)continue;
        // Use the unblended analytical normal for the footprint estimate;
        // the base footprint is enlarged at glancing hits on the grain.
        const float localFootprint=fp*cell/std::max(.05f,dot(n,s.toward));
        best={true,t,normalize(lerp(float3{0,0,1},n,visibility)),visibility,x,y,
              {l.x*radius*cell,l.y*rv*cell},localFootprint};
    }
    return best;
}
inline AnalyticHit intersectAnalyticGrains(const MaterialProfile& p,const AnalyticSample& s) {
    bool complete=true;
    return intersectAnalyticGrainsAnchored(p,s,false,0,0,
        [](int32_t,int32_t,float,float,float& z){z=0;return true;},complete);
}

} // namespace aiverse::render::macro
