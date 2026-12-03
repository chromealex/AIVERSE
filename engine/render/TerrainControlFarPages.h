// Bounded categorical far control windows. These are presentation pages,
// not a second authoring map or filtered material VT domain.
#pragma once
#include "engine/render/TerrainControlMapRhi.h"
#include <tuple>

namespace aiverse::render {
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
inline int64_t terrainControlFarSpan(uint32_t level){return terrainControlFarStride(level)*kTerrainControlFarPageSide;}

inline bool validTerrainControlFarWindow(const TerrainControlFarWindow& w,const TerrainControlMap& source) {
    if(w.source!=&source||!w.stamp.epoch||!w.levels||w.levels>kTerrainControlFarMaxLevels)return false;
    const auto lo=terrain::terrainControlFloorDiv(-terrain::kTerrainControlWorldLimitCm,source.spacingCm());
    const auto hi=terrain::terrainControlFloorDiv(terrain::kTerrainControlWorldLimitCm-1,source.spacingCm());
    for(uint32_t i=0;i<w.levels;++i){
        const auto span=terrainControlFarSpan(i);
        const auto minPage=terrain::terrainControlFloorDiv(lo,span)-2;
        const auto maxPage=terrain::terrainControlFloorDiv(hi,span)-2;
        const auto o=w.level[i].pageOrigin;
        if(o.x<minPage||o.x>maxPage||o.z<minPage||o.z>maxPage)return false;
    }
    for(uint32_t i=w.levels;i<kTerrainControlFarMaxLevels;++i)
        if(w.level[i].pageOrigin!=TerrainControlCell{})return false;
    return true;
}
inline TerrainControlFarWindow planTerrainControlFarWindow(const TerrainControlMap& source,
        int64_t cameraXcm,int64_t cameraZcm,uint32_t levels=16) {
    if(!levels||levels>kTerrainControlFarMaxLevels)throw std::invalid_argument("TerrainControl far levels");
    const auto c=source.cellAt(cameraXcm,cameraZcm);
    TerrainControlFarWindow out{&source,source.stamp(),levels,{}};
    for(uint32_t i=0;i<levels;++i){
        const auto span=terrainControlFarSpan(i);
        out.level[i].pageOrigin={int32_t(terrain::terrainControlFloorDiv(c.x,span)-2),
                                 int32_t(terrain::terrainControlFloorDiv(c.z,span)-2)};
    }
    return out;
}
inline bool terrainControlFarContains(const TerrainControlFarWindow& w,TerrainControlFarPage p) {
    if(p.level>=w.levels)return false;
    const auto o=w.level[p.level].pageOrigin;
    return p.page.x>=o.x&&p.page.z>=o.z&&int64_t(p.page.x)<int64_t(o.x)+4&&
           int64_t(p.page.z)<int64_t(o.z)+4;
}
inline TerrainControlFarPage terrainControlFarPageAt(TerrainControlCell c,uint32_t level) {
    const auto span=terrainControlFarSpan(level);
    return {level,{int32_t(terrain::terrainControlFloorDiv(c.x,span)),
                   int32_t(terrain::terrainControlFloorDiv(c.z,span))}};
}
// The coarser 4x4 windows enclose their finer predecessors. Determine
// a sufficient fixed pool level count from the host's actual intended
// world-cell rectangle instead of assuming that 16 levels covers it.
inline bool terrainControlFarCovers(const TerrainControlFarWindow& w,
        const terrain::TerrainControlRect& cells) {
    if(!w.source||!validTerrainControlFarWindow(w,*w.source)||
       cells.minX>cells.maxX||cells.minZ>cells.maxZ||
       !w.source->validCell({cells.minX,cells.minZ})||
       !w.source->validCell({cells.maxX,cells.maxZ}))return false;
    const auto level=w.levels-1;
    return terrainControlFarContains(w,terrainControlFarPageAt({cells.minX,cells.minZ},level))&&
           terrainControlFarContains(w,terrainControlFarPageAt({cells.maxX,cells.maxZ},level));
}
inline std::optional<uint32_t> terrainControlFarRequiredLevels(const TerrainControlMap& source,
        int64_t cameraXcm,int64_t cameraZcm,const terrain::TerrainControlRect& cells) {
    if(cells.minX>cells.maxX||cells.minZ>cells.maxZ||
       !source.validCell({cells.minX,cells.minZ})||!source.validCell({cells.maxX,cells.maxZ}))
        throw std::invalid_argument("TerrainControl far coverage rectangle");
    for(uint32_t n=1;n<=kTerrainControlFarMaxLevels;++n)
        if(terrainControlFarCovers(planTerrainControlFarWindow(source,cameraXcm,cameraZcm,n),cells))
            return n;
    return {};
}
inline uint32_t terrainControlFarPhysicalPage(TerrainControlFarPage p) {
    return p.level*16+terrain::terrainControlMod(p.page.z,4)*4+terrain::terrainControlMod(p.page.x,4);
}
struct TerrainControlFarAddress {
    TerrainControlFarPage page{};
    uint32_t x=0,y=0; // physical atlas texel
    bool operator==(const TerrainControlFarAddress&)const=default;
};
// Nearest categorical selection: finest fully published covering level.
// The local exact-resolution window is tested before calling this helper.
inline std::optional<TerrainControlFarAddress> terrainControlFarAddress(
        const TerrainControlFarWindow& w,TerrainControlCell cell) {
    if(!w.source||!w.source->validCell(cell)||!w.levels||w.levels>kTerrainControlFarMaxLevels)return {};
    for(uint32_t i=0;i<w.levels;++i){
        const auto p=terrainControlFarPageAt(cell,i);
        if(!terrainControlFarContains(w,p))continue;
        const auto stride=terrainControlFarStride(i);
        const auto cx=terrain::terrainControlFloorDiv(cell.x,stride);
        const auto cz=terrain::terrainControlFloorDiv(cell.z,stride);
        return TerrainControlFarAddress{p,
            terrain::terrainControlMod(p.page.x,4)*32+terrain::terrainControlMod(cx,32),
            i*kTerrainControlFarSide+terrain::terrainControlMod(p.page.z,4)*32+terrain::terrainControlMod(cz,32)};
    }
    return {};
}
inline gfx::TextureDesc terrainControlFarTextureDesc(uint32_t levels) {
    if(!levels||levels>kTerrainControlFarMaxLevels)throw std::invalid_argument("TerrainControl far levels");
    gfx::TextureDesc d{};d.width=kTerrainControlFarSide;d.height=int(kTerrainControlFarSide*levels);
    d.format=gfx::PixelFormat::RGBA8;d.filter=gfx::Filter::Nearest;d.mipLevels=1;
    d.label="Terrain categorical far control pages";return d;
}

inline bool terrainControlFarDirty(TerrainControlFarPage page,const terrain::TerrainControlRect& dirty) {
    const auto span=terrainControlFarSpan(page.level);
    const int64_t x=int64_t(page.page.x)*span,z=int64_t(page.page.z)*span;
    return x<=dirty.maxX&&z<=dirty.maxZ&&x+span-1>=dirty.minX&&z+span-1>=dirty.minZ;
}
// A complete delta can preserve every page outside the changed rectangle;
// unknown history, source change or rollback requires full regeneration.
inline std::vector<TerrainControlFarPage> terrainControlFarChangedPages(
        const TerrainControlMap& source,const TerrainControlFarWindow& next,
        const std::optional<TerrainControlFarWindow>& before) {
    if(!validTerrainControlFarWindow(next,source)||next.stamp!=source.stamp())
        throw std::invalid_argument("TerrainControl far window");
    const auto& change=source.lastChange();
    const bool reusable=before&&validTerrainControlFarWindow(*before,source)&&before->levels==next.levels&&
        (before->stamp==next.stamp||(change&&change->before==before->stamp&&change->after==next.stamp));
    const terrain::TerrainControlRect* dirty=nullptr;
    if(reusable&&before->stamp!=next.stamp&&change->dirty)
        dirty=&*change->dirty;
    std::vector<TerrainControlFarPage> out;
    for(uint32_t i=0;i<next.levels;++i){
        const auto o=next.level[i].pageOrigin;
        for(int z=0;z<4;++z)for(int x=0;x<4;++x){
            TerrainControlFarPage p{i,{o.x+x,o.z+z}};
            if(!reusable||!terrainControlFarContains(*before,p)||(dirty&&terrainControlFarDirty(p,*dirty)))
                out.push_back(p);
        }
    }
    return out;
}

// Aggregate from exact authored cells, not recursively averaged parent
// representatives. Every coarse word is one original 32-bit word. Default
// cells contribute to the exact area count, ties prefer default, otherwise
// lowest packed word. Out-of-world cells are explicitly default.
// A budget failure occurs BEFORE any GPU upload; no partial publication.
inline std::optional<TerrainControlFarBatch> prepareTerrainControlFarBatch(
        const TerrainControlMap& source,const TerrainControlFarWindow& next,
        const std::optional<TerrainControlFarWindow>& before={},TerrainControlFarBudget budget={}) {
    if(budget.maxPages>kTerrainControlFarMaxPages||budget.maxOverrideVisits>64u*1024u*1024u||
       budget.maxHistogramEntries>2u*1024u*1024u)
        throw std::invalid_argument("TerrainControl far work budget");
    TerrainControlFarBatch out{before,next,terrainControlFarChangedPages(source,next,before),{},0,0};
    if(out.pages.size()>budget.maxPages)return {};
    if(out.pages.empty())return out;
    std::array<int32_t,kTerrainControlFarMaxPages> index{};
    index.fill(-1);
    std::array<bool,kTerrainControlFarMaxLevels> changedLevel{};
    size_t activeLevels=0;
    for(size_t i=0;i<out.pages.size();++i){
        const auto p=out.pages[i];
        index[terrainControlFarPhysicalPage(p)]=int32_t(i);
        if(!changedLevel[p.level]){changedLevel[p.level]=true;++activeLevels;}
    }
    if(source.overrideCount()>budget.maxOverrideVisits/activeLevels)return {};
    const size_t texels=out.pages.size()*kTerrainControlFarPageTexels;
    std::vector<uint32_t> words(texels,source.defaultWord());
    // Each entry counts an actual non-default source word in one coarse
    // texel. Sparse map traversal is bounded by the source override budget.
    // Level zero is copied exactly and needs no histogram.
    using HistKey=std::pair<size_t,uint32_t>;
    std::map<HistKey,uint32_t> histogram;
    bool exceeded=false;
    source.visitOverrides([&](TerrainControlCell c,uint32_t word){
        if(exceeded)return;
        for(uint32_t level=0;level<next.levels;++level){
            if(!changedLevel[level])continue;
            ++out.examinedOverrides;
            const auto page=terrainControlFarPageAt(c,level);
            if(!terrainControlFarContains(next,page))continue;
            const int32_t pageIndex=index[terrainControlFarPhysicalPage(page)];
            if(pageIndex<0)continue;
            const auto stride=terrainControlFarStride(level);
            const uint32_t x=terrain::terrainControlMod(terrain::terrainControlFloorDiv(c.x,stride),32);
            const uint32_t z=terrain::terrainControlMod(terrain::terrainControlFloorDiv(c.z,stride),32);
            const size_t at=size_t(pageIndex)*kTerrainControlFarPageTexels+z*32+x;
            if(level==0){words[at]=word;continue;}
            const HistKey key{at,word};
            auto it=histogram.find(key);
            if(it==histogram.end()){
                if(histogram.size()>=budget.maxHistogramEntries){exceeded=true;return;}
                it=histogram.emplace(key,0).first;
            }
            ++it->second;
        }
    });
    if(exceeded)return {};
    out.histogramEntries=histogram.size();
    for(auto it=histogram.begin();it!=histogram.end();){
        const size_t at=it->first.first;
        const auto level=out.pages[at/kTerrainControlFarPageTexels].level;
        const uint64_t stride=uint64_t(terrainControlFarStride(level));
        const uint64_t area=stride*stride;
        uint64_t nonDefault=0,best=0;uint32_t winner=source.defaultWord();
        // Ordered by full packed word: first non-default wins equal counts.
        while(it!=histogram.end()&&it->first.first==at){
            const auto count=uint64_t(it->second);nonDefault+=count;
            if(count>best){best=count;winner=it->first.second;}
            ++it;
        }
        if(nonDefault>area)throw std::logic_error("TerrainControl far histogram area");
        words[at]=area-nonDefault>=best?source.defaultWord():winner;
    }
    out.bytes.reserve(texels*4);
    for(const auto word:words){
        const auto encoded=terrain::terrainControlBytes(word);
        out.bytes.insert(out.bytes.end(),encoded.begin(),encoded.end());
    }
    return out;
}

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
    for(size_t i=0;i<batch.bytes.size();i+=4) {
        const auto word=terrain::terrainControlWord({batch.bytes[i],batch.bytes[i+1],batch.bytes[i+2],batch.bytes[i+3]});
        terrain::validateTerrainControlWord(word,source.palette());
    }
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
} // namespace aiverse::render
