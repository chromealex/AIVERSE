#pragma once
#include "spatium_gpu45_common.h"
#include "engine/nav/GpuGridPathQueries.h"

// NAV GPU twins of the grid searches: every result must equal the
// CPU reference bit for bit (costs, expansions, paths, planner labels).
namespace nemi::nav::test {
using spatial::test45::Buffers;
using spatial::test45::Rng;
using spatial::test45::require;
using spatial::test45::submit;

inline NavGrid makeGrid(uint32_t w,uint32_t h,uint32_t seed,uint32_t wallPct,bool weighted){
    Rng r(seed);NavGrid g(w,h,1);
    for(auto& c:g.cost)c=r.next()%100<wallPct?0:uint8_t(weighted?1+r.next()%4:1);
    for(uint32_t k=0;k<w*h/200;++k){
        const uint32_t x=r.next()%w,y=r.next()%h,len=3+r.next()%12;const bool hor=r.next()%2;
        for(uint32_t i=0;i<len;++i){const uint32_t cx=hor?x+i:x,cy=hor?y:y+i;if(cx<w&&cy<h)g.cost[size_t(cy)*w+cx]=0;}
    }
    return g;
}
inline uint32_t openCell(Rng& r,const NavGrid& g){for(;;){const uint32_t c=r.next()%g.cells();if(g.cost[c])return c;}}
inline std::vector<uint32_t> gridWords(const NavGrid& g){return std::vector<uint32_t>(g.cost.begin(),g.cost.end());}
inline GpuGridPathParams params(const NavGrid& g,uint32_t queries,uint32_t stride,uint32_t heap,uint32_t pathCap,uint32_t aux=0){
    GpuGridPathParams p;p.info={g.width,g.height,queries,g.cells()};p.caps={stride,heap,pathCap,aux};return p;
}

// A way through jump points with every cell between them; a flag of a jump point stays at its cell.
inline std::vector<uint32_t> filled(const NavGrid& g,const std::vector<uint32_t>& points){
    std::vector<uint32_t> out;
    for(uint32_t point:points){
        const uint32_t cell=point&~kGpuPathViaLink;
        if(!out.empty()&&cell==point){
            const int to[2]={int(cell%g.width),int(cell/g.width)};
            for(uint32_t at=out.back()&~kGpuPathViaLink;at!=cell;){
                const int x=int(at%g.width),y=int(at/g.width);
                at=uint32_t(y+(to[1]>y)-(to[1]<y))*g.width+uint32_t(x+(to[0]>x)-(to[0]<x));
                out.push_back(at);
            }
        }else out.push_back(point);
    }
    return out;
}
inline fledge::GridChange change(uint32_t what,uint32_t value){
    using C=fledge::GridChange;
    return what&kGpuPlannerLinkChange?C{C::Open,int32_t(what&~kGpuPlannerLinkChange),int32_t(value)}:C{C::Cost,int32_t(what),int32_t(value)};
}

inline void runPathQueries(gfx::Device& d,GpuGridPathQueries& gq){
    size_t thetaN=0,jpsN=0,biN=0,pullN=0,found=0,cut=0;
    for(uint32_t sc=0;sc<4;++sc){
        const uint32_t w=24+sc*20,h=20+sc*14;
        const bool weighted=sc%2==1;
        const NavGrid g=makeGrid(w,h,4600+sc,sc==2?8:20,weighted);
        const NavGrid u=makeGrid(w,h,4650+sc,sc==2?8:20,false);   // uniform grid for JPS
        Rng r(4610+sc);
        const uint32_t Q=24;
        std::vector<std::array<uint32_t,4>> qs(Q),qu(Q);
        for(uint32_t q=0;q<Q;++q){
            const uint32_t budget=q%7==3?40u:0u;
            qs[q]={openCell(r,g),q%9==0?0u:openCell(r,g),budget,0};if(q%9==0)qs[q][1]=qs[q][0];
            qu[q]={openCell(r,u),openCell(r,u),budget,0};
        }
        const uint32_t N=g.cells(),pathCap=N+1,heapCap=gpuPathHeapCapacity(N);
        auto runKernel=[&](GpuGridPathQueries::Kernel k,const NavGrid& grid,const std::vector<std::array<uint32_t,4>>& qv,bool bi,
                           std::vector<std::array<uint32_t,4>>& res,std::vector<uint32_t>& path){
            Buffers b(d);GpuGridPathBuffers gb;
            gb.cost=b.upload(gridWords(grid));gb.queries=b.upload(qv);
            const uint32_t stride=gpuPathScratchStride(N,bi);
            gb.scratch=b.make(size_t(stride)*Q*4);gb.heap=b.make(size_t(heapCap)*(bi?2:1)*Q*16);
            gb.results=b.make(size_t(Q)*16);gb.path=b.make(size_t(pathCap)*Q*4);
            const auto p=params(grid,Q,stride,heapCap,pathCap,k==GpuGridPathQueries::JumpPoint?gridUniformCost(grid):0);
            submit(d,[&]{return gq.encodeQueries(d,k,gb,p);});
            res=b.read<std::array<uint32_t,4>>(gb.results,Q);path=b.read<uint32_t>(gb.path,size_t(pathCap)*Q);
        };
        std::vector<std::array<uint32_t,4>> res;std::vector<uint32_t> path;
        auto slice=[&](uint32_t q,uint32_t len){return std::vector<uint32_t>(path.begin()+size_t(q)*pathCap,path.begin()+size_t(q)*pathCap+len);};
        // Theta* (passability of g)
        runKernel(GpuGridPathQueries::ThetaStar,g,qs,false,res,path);
        for(uint32_t q=0;q<Q;++q){
            const auto c=gridFind(g,fledge::GridSearch::Free,qs[q][0],qs[q][1]);
            require(!(res[q][3]&6u),"Theta* GPU overflow",d);
            if(qs[q][2]&&!(res[q][3]&1u)){++cut;continue;}   // the limit of cells to look at is only for the GPU
            require(res[q][0]==c.cost,"Theta* GPU cost vs CPU",d);
            require(c.found()==bool(res[q][3]&1u)&&(!c.found()||slice(q,res[q][2])==c.cells),"Theta* GPU turns vs CPU",d);
            ++thetaN;found+=c.found();
        }
        // JPS on the uniform grid, and the weighted grid must report not uniform
        runKernel(GpuGridPathQueries::JumpPoint,u,qu,false,res,path);
        for(uint32_t q=0;q<Q;++q){
            const auto c=gridFind(u,fledge::GridSearch::Jump,qu[q][0],qu[q][1]);
            require(!(res[q][3]&6u),"JPS GPU overflow",d);
            if(qu[q][2]&&!(res[q][3]&1u)){++cut;continue;}
            require(res[q][0]==c.cost,"JPS GPU cost vs CPU",d);
            require(c.found()==bool(res[q][3]&1u)&&(!c.found()||filled(u,slice(q,res[q][2]))==c.cells),"JPS GPU path vs CPU",d);
            ++jpsN;found+=c.found();
        }
        if(weighted){
            runKernel(GpuGridPathQueries::JumpPoint,g,qs,false,res,path);
            for(uint32_t q=0;q<Q;++q)require(res[q][3]==kGpuPathNotUniform,"JPS GPU weighted grid flag",d);
        }
        // from both ends: the same cost, a way of its own
        runKernel(GpuGridPathQueries::Bidirect,g,qs,true,res,path);
        for(uint32_t q=0;q<Q;++q){
            const auto c=gridAStar(g,qs[q][0],qs[q][1]);
            require(!(res[q][3]&6u),"bidirectional GPU overflow",d);
            if(qs[q][2]&&!(res[q][3]&1u)){++cut;continue;}
            require(res[q][0]==c.cost&&c.found()==bool(res[q][3]&1u),"bidirectional GPU cost vs CPU",d);
            if(c.found()){
                const auto way=slice(q,res[q][2]);
                require(way.front()==qs[q][0]&&way.back()==qs[q][1]&&gridPathCost(g,way)==c.cost,"bidirectional GPU way",d);
            }
            ++biN;found+=c.found();
        }
        // string pulling of A* cell paths with three windows
        {
            std::vector<uint32_t> cells;std::vector<std::array<uint32_t,4>> pq;std::vector<std::vector<uint32_t>> want;
            for(uint32_t q=0;q<Q;++q){
                const auto a=gridAStar(g,qs[q][0],qs[q][1]);
                if(!a.found())continue;
                const uint32_t window=q%3==0?3u:q%3==1?48u:0xffffffffu;
                pq.push_back({uint32_t(cells.size()),uint32_t(a.cells.size()),window,0});
                cells.insert(cells.end(),a.cells.begin(),a.cells.end());
                const std::vector<int32_t> way(a.cells.begin(),a.cells.end());
                const auto kept=fledge::gridPull(gridCosts(g),way,int32_t(std::min(window,0x7fffffffu)));
                want.emplace_back(kept.begin(),kept.end());
            }
            if(!pq.empty()){
                Buffers b(d);GpuGridPathBuffers gb;
                const uint32_t P=uint32_t(pq.size()),cap=N+1;
                gb.cost=b.upload(gridWords(g));gb.queries=b.upload(pq);gb.cells=b.upload(cells);
                gb.results=b.make(size_t(P)*16);gb.path=b.make(size_t(cap)*P*4);
                submit(d,[&]{return gq.encodePull(d,gb,params(g,P,0,0,cap));});
                const auto rr=b.read<std::array<uint32_t,4>>(gb.results,P);const auto pp=b.read<uint32_t>(gb.path,size_t(cap)*P);
                for(uint32_t q=0;q<P;++q){
                    require(rr[q][3]==1u,"string pull GPU status",d);
                    require(std::vector<uint32_t>(pp.begin()+size_t(q)*cap,pp.begin()+size_t(q)*cap+rr[q][2])==want[q],"string pull GPU vs CPU",d);
                    ++pullN;
                }
            }
        }
    }
    std::cout<<"NAV GPU grid path queries parity PASS (Theta* "<<thetaN<<", JPS "<<jpsN<<", bidirectional "<<biN
             <<", string pulls "<<pullN<<"; "<<found<<" paths, "<<cut<<" ended at the limit)\n";
}

// Planners that stay (LPA* from the start, D* Lite from the goal): the GPU keeps one per thread over rounds of changes and
// moves; costs and ways must equal those of fledge::gridReplan for the same changes.
struct PlannerRound {std::vector<std::array<uint32_t,4>> result;std::vector<std::vector<uint32_t>> ways;std::vector<std::vector<fledge::GridChange>> after;};
inline size_t runPlannerRounds(gfx::Device& d,GpuGridPathQueries& gq,const NavGrid& base,const GridLinks& L,Rng& r,uint32_t Pn,uint32_t highest){
    const uint32_t N=base.cells(),links=uint32_t(L.linkCount()),stride=gpuPlannerStride(N,links,uint32_t(L.edgeCount())),heapCap=64*N+64,pathCap=N+1;
    std::vector<std::array<uint32_t,4>> pl(Pn);
    std::vector<uint32_t> robot(Pn);
    for(uint32_t k=0;k<Pn;++k){pl[k]={openCell(r,base),openCell(r,base),k%2,0};robot[k]=pl[k][0];}
    Buffers b(d);GpuGridPathBuffers gb;
    gb.base=b.upload(gridWords(base));gb.queries=b.upload(pl);
    std::vector<uint32_t> costWords(size_t(N)*Pn,0);
    if(links){const auto sec=L.gpuSection();costWords.insert(costWords.end(),sec.begin(),sec.end());}
    gb.cost=b.upload(costWords);gb.scratch=b.make(size_t(stride)*Pn*4);gb.heap=b.make(size_t(heapCap)*Pn*16);
    gb.results=b.make(size_t(Pn)*16);gb.path=b.make(size_t(pathCap)*Pn*4);
    auto p=params(base,Pn,stride,heapCap,pathCap,0);
    const uint32_t lb=links?N*Pn:0;
    p.extra={0,0,lb,links};
    submit(d,[&]{return gq.encodePlannerInit(d,gb,p);});
    std::vector<PlannerRound> rounds(8);
    for(uint32_t round=0;round<rounds.size();++round){
        PlannerRound& now=rounds[round];
        now.after.resize(Pn);
        p.extra={0,0,lb,links};
        submit(d,[&]{return gq.encodePlannerCompute(d,gb,p);});
        now.result=b.read<std::array<uint32_t,4>>(gb.results,Pn);
        for(const auto& res:now.result)require(!(res[3]&2u),"planner GPU heap overflow",d);
        // the way, then the start of D* Lite moves along it
        p.extra={0,round+1,lb,links};
        submit(d,[&]{return gq.encodePlannerPath(d,gb,p);});
        const auto res=b.read<std::array<uint32_t,4>>(gb.results,Pn);
        const auto path=b.read<uint32_t>(gb.path,size_t(pathCap)*Pn);
        for(uint32_t k=0;k<Pn;++k){
            const auto from=path.begin()+size_t(k)*pathCap;
            now.ways.emplace_back(from,from+res[k][2]);
            const auto& way=now.ways.back();
            if(k%2==0&&way.size()>2){
                robot[k]=way[std::min<size_t>(way.size()-1,1+(round+k)%4)]&~kGpuPathViaLink;
                now.after[k].push_back({fledge::GridChange::Move,int32_t(robot[k])});
            }
        }
        // cells and links change, in one ordered list for every planner
        std::vector<std::array<uint32_t,2>> ch;
        for(int c=0;c<8;++c){
            if(links&&c%3==2){const uint32_t li=r.next()%links;ch.push_back({kGpuPlannerLinkChange|li,r.next()%2});continue;}
            const uint32_t cell=r.next()%N;
            bool endpoint=false;
            for(uint32_t k=0;k<Pn;++k)endpoint|=cell==robot[k]||cell==pl[k][0]||cell==pl[k][1];
            if(!endpoint)ch.push_back({cell,r.next()%3==0?0u:1u+r.next()%highest});
        }
        if(ch.empty())continue;
        for(auto& after:now.after)for(auto c:ch)after.push_back(change(c[0],c[1]));
        Buffers cb(d);gb.changes=cb.upload(ch);
        p.extra={uint32_t(ch.size()),0,lb,links};
        submit(d,[&]{return gq.encodePlannerChanges(d,gb,p);});
    }
    size_t found=0;
    for(uint32_t k=0;k<Pn;++k){
        std::vector<fledge::GridChange> changes;
        for(const auto& round:rounds){changes.push_back({});changes.insert(changes.end(),round.after[k].begin(),round.after[k].end());}
        const auto want=fledge::gridReplan(gridCosts(base,&L),{int32_t(pl[k][0]),int32_t(pl[k][1])},k%2==1,changes);
        for(size_t round=0;round<rounds.size();++round){
            auto way=gridPathOf(want[round],true);
            for(size_t i=0;i<way.cells.size();++i)if(way.viaLink[i])way.cells[i]|=kGpuPathViaLink;
            require(rounds[round].result[k][0]==way.cost,"planner GPU cost vs CPU",d);
            require(rounds[round].ways[k]==way.cells,"planner GPU way vs CPU",d);
            found+=way.found();
        }
    }
    return found;
}
inline void runPlanners(gfx::Device& d,GpuGridPathQueries& gq){
    size_t found=0;
    for(uint32_t sc=0;sc<2;++sc){
        Rng r(4710+sc);
        found+=runPlannerRounds(d,gq,makeGrid(28+sc*16,22+sc*10,4700+sc,15,sc==1),{},r,16,sc==1?4:1);
    }
    std::cout<<"NAV GPU LPA*/D* Lite planner parity PASS (32 planners, 8 rounds of changes, "<<found<<" ways identical)\n";
}

inline void runPathQueryTwins(gfx::Device& d){
    if(!GpuGridPathQueries::supported(d)){std::cout<<"NAV GPU grid path queries SKIP\n";return;}
    GpuGridPathQueries gq;require(gq.initialize(d),"compile grid path query kernels",d);
    runPathQueries(d,gq);
    runPlanners(d,gq);
    gq.shutdown(d);
}
} // namespace nemi::nav::test
