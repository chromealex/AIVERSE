// Camera-local presentation cache of the world control map. Fixed material
// texel spacing (NOT geometry LOD): categorical IDs must never be averaged.
#pragma once
#include "engine/world/TerrainControlMap.h"
#include "engine/gfx/Gfx.h"
#include <memory>

namespace nemi::render {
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
TerrainControlWindow planTerrainControlWindow(const TerrainControlMap& source,int64_t cameraXcm,int64_t cameraZcm,uint32_t side=256);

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
std::optional<TerrainControlBatch> prepareTerrainControlBatch(const TerrainControlMap& source,
        const TerrainControlWindow& next,const std::optional<TerrainControlWindow>& previous={},
        size_t maxTexels=kTerrainControlMaxAtlasTexels);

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
} // namespace nemi::render
