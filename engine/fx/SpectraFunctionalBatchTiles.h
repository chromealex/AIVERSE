// Camera-local conservative primary-ray tile masks; shadow rays use all sources.
#pragma once
#include "SpectraFunctionalBatch.h"
#include "SpectraFunctionalScreenQuality.h"
namespace aiverse::spectra::functional {
struct BatchTiles {
    std::array<uint8_t,kBatchTileCount> masks{};
    unsigned occupied=0;
};
inline unsigned batchTile(float x){return unsigned(std::clamp(std::floor(x*16.f),0.f,15.f));}
inline unsigned batchTileMask(const BatchTiles& tiles,float x,float y){
    if(!std::isfinite(x)||!std::isfinite(y)||x<0||x>1||y<0||y>1)return 255u;
    return tiles.masks[batchTile(x)+16*batchTile(y)];
}
// Project with the same world view projection as the ray kernel. For
// ambiguous eye-plane / numerically extreme projections, include every tile.
// One tile of guard band plus two pixels covers boundary discretization.
inline bool buildBatchTiles(const BatchPacket& packet,const render::mat4& vp,unsigned width,unsigned height,BatchTiles& out){
    if(!width||!height||packet.count>kBatchEffects)return false;
    BatchTiles result;
    for(unsigned i=0;i<packet.count;++i){
        const auto lo=packet.parts[2+3*i],hi=packet.parts[3+3*i];
        float minX=1e30f,minY=1e30f,maxX=-1e30f,maxY=-1e30f;
        bool uncertain=false;
        for(unsigned j=0;j<8;++j){
            const render::float4 pos{(j&1)?hi.x:lo.x,(j&2)?hi.y:lo.y,(j&4)?hi.z:lo.z,1};
            const auto q=vp*pos;
            if(!std::isfinite(q.x)||!std::isfinite(q.y)||!std::isfinite(q.w)||q.w<=1e-5f||
               std::max({std::abs(pos.x),std::abs(pos.y),std::abs(pos.z)})>1e5f){uncertain=true;break;}
            // Bound cancellation in the clip coordinates, especially near w=0.
            const float a[]={pos.x,pos.y,pos.z,pos.w};
            float mag[3]{};
            for(unsigned k=0;k<4;++k){mag[0]+=std::abs(vp.at(0,k)*a[k]);mag[1]+=std::abs(vp.at(1,k)*a[k]);mag[2]+=std::abs(vp.at(3,k)*a[k]);}
            const float eps=64.f*std::numeric_limits<float>::epsilon();
            const float ew=eps*mag[2];
            if(!(q.w>ew)||!std::isfinite(mag[0]+mag[1]+mag[2])){uncertain=true;break;}
            const float x=q.x/q.w,y=q.y/q.w;
            const float ex=(eps*mag[0]+std::abs(x)*ew)/(q.w-ew),ey=(eps*mag[1]+std::abs(y)*ew)/(q.w-ew);
            if(!std::isfinite(x+y+ex+ey)){uncertain=true;break;}
            minX=std::min(minX,.5f*(x-ex+1));maxX=std::max(maxX,.5f*(x+ex+1));
            minY=std::min(minY,.5f*(y-ey+1));maxY=std::max(maxY,.5f*(y+ey+1));
        }
        const unsigned bit=1u<<i;
        if(uncertain){for(auto& cell:result.masks)cell|=uint8_t(bit);continue;}
        const float px=1.f/16+2.f/width,py=1.f/16+2.f/height;
        minX-=px;maxX+=px;minY-=py;maxY+=py;
        if(maxX<0||minX>1||maxY<0||minY>1)continue;
        for(unsigned y=batchTile(minY);y<=batchTile(maxY);++y)
            for(unsigned x=batchTile(minX);x<=batchTile(maxX);++x)result.masks[x+16*y]|=uint8_t(bit);
    }
    for(auto mask:result.masks)result.occupied+=mask!=0;
    out=result;return true;
}
inline void packBatchTiles(const BatchTiles& tiles,render::float4* rows){
    for(unsigned i=0;i<kBatchTileRows;++i)rows[i]={float(tiles.masks[4*i]),float(tiles.masks[4*i+1]),float(tiles.masks[4*i+2]),float(tiles.masks[4*i+3])};
}
inline bool appendBatchTiles(BatchPacket& packet,const BatchTiles& tiles){
    if(packet.parts[0].w!=0||packet.rowCount>kBatchRows||packet.rowCount<2+3*kBatchEffects)return false;
    if(packet.count>kBatchEffects)return false;
    const unsigned valid=(1u<<packet.count)-1u;
    for(auto mask:tiles.masks)if((unsigned(mask)&~valid)!=0)return false;
    packBatchTiles(tiles,packet.parts.data()+packet.rowCount);
    packet.parts[0].w=float(packet.rowCount);packet.rowCount+=kBatchTileRows;return true;
}
inline bool selectBatchScreenQuality(const BatchSource* sources,size_t count,const ScreenQualityPolicy& policy,
        const render::mat4& vp,unsigned width,unsigned height,unsigned steps,unsigned shadows,
        std::array<BatchSource,kBatchEffects>& selected,unsigned& primary,unsigned& shadow){
    if(count>kBatchEffects||(count&&!sources)||!policy.valid()||!width||!height||!steps||steps>128||shadows>8)return false;
    auto next=selected;unsigned maxSteps=0,maxShadows=0;
    for(size_t i=0;i<count;++i){
        auto s=sources[i];GpuProgram g;
        if(!s.definition||!compileGpuProgramContinuous(*s.definition,s.seconds,s.level,g))return false;
        if(g.count&&policy.enabled){
            const float pixels=projectedVolumePixels(g.lo,g.hi,vp,width,height);
            ScreenQualityDecision q;
            if(!chooseScreenQuality(policy,pixels,unsigned(std::ceil(s.level)),steps,shadows,{},q))return false;
            s.level=std::min(s.level,q.detailLevel);
            maxSteps=std::max(maxSteps,q.steps);maxShadows=std::max(maxShadows,q.shadowSteps);
        }
        next[i]=s;
    }
    selected=next;primary=maxSteps?maxSteps:steps;shadow=maxSteps?maxShadows:shadows;return true;
}
} // namespace aiverse::spectra::functional
