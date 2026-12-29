// The plan of MACRO, the static boxes of physics and the boxes of local fog against
// copies of the C++ they had before. Quadtrees and turned boxes themselves are
// tested in Fledge (tests/fledge/modules/quadtree_test.fdg, turned_boxes.fdg). Link: Macro.cpp and LocalFog.cpp (targets
// nemi_macro and the render target that owns LocalFog.cpp).
#include "engine/render/Macro.h"
#include "engine/render/LocalFog.h"
#include "engine/physics/StaticBoxBatch.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <tuple>
#include <vector>


static int failures=0;
#define CHECK(c) do{if(!(c)){++failures;if(failures<20)std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#c);}}while(0)

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+1){}
    uint64_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
    double unit(){return double(next()>>11)*(1.0/9007199254740992.0);}
    double range(double a,double b){return a+(b-a)*unit();}
    uint32_t below(uint32_t n){return uint32_t(next()%n);}
};
template<class T> static bool same(const T& a,const T& b){return std::memcmp(&a,&b,sizeof(T))==0;}

// ===================================================================== legacy
namespace legacy_macro {
using namespace nemi::render;
using namespace nemi::render::macro;
bool finite(float v) { return std::isfinite(v); }
bool finite(float3 v) { return finite(v.x) && finite(v.y) && finite(v.z); }
bool unit(float3 v) { return finite(v) && std::abs(dot(v,v)-1.f) < 1e-4f; }
bool safeCellOrigin(int64_t x, uint32_t side) {
    return x <= std::numeric_limits<int64_t>::max() - int64_t(side-1);
}
bool validView(const ViewConfig& v) {
    if (uint8_t(v.maxDetail)>uint8_t(DetailLevel::Macro3) ||
        !finite(v.cameraPosition) || !unit(v.cameraForward) ||
        !finite(v.pixelScale) || v.pixelScale <= 0 ||
        !finite(v.nearDepth) || v.nearDepth <= 0 ||
        !finite(v.pointPixels) || !finite(v.surfelPixels) || !finite(v.analyticPixels) ||
        v.pointPixels <= 0 || v.pointPixels >= v.surfelPixels ||
        v.surfelPixels >= v.analyticPixels || !v.maxVisitedNodes ||
        v.maxVisitedNodes > maxPlanNodes || !v.maxRegions ||
        v.maxRegions > maxPlanNodes ||
        v.maxExplicitGrains > uint64_t(maxSideCells)*maxSideCells) return false;
    for (float x : v.worldToClip.m) if (!finite(x)) return false;
    return true;
}
struct Node { uint32_t u, v, side; };
struct Bounds { float3 centre; double radius, depth; };
Bounds bounds(const Patch& p, const ViewConfig& view, Node n) {
    const float half = float(n.side)*.5f;
    const float s = p.profile.cellMetres;
    const float3 c = p.origin + p.axisU*((float(n.u)+half)*s)
                             + p.axisV*((float(n.v)+half)*s);
    // Inflate for the accepted near-orthonormal frame tolerance.
    const double r = double(half)*s*1.4142135623730951*1.001 +
                     p.profile.maxHeight + p.profile.maxDiameter + p.maxSurfaceDisplacementMetres;
    // Allow roundoff of render-origin-relative float centre arithmetic.
    const double pad = 8.0*std::numeric_limits<float>::epsilon()*
        (std::abs(double(c.x))+std::abs(double(c.y))+std::abs(double(c.z))+r+1.0);
    const double d = (double(c.x)-view.cameraPosition.x)*view.cameraForward.x +
                     (double(c.y)-view.cameraPosition.y)*view.cameraForward.y +
                     (double(c.z)-view.cameraPosition.z)*view.cameraForward.z;
    return {c,r+pad,d};
}
bool outside(const ViewConfig& v, const Bounds& b) {
    if (!v.frustumCull) return false;
    // Homogeneous clip half-spaces. Plane need not be normalized.
    const auto plane = [&](int row, double sign, bool w) {
        double p[4]{};
        for(int i=0;i<4;++i)
            p[i]=(w?double(v.worldToClip.at(3,i)):0.0)+sign*v.worldToClip.at(row,i);
        const double length = std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2]);
        const double distance = p[0]*b.centre.x+p[1]*b.centre.y+p[2]*b.centre.z+p[3];
        return distance < -b.radius*length;
    };
    return plane(0,1,true) || plane(0,-1,true) ||
           plane(1,1,true) || plane(1,-1,true) ||
           plane(2,1,!v.clipDepthZeroToOne) || plane(2,-1,true);
}
Representation choose(const ViewConfig& v, double pixels) {
    if (v.maxDetail==DetailLevel::Macro3 && pixels >= v.analyticPixels) return Representation::Analytic;
    if ((v.maxDetail==DetailLevel::Macro3||v.maxDetail==DetailLevel::Macro2) &&
        pixels >= v.surfelPixels) return Representation::Surfel;
    if (v.maxDetail!=DetailLevel::Base && pixels >= v.pointPixels) return Representation::Point;
    return Representation::Aggregate;
}
double pixels(const ViewConfig& v, double diameter, double depth) {
    return diameter*v.pixelScale/(v.orthographic?1.0:std::max(double(v.nearDepth),depth));
}
bool legacyPlanView(const Patch& p, const ViewConfig& v, ViewPlan& out, std::string* error) {
    if (!validatePatch(p) || !validView(v)) {
        if(error) *error="invalid MACRO patch or view";
        return false;
    }
    ViewPlan plan{};
    plan.virtualGrains = uint64_t(p.sideCells)*p.sideCells;
    if(analyticOnlyLayout(p.profile.layoutVersion)){
        plan.regions.push_back({0,0,p.sideCells,Representation::Aggregate});
        plan.aggregateGrains=plan.virtualGrains;plan.visitedNodes=1;
        out=std::move(plan);if(error)error->clear();return true;
    }
    plan.regions.reserve(std::min(v.maxRegions,256u));
    std::vector<Node> pending;
    pending.reserve(48); // depth <= 15, at most 3 deferred siblings per level
    pending.push_back({0,0,p.sideCells});
    const auto emit=[&](Node n, Representation mode) {
        const Region r{n.u,n.v,n.side,mode};
        plan.regions.push_back(r);
        if(mode==Representation::Aggregate) plan.aggregateGrains+=r.grainCount();
        else plan.explicitGrains+=r.grainCount();
    };
    while (!pending.empty()) {
        const Node n=pending.back();
        pending.pop_back();
        ++plan.visitedNodes;
        const uint64_t count=uint64_t(n.side)*n.side;
        const Bounds b=bounds(p,v,n);
        if (outside(v,b)) { plan.culledGrains+=count; continue; }
        const auto nearMode=choose(v,pixels(v,grainMaximumTransverseMetres(p.profile),b.depth-b.radius));
        const auto farMode=choose(v,pixels(v,grainMaximumTransverseMetres(p.profile),b.depth+b.radius));
        if (nearMode==Representation::Aggregate) { emit(n,nearMode); continue; }
        const uint64_t remaining=v.maxExplicitGrains-plan.explicitGrains;
        const bool fits=count<=remaining;
        if(fits && (nearMode==farMode || n.side==1)) { emit(n,nearMode); continue; }
        // Every queued node needs at least one future visit and region slot.
        // Never subdivide if it would jeopardize coverage or bounded work.
        if (n.side>1 && remaining>0 &&
            uint64_t(plan.visitedNodes)+pending.size()+4<=v.maxVisitedNodes &&
            uint64_t(plan.regions.size())+pending.size()+4<=v.maxRegions) {
            const uint32_t h=n.side/2;
            std::array<Node,4> children{{{n.u,n.v,h},{n.u+h,n.v,h},
                                       {n.u,n.v+h,h},{n.u+h,n.v+h,h}}};
            // Far-to-near push, so nearest is popped first. Stable tie-break.
            std::sort(children.begin(),children.end(),[&](Node a,Node c) {
                const double da=bounds(p,v,a).depth, dc=bounds(p,v,c).depth;
                if(da!=dc) return da>dc;
                if(a.v!=c.v) return a.v>c.v;
                return a.u>c.u;
            });
            for(auto child:children) pending.push_back(child);
        } else {
            // If a mixed-LOD node still fits the grain budget, the
            // conservative higher detail is safe; otherwise retain base.
            plan.budgetLimited=true;
            emit(n,fits?nearMode:Representation::Aggregate);
        }
    }
    out=std::move(plan);
    if(error) error->clear();
    return true;
}
} // namespace legacy_macro

namespace legacy_fog {
using namespace nemi::render;
bool finite(float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
bool validate(FogRegion& r){
    if((r.shape!=FogShape::Sphere&&r.shape!=FogShape::Obb)||!finite(r.center)||
       std::max({std::abs(r.center.x),std::abs(r.center.y),std::abs(r.center.z)})>1000000.f||
       !std::isfinite(r.feather)||r.feather<0||r.feather>50000)return false;
    if(r.shape==FogShape::Sphere){if(!std::isfinite(r.radius)||r.radius<=0||r.radius>50000)return false;r.orientation={};r.halfExtents={r.radius,r.radius,r.radius};}
    else {if(!finite(r.halfExtents)||std::min({r.halfExtents.x,r.halfExtents.y,r.halfExtents.z})<=0||std::max({r.halfExtents.x,r.halfExtents.y,r.halfExtents.z})>50000)return false;
        const auto q=r.orientation;const double n=double(q.x)*q.x+double(q.y)*q.y+double(q.z)*q.z+double(q.w)*q.w;
        if(!std::isfinite(n)||n<1e-12)return false;
        const float inv=float(1/std::sqrt(n));r.orientation={q.x*inv,q.y*inv,q.z*inv,q.w*inv};}
    return true;
}
float legacyFogRegionWeight(const FogRegion& region,float3 point){
    FogRegion r=region;if(!validate(r)||!finite(point))return 0;
    const auto p=point-r.center;float sdf=length(p)-r.radius;
    if(r.shape==FogShape::Obb){const auto q=r.orientation;
        const float3 d{std::abs(dot(p,q.rotate({1,0,0})))-r.halfExtents.x,std::abs(dot(p,q.rotate({0,1,0})))-r.halfExtents.y,std::abs(dot(p,q.rotate({0,0,1})))-r.halfExtents.z};
        sdf=length(float3{std::max(d.x,0.f),std::max(d.y,0.f),std::max(d.z,0.f)})+std::min(std::max({d.x,d.y,d.z}),0.f);}
    if(r.feather==0)return sdf<=0?1.f:0.f;
    const float t=std::clamp((sdf+r.feather)/r.feather,0.f,1.f);return 1-t*t*(3-2*t);
}
} // namespace legacy_fog

namespace legacy_phys {
using nemi::physics::StaticBoxAxes;
using nemi::physics::kStaticBoxIdentity;
using nemi::physics::StaticBoxInput;
using nemi::physics::StaticBoxBody;
using nemi::physics::kStaticBoxBatchLimit;
namespace static_box_detail {
using V=std::array<double,3>;
inline double dot(const V& a,const V& b) {
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
inline V cross(const V& a,const V& b) {
    return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
inline bool validAxes(const StaticBoxAxes& a) {
    for(const auto& u:a)for(double v:u)if(!std::isfinite(v))return false;
    for(int i=0;i<3;++i)for(int j=0;j<3;++j)
        if(std::abs(dot(a[i],a[j])-(i==j?1.:0.))>1e-8)return false;
    return std::abs(dot(cross(a[0],a[1]),a[2])-1.)<=1e-8;
}
// Axes are columns of the local-to-world rotation. Quaternion order x,y,z,w.
inline bool rotation(const StaticBoxAxes& a,std::array<float,4>& out,StaticBoxAxes& reconstructed) {
    if(!validAxes(a))return false;
    const auto m=[&](int row,int col){return a[col][row];};
    std::array<double,4> q{};
    const double trace=m(0,0)+m(1,1)+m(2,2);
    if(trace>0) {
        const double s=2*std::sqrt(1+trace);
        q={(m(2,1)-m(1,2))/s,(m(0,2)-m(2,0))/s,(m(1,0)-m(0,1))/s,s/4};
    } else {
        int i=0;
        if(m(1,1)>m(i,i))i=1;
        if(m(2,2)>m(i,i))i=2;
        const int j=(i+1)%3,k=(i+2)%3;
        const double s=2*std::sqrt(1+m(i,i)-m(j,j)-m(k,k));
        q[i]=s/4;q[j]=(m(j,i)+m(i,j))/s;q[k]=(m(k,i)+m(i,k))/s;
        q[3]=(m(k,j)-m(j,k))/s;
    }
    const double n=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);
    if(!std::isfinite(n)||n<=0)return false;
    // Canonical sign (including half turns), independent of matrix branch.
    for(int i=3;i>=0;--i)if(q[i]!=0){if(q[i]<0)for(auto& x:q)x=-x;break;}
    for(int i=0;i<4;++i)out[i]=static_cast<float>(q[i]/n);
    // Model the Scene's float quaternion normalization; precision check below
    // compares corners in double from the quantized, normalized descriptor.
    const float l=std::sqrt(out[0]*out[0]+out[1]*out[1]+out[2]*out[2]+out[3]*out[3]);
    if(!std::isfinite(l)||l<=0)return false;
    const double x=out[0]/l,y=out[1]/l,z=out[2]/l,w=out[3]/l;
    reconstructed={{{1-2*(y*y+z*z),2*(x*y+w*z),2*(x*z-w*y)},
                    {2*(x*y-w*z),1-2*(x*x+z*z),2*(y*z+w*x)},
                    {2*(x*z+w*y),2*(y*z-w*x),1-2*(x*x+y*y)}}};
    return true;
}
inline double projectedRadius(const StaticBoxAxes& a,const V& h,const V& n) {
    return h[0]*std::abs(dot(a[0],n))+h[1]*std::abs(dot(a[1],n))+h[2]*std::abs(dot(a[2],n));
}
// Source OBB SAT, with the original 1 nm shared-face tolerance. No contact
// margin or solver claim. Fast world-axis rejection precedes the 15 axes.
inline bool interiorsOverlap(const V& c,const StaticBoxAxes& a,const V& h,
                             const V& d,const StaticBoxAxes& b,const V& k) {
    const V delta{d[0]-c[0],d[1]-c[1],d[2]-c[2]};
    if(a==kStaticBoxIdentity&&b==kStaticBoxIdentity) {
        for(int i=0;i<3;++i)
            if(std::min(c[i]+h[i],d[i]+k[i])-std::max(c[i]-h[i],d[i]-k[i])<=1e-9)return false;
        return true;
    }
    const auto separated=[&](const V& axis) {
        const double len=std::sqrt(dot(axis,axis));
        if(len<=1e-12)return false;
        const V n{axis[0]/len,axis[1]/len,axis[2]/len};
        return projectedRadius(a,h,n)+projectedRadius(b,k,n)-std::abs(dot(delta,n))<=1e-9;
    };
    for(const auto& n:a)if(separated(n))return false;
    for(const auto& n:b)if(separated(n))return false;
    for(const auto& u:a)for(const auto& v:b)if(separated(cross(u,v)))return false;
    return true;
}
} // namespace static_box_detail
inline bool legacyPrepareStaticBoxes(const std::array<double,3>& translation,
                               const std::vector<StaticBoxInput>& boxes,
                               std::vector<StaticBoxBody>& out) {
    if (boxes.empty() || boxes.size() > kStaticBoxBatchLimit) return false;
    for (double t : translation) if (!std::isfinite(t) || std::abs(t) > 100000) return false;
    std::vector<StaticBoxBody> next;
    next.reserve(boxes.size());
    for (const auto& b : boxes) {
        StaticBoxBody d;
        StaticBoxAxes actual;
        if(!static_box_detail::rotation(b.axes,d.rotation,actual))return false;
        std::array<double,3> center{};
        for (std::size_t a=0; a<3; ++a) {
            const double c=b.centerM[a]+translation[a], h=b.halfExtentsM[a];
            if (!std::isfinite(b.centerM[a]) || !std::isfinite(h) || h<0.005 || h>10000 ||
                !std::isfinite(c) || std::abs(c)>100000) return false;
            center[a]=c;
            d.position[a]=static_cast<float>(c); d.size[a]=static_cast<float>(2*h);
        }
        // The entire world OBB must fit the backend coordinate envelope.
        // Worst corner error per coordinate (including quaternion conversion).
        for(std::size_t a=0;a<3;++a) {
            double extent=0,error=std::abs(double(d.position[a])-center[a]);
            for(std::size_t i=0;i<3;++i) {
                extent+=std::abs(b.axes[i][a])*b.halfExtentsM[i];
                error+=std::abs(actual[i][a]*(double(d.size[i])/2)-b.axes[i][a]*b.halfExtentsM[i]);
            }
            if(std::abs(center[a])+extent>100000||error>0.001)return false;
        }
        next.push_back(d);
    }
    // Reject overlapping interiors in source-local coordinates. Shared faces
    // are intentional; 1 nm numerical noise is tolerated, not a contact margin.
    for (std::size_t i=0; i<boxes.size(); ++i) for (std::size_t j=0; j<i; ++j) {
        const auto& x=boxes[i];const auto& y=boxes[j];
        if(static_box_detail::interiorsOverlap(x.centerM,x.axes,x.halfExtentsM,y.centerM,y.axes,y.halfExtentsM))return false;
    }
    std::sort(next.begin(),next.end(),[](const auto& a,const auto& b){
        if(a.position!=b.position)return a.position<b.position;
        if(a.size!=b.size)return a.size<b.size;
        return a.rotation<b.rotation;
    });
    out.swap(next);
    return true;
}
} // namespace legacy_phys

// ================================================================ MACRO parity
static nemi::render::float3 f3(double x,double y,double z){return {float(x),float(y),float(z)};}
// Sequenced draws (function argument order is unspecified across compilers).
static nemi::render::float3 rand3(Rng& r,double a,double b){const double x=r.range(a,b),y=r.range(a,b),z=r.range(a,b);return f3(x,y,z);}
static std::array<std::array<double,3>,3> randomAxes(Rng& r){
    double q[4];double n=0;
    do{n=0;for(double& x:q){x=r.range(-1,1);n+=x*x;}}while(n<1e-3||n>1);
    n=std::sqrt(n);for(double& x:q)x/=n;
    const double x=q[0],y=q[1],z=q[2],w=q[3];
    // columns of the rotation matrix = local axes in world
    return {{{1-2*(y*y+z*z),2*(x*y+w*z),2*(x*z-w*y)},
             {2*(x*y-w*z),1-2*(x*x+z*z),2*(y*z+w*x)},
             {2*(x*z+w*y),2*(y*z-w*x),1-2*(x*x+y*y)}}};
}
static void macroParity(){
    using namespace nemi::render;
    using namespace nemi::render::macro;
    Rng r(44);
    int planned=0,limited=0,regions=0;
    for(int it=0;it<1500;++it){
        Patch p;
        p.surfaceId=1+r.below(1000);
        p.firstCellU=int64_t(r.below(100000))-50000;p.firstCellV=int64_t(r.below(100000))-50000;
        p.sideCells=1u<<r.below(11);
        p.profile.seed=r.next();
        p.profile.cellMetres=float(r.range(.0002,.004));
        p.profile.minDiameter=p.profile.cellMetres*.3f;p.profile.maxDiameter=p.profile.cellMetres*.9f;
        p.profile.maxHeight=p.profile.cellMetres*.4f;
        p.profile.layoutVersion=uint8_t(1+r.below(10));
        const auto ax=randomAxes(r);
        p.axisU=f3(ax[0][0],ax[0][1],ax[0][2]);p.axisV=f3(ax[1][0],ax[1][1],ax[1][2]);
        p.origin=rand3(r,-2,2);
        p.maxSurfaceDisplacementMetres=float(r.range(0,.01));
        ViewConfig v;
        const float side=p.profile.cellMetres*float(p.sideCells);
        const float3 centre=p.origin+p.axisU*(side*.5f)+p.axisV*(side*.5f);
        const float3 offset=rand3(r,-1,1);
        v.cameraPosition=centre+offset*float(r.range(.05,3)*side+.01);
        const float3 target=centre+rand3(r,-1,1)*(side*.5f);
        v.cameraForward=normalize(target-v.cameraPosition);
        v.cameraForward=normalize(v.cameraForward);
        const bool zeroOne=r.below(2);
        v.clipDepthZeroToOne=zeroOne;
        const float fovY=float(r.range(.4,1.4)),aspect=float(r.range(.6,2));
        v.worldToClip=mat4::perspective(fovY,aspect,.01f,100.f,zeroOne)*
            mat4::lookAt(v.cameraPosition,v.cameraPosition+v.cameraForward,std::abs(v.cameraForward.y)>.9f?f3(1,0,0):f3(0,1,0));
        v.pixelScale=float(r.range(100,4000));
        v.orthographic=r.below(8)==0;v.frustumCull=r.below(6)!=0;
        v.maxVisitedNodes=r.below(3)?1+r.below(400):4096;
        v.maxRegions=r.below(3)?1+r.below(300):1024;
        v.maxExplicitGrains=r.below(3)?r.below(20000):65536;
        v.maxDetail=DetailLevel(r.below(4));
        ViewPlan a,b;std::string ea,eb;
        const bool oa=legacy_macro::legacyPlanView(p,v,a,&ea),ob=planView(p,v,b,&eb);
        CHECK(oa==ob);CHECK(ea==eb);
        if(!oa)continue;
        ++planned;limited+=a.budgetLimited;regions+=int(a.regions.size());
        CHECK(a.regions.size()==b.regions.size());
        for(size_t i=0;i<std::min(a.regions.size(),b.regions.size());++i){
            const auto& x=a.regions[i];const auto& y=b.regions[i];
            CHECK(x.u==y.u&&x.v==y.v&&x.side==y.side&&x.representation==y.representation);
        }
        CHECK(a.virtualGrains==b.virtualGrains&&a.explicitGrains==b.explicitGrains&&
              a.aggregateGrains==b.aggregateGrains&&a.culledGrains==b.culledGrains&&
              a.visitedNodes==b.visitedNodes&&a.budgetLimited==b.budgetLimited);
    }
    CHECK(planned>500&&limited>20);
    std::printf("macro planView parity: %d plans, %d budget-limited, %d regions\n",planned,limited,regions);
}

// ======================================================= physics + fog parity
static void physicsParity(){
    using namespace nemi::physics;
    Rng r(4405);
    int accepted=0;
    for(int it=0;it<3000;++it){
        std::vector<StaticBoxInput> boxes;
        const int n=1+int(r.below(6));
        for(int i=0;i<n;++i){
            StaticBoxInput b;
            const int kind=int(r.below(4));
            if(kind>0)b.axes=randomAxes(r);
            if(kind==3)b.axes[0][0]+=1e-9*r.range(-20,20); // near/over the frame tolerance
            for(int a=0;a<3;++a){b.centerM[a]=r.range(-6,6);b.halfExtentsM[a]=r.range(.004,1.5);}
            if(i>0&&r.below(3)==0){ // shared face with the previous box
                b.axes=boxes.back().axes;const int a=int(r.below(3));
                for(int j=0;j<3;++j)b.centerM[j]=boxes.back().centerM[j]+b.axes[a][j]*(boxes.back().halfExtentsM[a]+b.halfExtentsM[a])*(r.below(2)?1:1+1e-12);
                for(int k=0;k<3;++k)if(k!=a)b.halfExtentsM[k]=boxes.back().halfExtentsM[k];
            }
            boxes.push_back(b);
        }
        const std::array<double,3> t{r.range(-10,10),r.range(-10,10),r.range(-10,10)};
        std::vector<StaticBoxBody> x,y;
        const bool ox=legacy_phys::legacyPrepareStaticBoxes(t,boxes,x),oy=prepareStaticBoxes(t,boxes,y);
        CHECK(ox==oy);accepted+=ox;
        CHECK(x.size()==y.size());
        for(size_t i=0;i<std::min(x.size(),y.size());++i)CHECK(x[i].position==y[i].position&&x[i].size==y[i].size&&x[i].rotation==y[i].rotation);
    }
    CHECK(accepted>200);
    std::printf("physics static-box parity: 3000 batches (%d accepted)\n",accepted);
}
static void fogParity(){
    using namespace nemi::render;
    Rng r(4406);
    int inside=0,n=0;
    for(int it=0;it<100000;++it){
        FogRegion g;
        g.shape=r.below(4)?FogShape::Obb:FogShape::Sphere;
        g.center=rand3(r,-100,100);
        g.radius=float(r.range(.5,40));
        g.halfExtents=rand3(r,.5,40);
        g.orientation={float(r.range(-1,1)),float(r.range(-1,1)),float(r.range(-1,1)),float(r.range(-1,1))};
        g.feather=r.below(5)?float(r.range(0,10)):0.f;
        const float3 p=g.center+rand3(r,-60,60);
        const float a=legacy_fog::legacyFogRegionWeight(g,p),b=fogRegionWeight(g,p);
        CHECK(same(a,b));inside+=a>0;++n;
    }
    CHECK(inside>1000);
    std::printf("local fog region weight parity: %d samples bit-identical (%d nonzero)\n",n,inside);
}

int main(){
    macroParity();
    physicsParity();
    fogParity();
    if(failures){std::fprintf(stderr,"%d failures\n",failures);return 1;}
    std::printf("spatium_lod_obb44: all checks passed\n");
    return 0;
}
