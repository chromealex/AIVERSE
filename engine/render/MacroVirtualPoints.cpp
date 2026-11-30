#include "MacroVirtualPoints.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <queue>
#include <tuple>
#include <utility>

namespace aiverse::render::macro {
namespace {

PointD3 add(PointD3 a,PointD3 b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
PointD3 sub(PointD3 a,PointD3 b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
PointD3 mul(PointD3 a,double s){return {a.x*s,a.y*s,a.z*s};}
double dotD(PointD3 a,PointD3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
PointD3 unitD(PointD3 a){return mul(a,1/std::sqrt(dotD(a,a)));}
bool finite(PointD3 a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
bool unit(PointD3 a){return finite(a)&&std::abs(dotD(a,a)-1)<1e-8;}
bool validShape(const PointShape& s){
    const auto radius=[](double x){return std::isfinite(x)&&x>=1e-12&&x<=1e3;};
    return radius(s.radiusU)&&radius(s.radiusN)&&radius(s.radiusV)&&
        std::isfinite(s.rotationRadians)&&std::abs(s.rotationRadians)<=1e6;
}
bool validCell(const PointCell& c){
    return c.face<6&&c.level<=maxPointDepth&&c.u<(1u<<c.level)&&c.v<(1u<<c.level);
}
bool validView(const PointView& v){
    return finite(v.eye)&&std::max({std::abs(v.eye.x),std::abs(v.eye.y),std::abs(v.eye.z)})<=1e10&&
        unit(v.forward)&&unit(v.right)&&unit(v.up)&&std::abs(dotD(v.forward,v.right))<1e-8&&
        std::abs(dotD(v.forward,v.up))<1e-8&&std::abs(dotD(v.right,v.up))<1e-8&&
        std::isfinite(v.halfX)&&v.halfX>=1e-12&&v.halfX<=1e9&&
        std::isfinite(v.halfY)&&v.halfY>=1e-12&&v.halfY<=1e9&&
        std::isfinite(v.nearMetres)&&v.nearMetres>=1e-15&&
        std::isfinite(v.farMetres)&&v.farMetres>v.nearMetres&&v.farMetres<=1e12&&
        v.viewportWidth>0&&v.viewportHeight>0&&v.viewportWidth<=65536&&v.viewportHeight<=65536&&
        std::isfinite(v.targetPixels)&&v.targetPixels>=.25&&v.targetPixels<=64&&
        std::isfinite(v.minSpacingMetres)&&v.minSpacingMetres>=1e-15&&
        v.maxDepth<=maxPointDepth&&v.maxPoints>=6&&v.maxPoints<=maxPointFrontier&&
        v.maxVisitedNodes>=6&&v.maxVisitedNodes<=maxPointVisits;
}
PointD3 direction(const PointCell& c){
    const double side=double(1u<<c.level);
    const double u=2*(double(c.u)+.5)/side-1;
    const double v=2*(double(c.v)+.5)/side-1;
    PointD3 d;
    switch(c.face){
        case 0:d={1,u,v};break;
        case 1:d={-1,u,v};break;
        case 2:d={u,1,v};break;
        case 3:d={u,-1,v};break;
        case 4:d={u,v,1};break;
        default:d={u,v,-1};break;
    }
    return unitD(d);
}
struct ShapeTransform {
    PointShape shape;
    double c,s;
    explicit ShapeTransform(const PointShape& p):shape(p),c(std::cos(p.rotationRadians)),s(std::sin(p.rotationRadians)){}
    PointD3 rotate(PointD3 a)const{return {c*a.x-s*a.z,a.y,s*a.x+c*a.z};}
    PointD3 position(PointD3 d)const{return rotate({shape.radiusU*d.x,shape.radiusN*d.y,shape.radiusV*d.z});}
    PointD3 normal(PointD3 d)const{return unitD(rotate({d.x/shape.radiusU,d.y/shape.radiusN,d.z/shape.radiusV}));}
    double maxRadius()const{return std::max({shape.radiusU,shape.radiusN,shape.radiusV});}
};
struct Node {PointCell cell;double radius,pixels;};
auto key(const PointCell& c){return std::tuple(c.face,c.level,c.v,c.u);}
struct Priority {
    bool operator()(const Node& a,const Node& b)const{
        if(a.pixels!=b.pixels)return a.pixels<b.pixels;
        return key(a.cell)>key(b.cell);
    }
};

// The cube-face direction map is Lipschitz <=1 on each face: the unnormalized
// vector always has length >=1. A cell corner is sqrt(2)/side away from its
// centre on that face. Scale by the largest ellipsoid axis for a conservative
// enclosing sphere. No mesh triangles or point positions are stored in the tree.
bool visibleNode(const ShapeTransform& shape,const PointView& view,const PointCell& cell,Node& out){
    const auto centre=shape.position(direction(cell));
    const auto delta=sub(centre,view.eye);
    const double radius=std::sqrt(2.0)*shape.maxRadius()/double(1u<<cell.level);
    const double x=dotD(delta,view.right),y=dotD(delta,view.up),z=dotD(delta,view.forward);
    // Relative floating point roundoff only; no metre-sized fixed epsilon.
    const double pad=32*2.220446049250313e-16*
        (std::abs(x)+std::abs(y)+std::abs(z)+shape.maxRadius());
    const double r=radius+pad;
    if(z+r<view.nearMetres||z-r>view.farMetres)return false;
    if(view.orthographic){
        if(std::abs(x)>view.halfX+r||std::abs(y)>view.halfY+r)return false;
    }else{
        if(std::abs(x)-z*view.halfX>r*std::hypot(1.,view.halfX)||
           std::abs(y)-z*view.halfY>r*std::hypot(1.,view.halfY))return false;
    }
    const double scale=std::max(double(view.viewportWidth)/(2*view.halfX),
                                double(view.viewportHeight)/(2*view.halfY));
    const double pixels=2*r*scale/(view.orthographic?1.:std::max(view.nearMetres,z-r));
    out={cell,radius,pixels};return true;
}
} // namespace

PointShape pointShape(const Grain& grain){
    const double r=double(grain.diameter)*.5;
    return {r,r*grain.aspect,r*grain.aspect,grain.rotationRadians};
}
uint64_t virtualPointCount(uint32_t level){
    return level<=maxPointDepth?6ULL*(1ULL<<(2*level)):0;
}
bool sampleVirtualPoint(const PointShape& shape,const PointCell& cell,VirtualPoint& out){
    if(!validShape(shape)||!validCell(cell))return false;
    const ShapeTransform transform(shape);
    const auto d=direction(cell);
    out={transform.position(d),transform.normal(d)};return true;
}

bool planVirtualPoints(const PointShape& shape,const PointView& view,
                       VirtualPointPlan& out,std::string* error){
    if(!validShape(shape)||!validView(view)){
        if(error)*error="invalid MACRO virtual point shape or view";
        return false;
    }
    const ShapeTransform transform(shape);
    VirtualPointPlan next;
    next.logicalPointsAtMaxDepth=virtualPointCount(view.maxDepth);
    next.frontier.reserve(std::min(view.maxPoints,4096u));
    std::priority_queue<Node,std::vector<Node>,Priority> pending;
    for(uint32_t face=0;face<6;++face){
        Node root;++next.visitedNodes;
        if(visibleNode(transform,view,{face,0,0,0},root))pending.push(root);
        else ++next.culledNodes;
    }
    // Best-first projected footprint. At every step the combined emitted and
    // pending frontier is bounded. Refinement replaces one parent, never
    // materializes its complete descendant cloud.
    while(!pending.empty()){
        const Node parent=pending.top();pending.pop();
        if(parent.pixels<=view.targetPixels){
            next.frontier.push_back(parent.cell);continue;
        }
        if(parent.cell.level==view.maxDepth||parent.radius<=view.minSpacingMetres){
            next.scaleLimited=true;next.frontier.push_back(parent.cell);continue;
        }
        if(view.maxVisitedNodes-next.visitedNodes<4){
            next.budgetLimited=true;next.frontier.push_back(parent.cell);continue;
        }
        std::array<Node,4> children{};
        uint32_t count=0;
        for(uint32_t y=0;y<2;++y)for(uint32_t x=0;x<2;++x){
            PointCell cell{parent.cell.face,parent.cell.level+1,parent.cell.u*2+x,parent.cell.v*2+y};
            Node child;++next.visitedNodes;
            if(visibleNode(transform,view,cell,child))children[count++]=child;
            else ++next.culledNodes;
        }
        if(next.frontier.size()+pending.size()+count>view.maxPoints){
            next.budgetLimited=true;next.frontier.push_back(parent.cell);continue;
        }
        for(uint32_t i=0;i<count;++i)pending.push(children[i]);
    }
    std::sort(next.frontier.begin(),next.frontier.end(),[](const PointCell& a,const PointCell& b){return key(a)<key(b);});
    out=std::move(next);if(error)error->clear();return true;
}

} // namespace aiverse::render::macro
