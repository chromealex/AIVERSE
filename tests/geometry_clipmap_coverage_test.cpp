#include "engine/render/GeometryClipmapCoverage.h"
#include <iostream>

using namespace aiverse::render;

namespace {
void require(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
constexpr GeometryClipmapHeightStamp stamp{1,7};
constexpr int64_t tile=1600;
const auto sample=[](int64_t x,int64_t z)->int32_t{return int32_t((x+z)/100);};
GeometryClipmapCoverageTile& at(std::vector<GeometryClipmapCoverageTile>& tiles,int32_t x,int32_t z){
    for(auto& t:tiles)if(t.key==GeometryClipmapTileKey{x,z})return t;
    throw std::runtime_error("missing fixture tile");
}
std::vector<GeometryClipmapCoverageTile> roster(){
    std::vector<GeometryClipmapCoverageTile> tiles;
    for(int32_t x=-2;x<=1;++x)for(int32_t z=-2;z<=1;++z){
        const bool inside=x>=-1&&x<1&&z>=-1&&z<1;
        GeometryClipmapCoverageTile t;
        t.key={x,z};t.stamp=stamp;t.ready=true;
        t.kind=inside?GeometryClipmapSurfaceKind::Heightfield:GeometryClipmapSurfaceKind::Empty;
        t.triangles=inside?8192:0;t.drawCalls=inside?1:0;
        tiles.push_back(t);
    }
    return tiles;
}
void testCounts(){
    for(uint32_t q:{4u,8u,16u,32u,64u}){
        GeometryClipmapTemplates geometry(q);
        const auto p=planGeometryClipmap({q,3,100},-123,567);
        uint64_t count=0;
        for(const auto& l:p.active())count+=geometry.indices(l.topology).size()/3;
        require(count==geometryClipmapTriangleCount(p),"actual immutable topology cost");
    }
}
void testCoverage(){
    GeometryClipmapHeightWindow window{planGeometryClipmap({4,2,100},0,0),stamp};
    const auto select=[&](const std::vector<GeometryClipmapCoverageTile>& tiles,
                          GeometryClipmapRouteSettings settings={}){
        return planGeometryClipmapCoverage(window,stamp,9,tile,tiles,sample,settings);
    };
    auto tiles=roster();
    auto route=select(tiles);
    require(route.selected()&&route.suppressed.size()==4&&
            route.suppresses({-1,-1})&&route.suppresses({0,0})&&!route.suppresses({-2,-1}),
            "only complete covered heightfield tiles suppressed");
    require(route.fallbackTriangles==32768&&route.fallbackDrawCalls==4&&route.clipmapDrawCalls==2,
            "geometry cost counters");
    for(auto kind:{GeometryClipmapSurfaceKind::Unknown,GeometryClipmapSurfaceKind::Empty,
                   GeometryClipmapSurfaceKind::FlatQuad,GeometryClipmapSurfaceKind::ClippedOrVolume,
                   GeometryClipmapSurfaceKind::Strata,GeometryClipmapSurfaceKind::AuthoredMesh}){
        auto protectedTiles=tiles;
        at(protectedTiles,0,0).kind=kind;
        auto rejected=select(protectedTiles);
        require(rejected.reason==GeometryClipmapRouteReason::ProtectedSurface&&rejected.suppressed.empty(),
                "preserve protected tile and whole fallback");
    }
    auto missing=tiles;missing.pop_back();
    require(select(missing).reason==GeometryClipmapRouteReason::MissingTile,"unknown exterior is not empty");
    auto stale=tiles;at(stale,-1,0).stamp.revision--;
    require(select(stale).reason==GeometryClipmapRouteReason::UnreadyTile,"stale resident");
    auto notReady=tiles;at(notReady,-2,-1).ready=false;
    require(select(notReady).reason==GeometryClipmapRouteReason::UnreadyTile,"unready exterior");
    auto cheap=tiles;
    for(auto& t:cheap)if(t.kind==GeometryClipmapSurfaceKind::Heightfield)t.triangles=2;
    require(select(cheap).reason==GeometryClipmapRouteReason::Cost,"cheap mesh stays selected");
    GeometryClipmapRouteSettings prefer;prefer.mode=GeometryClipmapRouteMode::PreferClipmap;
    require(select(cheap,prefer).selected(),"explicit preference only overrides cost");
    at(cheap,0,0).kind=GeometryClipmapSurfaceKind::FlatQuad;
    require(select(cheap,prefer).reason==GeometryClipmapRouteReason::ProtectedSurface,"preference cannot override safety");
    GeometryClipmapRouteSettings disabled;disabled.mode=GeometryClipmapRouteMode::Disabled;
    require(select(tiles,disabled).reason==GeometryClipmapRouteReason::Disabled,"disabled");
    GeometryClipmapRouteSettings limited;limited.maxTiles=3;
    require(select(tiles,limited).reason==GeometryClipmapRouteReason::TooManyTiles,"tile budget");
    auto unaligned=window;unaligned.plan=planGeometryClipmap({4,2,100},400,0);
    require(planGeometryClipmapCoverage(unaligned,stamp,9,tile,tiles,sample).reason==
            GeometryClipmapRouteReason::Unaligned,"no partial tile replacement");
    require(planGeometryClipmapCoverage(window,{1,8},9,tile,tiles,sample).reason==
            GeometryClipmapRouteReason::StaleHeight,"stale atlas");
    require(planGeometryClipmapCoverage(window,stamp,0,tile,tiles,sample).reason==
            GeometryClipmapRouteReason::NoCompleteRoster,"missing coverage epoch");
    auto duplicate=tiles;duplicate.push_back(tiles.front());
    bool rejected=false;
    try{(void)select(duplicate);}catch(const std::invalid_argument&){rejected=true;}
    require(rejected,"duplicate roster rejected");
    // Exterior flat quad remains on the original renderer and shares an
    // exact visual edge (a single long segment can cover collinear knots).
    auto mixed=tiles;
    auto& west=at(mixed,-2,-1);
    west.kind=GeometryClipmapSurfaceKind::FlatQuad;west.triangles=2;west.drawCalls=1;
    const auto flat=[](int64_t,int64_t)->int32_t{return 25;};
    std::array<GeometryClipmapBoundaryPoint,2> edge{{{-1600,25},{0,25}}};
    west.edges[size_t(GeometryClipmapSide::East)]=edge;
    auto mr=planGeometryClipmapCoverage(window,stamp,9,tile,mixed,flat);
    require(mr.selected()&&!mr.suppresses(west.key),"compatible flat quad remains outside");
    west.kind=GeometryClipmapSurfaceKind::Strata;
    require(planGeometryClipmapCoverage(window,stamp,9,tile,mixed,flat).selected(),"compatible exterior STRATA stays owner");
    edge[1].heightCm=26;
    require(planGeometryClipmapCoverage(window,stamp,9,tile,mixed,flat).reason==
            GeometryClipmapRouteReason::BoundaryMismatch,"nonmatching mesh edge fails closed");
    edge[1].heightCm=25;
    auto& diagonal=at(mixed,-2,-2);diagonal.kind=GeometryClipmapSurfaceKind::ClippedOrVolume;
    std::array<GeometryClipmapBoundaryPoint,2> corner{{{-3200,25},{-1600,25}}};
    diagonal.edges[size_t(GeometryClipmapSide::East)]=corner;
    require(planGeometryClipmapCoverage(window,stamp,9,tile,mixed,flat).selected(),"certified exterior corner");
    corner[1].heightCm=24;
    require(planGeometryClipmapCoverage(window,stamp,9,tile,mixed,flat).reason==
            GeometryClipmapRouteReason::BoundaryMismatch,"corner height mismatch");
}
void testBoundary(){
    const auto p=planGeometryClipmap({4,2,100},0,0);
    const auto& outer=p.levels[p.count-1];
    const auto kink=[](int64_t,int64_t z)->int32_t{return z==-1200?100:0;};
    const std::array<GeometryClipmapBoundaryPoint,2> omitted{{{-1600,0},{0,0}}};
    require(!geometryClipmapBoundaryMatches(outer,GeometryClipmapSide::West,-1600,0,omitted,kink),
            "fallback segment omitted coarse kink");
    const std::array<GeometryClipmapBoundaryPoint,6> exact{{
        {-1600,0},{-1400,50},{-1200,100},{-1000,50},{-800,0},{0,0}}};
    require(geometryClipmapBoundaryMatches(outer,GeometryClipmapSide::West,-1600,0,exact,kink),
            "finer collinear fallback subdivisions");
    auto wrong=exact;wrong[1].heightCm=51;
    require(!geometryClipmapBoundaryMatches(outer,GeometryClipmapSide::West,-1600,0,wrong,kink),
            "one-centimetre profile mismatch");
    wrong=exact;wrong[1].alongCm=wrong[0].alongCm;
    require(!geometryClipmapBoundaryMatches(outer,GeometryClipmapSide::West,-1600,0,wrong,kink),
            "duplicate boundary point");
}
}
int main(){
    try{testCounts();testCoverage();testBoundary();std::cout<<"GeometryClipmap coverage routing PASS\n";return 0;}
    catch(const std::exception& e){std::cerr<<"GeometryClipmap coverage routing FAIL: "<<e.what()<<'\n';return 1;}
}
