#include "engine/world/TerraWeavePlanetSnowMesh.h"
#include "AlwaysCheck.h"
#include <cstdio>
#include <map>
#include <set>
using namespace aiverse::terraweave;
using Axis=std::array<int,3>;
struct Face{Axis n,u,v;};
static constexpr Face basis[6]={
    {{1,0,0},{0,0,-1},{0,-1,0}},{{-1,0,0},{0,0,1},{0,-1,0}},
    {{0,1,0},{1,0,0},{0,0,1}},{{0,-1,0},{1,0,0},{0,0,-1}},
    {{0,0,1},{1,0,0},{0,-1,0}},{{0,0,-1},{-1,0,0},{0,-1,0}}};
static constexpr int64_t one=planetSnowMeshOne;
static PlanetSnowPoint point(int face,int64_t u,int64_t v){
    PlanetSnowPoint p{};const auto& f=basis[face];
    for(size_t i=0;i<3;++i)p[i]=f.n[i]*10*one+f.u[i]*(20*u-10*one)+f.v[i]*(20*v-10*one);
    return p;
}
using Edge=std::pair<PlanetSnowPoint,PlanetSnowPoint>;
static Edge edge(PlanetSnowPoint a,PlanetSnowPoint b){if(b<a)std::swap(a,b);return {a,b};}
static PlanetSnowChord chord(int face){
    return {{point(face,0,0),point(face,one,0),point(face,0,one),point(face,one,one)},
        {uint32_t(one),uint32_t(one),uint32_t(one),uint32_t(one)}};
}
static auto sample(int face,const PlanetSnowChord& c,bool relief,uint32_t u,uint32_t v){
    const auto p=point(face,u,v);PlanetSnowPoint up{};
    for(size_t i=0;i<3;++i)up[i]=p[i]/20; // continuous seam direction, synthetic cube fixture
    const int64_t residual=relief?((p[0]+2*p[1]-p[2])%8000):0;
    return c.sample(u,v,up,residual);
}
int main(){
    uint64_t meshes=0,triangles=0,edgeChecks=0;
    for(uint32_t factor:{2u,4u,8u,16u,32u,64u,128u})for(uint8_t mask=0;mask<16;++mask){
        for(int face=0;face<6;++face){
            const auto c=chord(face);
            auto m=buildPlanetSnowCellMesh(factor,mask,[&](auto u,auto v){return sample(face,c,false,u,v);});
            AIVERSE_TEST_CHECK(m);++meshes;triangles+=m->indices.size()/3;
            AIVERSE_TEST_CHECK(m->indices.size()==3ull*planetSnowMeshTriangleCount(factor,mask));
            std::map<Edge,int> edges;std::vector<bool> used(m->vertices.size());
            for(size_t i=0;i<m->indices.size();i+=3){
                const auto a=m->indices[i],b=m->indices[i+1],d=m->indices[i+2];
                used[a]=used[b]=used[d]=true;
                const auto& A=m->vertices[a];const auto& B=m->vertices[b];const auto& D=m->vertices[d];
                AIVERSE_TEST_CHECK(A.position==point(face,A.uRaw,A.vRaw));
                AIVERSE_TEST_CHECK(B.position==point(face,B.uRaw,B.vRaw));
                AIVERSE_TEST_CHECK(D.position==point(face,D.uRaw,D.vRaw));
                ++edges[edge(A.position,B.position)];++edges[edge(B.position,D.position)];++edges[edge(D.position,A.position)];
            }
            AIVERSE_TEST_CHECK(std::all_of(used.begin(),used.end(),[](bool x){return x;}));
            size_t boundary=0;for(auto [e,count]:edges){(void)e;AIVERSE_TEST_CHECK(count==1||count==2);boundary+=count==1;}
            size_t expected=0;for(uint8_t bit=1;bit<=8;bit<<=1)expected+=(mask&bit)?factor:1;
            AIVERSE_TEST_CHECK(boundary==expected);
        }
        // Entire cube with identical masks 0 or 15: each edge segment is
        // shared twice, even under reversed or swapped face coordinates.
        if(mask==0||mask==15){
            std::map<Edge,int> all;
            for(int face=0;face<6;++face){
                const auto c=chord(face);auto m=buildPlanetSnowCellMesh(factor,mask,[&](auto u,auto v){return sample(face,c,true,u,v);});AIVERSE_TEST_CHECK(m);
                std::map<Edge,int> local;
                for(size_t i=0;i<m->indices.size();i+=3){
                    for(size_t j=0;j<3;++j)++local[edge(m->vertices[m->indices[i+j]].position,m->vertices[m->indices[i+(j+1)%3]].position)];
                }
                for(auto [e,count]:local)if(count==1)++all[e];
            }
            for(auto [e,count]:all){(void)e;AIVERSE_TEST_CHECK(count==2);++edgeChecks;}
        }
    }
    // Different resolution on adjacent faces still has the original edge.
    const auto a=chord(0),b=chord(4);
    auto f=buildPlanetSnowCellMesh(128,0,[&](auto u,auto v){return sample(0,a,true,u,v);});
    auto g=buildPlanetSnowCellMesh(2,0,[&](auto u,auto v){return sample(4,b,true,u,v);});
    AIVERSE_TEST_CHECK(f&&g);
    const auto cornerA=sample(0,a,true,0,0),cornerB=sample(4,b,true,one,0);
    AIVERSE_TEST_CHECK(cornerA&&cornerB&&cornerA->position==cornerB->position);
    // Preserve planar 8x policy and reject malformed/degenerate geometry.
    AIVERSE_TEST_CHECK(!validSnowNestedGrid(2,129,15)&&validSnowNestedGridLimited(2,129,15,128));
    AIVERSE_TEST_CHECK(!buildPlanetSnowCellMesh(3,0,[&](auto u,auto v){return sample(0,a,false,u,v);}));
    AIVERSE_TEST_CHECK(!buildPlanetSnowCellMesh(8,16,[&](auto u,auto v){return sample(0,a,false,u,v);}));
    auto degenerate=a;degenerate.top.fill({0,0,0});
    AIVERSE_TEST_CHECK(!buildPlanetSnowCellMesh(8,15,[&](auto u,auto v){return degenerate.sample(u,v,{0,0,0},0);}));
    auto dry=a;dry.depthRaw.fill(0);AIVERSE_TEST_CHECK(dry.sample(0,0,{one,0,0},10000)->depthRaw==0);
    AIVERSE_TEST_CHECK(a.sample(0,0,{one,0,0},-2*one)->depthRaw==0);
    AIVERSE_TEST_CHECK(!a.sample(one+1,0,{one,0,0},0));
    std::printf("Planet snow mesh PASS: %llu stitched meshes, %llu triangles, %llu shared cube edge segments\n",
        (unsigned long long)meshes,(unsigned long long)triangles,(unsigned long long)edgeChecks);
}
