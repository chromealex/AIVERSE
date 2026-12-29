#include "engine/spatial/GpuWideBvhTypes.h"
#include <cstdlib>
#include <iostream>

static void check(bool ok) {
    if(!ok){std::cerr<<"SPATIUM wide BVH parity failure\n";std::exit(1);}
}
static void floatTrees() {
    using namespace nemi::spatial;
    std::vector<GpuBounds> rows;
    for(uint32_t i=0;i<2049;++i){
        float x=float(int(i%65)-32)*128.f;
        float y=float(i/65)*128.f;
        float e=float(1u<<(i%7));
        rows.push_back({{x,y,-e,0},{x+e,y+e,e,0}});
    }
    for(uint32_t i=0;i<130;++i)rows.push_back({{0,0,0,0},{1,1,1,0}});
    rows.push_back({{2,0,0,0},{1,0,0,0}});
    rows.push_back({{std::numeric_limits<float>::quiet_NaN(),0,0,0},{1,1,1,0}});
    rows.push_back({{-1e15f,-1e15f,-1e15f,0},{1e15f,1e15f,1e15f,0}});
    for(uint32_t width:{4u,8u}){
        auto packet=buildGpuWideBvh(rows,width,{8,12});
        check(packet.roots>1&&packet.entries.size()==rows.size());
        std::vector<uint32_t> seen(rows.size());
        uint32_t previous=packet.roots;
        auto inspect=[&](auto&& self,uint32_t at,uint32_t end)->uint32_t{
            const auto& n=packet.nodes.at(at);
            check(n.info[2]>at&&n.info[2]<=end);
            if(n.info[1]){
                check(n.info[1]<=64&&n.info[2]==at+1);
                for(uint32_t j=0;j<n.info[1];++j){
                    const auto& e=packet.entries.at(n.info[0]+j);
                    check(e.info[0]<rows.size());++seen[e.info[0]];
                    if(!n.info[3])for(size_t a=0;a<3;++a)
                        check(n.bounds.lo[a]<=e.bounds.lo[a]&&n.bounds.hi[a]>=e.bounds.hi[a]);
                }
            }else{
                uint32_t child=at+1,count=0;
                while(child<n.info[2]){
                    const auto& b=packet.nodes.at(child);
                    if(!n.info[3]){
                        check(!b.info[3]);
                        for(size_t a=0;a<3;++a)
                            check(n.bounds.lo[a]<=b.bounds.lo[a]&&n.bounds.hi[a]>=b.bounds.hi[a]);
                    }
                    child=self(self,child,n.info[2]);++count;
                }
                check(count>=2&&count<=width&&child==n.info[2]);
            }
            return n.info[2];
        };
        for(uint32_t r=0;r<packet.roots;++r){
            const auto dir=packet.nodes[r].info;
            check(dir[0]==previous&&dir[2]-dir[0]<=kWideRootNodeBudget);
            check(inspect(inspect,dir[0],dir[2])==dir[2]);
            previous=dir[2];
        }
        check(previous==packet.nodes.size());
        for(uint32_t n:seen)check(n==1);
        bool reduced=false;
        for(int q=-32;q<=32;q+=2){
            GpuQueryParams p{};
            p.info[0]=uint32_t(rows.size());
            const float x=float(q)*128.f;
            p.box={{x,-1,-1,0},{x+60,250,50,0}};
            for(auto mode:{QueryMode::Aabb,QueryMode::Frustum}){
                p.info[1]=uint32_t(mode);p.info[2]=mode==QueryMode::Frustum?6u:0u;
                p.planes={{{1,0,0,-x},{-1,0,0,x+60},{0,1,0,1},
                           {0,-1,0,250},{0,0,1,1},{0,0,-1,50}}};
                check(validGpuQuery(p));
                std::vector<uint32_t> expected,actual;
                for(uint32_t i=0;i<rows.size();++i)
                    if(gpuQueryVisible(rows[i],p))expected.push_back(i);
                size_t tested=0;
                for(uint32_t r=0;r<packet.roots;++r){
                    auto at=packet.nodes[r].info[0],end=packet.nodes[r].info[2];
                    while(at<end){
                        const auto& n=packet.nodes[at];
                        if(!wideNodeVisible(n,p)){at=n.info[2];continue;}
                        if(!n.info[1]){++at;continue;}
                        tested+=n.info[1];
                        for(uint32_t j=0;j<n.info[1];++j){
                            const auto& e=packet.entries[n.info[0]+j];
                            if(gpuQueryVisible(e.bounds,p))actual.push_back(e.info[0]);
                        }
                        at=n.info[2];
                    }
                }
                std::sort(actual.begin(),actual.end());check(actual==expected);
                reduced|=tested<rows.size();
            }
        }
        check(reduced);
    }
    const auto empty=buildGpuWideBvh(std::span<const GpuBounds>{});
    check(empty.roots==0&&empty.nodes.empty()&&empty.entries.empty());
}
int main(){
    floatTrees();
    std::cout<<"SPATIUM wide GPU packet parity PASS\n";
}
