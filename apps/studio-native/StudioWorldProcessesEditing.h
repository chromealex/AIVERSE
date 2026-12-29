// Interactive World Processes Scene handles. Geometry and hit testing
// are read-only; the actual edit is submitted to StudioSession on mouse-up.
// No runtime ECS mutation or independent editor Undo stack.
#pragma once
#include "apps/editor/core/MapDoc.h"
#include "apps/editor/fledge/AreaEdit.h"
#include "apps/studio-native/StudioScene.h"
#include "libraries/include/nemilib/world/WorldProcessesExtendedLinks.h"
#include "libraries/include/nemilib/world/WorldProcessesLinkedAuthoring.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace nemi::studio::worldprocess_edit {

struct Handle {
    enum class Mode:std::uint8_t {Reference,Radius,GridWidth,GridHeight,AreaWidth,AreaDepth,AreaWidthNegative,AreaDepthNegative,AreaCenterX,AreaCenterZ,GroupPivotX,GroupPivotZ,GroupCornerXZ};
    Mode mode=Mode::Reference;
    std::string owner,component,key,targetType;
    render::float3 position{};
    float baseline=0; // editor-unit radius or grid size in metres
};
inline bool alongX(Handle::Mode mode){return mode==Handle::Mode::AreaWidth||mode==Handle::Mode::AreaWidthNegative;}
inline bool alongZ(Handle::Mode mode){return mode==Handle::Mode::AreaDepth||mode==Handle::Mode::AreaDepthNegative;}
// The number of an object on the map, from its name or from "entity:@" and its name.
inline int mapIndex(const editor::MapDoc& map,const std::string& id){return map.findEntity(id.rfind("entity:@",0)==0?id.substr(8):id);}
inline render::float3 point(const editor::DocEntity& entity,float y=.35f){
    return {entity.x,y,entity.z};
}
inline std::vector<Handle> handles(const editor::MapDoc& map,
                                   std::string_view selected) {
    std::vector<Handle> out;
    if(map.data.planet())return out;
    std::string id(selected);
    if(id.rfind("entity:@",0)==0)id.erase(0,8);
    if(id.empty())return out;
    const int ownerIndex=map.findEntity(id);
    if(ownerIndex<0)return out;
    const auto& owner=map.data.entities[std::size_t(ownerIndex)];
    const auto& components=owner.extra["components"];
    if(!components.isObject())return out;
    for(const auto& [component,document]:components.members()){
        if(!document.isObject())continue;
        for(const auto& [key,value]:document.members()){
            std::string_view required;
            if(lib::worldprocess::extendedLinks::supports(component))
                required=lib::worldprocess::extendedLinks::referenceTarget(component,key);
            else if(lib::worldprocess::linked::isReference(component,key))
                required=lib::worldprocess::linked::targetType(component);
            if(required.empty()||!value.isString())continue;
            // Unbound refs have no endpoint to grab: add a small offset
            // "socket" next to their owning object, one per field.
            render::float3 where=point(owner);
            if(!value.str().empty()){
                const int at=map.findEntity(value.str());
                if(at>=0)where=point(map.data.entities[std::size_t(at)]);
            } else {
                const float offset=0.5f+float(out.size()%6)*.3f;
                where.x+=offset;
                where.z+=.5f;
            }
            out.push_back({Handle::Mode::Reference,owner.id,component,key,
                           std::string(required),where,0});
            if(out.size()>=48)return out;
        }
    }
    // Native EVOLVE ecology now reads this exact ECS-persisted Area.
    if(const auto& area=components["EvolveArea"];area.isObject()){
        const auto offsetX=area.getInt("offsetXcm",0);
        const auto offsetZ=area.getInt("offsetZcm",0);
        const float centerX=owner.x+float(offsetX)/100.f;
        const float centerZ=owner.z+float(offsetZ)/100.f;
        const auto width=area.getInt("halfWidthCm",1000);
        const auto depth=area.getInt("halfDepthCm",1000);
        if(width>=50&&width<=evolve::kAreaMaxHalfExtentCm&&
           depth>=50&&depth<=evolve::kAreaMaxHalfExtentCm){
            out.push_back({Handle::Mode::AreaWidth,owner.id,"EvolveArea","halfWidthCm",
                           {},{centerX+float(width)/100.f,.35f,centerZ},0});
            out.push_back({Handle::Mode::AreaDepth,owner.id,"EvolveArea","halfDepthCm",
                           {},{centerX,.35f,centerZ+float(depth)/100.f},0});
            // Each opposing edge is draggable independently. The area stays
            // centered on its map entity; either edge edits the same persisted
            // half-extent and creates one MapDoc Undo entry on mouse release.
            out.push_back({Handle::Mode::AreaWidthNegative,owner.id,"EvolveArea","halfWidthCm",
                           {},{centerX-float(width)/100.f,.35f,centerZ},0});
            out.push_back({Handle::Mode::AreaDepthNegative,owner.id,"EvolveArea","halfDepthCm",
                           {},{centerX,.35f,centerZ-float(depth)/100.f},0});
            out.push_back({Handle::Mode::AreaCenterX,owner.id,"EvolveArea","offsetXcm",
                           {},{centerX,.35f,centerZ},0});
            out.push_back({Handle::Mode::AreaCenterZ,owner.id,"EvolveArea","offsetZcm",
                           {},{centerX,.55f,centerZ},0});
        }
    }else if(components["EvolveRegion"].isObject()){
        // Legacy visual-only rings remain editable for older maps until
        // the author explicitly adds EvolveArea to become authoritative.
        const float r=float(owner.extra["worldProcessGizmo"]
                                ["radiusMetres"].toDouble(10));
        if(std::isfinite(r))
            out.push_back({Handle::Mode::Radius,owner.id,"EvolveRegion","radiusMetres",
                           {},{owner.x+std::clamp(r,.5f,500.f),.35f,owner.z},r});
    }
    if(const auto& grid=components["GranularField"];grid.isObject()){
        const float cell=float(owner.extra["worldProcessGizmo"]
                               ["cellSizeMetres"].toDouble(1));
        const float size=std::isfinite(cell)?std::clamp(cell,.05f,32.f):1.f;
        const float width=float(grid.getInt("width",1));
        const float height=float(grid.getInt("height",1));
        if(width>=1&&width<=128&&height>=1&&height<=128){
            out.push_back({Handle::Mode::GridWidth,owner.id,"GranularField","width",
                          {},{owner.x+width*size/2.f,.35f,owner.z},size});
            out.push_back({Handle::Mode::GridHeight,owner.id,"GranularField","height",
                          {},{owner.x,.35f,owner.z+height*size/2.f},size});
        }
    }
    return out;
}
// Stable-ID neighbor edge snap, in map-local centimetres of the active
// owner. Compare all authored EVOLVE rectangles without touching live ECS.
// At equal distances choose lexicographically smaller stable map ID.
struct EdgeSnap {
    bool found=false;
    float valueCm=0;
    std::string targetId;
    float guideStart=0,guideEnd=0; // overlap along perpendicular world axis, metres
};
inline EdgeSnap snapNeighborEdge(const editor::MapDoc& map,
                                const editor::DocEntity& owner,
                                Handle::Mode mode,float proposedCm,
                                float thresholdCm=100.f){
    const bool x=alongX(mode);
    if((!x&&!alongZ(mode))||!std::isfinite(proposedCm)||thresholdCm<0)return {};
    const auto& ownArea=owner.extra["components"]["EvolveArea"];
    if(!ownArea.isObject())return {};
    const auto ownHalf=ownArea.getInt(x?"halfDepthCm":"halfWidthCm",0);
    if(ownHalf<50||ownHalf>evolve::kAreaMaxHalfExtentCm)return {};
    const double origin=(x?double(owner.x):double(owner.z))*100.;
    std::vector<double> rows;
    std::vector<std::string_view> names;
    for(const auto& other:map.data.entities){
        if(other.id==owner.id||other.id.empty())continue;
        const auto& components=other.extra["components"];
        if(!components["EvolveRegion"].isObject())continue;
        const auto& area=components["EvolveArea"];
        if(!area.isObject()||!area["enabled"].boolean())continue;
        const double cx=double(other.x)*100.+double(area.getInt("offsetXcm",0)),cz=double(other.z)*100.+double(area.getInt("offsetZcm",0));
        const double hx=double(area.getInt("halfWidthCm",0)),hz=double(area.getInt("halfDepthCm",0));
        rows.insert(rows.end(),{x?cx:cz,x?hx:hz,x?cz:cx,x?hz:hx});
        names.push_back(other.id);
    }
    const auto best=fledge::snappedEdge((x?double(owner.z):double(owner.x))*100.+double(ownArea.getInt(x?"offsetZcm":"offsetXcm",0)),
                                        double(ownHalf),origin,rows,names,double(proposedCm),double(thresholdCm));
    if(best.row<0)return {};
    return {true,float(best.edge),std::string(names[std::size_t(best.row)]),float(best.start/100.),float(best.end/100.)};
}
// Group pivot is editor-only, derived from stable authored areas.
inline bool groupCentroid(const editor::MapDoc& map,
                          const std::vector<std::string>& selected,
                          render::float3& result){
    if(map.data.planet()||selected.size()<2||selected.size()>256)return false;
    long double x=0,z=0;
    std::set<std::string> seen;
    for(const auto& stable:selected){
        if(!seen.insert(stable.rfind("entity:@",0)==0?stable.substr(8):stable).second)return false;
        const int index=mapIndex(map,stable);
        if(index<0)return false;
        const auto& e=map.data.entities[std::size_t(index)];
        const auto& area=e.extra["components"]["EvolveArea"];
        if(!area.isObject()||!e.extra["components"]["EvolveRegion"].isObject())
            return false;
        x+=double(e.x)+double(area.getInt("offsetXcm",0))/100.;
        z+=double(e.z)+double(area.getInt("offsetZcm",0))/100.;
    }
    result={float(x/selected.size()),.65f,float(z/selected.size())};
    return true;
}
inline bool compatible(const editor::DocEntity& target,
                       std::string_view required){
    if(required=="Entity")return !target.id.empty();
    return !target.id.empty()&&
           target.extra["components"].has(std::string(required));
}
inline const editor::DocEntity* nearestTarget(
        const editor::MapDoc& map,const Handle& handle,
        const StudioScene& scene,double x,double y,double width,double height,
        float maxDistancePx=14.f) {
    std::vector<const editor::DocEntity*> seen;
    std::vector<float> points;
    seen.reserve(16);
    points.reserve(32);
    for(const auto& entity:map.data.entities){
        if(!compatible(entity,handle.targetType))continue;
        render::float2 screen{};
        if(!scene.projectPoint(point(entity),float(width),float(height),screen))continue;
        seen.push_back(&entity);
        points.insert(points.end(),{screen.x,screen.y});
    }
    const auto near=fledge::nearPoints(points,x,y,double(maxDistancePx));
    return near.empty()?nullptr:seen[std::size_t(near.front())];
}
// All nearby handles are returned in stable distance/identity order. The
// native host can cycle overlapping sockets by repeated clicks without
// ambiguity or relying on ECS slot order.
inline std::vector<int> hitCandidates(const std::vector<Handle>& choices,
               const StudioScene& scene,
               double x,double y,double width,double height,
               float maxDistancePx=11.f){
    std::vector<float> points;
    points.reserve(choices.size()*2);
    for(const auto& choice:choices){
        render::float2 screen{};
        if(!scene.projectPoint(choice.position,float(width),float(height),screen))
            screen.x=screen.y=std::numeric_limits<float>::quiet_NaN();   // behind the camera: near nothing
        points.insert(points.end(),{screen.x,screen.y});
    }
    return fledge::nearPoints(points,x,y,double(maxDistancePx));
}
inline int hit(const std::vector<Handle>& choices,
               const StudioScene& scene,
               double x,double y,double width,double height,
               float maxDistancePx=11.f){
    auto near=hitCandidates(choices,scene,x,y,width,height,maxDistancePx);
    return near.empty()?-1:near.front();
}
// Preview-only geometry, derived from the same opposite-fixed edge arithmetic
// as studio.worldProcessAreaSet. Does not mutate MapDoc or ECS.
struct AreaPreview {
    double centerX=0,centerZ=0,halfWidth=0,halfDepth=0;
};
inline bool previewArea(const editor::DocEntity& owner,Handle::Mode mode,
                        double valueCm,bool symmetric,AreaPreview& result){
    const auto& area=owner.extra["components"]["EvolveArea"];
    if(!lib::worldprocess::extended::validate("EvolveArea",area)||
       !std::isfinite(valueCm)||std::abs(valueCm)>2.*evolve::kAreaCoordinateCm)return false;
    fledge::AreaSpan spanX{area.getInt("offsetXcm",0),area.getInt("halfWidthCm",1000)};
    fledge::AreaSpan spanZ{area.getInt("offsetZcm",0),area.getInt("halfDepthCm",1000)};
    const bool center=mode==Handle::Mode::AreaCenterX||mode==Handle::Mode::AreaCenterZ;
    if(!center&&!alongX(mode)&&!alongZ(mode))return false;
    const int side=center?0:mode==Handle::Mode::AreaWidth||mode==Handle::Mode::AreaDepth?1:-1;
    fledge::AreaSpan& moved=mode==Handle::Mode::AreaCenterX||alongX(mode)?spanX:spanZ;
    moved=fledge::draggedArea(moved,side,std::llround(valueCm),symmetric);
    const auto worldX=std::llround(double(owner.x)*100.)+spanX.center;
    const auto worldZ=std::llround(double(owner.z)*100.)+spanZ.center;
    if(!fledge::areaIsInside(worldX,spanX.half)||!fledge::areaIsInside(worldZ,spanZ.half))return false;
    result={double(worldX)/100.,double(worldZ)/100.,double(spanX.half)/100.,double(spanZ.half)/100.};
    return true;
}
// Centre and half along x, then along z, of an object with an area; false: it has none.
inline bool pushArea(const editor::DocEntity& e,std::vector<std::int64_t>& rows){
    const auto& area=e.extra["components"]["EvolveArea"];
    if(!area.isObject()||!e.extra["components"]["EvolveRegion"].isObject())return false;
    rows.insert(rows.end(),{std::llround(double(e.x)*100.)+area.getInt("offsetXcm",0),area.getInt("halfWidthCm",0),
                            std::llround(double(e.z)*100.)+area.getInt("offsetZcm",0),area.getInt("halfDepthCm",0)});
    return true;
}
inline void previewsOf(const std::vector<std::int64_t>& rows,std::vector<AreaPreview>& output){
    output.reserve(rows.size()/4);
    for(std::size_t i=0;i<rows.size();i+=4)
        output.push_back({double(rows[i])/100.,double(rows[i+2])/100.,double(rows[i+1])/100.,double(rows[i+3])/100.});
}
// Mirrors the Stage40 group resize ratio and pivot, without mutating MapDoc.
// Invalid members reject the entire preview rather than drawing partial data.
inline bool previewGroupResize(const editor::MapDoc& map,
                               const std::vector<std::string>& selected,
                               const std::string& ownerId,Handle::Mode mode,
                               double proposedCm,bool individual,
                               std::vector<AreaPreview>& output,
                               render::float3& pivotPoint){
    output.clear();
    const bool x=alongX(mode);
    if((!x&&!alongZ(mode))||selected.size()<2||selected.size()>256)return false;
    const int activeIndex=map.findEntity(ownerId);
    if(activeIndex<0)return false;
    const auto& active=map.data.entities[std::size_t(activeIndex)];
    const auto& activeArea=active.extra["components"]["EvolveArea"];
    if(!activeArea.isObject())return false;
    AreaPreview activePreview;
    if(!previewArea(active,mode,proposedCm,individual,activePreview))
        return false;
    const double oldHalf=double(activeArea.getInt(x?"halfWidthCm":"halfDepthCm",0));
    const double newHalf=(x?activePreview.halfWidth:activePreview.halfDepth)*100.;
    if(oldHalf<50||newHalf<50)return false;
    const auto n=std::llround(newHalf),d=std::llround(oldHalf);
    if(n<1||n>1000000||d<1||d>1000000)return false;
    std::vector<std::int64_t> rows,centers;
    rows.reserve(selected.size()*4);
    centers.reserve(selected.size());
    for(const auto& id:selected){
        const int index=mapIndex(map,id);
        if(index<0||!pushArea(map.data.entities[std::size_t(index)],rows))return false;
        centers.push_back(rows[rows.size()-(x?4:2)]);
    }
    const auto shared=fledge::middleOf(centers);
    pivotPoint=x?render::float3{float(shared)/100.f,.65f,active.z}:
                 render::float3{active.x,.65f,float(shared)/100.f};
    const fledge::AreaScale by{shared,n,d},still;
    const auto scaled=fledge::scaledAreas(rows,x?by:still,x?still:by,individual);
    if(scaled.empty())return false;
    previewsOf(scaled,output);
    return true;
}
// Stage43 numeric two-axis preview. The same rational inputs and custom
// world-space pivot are accepted by studio.worldProcessAreaBatchResize.
inline bool previewGroupScale2D(
    const editor::MapDoc& map,const std::vector<std::string>& selected,
    std::int64_t numeratorX,std::int64_t denominatorX,
    std::int64_t numeratorZ,std::int64_t denominatorZ,
    std::int64_t pivotXcm,std::int64_t pivotZcm,
    std::vector<AreaPreview>& output,bool individual=false){
    output.clear();
    if(selected.size()<2||selected.size()>256)return false;
    std::vector<std::int64_t> rows;
    rows.reserve(selected.size()*4);
    std::set<std::string> unique;
    for(const auto& stable:selected){
        if(!unique.insert(stable).second)return false;
        const int index=mapIndex(map,stable);
        if(index<0)return false;
        const auto& entity=map.data.entities[std::size_t(index)];
        if(!lib::worldprocess::extended::validate("EvolveArea",entity.extra["components"]["EvolveArea"])||!pushArea(entity,rows))return false;
    }
    const auto scaled=fledge::scaledAreas(rows,{pivotXcm,numeratorX,denominatorX},{pivotZcm,numeratorZ,denominatorZ},individual);
    if(scaled.empty())return false;
    previewsOf(scaled,output);
    return true;
}
inline bool extent(const editor::DocEntity& owner,const Handle& handle,
                   render::float3 mouse,float& value) {
    // For an edge the pointer gives its place in centimetres from the object. StudioSession derives both the half and the offset of the
    // centre from it and holds the opposite edge.
    const float length=fledge::pulledHandle(int(handle.mode),handle.baseline,mouse.x,mouse.z,owner.x,owner.z);
    if(std::isnan(length))return false;
    value=length;
    return true;
}
} // namespace nemi::studio::worldprocess_edit
