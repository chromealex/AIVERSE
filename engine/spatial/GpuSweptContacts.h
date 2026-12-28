#pragma once
#include "engine/compute/shaders/generated/swept_boxes.h"
#include "GpuComputeKernel.h"
#include "GpuRTree.h"
#include "SweptBroadphase.h"

namespace nemi::spatial {

// GPU twin of continuous collision detection (SPATIUM stage 47):
// lib::algorithms::sweptContacts, i.e. swept boxes against each other and
// against a static set, with exact rational time of impact. Swept mover boxes
// and static boxes are packed as two R-trees (GpuRTree.h) in one box-tree
// packet; one GPU thread per mover walks the mover tree (pairs with a higher
// mover index) and the static tree, and evaluates sweptTimeOfImpact in exact
// 32/64-bit integers. Each record is {other, flags (1 = static, 2 = negative
// time), numerator, denominator}; gpuSweptGather sorts the records like
// sweptContacts, so the result equals the CPU contact list bit for bit
// (ExactRatio fields included). Mover ids are indices 0..n-1, static ids are
// indices too; coordinates and deltas must satisfy |v| < 2^29.
struct alignas(16) GpuSweptMover {
    std::array<int32_t,4> lo{},hi{},delta{};
};
static_assert(sizeof(GpuSweptMover)==48);
struct GpuSweptPacket {
    GpuLoosePacket tree;                   // mover tree first, then static tree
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

inline void gpuSweptAppend(GpuLoosePacket& dst,const GpuLoosePacket& src){
    const uint32_t nodeBase=uint32_t(dst.nodes.size()),childBase=uint32_t(dst.children.size()),entryBase=uint32_t(dst.entries.size());
    for(auto n:src.nodes){n.info[0]+=entryBase;n.info[2]+=childBase;dst.nodes.push_back(n);}
    for(uint32_t c:src.children)dst.children.push_back(c+nodeBase);
    dst.entries.insert(dst.entries.end(),src.entries.begin(),src.entries.end());
}

template<class Id>
bool packGpuSwept(const std::vector<lib::algorithms::SweptBody<3,Id>>& movers,
                  const std::vector<std::array<int64_t,6>>& statics,GpuSweptPacket& out){
    out={};
    bool ok=true;
    auto fit=[&](int64_t v){if(v<=-kGpuSweptLimit||v>=kGpuSweptLimit)ok=false;return int32_t(std::clamp<int64_t>(v,-kGpuSweptLimit,kGpuSweptLimit));};
    using Tree=RTree<3,uint32_t>;
    std::vector<std::pair<uint32_t,Tree::Bounds>> swept,fixed;
    for(std::size_t m=0;m<movers.size();++m){
        const auto& b=movers[m];
        if(uint64_t(b.id)!=m)ok=false;
        GpuSweptMover g;Tree::Bounds s;
        for(int a=0;a<3;++a){
            g.lo[a]=fit(b.start.min[a]);g.hi[a]=fit(b.start.max[a]);g.delta[a]=fit(b.delta[a]);
            s.min[a]=std::min<int64_t>(g.lo[a],int64_t(g.lo[a])+g.delta[a]);
            s.max[a]=std::max<int64_t>(g.hi[a],int64_t(g.hi[a])+g.delta[a]);
        }
        out.movers.push_back(g);swept.push_back({uint32_t(m),s});
    }
    for(std::size_t k=0;k<statics.size();++k){
        Tree::Bounds s;
        for(int a=0;a<3;++a){s.min[a]=fit(statics[k][a]);s.max[a]=fit(statics[k][3+a]);}
        fixed.push_back({uint32_t(k),s});
    }
    Tree mt,st;mt.bulkLoad(swept);st.bulkLoad(fixed);
    GpuLoosePacket mp,sp;
    if(!packGpuRTree(mt,mp)||!packGpuRTree(st,sp))ok=false;
    if(!mp.nodes.empty())out.moverRoot=0;
    if(!sp.nodes.empty())out.staticRoot=uint32_t(mp.nodes.size());
    gpuSweptAppend(out.tree,mp);gpuSweptAppend(out.tree,sp);
    return ok;
}

// Rebuilds the sorted contact list from GPU rows (false if a row overflowed).
inline bool gpuSweptGather(const std::vector<uint32_t>& rows,uint32_t movers,uint32_t maxContacts,
                           std::vector<lib::algorithms::SweptContact<uint32_t>>& out){
    out.clear();
    const std::size_t stride=1+std::size_t(maxContacts)*4;
    for(uint32_t m=0;m<movers;++m){
        const uint32_t* r=rows.data()+m*stride;
        if(r[0]>maxContacts)return false;
        for(uint32_t k=0;k<r[0];++k){
            const uint32_t* c=r+1+k*4;
            lib::algorithms::SweptContact<uint32_t> x;
            x.time={(c[1]&2u)!=0,c[2],c[3]};x.a=m;x.b=c[0];x.againstStatic=(c[1]&1u)!=0;
            out.push_back(x);
        }
    }
    std::sort(out.begin(),out.end(),[](const auto& x,const auto& y){
        if(auto c=x.time<=>y.time;c!=0)return c<0;
        if(x.againstStatic!=y.againstStatic)return !x.againstStatic;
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
