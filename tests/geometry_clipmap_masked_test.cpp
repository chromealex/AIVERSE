#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/GeometryClipmapOccluderTriangles.h"
#include "engine/render/TerraWeaveClipmapTileCertificate.h"
#include <iostream>
#include <optional>
#include <set>

using namespace nemi::render;
using namespace nemi::terraweave;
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
    require(mismatch.selected()&&!r.has(mismatch,1,1)&&r.has(mismatch,-2,-2),
            "protected incompatible edge cannot cause global disappearance");
    auto stale=planGeometryClipmapMaskedCoverage(mesh,window,{1,8},1,span,r.tiles,sample,settings);
    require(!stale.selected()&&stale.blocks.empty()&&stale.suppressed.empty(),"stale atlas");
    settings.maxBlocks=1;
    auto budget=planGeometryClipmapMaskedCoverage(mesh,window,stamp,1,span,r.tiles,sample,settings);
    require(!budget.selected()&&budget.suppressed.empty(),"bounded planning work");
}

// The height of an edge at a place, between its numbers.
std::optional<double> profileHeightCm(std::span<const GeometryClipmapBoundaryPoint> profile,int64_t along){
    for(size_t i=1;i<profile.size();++i){
        const auto& a=profile[i-1];const auto& b=profile[i];
        if(along<a.alongCm||along>b.alongCm)continue;
        return a.heightCm+double(b.heightCm-a.heightCm)*double(along-a.alongCm)/double(b.alongCm-a.alongCm);
    }
    return std::nullopt;
}
void testSeamTransitions(){
    using namespace clipmap_transition_detail;
    GeometryClipmapBlockTemplates mesh(4);
    GeometryClipmapHeightWindow window{planGeometryClipmap({4,3,100},0,0),stamp};
    const auto sample=[](int64_t,int64_t){return 25;};
    Roster roster;
    auto& protectedTile=roster.at(0,0);
    protectedTile.kind=GeometryClipmapSurfaceKind::ClippedOrVolume;
    std::array<GeometryClipmapBoundaryPoint,3> target{{{0,25},{350,75},{span,25}}};
    protectedTile.edges[0]=target;
    GeometryClipmapMaskedSettings settings;
    settings.route.mode=GeometryClipmapRouteMode::PreferClipmap;
    auto fallback=planGeometryClipmapMaskedCoverage(mesh,window,stamp,1,span,roster.tiles,sample,settings);
    require(fallback.selected()&&!roster.has(fallback,-1,0),"incompatible seam retains fallback");
    settings.transition.enabled=true;
    settings.transition.morphCells=2.f;
    settings.transition.maxHeightDeltaCm=100;
    auto corrected=planGeometryClipmapMaskedCoverage(mesh,window,stamp,2,span,roster.tiles,sample,settings);
    require(corrected.selected()&&corrected.suppressed.size()==15&&roster.has(corrected,-1,0)&&
            !roster.has(corrected,0,0)&&corrected.transitionBlocks>0&&!corrected.transition.empty(),
            "bounded seam correction retains protected cave and recovers neighbor");
    require(corrected.morphCells==0.f,"explicit CPU transition geometry uses exact atlas heights");
    std::map<GeometryClipmapTileKey,uint64_t> areas;
    for(const auto& draw:corrected.blocks){
        const auto& l=window.plan.levels[draw.level];
        const auto& b=mesh.blocks(l.topology)[draw.block];
        const auto tx=geometryClipmapFloorDiv(l.originXcm+b.minX*l.spacingCm,span);
        const auto tz=geometryClipmapFloorDiv(l.originZcm+b.minZ*l.spacingCm,span);
        areas[{int32_t(tx),int32_t(tz)}]+=uint64_t(b.area2)*uint64_t(l.spacingCm)*uint64_t(l.spacingCm);
    }
    const auto decode=[](const GeometryClipmapTransitionVertex& v){
        return GeometryClipmapSeamPoint{int64_t(v.xHigh)*65536+int64_t(v.xLow),
            int64_t(v.zHigh)*65536+int64_t(v.zLow),v.heightMetres};
    };
    bool sawKnot=false;std::vector<std::pair<int64_t,int64_t>> seam;
    const auto& tr=corrected.transition;
    for(size_t k=0;k<tr.indices.size();k+=3){
        std::array<GeometryClipmapSeamPoint,3> t{};
        for(size_t j=0;j<3;++j)t[j]=decode(tr.vertices.at(tr.indices[k+j]));
        const auto signedArea=area2(t[0],t[1],t[2]);
        require(signedArea<0,"nondegenerate Y-up replacement triangles");
        const auto x=std::min({t[0].x,t[1].x,t[2].x}),z=std::min({t[0].z,t[1].z,t[2].z});
        const auto tx=geometryClipmapFloorDiv(x,span),tz=geometryClipmapFloorDiv(z,span);
        require(roster.has(corrected,int(tx),int(tz)),"replacement belongs to selected cell");
        for(const auto& v:t)require(v.x>=tx*span&&v.x<=(tx+1)*span&&
                                  v.z>=tz*span&&v.z<=(tz+1)*span,"no cross-cell transition");
        areas[{int32_t(tx),int32_t(tz)}]+=uint64_t(-signedArea);
        for(size_t j=0;j<3;++j){
            const auto& a=t[j];const auto& b=t[(j+1)%3];
            if(a.x!=0||b.x!=0||a.z<0||b.z<0||a.z>span||b.z>span||a.z==b.z)continue;
            seam.emplace_back(std::min(a.z,b.z),std::max(a.z,b.z));
            for(const auto& v:{a,b}){
                const auto h=profileHeightCm(target,v.z);
                require(h&&std::abs(v.heightMetres-float(*h)*0.01f)<1e-5f,"corrected actual edge height");
                if(v.z==350){sawKnot=true;require(v.heightMetres==heightMetres(75),"inserted neighbor knot");}
            }
        }
    }
    require(sawKnot,"all target breakpoints represented by real vertices");
    std::sort(seam.begin(),seam.end());
    int64_t cursor=0;
    for(const auto& e:seam){require(e.first==cursor&&e.second>cursor,"complete seam chain");cursor=e.second;}
    require(cursor==span,"corrected seam reaches endpoint");
    require(areas.size()==corrected.suppressed.size(),"exact tile ownership");
    for(const auto& [key,area]:areas){(void)key;require(area==2ull*span*span,"transition replaces area, not overlays it");}
    settings.transition.maxHeightDeltaCm=10;
    auto limited=planGeometryClipmapMaskedCoverage(mesh,window,stamp,3,span,roster.tiles,sample,settings);
    require(limited.selected()&&!roster.has(limited,-1,0),"height delta threshold retains fallback");
    settings.transition.maxHeightDeltaCm=100;settings.transition.maxTransitionTriangles=1;
    auto budget=planGeometryClipmapMaskedCoverage(mesh,window,stamp,4,span,roster.tiles,sample,settings);
    require(!budget.selected()&&budget.suppressed.empty()&&budget.transition.empty(),"atomic transition budget refusal");

    Roster compatible;
    settings.transition.maxTransitionTriangles=65536;
    auto pinned=planGeometryClipmapMaskedCoverage(mesh,window,stamp,5,span,compatible.tiles,sample,settings);
    require(pinned.selected()&&pinned.transition.empty()&&pinned.morphCells==2.f,"compatible mask keeps spatial morph");
    auto nonlinear=[](int64_t x,int64_t z){return int32_t((x*x+z*z)/10000);};
    const auto& p=window.plan;
    const auto& l=p.levels[0];
    const auto raw=[&](GeometryClipmapVertex v){return heightMetres(nonlinear(l.originXcm+v.x*l.spacingCm,l.originZcm+v.z*l.spacingCm));};
    require(maskedVertexHeight(p,0,{8,1},span,2.f,nonlinear)==raw({8,1}),"tile border pinned");
    require(maskedVertexHeight(p,0,{0,2},span,2.f,nonlinear)==raw({0,2}),"parent lattice seam pinned");
    require(maskedVertexHeight(p,0,{1,3},span,2.f,nonlinear)!=raw({1,3}),"interior spatial morph is active");
    auto read=[&](int64_t spacing,int64_t x,int64_t z){
        require(spacing==100||spacing==200,"actual fine/parent atlas spacing");
        return nonlinear(x,z);
    };
    const auto reference=vertexMorphHeight(p,0,{1,3},span,2.f,read);
    require(!reference.invariant&&reference.metres==maskedVertexHeight(p,0,{1,3},span,2.f,nonlinear),
            "coverage and selected-surface morph share one reference");
    require(vertexMorphHeight(p,0,{8,1},span,2.f,read).invariant&&
            vertexMorphHeight(p,0,{0,2},span,2.f,read).invariant,"pinned vertices exact");
    const auto full=vertexMorphHeight(p,0,{8,1},0,2.f,read);
    require(!full.invariant&&full.metres!=raw({8,1}),"unmasked ring uses no tile pin");
    auto constant=[](int64_t,int64_t,int64_t){return 25;};
    const auto flat=vertexMorphHeight(p,0,{1,3},span,2.f,constant);
    require(flat.invariant&&flat.metres==heightMetres(25),"constant parent neighbourhood invariant");

    const std::array<GeometryClipmapSeamPoint,3> triangle{{{0,0,0},{0,100,0},{100,0,0}}};
    std::array<std::vector<GeometryClipmapSeamPoint>,3> knots;
    knots[0]={{0,30,1},{0,75,2}};knots[1]={{50,50,3}};knots[2]={{20,0,4}};
    std::vector<std::array<GeometryClipmapSeamPoint,3>> split;
    require(splitTriangle(triangle,knots,split,5)&&split.size()==5,"multiple corrected original edges");
    int64_t sum=0;for(const auto& t:split){const auto a=area2(t[0],t[1],t[2]);require(a<0,"split winding");sum+=a;}
    require(sum==area2(triangle[0],triangle[1],triangle[2]),"split exact area");
    require(!splitTriangle(triangle,knots,split,4),"triangle subdivision budget");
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

void testOccluderExtraction(){
    GeometryClipmapBlockTemplates mesh(4);
    GeometryClipmapHeightPages pages([](int64_t,int64_t){return 25;});
    pages.advance(stamp);
    GeometryClipmapHeightWindow window{planGeometryClipmap({4,3,100},0,0),stamp};
    const auto sample=[](int64_t,int64_t){return 25;};
    GeometryClipmapMaskedSettings settings;settings.route.mode=GeometryClipmapRouteMode::PreferClipmap;
    Roster roster;
    roster.at(0,0).kind=GeometryClipmapSurfaceKind::ClippedOrVolume;
    auto mask=planGeometryClipmapMaskedCoverage(mesh,window,stamp,1,span,roster.tiles,sample,settings);
    require(mask.selected(),"occluder mask selected");
    const GeometryClipmapRenderOriginCm origin{-300,100,700};
    auto tris=extractGeometryClipmapMaskedOccluders(pages,mesh,window,mask,origin);
    require(tris&&tris->size()==mask.clipmapTriangles,"all selected triangles extracted");
    for(const auto& t:*tris)for(const auto& v:t.vertices)
        require(v[1]==float(25)*0.01f-float(origin.y)*0.01f,"same rebased R32F height");
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,mask,origin,tris->size()-1),
            "no truncated packet at physical budget");
    auto bad=mask;bad.blocks.push_back(bad.blocks.back());
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,bad,origin),"duplicate block refused");
    bad=mask;bad.suppressed.pop_back();
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,bad,origin),"outside selected roster refused");
    settings.transition.morphCells=2.f;
    auto morphMask=planGeometryClipmapMaskedCoverage(mesh,window,stamp,2,span,roster.tiles,sample,settings);
    require(morphMask.selected()&&morphMask.transition.empty()&&morphMask.morphCells==2.f,"actual flat spatial morph plan");
    auto invariant=extractGeometryClipmapMaskedOccluders(pages,mesh,window,morphMask,origin);
    require(invariant&&invariant->size()==tris->size(),"invariant morph accepted by strict visibility extraction");
    for(size_t i=0;i<invariant->size();++i)
        require((*invariant)[i].vertices==(*tris)[i].vertices,"flat spatial morph retains identical vertices");
    GeometryClipmapHeightPages nonflat([](int64_t x,int64_t z){return int32_t((x*x+z*z)/100000);});
    nonflat.advance(stamp);
    require(!extractGeometryClipmapMaskedOccluders(nonflat,mesh,window,morphMask,origin),
            "rounding-dependent morph cannot be published as exact raster geometry");
    const uint32_t n=4*window.plan.quarterCells+1;
    std::vector<float> offsets(size_t(n)*n*window.plan.count,0.125f);
    auto displaced=extractGeometryClipmapMaskedOccluders(pages,mesh,window,mask,origin,
        kGeometryClipmapOccluderTriangleLimit,offsets);
    require(displaced&&displaced->size()==tris->size(),"physical atlas offsets included");
    for(const auto& t:*displaced)for(const auto& v:t.vertices)
        require(v[1]==float(25)*0.01f+0.125f-float(origin.y)*0.01f,"displaced R32F rebase");
    // Synthetic complete seam-only replacement: negative tile, actual
    // split-coordinate input, no regular block left underneath.
    GeometryClipmapMaskedPlan seam;seam.window=window;seam.coverageVersion=2;
    seam.reason=GeometryClipmapRouteReason::Selected;seam.tileSpanCm=span;
    seam.suppressed={{-1,-1}};seam.clipmapTriangles=2;
    for(const auto& v:std::array<GeometryClipmapSeamPoint,4>{{{-span,-span,0.25f},
        {0,-span,0.5f},{0,0,0.75f},{-span,0,0.25f}}})
        seam.transition.vertices.push_back(geometryClipmapTransitionVertex(v));
    seam.transition.indices={0,2,1,0,3,2};
    auto seamTris=extractGeometryClipmapMaskedOccluders(pages,mesh,window,seam,origin);
    require(seamTris&&seamTris->size()==2&&(*seamTris)[0].vertices[1][1]==-0.25f,
            "seam uses actual split vertex and replaces lattice");
    seam.morphCells=1.f;
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,seam,origin),"CPU replacement and morph cannot mix");
    seam.morphCells=0.f;seam.transition.indices[0]=99;
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,seam,origin),"invalid seam index refused");
    pages.advance({stamp.epoch,stamp.revision+1});
    require(!extractGeometryClipmapMaskedOccluders(pages,mesh,window,mask,origin),"stale source refused");
}

void testCulling(){
    const std::array<float,16> id{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
    GeometryClipmapLevel level{0,-200,50,800,GeometryClipmapTopology::Centre};
    GeometryClipmapBlock block{.firstIndex=0,.indexCount=24,.area2=8,.minX=0,.minZ=0,.maxX=2,.maxZ=2};
    GeometryClipmapBlockDraw d{0,0,0,0};
    require(geometryClipmapBlockVisible(level,block,d,id,{},false),"GL near-plane intersection");
    require(!geometryClipmapBlockVisible(level,block,d,id,{},true),"zero-to-one near-plane cull");
    require(!geometryClipmapBlockVisible(level,block,d,id,{-1000,0,0},false),"offscreen block cull");
    require(geometryClipmapBlockVisible(level,block,d,id,{50,0,-150},false),"rebased visible block");
}
}
int main(){
    try{testImmutableBlocks();testMaskedCoverage();testSeamTransitions();testCertificate();testOccluderExtraction();testCulling();
        std::cout<<"GeometryClipmap masked coverage and block tests PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"GeometryClipmap masked FAIL: "<<e.what()<<'\n';return 1;}
}
