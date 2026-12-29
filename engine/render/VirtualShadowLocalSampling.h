// Local-light sampling contract; negative visibility means use the host's
// conventional shadow, never assume a missing page is lit. The filter is in
// engine/fledge/lamp_shadow.fdg.
#pragma once
#include "VirtualShadowLocalRaster.h"
#include <array>
#include <cmath>
#include <functional>

namespace nemi::render {
inline constexpr int kLocalShadowResolution=kLocalShadowTiles*kVirtualShadowPageTexels;
struct alignas(16) LocalShadowSampleFace {
    float4 right{},up{},forward{},params{}; // near,far,halfTangent,layer (-1 absent)
};
struct alignas(16) LocalShadowSampleUniforms {
    float4 position{}; // xyz, kind (0 disabled, 1 spot, 2 point)
    float4 layout{}; // columns, rows, capacity, flipY
    std::array<LocalShadowSampleFace,6> faces{};
};
static_assert(sizeof(LocalShadowSampleUniforms)==26*16);
inline bool localShadowSamePosition(float3 a,float3 b){
    return a.x==b.x&&a.y==b.y&&a.z==b.z;
}
inline bool localShadowPackSampling(const LocalShadowRasterBank::Binding& b,
        const LocalShadowProjectionSet& set,uint64_t light,uint64_t lifetime,
        uint64_t fence,LocalShadowSampleUniforms& out,
        ShadowSourceOwner owner=ShadowSourceOwner::Legacy){
    out={};
    if(!b.valid()||b.split()||!set.valid()||!light||!lifetime||b.frameFence!=fence||
       b.frame.maps!=set.frame.maps)return false;
    LocalShadowSampleUniforms u{};
    for(auto& face:u.faces)face.params.w=-1;
    const LocalShadowProjection* first=nullptr;
    unsigned mask=0;
    for(size_t layer=0;layer<set.frame.maps.size();++layer){
        const auto& id=set.frame.maps[layer];
        if(!id.valid()||id.owner!=owner||id.light!=light||id.lifetime!=lifetime)continue;
        const auto& p=set.projections[layer];
        if(first&&(p.map.kind!=first->map.kind||!localShadowSamePosition(p.position,first->position)||
           p.nearPlane!=first->nearPlane||p.farPlane!=first->farPlane))return false;
        if(!first)first=&p;
        if(id.kind==VirtualShadowLightKind::Point){
            LocalShadowProjection canonical;
            if(!localShadowPointProjection(id,p.position,p.nearPlane,p.farPlane,canonical)||
               !localShadowSameProjection(p,canonical))return false;
        }
        auto& f=u.faces[id.face];
        f.right={p.right.x,p.right.y,p.right.z,0};
        f.up={p.up.x,p.up.y,p.up.z,0};
        f.forward={p.forward.x,p.forward.y,p.forward.z,0};
        f.params={p.nearPlane,p.farPlane,p.halfTangent,float(layer)};
        mask|=1u<<id.face;
    }
    if(!first||mask!=(first->map.kind==VirtualShadowLightKind::Point?63u:1u))return false;
    u.position={first->position.x,first->position.y,first->position.z,
        first->map.kind==VirtualShadowLightKind::Point?2.f:1.f};
    u.layout={float(b.layout.columns),float(b.layout.rows),float(b.layout.capacity),
        b.renderTargetFlipY?1.f:0.f};
    out=u;return true;
}
inline float3 localShadowXYZ(float4 x){return {x.x,x.y,x.z};}
struct LocalShadowTap{
    int layer=-1,x=-1,y=-1; // absolute virtual texel, Y-up
    float depth=0;
    bool valid()const{return layer>=0&&layer<kLocalShadowLayers&&x>=0&&y>=0&&
        x<kLocalShadowResolution&&y<kLocalShadowResolution&&std::isfinite(depth)&&depth>=0&&depth<=1;}
};
struct LocalShadowPhysicalTexel{int x=-1,y=-1;bool valid()const{return x>=0&&y>=0;}};
inline LocalShadowPhysicalTexel localShadowPhysicalAddress(const LocalShadowRasterBank::Binding& b,
        const LocalShadowTap& t,const std::array<uint8_t,4>& bytes){
    if(!b.valid()||!t.valid()||!b.frame.maps[size_t(t.layer)].valid()||bytes[3]<128||bytes[2]!=0)return {};
    const auto rect=b.layout.pageRect(int(bytes[0])+256*int(bytes[1]));
    if(!rect.w)return {};
    const int x=t.x%128,y=t.y%128;
    return {rect.x+x,b.renderTargetFlipY?rect.y+127-y:b.layout.height()-128-rect.y+y};
}
// Each point tap is reprojected along its cube ray at the receiver's radial
// distance. Spot taps beyond the map return unavailable (whole-filter fallback).
using LocalShadowFetch=std::function<bool(const LocalShadowTap&,float&)>;
float localShadowVisibility(const LocalShadowSampleUniforms& u,float3 world,float bias,const LocalShadowFetch& fetch);
} // namespace nemi::render
