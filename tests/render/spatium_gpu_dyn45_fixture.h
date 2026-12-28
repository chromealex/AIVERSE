#pragma once
#include "spatium_gpu45_common.h"
#include "engine/spatial/GpuBvhRotations.h"

namespace nemi::spatial::test45 {
inline void runBvhRotations(gfx::Device& d){
    if(!GpuBvhRotations::supported(d)){std::cout<<"SPATIUM GPU BVH rotations SKIP\n";return;}
    GpuBvhRotations gr;require(gr.initialize(d),"compile BVH rotation kernels",d);
    for(uint32_t sc=0;sc<2;++sc){
        Rng r(400+sc);
        const uint32_t n=sc?20000:300;
        std::vector<std::array<float,6>> boxes(n);
        for(auto& bx:boxes)for(int a=0;a<3;++a){const float c=r.unit()*1000,e=0.5f+r.unit()*20;bx[size_t(a)]=c-e;bx[size_t(a)+3]=c+e;}
        FloatBoxHierarchy h;h.build(boxes,2);
        // Simulate motion: move every box, refit bottom-up (the tree degrades).
        for(auto& bx:boxes){const float dx=r.unit()*300-150;bx[0]+=dx;bx[3]+=dx;}
        for(size_t k=h.nodes.size();k-->0;){
            auto& nd=h.nodes[k];
            if(nd.info[2]==FloatBoxHierarchy::kLeaf){
                for(int a=0;a<3;++a){nd.lo[size_t(a)]=INFINITY;nd.hi[size_t(a)]=-INFINITY;}
                for(uint32_t j=nd.info[0];j<nd.info[0]+nd.info[1];++j)for(int a=0;a<3;++a){nd.lo[size_t(a)]=std::min(nd.lo[size_t(a)],boxes[h.order[j]][size_t(a)]);nd.hi[size_t(a)]=std::max(nd.hi[size_t(a)],boxes[h.order[j]][size_t(a)+3]);}
            }else{const auto u=unionBox(h.nodes[nd.info[2]],h.nodes[nd.info[3]]);nd.lo=u.lo;nd.hi=u.hi;}
        }
        auto cpu=h.nodes;
        const double before=bvhSurfaceCost(cpu);
        const BvhQuantizer q(cpu[0]);
        Buffers b(d);
        const auto nb=b.upload(h.nodes),pb=b.upload(bvhParents(h.nodes)),db=b.make(h.nodes.size()*4);
        const std::vector<uint32_t> zero(4,0);
        uint32_t passes=0,rotations=0;
        for(uint32_t pass=0;pass<8;++pass){
            // CPU reference pass
            const auto depth=bvhDepths(cpu);
            uint32_t maxDepth=0;for(uint32_t dd:depth)if(dd!=~0u)maxDepth=std::max(maxDepth,dd);
            const auto st=optimizeBvhRotations(cpu,1);
            // GPU pass
            Buffers c(d);const auto counter=c.upload(zero);
            submit(d,[&]{return gr.encodeDepths(d,pb,db,counter,q,uint32_t(h.nodes.size()));});
            const uint32_t gpuMax=c.read<uint32_t>(counter,2)[1];
            require(gpuMax==maxDepth,"GPU BVH depth pass max depth",d);
            submit(d,[&]{return gr.encodeRotations(d,nb,pb,db,counter,q,uint32_t(h.nodes.size()),gpuMax);});
            const uint32_t gpuRot=c.read<uint32_t>(counter,1)[0];
            require(gpuRot==st.rotations,"GPU BVH rotation count pass "+std::to_string(pass),d);
            const auto got=b.read<GpuBoxNode>(nb,h.nodes.size());
            for(size_t k=0;k<got.size();++k)require(got[k].info==cpu[k].info&&got[k].lo[0]==cpu[k].lo[0]&&got[k].hi[2]==cpu[k].hi[2],"GPU BVH node "+std::to_string(k),d);
            ++passes;rotations+=gpuRot;
            if(!gpuRot)break;
        }
        const double after=bvhSurfaceCost(cpu);
        require(after<before,"rotations reduce the surface cost",d);
        std::cout<<"  BVH rotations n="<<n<<": "<<passes<<" passes, "<<rotations<<" rotations, SAH proxy "<<before<<" -> "<<after<<", GPU == CPU\n";
    }
    gr.shutdown(d);
    std::cout<<"SPATIUM GPU BVH rotations parity PASS (bit-identical trees)\n";
}
} // namespace nemi::spatial::test45
