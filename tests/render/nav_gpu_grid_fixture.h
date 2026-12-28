#pragma once
#include "spatium_gpu45_common.h"
#include "engine/nav/GpuGridNavigation.h"

namespace nemi::nav::test {
using spatial::test45::Buffers;
using spatial::test45::Rng;
using spatial::test45::require;
using spatial::test45::submit;
inline NavGrid randomNavGrid(Rng& r,uint32_t w,uint32_t h,uint32_t wallPercent){
    NavGrid g(w,h);
    for(auto& c:g.cost){const uint32_t x=r.next()%100;c=x<wallPercent?0:uint8_t(1+(x%7==0?r.next()%5:0));}
    // long walls with gaps make paths wind across clusters
    for(uint32_t x=8;x<w;x+=13)for(uint32_t y=0;y<h;++y)if(r.next()%9)g.cost[size_t(y)*w+x]=0;
    return g;
}
// Encodes batches of sweeps until a batch improves nothing; returns sweeps run.
template<class Encode> uint32_t converge(gfx::Device& d,Buffers& b,gfx::BufferHandle counter,Encode&& encode){
    uint32_t total=0;
    for(int batch=0;batch<4000;++batch){
        const uint32_t n=32;
        submit(d,[&]{return encode(n);});
        total+=n;
        if(b.read<uint32_t>(counter,1)[0]==0)return total;
    }
    throw std::runtime_error("GPU relaxation did not converge");
}
// Up to four open cells of every cluster of K x K cells.
inline std::vector<uint32_t> clusterSources(Rng& r,const NavGrid& g,uint32_t K){
    std::vector<uint32_t> out;
    for(uint32_t y=0;y<g.height;y+=K)for(uint32_t x=0;x<g.width;x+=K)for(int k=0;k<4;++k){
        const uint32_t c=(y+r.next()%std::min(K,g.height-y))*g.width+x+r.next()%std::min(K,g.width-x);
        if(g.cost[c])out.push_back(c);
    }
    return out;
}
// Costs from each source to the cells of its cluster, on the GPU and by searches on the cluster alone.
inline size_t runClusterFields(gfx::Device& d,GpuGridNavigation& nav,const NavGrid& g,uint32_t K,const std::vector<uint32_t>& cells){
    const auto srcs=gpuHpaSources(g,K,cells);
    if(srcs.empty())return 0;
    Buffers b(d);
    const std::vector<uint32_t> cost(g.cost.begin(),g.cost.end());
    GpuNavBuffers buf{b.upload(cost),b.upload(srcs),b.make(srcs.size()*K*K*4),b.make(16),{}};
    GpuNavParams p{};p.info={g.width,g.height,g.cells(),uint32_t(srcs.size())};p.extra={K,0,0,0};
    submit(d,[&]{return nav.encodeHpaInit(d,buf,p);});
    converge(d,b,buf.counter,[&](uint32_t n){return nav.encodeHpaSweeps(d,buf,p,n);});
    const auto fields=b.read<uint32_t>(buf.values,srcs.size()*K*K);
    for(size_t s=0;s<srcs.size();++s){
        const auto [cell,x0,y0,size]=srcs[s];
        NavGrid part(size&0xffff,size>>16);
        for(uint32_t c=0;c<part.cells();++c)part.cost[c]=g.cost[size_t(y0+c/part.width)*g.width+x0+c%part.width];
        const int32_t from=int32_t((cell/g.width-y0)*part.width+cell%g.width-x0);
        std::vector<fledge::GridEnds> ends;
        for(uint32_t c=0;c<part.cells();++c)ends.push_back({from,int32_t(c)});
        const auto ways=fledge::gridWays(gridCosts(part),fledge::GridSearch::Cheapest,ends);
        for(uint32_t c=0;c<part.cells();++c)
            require(fields[s*K*K+size_t(c/part.width)*K+c%part.width]==(ways[c].found()?uint32_t(ways[c].cost):kGridInfinity),"GPU field inside a cluster",d);
    }
    return srcs.size();
}
inline void runNavigation(gfx::Device& d){
    if(!GpuGridNavigation::supported(d)){std::cout<<"NAV GPU navigation SKIP\n";return;}
    GpuGridNavigation nav;require(nav.initialize(d),"compile navigation kernels",d);
    for(uint32_t sc=0;sc<3;++sc){
        Rng r(200+sc);
        const uint32_t W=sc==0?7:sc==1?96:300,H=sc==0?5:sc==1?64:200;
        const auto g=randomNavGrid(r,W,H,sc==0?10:22);
        std::vector<uint32_t> goals;for(int k=0;k<(sc==2?3:1);++k)goals.push_back(r.next()%g.cells());
        const auto [want,wantDir]=gridFlow(g,goals);
        std::vector<uint32_t> cost(g.cost.begin(),g.cost.end());
        Buffers b(d);
        GpuNavBuffers nb{b.upload(cost),b.upload(goals),b.make(size_t(g.cells())*4),b.make(16),b.make(size_t(g.cells())*4)};
        GpuNavParams p{};p.info={W,H,g.cells(),uint32_t(goals.size())};
        submit(d,[&]{return nav.encodeFieldInit(d,nb,p);});
        const uint32_t sweeps=converge(d,b,nb.counter,[&](uint32_t n){return nav.encodeFieldSweeps(d,nb,p,n);});
        submit(d,[&]{return nav.encodeDirections(d,nb,p);});
        const auto got=b.read<uint32_t>(nb.values,g.cells());
        const auto dirs=b.read<uint32_t>(nb.dirs,g.cells());
        require(got==want,"GPU integration field equals CPU Dijkstra "+std::to_string(W)+"x"+std::to_string(H),d);
        for(uint32_t c=0;c<g.cells();++c)require(dirs[c]==(wantDir[c]==kGridFlowNone?0xffu:wantDir[c]),"GPU flow direction cell "+std::to_string(c),d);
        const size_t fields=runClusterFields(d,nav,g,16,clusterSources(r,g,16));
        std::cout<<"  nav "<<W<<"x"<<H<<": field + directions bit-exact after "<<sweeps<<" sweeps, "<<fields<<" fields inside clusters bit-exact\n";
    }
    nav.shutdown(d);
    std::cout<<"NAV GPU flow field / cluster fields parity PASS (bit-identical)\n";
}
} // namespace nemi::nav::test
