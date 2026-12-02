#pragma once
#include "LumaWeaveDepthPyramid.h"
#include <limits>

namespace aiverse::render::hybrid {
struct ScreenPoint { float x,y,z; }; // base pixel coordinates, normalized device depth
enum class ScreenTraceStatus { Miss, Hit, BudgetExceeded, Invalid };
struct ScreenTraceResult {
    ScreenTraceStatus status{ScreenTraceStatus::Miss};
    float t{}, confidence{};
    uint32_t visits{};
};
inline ScreenTraceResult traceScreen(const DepthPyramid& pyramid, ScreenPoint a,
    ScreenPoint b, float thickness, uint32_t budget, float startT=0.001f) {
    ScreenTraceResult r;
    const auto& levels=pyramid.levels();
    if(levels.empty() || !budget || !std::isfinite(thickness) || thickness<0 ||
       !std::isfinite(startT) || startT<0 || startT>1 ||
       !std::isfinite(a.x)||!std::isfinite(a.y)||!std::isfinite(a.z)||
       !std::isfinite(b.x)||!std::isfinite(b.y)||!std::isfinite(b.z)||
       a.z<0||a.z>1||b.z<0||b.z>1) {
        r.status=ScreenTraceStatus::Invalid; return r;
    }
    const double dx=double(b.x)-a.x, dy=double(b.y)-a.y, dz=double(b.z)-a.z;
    // Intersect each hierarchical cell with the projected line segment.
    // Traverse children in entry order; min/max bounds conservatively reject cells.
    struct Node { uint32_t level,x,y; double lo,hi; };
    auto clip=[](double origin,double delta,double low,double high,double& lo,double& hi) {
        if(delta==0) return origin>=low && origin<high;
        double t0=(low-origin)/delta,t1=(high-origin)/delta;
        if(t0>t1) std::swap(t0,t1);
        lo=std::max(lo,t0); hi=std::min(hi,t1);
        return lo<hi;
    };
    auto intersect=[&](Node& n) {
        const double s=double(uint32_t(1)<<n.level);
        return clip(a.x,dx,n.x*s,std::min((n.x+1)*s,double(levels[0].width)),n.lo,n.hi)
            && clip(a.y,dy,n.y*s,std::min((n.y+1)*s,double(levels[0].height)),n.lo,n.hi);
    };
    Node root{uint32_t(levels.size()-1),0,0,startT,1};
    if(!intersect(root)) return r;
    std::vector<Node> stack{root};
    double best=std::numeric_limits<double>::infinity();
    while(!stack.empty()) {
        Node n=stack.back(); stack.pop_back();
        if(n.lo>=best) continue;
        if(r.visits==budget) { r.status=ScreenTraceStatus::BudgetExceeded; return r; }
        ++r.visits;
        const auto& l=levels[n.level];
        const auto d=l.cells[uint64_t(n.y)*l.width+n.x];
        double lo=n.lo,hi=n.hi;
        if(d.nearDepth>=1.f) continue; // far clear depth
        if(dz==0) {
            if(a.z<d.nearDepth || a.z>d.farDepth+thickness) continue;
        } else {
            double t0=(d.nearDepth-a.z)/dz,t1=(double(d.farDepth)+thickness-a.z)/dz;
            if(t0>t1) std::swap(t0,t1);
            lo=std::max(lo,t0); hi=std::min(hi,t1);
            if(lo>hi) continue;
        }
        if(!n.level) { if(lo<n.hi) best=std::min(best,lo); continue; }
        const auto& child=levels[n.level-1];
        Node nodes[4]; unsigned count=0;
        for(uint32_t y=0;y<2;++y) for(uint32_t x=0;x<2;++x) {
            Node c{n.level-1,n.x*2+x,n.y*2+y,n.lo,n.hi};
            if(c.x<child.width && c.y<child.height && intersect(c)) nodes[count++]=c;
        }
        std::sort(nodes,nodes+count,[](const Node& x,const Node& y){return x.lo>y.lo;});
        for(unsigned i=0;i<count;++i) stack.push_back(nodes[i]);
    }
    if(std::isfinite(best)) {
        r.status=ScreenTraceStatus::Hit; r.t=float(best);
        const double x=a.x+dx*best,y=a.y+dy*best;
        r.confidence=float(std::clamp(std::min({x,y,levels[0].width-x,levels[0].height-y})/8.0,0.0,1.0));
    }
    return r;
}
}
