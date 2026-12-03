// Camera-local presentation cache of the world control map. Fixed material
// texel spacing (NOT geometry LOD): categorical IDs must never be averaged.
#pragma once
#include "engine/world/TerrainControlMap.h"
#include "engine/gfx/Gfx.h"
#include <memory>

namespace aiverse::render {
using terrain::TerrainControlMap;
using terrain::TerrainControlCell;
using terrain::TerrainControlStamp;

struct TerrainControlWindow {
    const TerrainControlMap* source=nullptr; // borrowed, must outlive window
    TerrainControlStamp stamp{};
    TerrainControlCell origin{}; // lower X/Z grid corner
    uint32_t side=0;
    bool operator==(const TerrainControlWindow&)const=default;
};
struct TerrainControlUpload {
    uint32_t x=0,z=0,width=0,height=0;
    size_t firstByte=0;
};
struct TerrainControlBatch {
    std::optional<TerrainControlWindow> before;
    TerrainControlWindow after;
    std::vector<TerrainControlUpload> regions;
    std::vector<uint8_t> bytes;
};
inline constexpr uint32_t kTerrainControlMaxAtlasSide=1024;
inline constexpr size_t kTerrainControlMaxAtlasTexels=size_t(kTerrainControlMaxAtlasSide)*kTerrainControlMaxAtlasSide;

inline bool validTerrainControlWindow(const TerrainControlWindow& w,const TerrainControlMap& source) {
    if(w.source!=&source||!w.stamp.epoch||w.side<8||w.side>kTerrainControlMaxAtlasSide||
       !source.validCell(w.origin))return false;
    const auto x=int64_t(w.origin.x)+w.side-1,z=int64_t(w.origin.z)+w.side-1;
    return x<=INT32_MAX&&z<=INT32_MAX&&source.validCell({int32_t(x),int32_t(z)});
}
inline TerrainControlWindow planTerrainControlWindow(const TerrainControlMap& source,
        int64_t cameraXcm,int64_t cameraZcm,uint32_t side=256) {
    if(side<8||side>kTerrainControlMaxAtlasSide)throw std::invalid_argument("TerrainControl atlas side");
    const auto c=source.cellAt(cameraXcm,cameraZcm);
    const auto lo=terrain::terrainControlFloorDiv(-terrain::kTerrainControlWorldLimitCm,source.spacingCm());
    const auto hi=terrain::terrainControlFloorDiv(terrain::kTerrainControlWorldLimitCm-1,source.spacingCm());
    if(hi-lo+1<side)throw std::out_of_range("TerrainControl atlas extent");
    const auto start=[&](int32_t coord){
        return int32_t(std::clamp(int64_t(coord)-side/2,lo,hi-int64_t(side)+1));
    };
    return {&source,source.stamp(),{start(c.x),start(c.z)},side};
}

inline gfx::TextureDesc terrainControlTextureDesc(uint32_t side) {
    if(side<8||side>kTerrainControlMaxAtlasSide)throw std::invalid_argument("TerrainControl atlas side");
    gfx::TextureDesc d{};
    d.width=d.height=int(side);d.format=gfx::PixelFormat::RGBA8;
    d.filter=gfx::Filter::Nearest;d.repeat=false;d.mipLevels=1;d.label="Terrain control words";
    return d;
}

// Global cell coordinates modulo the side keep overlapping texels in place.
// An unknown revision transition/restore/source change triggers full refresh.
// Budget refusal never exposes incomplete control words to a draw.
inline std::optional<TerrainControlBatch> prepareTerrainControlBatch(const TerrainControlMap& source,
        const TerrainControlWindow& next,const std::optional<TerrainControlWindow>& previous={},
        size_t maxTexels=kTerrainControlMaxAtlasTexels) {
    if(!validTerrainControlWindow(next,source)||next.stamp!=source.stamp()||
       maxTexels>kTerrainControlMaxAtlasTexels)
        throw std::invalid_argument("TerrainControl invalid next window/budget");
    TerrainControlBatch out{previous,next,{},{}};
    const auto& change=source.lastChange();
    const bool reusable=previous&&validTerrainControlWindow(*previous,source)&&previous->side==next.side&&
        (previous->stamp==next.stamp||(change&&change->before==previous->stamp&&change->after==next.stamp));
    const terrain::TerrainControlRect* dirty=nullptr;
    if(reusable&&previous->stamp!=next.stamp&&change->dirty)
        dirty=&*change->dirty;
    if(reusable&&previous->origin==next.origin&&!dirty)return out;
    const auto n=next.side;
    std::vector<uint8_t> mask(size_t(n)*n,0);
    const auto world=[&](uint32_t x,uint32_t z)->TerrainControlCell {
        return {int32_t(int64_t(next.origin.x)+terrain::terrainControlMod(int64_t(x)-next.origin.x,n)),
                int32_t(int64_t(next.origin.z)+terrain::terrainControlMod(int64_t(z)-next.origin.z,n))};
    };
    size_t changed=0;
    for(uint32_t z=0;z<n;++z)for(uint32_t x=0;x<n;++x) {
        const auto c=world(x,z);
        const bool overlap=reusable&&c.x>=previous->origin.x&&c.z>=previous->origin.z&&
            int64_t(c.x)<int64_t(previous->origin.x)+n&&int64_t(c.z)<int64_t(previous->origin.z)+n;
        if(!overlap||(dirty&&dirty->contains(c.x,c.z))){mask[size_t(z)*n+x]=1;++changed;}
    }
    if(changed>maxTexels)return std::nullopt;
    out.bytes.reserve(changed*4);
    for(uint32_t z=0;z<n;++z)for(uint32_t x=0;x<n;++x) {
        if(!mask[size_t(z)*n+x])continue;
        uint32_t w=1,h=1;
        while(x+w<n&&mask[size_t(z)*n+x+w])++w;
        while(z+h<n&&std::all_of(mask.begin()+size_t(z+h)*n+x,mask.begin()+size_t(z+h)*n+x+w,
                                [](uint8_t v){return v!=0;}))++h;
        out.regions.push_back({x,z,w,h,out.bytes.size()});
        for(uint32_t dz=0;dz<h;++dz)for(uint32_t dx=0;dx<w;++dx) {
            mask[size_t(z+dz)*n+x+dx]=0;
            const auto bytes=terrain::terrainControlBytes(source.wordAt(world(x+dx,z+dz)));
            out.bytes.insert(out.bytes.end(),bytes.begin(),bytes.end());
        }
    }
    return out;
}

template<class Upload>
bool publishTerrainControlBatch(const TerrainControlMap& source,const TerrainControlBatch& batch,
        std::optional<TerrainControlWindow>& publication,Upload&& upload) {
    if(publication!=batch.before||!validTerrainControlWindow(batch.after,source)||
       batch.after.stamp!=source.stamp())return false;
    size_t cursor=0;const auto n=batch.after.side;
    for(const auto& r:batch.regions) {
        if(!r.width||!r.height||r.width>n||r.height>n||r.x>n-r.width||r.z>n-r.height||
           r.firstByte!=cursor||size_t(r.width)*r.height*4>batch.bytes.size()-cursor)
            throw std::invalid_argument("TerrainControl malformed upload region");
        cursor+=size_t(r.width)*r.height*4;
    }
    if(cursor!=batch.bytes.size())throw std::invalid_argument("TerrainControl malformed upload data");
    try {
        for(const auto& r:batch.regions)if(!upload(r,std::span<const uint8_t>(batch.bytes).subspan(
                    r.firstByte,size_t(r.width)*r.height*4))) {
            publication.reset();return false;
        }
    } catch(...) {publication.reset();throw;}
    publication=batch.after;return true;
}

// The existing host owns the actual texture/fences/budget. Dedicated RGBA8
// linear single-mip texture only; reset publication on handle replacement.
// Never upload into an active render pass, or while any GPU/CPU reader of
// the previous publication remains. No implicit waiting or new RHI backend.
inline bool publishTerrainControlTexture(gfx::Device& device,gfx::TextureHandle texture,
        const TerrainControlMap& source,const TerrainControlBatch& batch,
        std::optional<TerrainControlWindow>& publication,bool exclusiveWriteAccess) {
    if(!exclusiveWriteAccess||!texture.valid()||!device.gpuHealthy())return false;
    gfx::TextureInfo info{};
    const auto d=terrainControlTextureDesc(batch.after.side);
    if(!device.textureInfo(texture,info)||info.format!=d.format||info.width!=d.width||info.height!=d.height)
        return false;
    return publishTerrainControlBatch(source,batch,publication,
        [&](const TerrainControlUpload& r,std::span<const uint8_t> bytes){
            gfx::TextureUploadDesc u{};
            u.x=int(r.x);u.y=int(r.z);u.width=int(r.width);u.height=int(r.height);
            u.rowPitchBytes=int(r.width*4);u.slicePitchBytes=int(bytes.size());u.data=bytes.data();
            return device.updateTextureRegion(texture,u);
        });
}
} // namespace aiverse::render
