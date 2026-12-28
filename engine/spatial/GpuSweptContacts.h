#pragma once
#include "engine/compute/shaders/generated/swept_boxes.h"
#include "GpuComputeKernel.h"
#include "GpuBoxTree.h"
#include "ExactIntegerMetric.h"
#include <algorithm>

namespace nemi::spatial {

// Which boxes touch when they move in a straight line, and when, as fledge::boxContacts. The ways of the movers and the
// boxes that stand still are two trees (GpuBoxTree.h) in one packet; one GPU thread per mover walks the first for movers
// with a higher index and the second, and computes the time exactly in whole numbers. Each record is {other, flags (1 =
// stands still, 2 = negative time), numerator, denominator}; gpuSweptGather sorts them, so the list is that of the CPU to
// the bit. Ids are the places in the lists; coordinates and ways must be below 2^29 either way.
struct alignas(16) GpuSweptMover {
    std::array<int32_t,4> lo{},hi{},delta{};
};
static_assert(sizeof(GpuSweptMover)==48);
struct GpuSweptPacket {
    GpuBoxTreePacket tree;                   // mover tree first, then static tree
    std::vector<GpuSweptMover> movers;
    uint32_t moverRoot=0xffffffffu,staticRoot=0xffffffffu;
};
struct alignas(16) GpuSweptParams {
    std::array<uint32_t,4> info{};          // movers, max contacts per mover, mover root, static root
};
struct GpuSweptBuffers {
    gfx::BufferHandle nodes,children,entries,movers,rows;   // rows: movers*(1+4*max) uints
};
inline constexpr int64_t kGpuSweptLimit=int64_t(1)<<29;

inline void gpuSweptAppend(GpuBoxTreePacket& dst,const GpuBoxTreePacket& src){
    const uint32_t nodeBase=uint32_t(dst.nodes.size()),childBase=uint32_t(dst.children.size()),entryBase=uint32_t(dst.entries.size());
    for(auto n:src.nodes){n.info[0]+=entryBase;n.info[2]+=childBase;dst.nodes.push_back(n);}
    for(uint32_t c:src.children)dst.children.push_back(c+nodeBase);
    dst.entries.insert(dst.entries.end(),src.entries.begin(),src.entries.end());
}

inline bool packGpuSwept(std::span<const fledge::MovingBox> movers,std::span<const fledge::SpaceBox> statics,GpuSweptPacket& out){
    out={};
    bool ok=true;
    auto fit=[&](int64_t v){if(v<=-kGpuSweptLimit||v>=kGpuSweptLimit)ok=false;return int32_t(std::clamp<int64_t>(v,-kGpuSweptLimit,kGpuSweptLimit));};
    std::vector<fledge::SpaceBox> ways,fixed;
    for(std::size_t m=0;m<movers.size();++m){
        const auto& b=movers[m];
        if(b.box.id!=int64_t(m))ok=false;
        GpuSweptMover g;fledge::SpaceBox s{int64_t(m),{},{}};
        for(std::size_t a=0;a<3;++a){
            g.lo[a]=fit(b.box.low[a]);g.hi[a]=fit(b.box.high[a]);g.delta[a]=fit(b.by[a]);
            s.low[a]=std::min<int64_t>(g.lo[a],int64_t(g.lo[a])+g.delta[a]);
            s.high[a]=std::max<int64_t>(g.hi[a],int64_t(g.hi[a])+g.delta[a]);
        }
        out.movers.push_back(g);ways.push_back(s);
    }
    for(std::size_t k=0;k<statics.size();++k){
        if(statics[k].id!=int64_t(k))ok=false;
        fledge::SpaceBox s{int64_t(k),{},{}};
        for(std::size_t a=0;a<3;++a){s.low[a]=fit(statics[k].low[a]);s.high[a]=fit(statics[k].high[a]);}
        fixed.push_back(s);
    }
    GpuBoxTreePacket mp,sp;
    if(!packGpuBoxes(ways,mp)||!packGpuBoxes(fixed,sp))ok=false;
    if(!mp.nodes.empty())out.moverRoot=0;
    if(!sp.nodes.empty())out.staticRoot=uint32_t(mp.nodes.size());
    gpuSweptAppend(out.tree,mp);gpuSweptAppend(out.tree,sp);
    return ok;
}

// Rebuilds the sorted contact list from GPU rows (false if a row overflowed).
inline bool gpuSweptGather(const std::vector<uint32_t>& rows,uint32_t movers,uint32_t maxContacts,
                           std::vector<fledge::BoxContact>& out){
    out.clear();
    const std::size_t stride=1+std::size_t(maxContacts)*4;
    for(uint32_t m=0;m<movers;++m){
        const uint32_t* r=rows.data()+m*stride;
        if(r[0]>maxContacts)return false;
        for(uint32_t k=0;k<r[0];++k){
            const uint32_t* c=r+1+k*4;
            out.push_back({m,c[0],{c[2],c[3],(c[1]&2u)!=0},(c[1]&1u)!=0});
        }
    }
    const auto when=[](const fledge::BoxContact& x){return ExactRatio{x.time.negative,x.time.above,x.time.below};};
    std::sort(out.begin(),out.end(),[&](const auto& x,const auto& y){
        if(auto c=when(x)<=>when(y);c!=0)return c<0;
        if(x.still!=y.still)return !x.still;
        return std::pair(x.a,x.b)<std::pair(y.a,y.b);
    });
    return true;
}

class GpuSweptContacts {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::swept_boxes::contacts()},"SPATIUM GPU swept contacts");
    }
    bool dispatch(gfx::Device& d,const GpuSweptBuffers& b,const GpuSweptParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>4096||
           !gpuBuffersDistinct({b.nodes,b.children,b.entries,b.movers,b.rows}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.movers,size_t(p.info[0])*sizeof(GpuSweptMover))||
           !bufferFits(d,b.rows,size_t(p.info[0])*(1+size_t(p.info[1])*4)*4))return false;
        return set_.encode(d,0,{b.nodes,b.children,b.entries,b.movers,b.rows},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial
