#pragma once
#include "apps/editor/core/MapDoc.h"
#include "engine/world/TerraWeaveCavernsPlanetRegionSet.h"
#include "engine/world/TerraWeaveCavernsPlanetCut.h"
#include "engine/world/TerraWeaveCavernsArchive.h"
#include "engine/world/TerraWeaveCavernsRaycast.h"
#include <array>
#include <charconv>
#include <map>
#include <limits>
#include <cmath>

namespace nemi::editor {
namespace planet_caves {
using namespace terraweave::caverns;
inline constexpr const char* key="terraweavePlanetCaverns";
// First authoring tier: one selected immutable chart per document.
// Store it separately from the flat-world key to prevent legacy consumers
// from interpreting local centimetres as absolute world coordinates.
inline void validateAnchor(const MapData& map,const CavePlanetAnchor& a){
    const int body=map.findBody(a.bodyId);
    if(!map.planet()||body<0)throw std::invalid_argument("Caverns planetary body missing");
    const auto& b=map.bodies[size_t(body)];
    const auto kind=b.meta.getStr("kind","planet");
    const auto radius=b.meta.getFx("radius",Real::fromInt(32));
    if((kind!="planet"&&kind!="moon")||b.faceSize<2||b.faceSize>512||
       radius<Real::fromInt(2)||radius>Real::fromInt(1200)||
       a.face<0||a.face>=6||a.a<Real{}||a.b<Real{}||
       a.a>Real::fromInt(b.faceSize)||a.b>Real::fromInt(b.faceSize)||
       a.halfExtentCm<100||Real::fromRatio(a.halfExtentCm,100)>radius/8)
        throw std::invalid_argument("Caverns planetary chart outside supported body bounds");
}
struct Region {CavePlanetAnchor anchor;CaveVolumeSnapshot volume;};
inline constexpr size_t maxRegions=kMaxPlanetCaveRegions;
inline uint64_t regionId(const Json& v){return parsePlanetCaveRegionId(v);}
inline Region decodeRegion(const MapData& map,const Json& j){
    Region r{cavePlanetAnchorFromJson(j["anchor"]),caveSnapshotFromJson(j["volume"])};
    validateAnchor(map,r.anchor);validateCavePlanetBounds(r.anchor,r.volume);return r;
}
struct RegionSet {
    uint64_t active=0,next=1;
    std::map<uint64_t,Region> regions;
};
inline std::string activeRegionId(const MapData& map){
    const auto& j=map.extra[key];
    if(j.isNull())return {};
    if(!j.isObject())throw std::invalid_argument("Caverns planetary document");
    if(j.getInt("version",0)==1)return "1";
    if(j.getInt("version",0)!=2)throw std::invalid_argument("Caverns planetary document version");
    const auto id=j.getStr("activeRegionId");
    if(!id.empty())(void)regionId(j["activeRegionId"]);
    return id;
}
inline void validateRegionSeparation(const MapData& map,const RegionSet& set);
inline RegionSet readRegions(const MapData& map,const Json& j){
    RegionSet out;
    if(j.isNull())return out;
    if(j.isObject()&&j.getInt("version",0)==1){
        out.active=1;out.next=2;out.regions.emplace(1,decodeRegion(map,j));return out;
    }
    if(!j.isObject()||j.getInt("version",0)!=2||!j["regions"].isArray()||
       j["regions"].size()>maxRegions||!j["activeRegionId"].isString())
        throw std::invalid_argument("Caverns planetary region set");
    out.next=regionId(j["nextRegionId"]);
    if(!j.getStr("activeRegionId").empty())out.active=regionId(j["activeRegionId"]);
    for(size_t i=0;i<j["regions"].size();++i){
        const auto& item=j["regions"][i];const auto id=regionId(item["id"]);
        if(id>=out.next||!out.regions.emplace(id,decodeRegion(map,item)).second)
            throw std::invalid_argument("Caverns duplicate or future region ID");
    }
    if((out.regions.empty()&&out.active)||(!out.regions.empty()&&!out.regions.contains(out.active)))
        throw std::invalid_argument("Caverns selected region missing");
    validateRegionSeparation(map,out);return out;
}
inline RegionSet readRegions(const MapData& map){return readRegions(map,map.extra[key]);}
inline const Json& selectedRegionRecord(const MapData& map){
    const auto id=activeRegionId(map);
    if(id.empty())throw std::invalid_argument("Create a planetary Caverns region first");
    const auto& j=map.extra[key];
    if(j.getInt("version",0)==1)return j;
    // Fast selected-chart path for scene picking; mutations validate full set.
    if(!j["regions"].isArray()||j["regions"].size()>maxRegions)
        throw std::invalid_argument("Caverns planetary region list");
    const Json* selected=nullptr;
    for(size_t i=0;i<j["regions"].size();++i){
        const auto& item=j["regions"][i];
        if(item.getStr("id")==id){
            if(selected)throw std::invalid_argument("Caverns duplicate selected region");
            selected=&item;
        }
    }
    if(!selected)throw std::invalid_argument("Caverns selected region missing");
    return *selected;
}
inline Region read(const MapData& map){return decodeRegion(map,selectedRegionRecord(map));}
inline CavePlanetAnchor readAnchor(const MapData& map){
    auto anchor=cavePlanetAnchorFromJson(selectedRegionRecord(map)["anchor"]);
    validateAnchor(map,anchor);return anchor;
}
// Editor-only body-local frame. Use actual authored coarse corners and the
// existing spatial::CubeSphere direction math. No simulation body-index claims or
// orbit state; never hand this temporary Surface to a gameplay owner.
inline CavePlanetFrame frameForDocument(const MapData& map,const CavePlanetAnchor& a){
    validateAnchor(map,a);
    const auto& doc=map.bodies[size_t(map.findBody(a.bodyId))];
    auto surface=std::make_shared<game::Surface>();
    game::BodyDef b;b.id=doc.id;b.kind=doc.meta.getStr("kind","planet")=="moon"?game::BodyKind::Moon:game::BodyKind::Planet;
    b.radius=doc.meta.getFx("radius",Real::fromInt(32));b.faceSize=doc.faceSize;
    const size_t count=6ull*size_t(b.faceSize+1)*size_t(b.faceSize+1);
    if(!doc.corners.empty()&&doc.corners.size()!=count)throw std::invalid_argument("Caverns malformed planet corners");
    surface->bodies.push_back(b);surface->corners=doc.corners;
    if(surface->corners.empty())surface->corners.resize(count);
    // Only facePoint/cubeOf are used in the editor chart: do not allocate
    // the full gameplay adjacency tables for every brush preview.
    auto tables=std::make_shared<game::SphereTables>();tables->cs.emplace_back(b.faceSize);
    surface->tab=std::move(tables);
    return CavePlanetFrame::make(std::move(surface),a);
}
inline void validateRegionSeparation(const MapData& map,const RegionSet& set){
    std::vector<CavePlanetFrame> frames;frames.reserve(set.regions.size());
    size_t stamps=0,entrances=0;
    for(const auto& [id,region]:set.regions){
        (void)id;
        stamps+=region.volume.stamps.size();entrances+=region.volume.entrances.size();
        if(stamps>131072||entrances>32768)
            throw std::length_error("Caverns total planetary edit budget");
        auto frame=frameForDocument(map,region.anchor);
        for(const auto& prior:frames)if(cavePlanetFramesMayOverlap(prior,frame))
            throw std::invalid_argument("Caverns overlapping planetary charts");
        frames.push_back(std::move(frame));
    }
}
inline CavePlanetSurfacePatch captureLocalSurface(const MapData& map,const CavePlanetAnchor& a,uint64_t revision){
    auto frame=frameForDocument(map,a);
    const auto n=frame.surface().bodies[0].faceSize;
    std::vector<CavePlanetSurfaceCell> cells;
    const auto cap=Real::fromRatio(a.halfExtentCm,100);
    // All faces are considered, including cube edges. The bounded
    // selected cells retain the original surface diagonal.
    for(int f=0;f<6;++f)for(int z=0;z<n;++z)for(int x=0;x<n;++x){
        bool inside=true;
        for(int dz=0;dz<2&&inside;++dz)for(int dx=0;dx<2;++dx){
            const auto p=frame.surface().facePoint(0,f,Real::fromInt(x+dx),Real::fromInt(z+dz));
            const auto q=frame.vectorFromBody(p-frame.originBody());
            if(fxAbs(q.x)>cap||fxAbs(q.y)>cap||fxAbs(q.z)>cap){inside=false;break;}
        }
        if(inside){if(cells.size()>=8192)throw std::length_error("Caverns planetary chart surface cell budget");cells.push_back({f,x,z});}
    }
    return captureCavePlanetSurface(frame,cells,revision?revision:1);
}
// Editor-only coarse cut preflight. Group the exact captured cells by face;
 // these are chart inspector groups, NOT native PlanetRenderer leaf leases.
 // The returned plan is not permission to expose a hole before volume pairing.
inline CavePlanetCutPlan planLocalSurfaceCut(const CavePlanetFrame& frame,
        const CavePlanetSurfacePatch& patch,const CaveVolumeSnapshot& volume,uint64_t epoch){
    if(!sameCavePlanetAnchor(frame.anchor(),patch.anchor)||patch.cells.empty()||
       patch.cells.size()>8192||patch.bodyTriangles.size()!=patch.cells.size()*2||
       patch.chartTriangles.size()!=patch.bodyTriangles.size())
        throw std::invalid_argument("Caverns chart cut source identity");
    std::map<int,CavePlanetSurfaceSlot> faces;
    const auto n=frame.surface().bodies[size_t(frame.body())].faceSize;
    const auto charts=projectPlanetSurface(frame,patch.bodyTriangles);
    for(size_t i=0;i<patch.cells.size();++i){
        const auto cell=patch.cells[i];
        if(cell.face<0||cell.face>=6||cell.x<0||cell.x>=n||cell.z<0||cell.z>=n)
            throw std::invalid_argument("Caverns chart cut source cell");
        auto& slot=faces[cell.face];
        slot.key={cell.face,0,0,n,0};
        for(size_t j=0;j<2;++j){
            const auto& body=patch.bodyTriangles[i*2+j];
            const auto& chart=charts[i*2+j];
            const auto& source=patch.chartTriangles[i*2+j];
            if(chart.a!=source.a||chart.b!=source.b||chart.c!=source.c)
                throw std::invalid_argument("Caverns chart cut source projection mismatch");
            slot.bodyTriangles.push_back(body);
        }
    }
    std::vector<CavePlanetSurfaceSlot> slots;
    for(auto& [face,slot]:faces){(void)face;slots.push_back(std::move(slot));}
    return planCavePlanetCut(frame,volume,slots,patch.surfaceRevision,epoch);
}
} // namespace planet_caves
} // namespace nemi::editor
