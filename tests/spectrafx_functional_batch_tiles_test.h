#pragma once
#include "engine/fx/SpectraFunctionalBatchTiles.h"
namespace aiverse::spectra::functional::tests {
inline bool tileRayHit(float3 eye,float3 dir,render::float4 lo,render::float4 hi){
    const float e[]={eye.x,eye.y,eye.z},d[]={dir.x,dir.y,dir.z},l[]={lo.x,lo.y,lo.z},h[]={hi.x,hi.y,hi.z};
    float a=0,b=1000;
    for(int k=0;k<3;++k){if(d[k]==0){if(e[k]<l[k]||e[k]>h[k])return false;continue;}
        const float u=(l[k]-e[k])/d[k],v=(h[k]-e[k])/d[k];a=std::max(a,std::min(u,v));b=std::min(b,std::max(u,v));if(b<a)return false;}
    return true;
}
template<class Check> void batchTileContracts(Check check){
    Definition defs[8];BatchSource sources[8];Part p;p.duration=5;p.strength={1,1,1,.5f};p.radius={.12f,.18f,.15f};p.density=1;p.emission={1,1,1};
    for(unsigned i=0;i<8;++i){defs[i].parts[defs[i].count++]=p;defs[i].origin={-.75f+.5f*float(i%4),-.45f+.9f*float(i/4),-2.f-.2f*i};sources[i]={&defs[i],1,3,false};}
    BatchPacket packet;BatchTiles tiles;
    check(compileBatch(sources,8,packet)&&packet.count==8);
    render::mat4 ortho,perspective;perspective.at(3,2)=-1;perspective.at(3,3)=0;
    for(bool persp:{false,true}){
        check(buildBatchTiles(packet,persp?perspective:ortho,321,199,tiles));
        check(tiles.occupied>0&&tiles.occupied<256);
        BatchPacket packed=packet;check(appendBatchTiles(packed,tiles)&&packed.rowCount==packet.rowCount+64&&packed.parts[0].w==packet.rowCount);
        check(!appendBatchTiles(packed,tiles));
        const auto row=unsigned(packed.parts[0].w);
        for(unsigned i=0;i<256;++i){const auto v=packed.parts[row+i/4];const float lanes[]={v.x,v.y,v.z,v.w};check(unsigned(lanes[i%4])==tiles.masks[i]);}
        for(bool flip:{false,true})for(unsigned y=0;y<199;++y)for(unsigned x=0;x<321;++x){
            const float sx=(x+.5f)/321,sy=flip?1-(y+.5f)/199:(y+.5f)/199;
            const float nx=2*sx-1,ny=2*sy-1;
            const float3 eye=persp?float3{}:float3{nx,ny,0},dir=persp?float3{nx,ny,-1}:float3{0,0,-1};
            unsigned expected=0;for(unsigned i=0;i<packet.count;++i)if(tileRayHit(eye,dir,packet.parts[2+3*i],packet.parts[3+3*i]))expected|=1u<<i;
            check((expected&~batchTileMask(tiles,sx,sy))==0);
        }
    }
    check(batchTileMask(tiles,-1,.5f)==255&&batchTileMask(tiles,.5f,std::numeric_limits<float>::quiet_NaN())==255);
    defs[7].origin={0,0,0};check(compileBatch(sources,8,packet)&&buildBatchTiles(packet,perspective,321,199,tiles));
    for(auto m:tiles.masks)check((m&128u)!=0);
    defs[7].origin={200000,0,-2};check(compileBatch(sources,8,packet)&&buildBatchTiles(packet,perspective,321,199,tiles));
    for(auto m:tiles.masks)check((m&128u)!=0);
    BatchTiles malformed;malformed.masks[0]=128;check(compileBatch(sources,1,packet)&&!appendBatchTiles(packet,malformed));
    auto policy=ScreenQualityPolicy::mobile();policy.continuous=true;
    defs[0].scale=1;defs[1].scale=.1f;sources[0].level=2.5f;
    std::array<BatchSource,kBatchEffects> selected{};unsigned steps=0,shadows=0;
    check(selectBatchScreenQuality(sources,2,policy,ortho,1280,720,128,8,selected,steps,shadows));
    check(selected[0].level<=2.5f&&selected[0].level>selected[1].level&&steps<=64&&shadows<=2);
    check(!selectBatchScreenQuality(sources,9,policy,ortho,1280,720,128,8,selected,steps,shadows));
    // Inactive source compaction must not shift a tile bit to the wrong field.
    Definition inactive=defs[0];inactive.parts[0].start=4;
    Definition a,b;a.parts[a.count++]=p;b=a;a.origin={0,0,0};b.origin={.5f,0,0};
    BatchSource shadowSources[]={{&inactive,1,0,false},{&a,1,0,false},{&b,1,0,false}};
    BatchField field;check(compileBatch(shadowSources,3,packet)&&packet.count==2&&packet.parts[4].y==1&&packet.parts[7].y==2&&field.compile(shadowSources,3));
    BatchOptical s,t;check(field.sample({},s,1)&&s.density==1&&field.sample({.5f,0,0},t,1)&&t.density==0);
    check(field.sample({.5f,0,0},t)&&t.density==1);
    Lighting light;light.sunDirection={1,0,0};light.sunColor={1,1,1};light.sunIntensity=1;light.sunReach=1;light.shadowSteps=8;
    volume::RayResult full,masked;
    check(field.march({0,0,-1},{0,0,1},0,2,128,3.8f,full,light)&&field.march({0,0,-1},{0,0,1},0,2,128,3.8f,masked,light,1));
    check(full.alpha==masked.alpha&&full.radiance.x==masked.radiance.x&&full.radiance.y==masked.radiance.y&&full.radiance.z==masked.radiance.z);
    check(field.march({0,0,-1},{0,0,1},0,2,128,3.8f,masked,light,0)&&masked.steps==0&&masked.alpha==0);
}
}
