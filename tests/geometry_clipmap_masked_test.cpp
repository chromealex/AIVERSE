#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/TerraWeaveClipmapTileCertificate.h"
#include <iostream>
#include <set>

using namespace aiverse::render;
using namespace aiverse::terraweave;
namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr GeometryClipmapHeightStamp stamp{1,7};
constexpr int64_t span=1600;

void testImmutableBlocks(){
    for(uint32_t q:{4u,8u,16u,32u,64u}){
        GeometryClipmapTemplates original(q);
        GeometryClipmapBlockTemplates blocks(q);
        for(unsigned v=0;v<5;++v){
            const auto t=static_cast<GeometryClipmapTopology>(v);
            const auto a=original.indices(t),b=blocks.indices(t);
            require(a.size()==b.size(),"same index count");
            using Tri=std::array<uint32_t,3>;
            std::vector<Tri> before,after;
            for(size_t k=0;k<a.size();k+=3){
                before.push_back({a[k],a[k+1],a[k+2]});
                after.push_back({b[k],b[k+1],b[k+2]});
            }
            std::sort(before.begin(),before.end());std::sort(after.begin(),after.end());
            require(before==after,"same exact oriented triangles after block reorder");
            uint64_t area=0;uint32_t cursor=0;
            for(const auto& block:blocks.blocks(t)){
                require(block.firstIndex==cursor&&block.indexCount&&block.indexCount%3==0,
                        "contiguous immutable range");
                require(block.maxX-block.minX<=2&&block.maxZ-block.minZ<=2,"two-cell extent");
                cursor+=block.indexCount;area+=block.area2;
            }
            require(cursor==b.size()&&area==32ull*q*q-(v?8ull*q*q:0),
                    "exact partition area");
        }
    }
}

struct Roster {
    std::vector<GeometryClipmapCoverageTile> tiles;
    std::vector<std::array<std::array<GeometryClipmapBoundaryPoint,2>,4>> profiles;
    Roster(){
        tiles.resize(36);profiles.resize(36);
        size_t k=0;
        for(int x=-3;x<=2;++x)for(int z=-3;z<=2;++z,++k){
            auto& t=tiles[k];t.key={x,z};t.stamp=stamp;t.ready=true;
            const bool inside=x>=-2&&x<2&&z>=-2&&z<2;
            t.kind=inside?GeometryClipmapSurfaceKind::Heightfield:GeometryClipmapSurfaceKind::Empty;
            t.triangles=inside?8192:0;t.drawCalls=inside?1:0;
            for(size_t side=0;side<4;++side){
                const int64_t lo=int64_t(side<2?z:x)*span;
                profiles[k][side]={{{lo,25},{lo+span,25}}};
                t.edges[side]=profiles[k][side];
            }
        }
    }
    GeometryClipmapCoverageTile& at(int x,int z){
        return tiles.at(size_t(x+3)*6+z+3);
    }
    bool has(const GeometryClipmapMaskedPlan& p,int x,int z){
        return std::binary_search(p.suppressed.begin(),p.suppressed.end(),GeometryClipmapTileKey{x,z});
    }
};

void testMaskedCoverage(){
    GeometryClipmapBlockTemplates mesh(4);
    GeometryClipmapHeightWindow window{planGeometryClipmap({4,3,100},0,0),stamp};
    const auto sample=[](int64_t,int64_t){return 25;};
    GeometryClipmapMaskedSettings settings;settings.route.mode=GeometryClipmapRouteMode::PreferClipmap;
    Roster r;
    r.at(0,0).kind=GeometryClipmapSurfaceKind::FlatQuad;
    r.at(-1,0).kind=GeometryClipmapSurfaceKind::ClippedOrVolume;
    r.at(0,-1).kind=GeometryClipmapSurfaceKind::Strata;
    r.at(1,0).kind=GeometryClipmapSurfaceKind::Empty;
    auto p=planGeometryClipmapMaskedCoverage(mesh,window,stamp,1,span,r.tiles,sample,settings);
    require(p.selected()&&p.suppressed.size()==12,"independent whole-tile selection with interior holes");
    require(!r.has(p,0,0)&&!r.has(p,-1,0)&&!r.has(p,0,-1)&&!r.has(p,1,0),
            "flat/cave/STRATA/empty protected");
    require(p.clipmapTriangles<geometryClipmapTriangleCount(window.plan)&&
            p.clipmapDrawCalls<=p.blocks.size(),"cost counts for actual selected ranges");
    std::map<GeometryClipmapTileKey,uint64_t> areas;
    for(const auto& d:p.blocks){
        const auto& l=window.plan.levels[d.level];const auto& b=mesh.blocks(l.topology)[d.block];
        const int64_t x0=l.originXcm+b.minX*l.spacingCm,z0=l.originZcm+b.minZ*l.spacingCm;
        const int64_t x1=l.originXcm+b.maxX*l.spacingCm,z1=l.originZcm+b.maxZ*l.spacingCm;
        const auto x=geometryClipmapFloorDiv(x0,span),z=geometryClipmapFloorDiv(z0,span);
        require(x==geometryClipmapFloorDiv(x1-1,span)&&z==geometryClipmapFloorDiv(z1-1,span),
                "no block crosses fallback tile");
        require(r.has(p,int(x),int(z)),"no draw into unsuppressed tile");
        areas[{int32_t(x),int32_t(z)}]+=uint64_t(b.area2)*uint64_t(l.spacingCm)*uint64_t(l.spacingCm);
        require(d.minHeightCm==25&&d.maxHeightCm==25,"actual vertex height bounds");
    }
    for(const auto& [key,area]:areas){(void)key;require(area==2*span*span,"full tile coverage");}
    require(areas.size()==p.suppressed.size(),"one draw owner per selected tile");
    r.at(0,0).ready=false;
    auto unknown=planGeometryClipmapMaskedCoverage(mesh,window,stamp,2,span,r.tiles,sample,settings);
    require(unknown.selected()&&!r.has(unknown,-1,-1)&&r.has(unknown,-2,-2),
            "uncertified neighbor removes only affected candidates");
    r.at(0,0).ready=true;
    const std::array<GeometryClipmapBoundaryPoint,2> wrong{{{0,26},{span,26}}};
    r.at(0,0).edges[1]=wrong;
    auto mismatch=planGeometryClipmapMaskedCoverage(mesh,window,stamp,3,span,r.tiles,sample,settings);
    require(mismatch.selected()&&!r.has(mismatch,1,0)&&r.has(mismatch,-2,-2),
            "protected incompatible edge cannot cause global disappearance");
    auto stale=planGeometryClipmapMaskedCoverage(mesh,window,{1,8},1,span,r.tiles,sample,settings);
    require(!stale.selected()&&stale.blocks.empty()&&stale.suppressed.empty(),"stale atlas");
    settings.maxBlocks=1;
    auto budget=planGeometryClipmapMaskedCoverage(mesh,window,stamp,1,span,r.tiles,sample,settings);
    require(!budget.selected()&&budget.suppressed.empty(),"bounded planning work");
}

void testCertificate(){
    EarthworksLayer earth(100,[](int64_t x,int64_t z){return int32_t((x+z)/100);});
    auto regular=bakeEarthworksTerrainPatch(earth,{-1,0,0},16,5);
    auto cert=makeTerraWeaveClipmapTileCertificate(regular);
    require(cert.kind==GeometryClipmapSurfaceKind::Heightfield&&cert.triangles==32,
            "actual regular geometry certificate");
    require(cert.edges[0].size()==5&&cert.edges[0].front().alongCm==0&&
            cert.edges[0].front().heightCm== -16,"negative tile visual boundary");
    require(makeTerraWeaveClipmapTileCertificate(regular,false).kind==
            GeometryClipmapSurfaceKind::AuthoredMesh,"uncertified transformed heightfield protected");
    auto cave=regular;cave.clippedSurface=true;cave.surfaceEpoch=1;
    cave.surfaceHoles.push_back({-1200,400,-800,800});
    cave.collision.erase(cave.collision.begin()+10,cave.collision.begin()+12);
    auto cc=makeTerraWeaveClipmapTileCertificate(cave);
    require(cc.kind==GeometryClipmapSurfaceKind::ClippedOrVolume&&cc.triangles==30,
            "interior cave preserved as clipped mesh");
    for(const auto& edge:cc.edges)require(edge.size()==5,"intact actual cave outer edge");
    cave.collision.erase(cave.collision.begin(),cave.collision.begin()+2);
    auto cut=makeTerraWeaveClipmapTileCertificate(cave);
    require(cut.edges[0].empty()&&cut.edges[2].empty(),"missing cave boundary rejected");
    EarthworksLayer flatEarth(100,[](int64_t,int64_t){return 37;});
    auto flat=makeTerraWeaveClipmapTileCertificate(bakeEarthworksTerrainPatch(flatEarth,{0,0,0},16,2));
    require(flat.kind==GeometryClipmapSurfaceKind::FlatQuad&&flat.triangles==2&&flat.edges[0].size()==2,
            "actual flat quad kept");
}

void testCulling(){
    const std::array<float,16> id{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    GeometryClipmapLevel level{0,-200,50,800,GeometryClipmapTopology::Centre};
    GeometryClipmapBlock block{0,24,0,0,2,2,8};
    GeometryClipmapBlockDraw d{0,0,0,0};
    require(geometryClipmapBlockVisible(level,block,d,id,{},false),"GL near-plane intersection");
    require(!geometryClipmapBlockVisible(level,block,d,id,{},true),"zero-to-one near-plane cull");
    require(!geometryClipmapBlockVisible(level,block,d,id,{-1000,0,0},false),"offscreen block cull");
    require(geometryClipmapBlockVisible(level,block,d,id,{50,0,-150},false),"rebased visible block");
}
}
int main(){
    try{testImmutableBlocks();testMaskedCoverage();testCertificate();testCulling();
        std::cout<<"GeometryClipmap masked coverage and block tests PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"GeometryClipmap masked FAIL: "<<e.what()<<'\n';return 1;}
}
