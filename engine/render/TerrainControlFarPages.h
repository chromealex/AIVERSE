// Bounded categorical far control windows. These are presentation pages,
// not a second authoring map or filtered material VT domain.
#pragma once
#include "engine/render/TerrainControlMapRhi.h"
#include <tuple>

namespace nemi::render {
inline constexpr uint32_t kTerrainControlFarPageSide=32;
inline constexpr uint32_t kTerrainControlFarPageGrid=4;
inline constexpr uint32_t kTerrainControlFarSide=kTerrainControlFarPageSide*kTerrainControlFarPageGrid;
inline constexpr uint32_t kTerrainControlFarMaxLevels=24;
inline constexpr size_t kTerrainControlFarPageTexels=size_t(kTerrainControlFarPageSide)*kTerrainControlFarPageSide;
inline constexpr size_t kTerrainControlFarMaxPages=kTerrainControlFarMaxLevels*16;

struct TerrainControlFarLevel {
    TerrainControlCell pageOrigin{};
    bool operator==(const TerrainControlFarLevel&)const=default;
};
struct TerrainControlFarWindow {
    const TerrainControlMap* source=nullptr;
    TerrainControlStamp stamp{};
    uint32_t levels=0;
    std::array<TerrainControlFarLevel,kTerrainControlFarMaxLevels> level{};
    bool operator==(const TerrainControlFarWindow&)const=default;
};
struct TerrainControlFarPage {
    uint32_t level=0;
    TerrainControlCell page{};
    auto operator<=>(const TerrainControlFarPage&)const=default;
};
struct TerrainControlFarBudget {
    size_t maxPages=kTerrainControlFarMaxPages;
    size_t maxOverrideVisits=16u*1024u*1024u;
    size_t maxHistogramEntries=262144;
};
struct TerrainControlFarBatch {
    std::optional<TerrainControlFarWindow> before;
    TerrainControlFarWindow after;
    std::vector<TerrainControlFarPage> pages;
    std::vector<uint8_t> bytes;
    size_t examinedOverrides=0,histogramEntries=0;
};
inline int64_t terrainControlFarStride(uint32_t level){
    if(level>=kTerrainControlFarMaxLevels)throw std::out_of_range("TerrainControl far level");
    return int64_t(1)<<level;
}
bool validTerrainControlFarWindow(const TerrainControlFarWindow& w,const TerrainControlMap& source);
TerrainControlFarWindow planTerrainControlFarWindow(const TerrainControlMap& source,
        int64_t cameraXcm,int64_t cameraZcm,uint32_t levels=16);
// The coarser 4x4 windows enclose their finer predecessors. Determine
// a sufficient fixed pool level count from the host's actual intended
// world-cell rectangle instead of assuming that 16 levels covers it.
bool terrainControlFarCovers(const TerrainControlFarWindow& w,const terrain::TerrainControlRect& cells);
std::optional<uint32_t> terrainControlFarRequiredLevels(const TerrainControlMap& source,
        int64_t cameraXcm,int64_t cameraZcm,const terrain::TerrainControlRect& cells);
struct TerrainControlFarAddress {
    TerrainControlFarPage page{};
    uint32_t x=0,y=0; // physical atlas texel
    bool operator==(const TerrainControlFarAddress&)const=default;
};
// Nearest categorical selection: finest fully published covering level.
// The local exact-resolution window is tested before calling this helper.
std::optional<TerrainControlFarAddress> terrainControlFarAddress(const TerrainControlFarWindow& w,TerrainControlCell cell);
inline gfx::TextureDesc terrainControlFarTextureDesc(uint32_t levels) {
    if(!levels||levels>kTerrainControlFarMaxLevels)throw std::invalid_argument("TerrainControl far levels");
    gfx::TextureDesc d{};d.width=kTerrainControlFarSide;d.height=int(kTerrainControlFarSide*levels);
    d.format=gfx::PixelFormat::RGBA8;d.filter=gfx::Filter::Nearest;d.mipLevels=1;
    d.label="Terrain categorical far control pages";return d;
}

// A complete delta can preserve every page outside the changed rectangle;
// unknown history, source change or rollback requires full regeneration.
std::vector<TerrainControlFarPage> terrainControlFarChangedPages(const TerrainControlMap& source,
        const TerrainControlFarWindow& next,const std::optional<TerrainControlFarWindow>& before);

// Aggregate from exact authored cells, not recursively averaged parent
// representatives. Every coarse word is one original 32-bit word. Default
// cells contribute to the exact area count, ties prefer default, otherwise
// lowest packed word. Out-of-world cells are explicitly default.
// A budget failure occurs BEFORE any GPU upload; no partial publication.
std::optional<TerrainControlFarBatch> prepareTerrainControlFarBatch(const TerrainControlMap& source,const TerrainControlFarWindow& next,
        const std::optional<TerrainControlFarWindow>& before={},TerrainControlFarBudget budget={});
// Whether each word of these bytes can stand in the map.
bool terrainControlBytesFit(const TerrainControlMap& source,std::span<const uint8_t> bytes);

// The upload callback consumes a complete page immediately. All changed
// pages must be present in exact planned order; no forged omission or
// stale source publication can make a new window visible.
template<class Upload>
bool publishTerrainControlFarBatch(const TerrainControlMap& source,const TerrainControlFarBatch& batch,
        std::optional<TerrainControlFarWindow>& publication,Upload&& upload) {
    if(publication!=batch.before||batch.after.source!=&source||batch.after.stamp!=source.stamp())return false;
    if(batch.pages!=terrainControlFarChangedPages(source,batch.after,publication)||
       batch.bytes.size()!=batch.pages.size()*kTerrainControlFarPageTexels*4)
        throw std::invalid_argument("TerrainControl malformed far batch");
    // Reject malformed externally supplied batches before the first upload.
    if(!terrainControlBytesFit(source,batch.bytes))
        throw std::invalid_argument("TerrainControl reserved bits or unresolved palette slot");
    try{
        for(size_t i=0;i<batch.pages.size();++i)
            if(!upload(batch.pages[i],std::span<const uint8_t>(batch.bytes).subspan(
                       i*kTerrainControlFarPageTexels*4,kTerrainControlFarPageTexels*4))){
                publication.reset();return false;
            }
    }catch(...){publication.reset();throw;}
    publication=batch.after;return true;
}
inline bool publishTerrainControlFarTexture(gfx::Device& d,gfx::TextureHandle texture,
        const TerrainControlMap& source,const TerrainControlFarBatch& batch,
        std::optional<TerrainControlFarWindow>& publication,bool exclusiveWriteAccess) {
    if(!exclusiveWriteAccess||!texture.valid()||!d.gpuHealthy())return false;
    gfx::TextureInfo info{};
    const auto desc=terrainControlFarTextureDesc(batch.after.levels);
    if(!d.textureInfo(texture,info)||info.format!=desc.format||info.width!=desc.width||info.height!=desc.height)
        return false;
    return publishTerrainControlFarBatch(source,batch,publication,
        [&](TerrainControlFarPage p,std::span<const uint8_t> bytes){
            gfx::TextureUploadDesc u{};
            u.x=int(terrain::terrainControlMod(p.page.x,4)*32);
            u.y=int(p.level*kTerrainControlFarSide+terrain::terrainControlMod(p.page.z,4)*32);
            u.width=u.height=32;u.rowPitchBytes=128;u.slicePitchBytes=int(bytes.size());u.data=bytes.data();
            return d.updateTextureRegion(texture,u);
        });
}
} // namespace nemi::render
