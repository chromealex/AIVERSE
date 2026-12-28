// Authoring overlay for flat map region letters. Coordinates are map cell corners.
#pragma once
#include "apps/studio-native/StudioTerrainGeometry.h"
#include <array>

namespace nemi::studio {
struct StudioRegionEdge { render::float3 a,b; char letter; };
struct StudioRegionBorders {
    std::vector<StudioRegionEdge> edges;
    using Rect=std::array<int,4>;
    Rect bounds{};
    float low=0,high=0;
    int stride=1;

    void measure(const editor::MapData& map,float level,bool terrain) {
        low=high=0;
        if(!terrain || std::max(map.w,map.h)<=256)return;
        const auto heights=fledge::groundHeights(terrainPreviewGround(map,level,true));
        low=heights.low;high=heights.high;
    }
    Rect visible(const editor::MapData& map,const render::Camera& view,int width,int height) const {
        const Rect whole{0,0,map.w,map.h};
        if(std::max(map.w,map.h)<=256)return whole;
        Rect box{map.w,map.h,0,0};
        for(const float y:{low,high})for(int sx:{0,width})for(int sy:{0,height}){
            render::float3 hit;
            if(!view.screenToGround(float(sx),float(sy),float(width),float(height),hit,y) ||
               !std::isfinite(hit.x)||!std::isfinite(hit.z))return whole;
            const int x=int(std::clamp(hit.x,0.f,float(map.w)));
            const int z=int(std::clamp(hit.z,0.f,float(map.h)));
            box[0]=std::min(box[0],std::max(0,x-2));box[2]=std::max(box[2],std::min(map.w,x+2));
            box[1]=std::min(box[1],std::max(0,z-2));box[3]=std::max(box[3],std::min(map.h,z+2));
        }
        return box;
    }
    void build(const editor::MapData& map,Rect area,float level,bool terrain,char selected) {
        bounds=area;edges.clear();stride=1;
        if(map.worldSpace || map.planet() || map.regions.size()!=size_t(map.w)*map.h)return;
        const auto made=fledge::regionBorders(terrainPreviewGround(map,level,true),map.regions,
                                              {area[0],area[1],area[2],area[3]},terrain,selected);
        stride=made.stride;
        edges.reserve(made.segments.size());
        for(const auto& s:made.segments)edges.push_back({{s.ax,s.ay,s.az},{s.bx,s.by,s.bz},char(uint8_t(s.region))});
    }
};
}
