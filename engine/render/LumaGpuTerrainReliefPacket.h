// Staged ALR3 terrain + ModelDraw visibility wire format.
// No current uploader/encoder accepts this type. ALPH and ALR2 consumers
// stay unchanged; native terrain traversal and receiver admission are
// separate stages. All offsets are relative uint32 WORDS in the same
// existing node sidecar payload; no new GPU binding or mesh.
#pragma once
#include "TerrainControlMacroRayVisibility.h"
#include "LumaGpuReliefPacket.h"
#include <algorithm>
#include <bit>
#include <cstring>

namespace aiverse::render {
class LumaGpuTerrainReliefPacket final {
public:
    LumaGpuTerrainReliefPacket(LumaGpuTerrainReliefPacket&&)=default;
    LumaGpuTerrainReliefPacket& operator=(LumaGpuTerrainReliefPacket&&)=default;
    LumaGpuTerrainReliefPacket(const LumaGpuTerrainReliefPacket&)=delete;
    LumaGpuTerrainReliefPacket& operator=(const LumaGpuTerrainReliefPacket&)=delete;

    static constexpr uint32_t kMagic=0x414c5233u; // ALR3, never ALR2 or ALPH
    static constexpr uint32_t kTerrainTag=0xfffffffcu; // not a public GiCpuAlphaTriangle tag
    static constexpr uint32_t kSchema=1u;
    static constexpr size_t kMaxImageBytes=LumaGpuAlphaPacket::kMaxAlphaBytes;
    // Keep the existing native physical storage ceiling. Control/phase/
    // descriptors also consume that ceiling: a large atlas can reduce
    // available texture bytes even when the image-only budget fits.
    static constexpr size_t kMaxPhysicalNodes=LumaGpuAlphaPacket::kMaxPhysicalNodes;
    static constexpr size_t kTriangleWords=12;
    static constexpr size_t kHeaderWords=24,kSlotWords=28,kPhaseWords=8,kMipWords=4;
    static constexpr size_t kSlotCount=32,kPhaseCount=kSlotCount*16u*8u;
    enum HeaderWord:size_t {
        Version=0,ControlOffset,ControlCount,ControlSide,ControlX,ControlZ,SpacingCm,
        OriginCellX,OriginCellZ,OriginPhaseXcm,OriginPhaseZcm,OutsideWord,UsedMask,
        BlendStrength,DetailCap,SlotsOffset,SlotsCount,SlotsStride,
        PhasesOffset,PhasesCount,PhasesStride,HeaderFlags,TerrainPadding,HeaderReserved
    };
    enum SlotWord:size_t {
        SlotFlags=0,SlotWidth,SlotHeight,SlotHeightOffset,SlotHeightBytes,SlotTileU,SlotTileV,
        SlotBound,SlotSlopeU,SlotSlopeV,SlotSeed,SlotCell,SlotMinDiameter,SlotMaxDiameter,
        SlotGrainHeight,SlotAspect,SlotDensity,SlotCellX,SlotCellZ,SlotPhaseX,SlotPhaseZ,
        SlotMipOffset,SlotMipCount,SlotDetail,SlotRepeatCm,SlotReserved0,SlotReserved1,SlotReserved2
    };
    enum PhaseWord:size_t {RowXX=0,RowXZ,RowZX,RowZZ,PhaseX,PhaseZ,PatchX,PatchZ};
    enum MipWord:size_t {MipWidth=0,MipHeight,MipDataOffset,MipByteCount};
    enum:uint32_t {
        DirectContrast=1u,
        HasHeight=1u,HasGrain=2u,Composite=4u,HasContrast=8u,AuthoredHeight=16u
    };
    static_assert(HeaderReserved+1==kHeaderWords&&SlotReserved2+1==kSlotWords&&
                  PatchZ+1==kPhaseWords&&MipByteCount+1==kMipWords);

    // Nonterrain prefix = exact surviving scene order after canonical mask
    // filtering (including explicitly certified opaque owner additions).
    // Compare its actual geometry, not only count. The terrain suffix is
    // supplied solely by the checked selected source, never by caller tags.
    static std::optional<LumaGpuTerrainReliefPacket> build(
            gfx::Device& dev,const TerrainControlMacroRayVisibility& source,
            std::span<const GiGpuBvhTri> scenePrefix,
            std::span<const GiCpuAlphaTriangle> sceneCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images={},
            std::span<const LumaGpuReliefBinding> bindings={}){
        return buildImpl(dev,source,scenePrefix,sceneCoverage,images,bindings,source.triangleCount(),false);
    }
    // Same exact CPU prefix, in collector order, followed by ordinary
    // GPU-only override/STRATA/RtDeform reservations. No CPU chart or
    // terrain owner is inferred for an unknown GPU-produced triangle.
    // Diagnostic only: a future native owner must rebuild in its live
    // scene/frame/fence/revision barrier, not publish a cached candidate.
    static std::optional<LumaGpuTerrainReliefPacket> buildFixed(
            gfx::Device& dev,const TerrainControlMacroRayVisibility& source,size_t total,
            std::span<const GiGpuBvhTri> scenePrefix,
            std::span<const GiCpuAlphaTriangle> sceneCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images={},
            std::span<const LumaGpuReliefBinding> bindings={}){
        return buildImpl(dev,source,scenePrefix,sceneCoverage,images,bindings,total,true);
    }
    bool fixed()const noexcept{return fixed_;}
    size_t triangleCount()const noexcept{return triangleCount_;}
    size_t prefixCount()const noexcept{return geometry_.triangles.size();}
    size_t terrainTriangleCount()const noexcept{return terrainCount_;}
    size_t logicalNodes()const noexcept{return geometry_.nodes.size();} // zero for fixed candidate
    size_t alphaBytes()const noexcept{return alphaBytes_;}
    size_t modelHeightBytes()const noexcept{return modelHeightBytes_;}
    size_t terrainHeightBytes()const noexcept{return terrainHeightBytes_;}
    size_t contrastBytes()const noexcept{return contrastBytes_;}
    uint32_t terrainDescriptor()const noexcept{return terrainDescriptor_;}
    std::span<const GiGpuBvhTri> triangles()const noexcept{return geometry_.triangles;}
    std::span<const GiGpuBvhNode> bvhNodes()const noexcept{return geometry_.nodes;}
    std::span<const GiGpuBvhNode> nodes()const noexcept{return nodes_;} // tail ONLY
    uint32_t payloadWord(size_t at)const noexcept{
        return !nodes_.empty()&&at<nodes_[0].meta[3]?nodes_[1+at/4u].meta[at%4u]:0u;
    }
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept{
        return fixed_&&prefix.size()==geometry_.triangles.size()&&
            (prefix.empty()||std::memcmp(prefix.data(),geometry_.triangles.data(),prefix.size_bytes())==0);
    }
private:
    LumaGpuTerrainReliefPacket()=default;
    static uint32_t bits(float v)noexcept{return std::bit_cast<uint32_t>(v);}
    static size_t byteWords(size_t n)noexcept{return (n+3u)/4u;}
    static uint32_t appendBytes(std::vector<uint32_t>& words,std::span<const uint8_t> bytes){
        const size_t start=words.size();
        words.resize(start+byteWords(bytes.size()),0u);
        for(size_t i=0;i<bytes.size();++i)
            words[start+i/4u]|=uint32_t(bytes[i])<<(8u*(i%4u));
        return uint32_t(start);
    }
    static bool finiteTriangle(const GiGpuBvhTri& t)noexcept{
        for(auto p:{t.a,t.b,t.c})
            if(!macro::rayGrainFinite({p.x,p.y,p.z})||
               std::max({std::abs(p.x),std::abs(p.y),std::abs(p.z)})>50000000.f||
               !std::isfinite(p.w))return false;
        return macro::rayGrainFinite({t.albedo.x,t.albedo.y,t.albedo.z})&&std::isfinite(t.albedo.w)&&
            t.albedo.x>=0&&t.albedo.y>=0&&t.albedo.z>=0&&
            t.albedo.x<=10000&&t.albedo.y<=10000&&t.albedo.z<=10000;
    }

    static std::optional<LumaGpuTerrainReliefPacket> buildImpl(
            gfx::Device& dev,const TerrainControlMacroRayVisibility& source,
            std::span<const GiGpuBvhTri> scenePrefix,std::span<const GiCpuAlphaTriangle> sceneCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const LumaGpuReliefBinding> bindings,size_t total,bool fixed){
        try{
            const size_t count=source.bvh_.triangles.size(),first=source.firstTerrain_;
            if(source.dev_!=&dev||!source.current()||!source.mask_||
               !source.owner_->ownsMasked(source.view_,*source.mask_)||!count||first>=count||
               count>total||total>GiGpuBvh::kMaxPagedTriangles||(!fixed&&total!=count)||
               source.sourceOrder_.size()!=count||scenePrefix.size()!=first||
               sceneCoverage.size()!=first||bindings.size()>GiCpuAlphaVisibility::kMaxReliefSources)return {};
            const auto checked=giValidateGpuBvh(source.bvh_,GiGpuBvh::kMaxPagedTriangles);
            if(!checked.valid||checked.referencedTriangles!=count)return {};
            const auto& material=*source.material_;
            const auto& u=material.uniforms;
            const auto& palette=material.atlas->window.source->palette();
            const auto resources=dev.textureResources();
            const auto resolved=resolveTerrainControlPalette(palette,material.assets->resolved,
                                                            material.assets->arrays,resources);
            if(!resolved||resolved->usedMask!=u.flags[1])return {};
            for(size_t i=0;i<kSlotCount;++i)if(resolved->slots[i].values!=u.palette[i])return {};
            const auto& publication=source.grain_->relief;
            if(publication&&(!publication->rayHeight||
               publication->rayHeight->device!=&dev||publication->rayHeight->texture!=publication->texture||
               !terrainMacroReliefPublicationMatches(publication,material.assets->macroPalette,material.assets->arrays,resources)))return {};
            const bool contrast=source.contrast_&&u.params[0]>0.f;
            if(contrast){
                const auto* height=terrainControlTextureResource(resources,material.assets->arrays.height);
                if(source.contrast_->materialAssets!=material.assets||
                   !validTerrainDisplacementAssets(*source.contrast_,palette,false)||
                   terrainControlMacroBlendExtent(*material.assets,resources)<=0.f||!height)return {};
                for(size_t i=0;i<kSlotCount;++i)if(palette[i]){
                    const auto& m=source.contrast_->slots[i].mips;
                    if(m.front().width!=uint32_t(height->width)||m.front().height!=uint32_t(height->height)||
                       m.size()!=size_t(height->mipLevels))return {};
                }
            }

            LumaGpuTerrainReliefPacket out;
            out.fixed_=fixed;out.triangleCount_=total;out.terrainCount_=count-first;
            if(fixed)out.geometry_.triangles.resize(count);
            else out.geometry_=source.bvh_;
            std::vector<GiCpuAlphaTriangle> coverage(total);
            std::vector<uint8_t> terrain(total,0),seen(count,0);
            for(size_t i=0;i<count;++i){
                const size_t original=source.sourceOrder_[i];
                if(original>=count||seen[original]++)return {};
                const auto& t=source.bvh_.triangles[i];
                if(!finiteTriangle(t))return {};
                const size_t at=fixed?original:i;
                if(fixed)out.geometry_.triangles[at]=t;
                if(original<first){
                    if(std::memcmp(&t,&scenePrefix[original],sizeof t)!=0)return {};
                    coverage[at]=sceneCoverage[original];
                }else terrain[at]=1; // local opaque placeholder only
            }
            // All ordinary model material rows retain the existing wire
            // format, including ALR2 descriptor offsets and alpha mip data.
            std::vector<macro::RayReliefSource> modelSources;
            modelSources.reserve(bindings.size());
            for(const auto& b:bindings){if(!b.receipt)return {};modelSources.push_back(b.receipt->source);}
            const auto alpha=GiCpuAlphaVisibility::validateCoverage(coverage,images,modelSources);
            if(!alpha||*alpha>kMaxImageBytes)return {};
            out.alphaBytes_=*alpha;
            std::vector<GiGpuBvhNode> old;
            size_t modelDecoded=0;
            if(bindings.empty()){
                for(size_t i=0;i<count;++i)
                    if(coverage[i].image==GiCpuAlphaTriangle::Grain&&
                       !macro::rayGrainChartValid(out.geometry_.triangles[i],coverage[i].uv,coverage[i].grain))return {};
                auto tail=LumaGpuAlphaPacket::packCoverage(coverage,images);
                if(!tail)return {};
                old=std::move(*tail);
            }else{
                auto tail=LumaGpuReliefPacket::pack(dev,coverage,images,modelSources,out.geometry_.triangles,bindings);
                if(!tail)return {};
                out.modelHeightBytes_=tail->heightBytes;old=std::move(tail->nodes);
                for(const auto& s:modelSources)modelDecoded+=s.tile->heights.size()*(sizeof(float)+sizeof(float3));
            }
            if(old.empty()||old[0].meta[1]!=total||old[0].meta[2]!=images.size()||
               (old[0].meta[0]!=(bindings.empty()?LumaGpuAlphaPacket::kMagic:LumaGpuReliefPacket::kMagic))||
               out.modelHeightBytes_>kMaxImageBytes-out.alphaBytes_||
               modelDecoded>GiCpuAlphaVisibility::kMaxReliefBytes||
               source.decodedBytes_>GiCpuAlphaVisibility::kMaxReliefBytes-modelDecoded)return {};
            // Model procedural rows are bounded by the legacy 8192 limit.
            // Terrain rows share ONE spatial field (not one chart per
            // triangle); their count is separately bounded by the total
            // 65536 BVH capacity. Trace work per candidate remains bounded.
            size_t remaining=kMaxImageBytes-out.alphaBytes_-out.modelHeightBytes_;
            const size_t side=size_t(u.control[2]);
            if(side<8||side>kTerrainControlMaxAtlasSide||source.words_.size()!=side*side||
               source.phase_.size()!=kSlotCount*kTerrainControlPhaseWidth||
               source.phase_.size()!=kPhaseCount*3u)return {};
            size_t added=kHeaderWords+source.words_.size()+kSlotCount*kSlotWords+kPhaseCount*kPhaseWords;
            for(size_t i=0;i<kSlotCount;++i){
                const auto& slot=source.slots_[i];
                if(!slot.tile)continue;
                if(!publication||!palette[i])return {};
                const auto& rg=publication->rayHeight->rg[i];
                const auto& tile=*slot.tile;
                const size_t texels=size_t(tile.width)*tile.height;
                if(tile.heights.size()!=texels||rg.size()!=texels*2u||rg.size()>remaining)return {};
                // The immutable CPU reference must still describe the
                // same exact signed upload that this packet will carry.
                for(size_t j=0;j<texels;++j){
                    const float bound=slot.profile.maxDisplacementMetres;
                    const float decoded=std::clamp(macro::decodeDerivedRelief(rg[j*2u],rg[j*2u+1u],bound),-bound,bound);
                    if(!std::isfinite(decoded)||decoded!=tile.heights[j])return {};
                }
                remaining-=rg.size();out.terrainHeightBytes_+=rg.size();added+=byteWords(rg.size());
                if(contrast){
                    const auto& m=source.contrast_->slots[i].mips;
                    added+=m.size()*kMipWords;
                    for(const auto& mip:m){
                        if(!mip.red||mip.red->size()!=size_t(mip.width)*mip.height||mip.red->size()>remaining)return {};
                        remaining-=mip.red->size();out.contrastBytes_+=mip.red->size();added+=byteWords(mip.red->size());
                    }
                }
            }
            const size_t reserve=fixed?2u*total+4096u+1u:source.bvh_.nodes.size();
            if(reserve>=kMaxPhysicalNodes)return {};
            const size_t maxWords=4u*(kMaxPhysicalNodes-reserve-1u),oldWords=old[0].meta[3];
            if(oldWords>maxWords||added>maxWords-oldWords||old.size()!=1u+(oldWords+3u)/4u)return {};

            std::vector<uint32_t> words(oldWords,0u);
            words.reserve(oldWords+added);
            for(size_t i=0;i<oldWords;++i)words[i]=old[1+i/4u].meta[i%4u];
            const size_t h=words.size();out.terrainDescriptor_=uint32_t(h);
            words.resize(h+kHeaderWords,0u);
            words[h+Version]=kSchema;words[h+ControlOffset]=uint32_t(words.size());
            words[h+ControlCount]=uint32_t(source.words_.size());words[h+ControlSide]=uint32_t(side);
            words[h+ControlX]=uint32_t(u.control[0]);words[h+ControlZ]=uint32_t(u.control[1]);
            words[h+SpacingCm]=uint32_t(u.control[3]);words[h+OriginCellX]=uint32_t(u.origin[0]);
            words[h+OriginCellZ]=uint32_t(u.origin[1]);words[h+OriginPhaseXcm]=uint32_t(u.origin[2]);
            words[h+OriginPhaseZcm]=uint32_t(u.origin[3]);words[h+OutsideWord]=u.flags[0];words[h+UsedMask]=u.flags[1];
            words[h+BlendStrength]=bits(u.params[0]);words[h+DetailCap]=material.macroDetailCap;
            words[h+HeaderFlags]=contrast?DirectContrast:0u;words[h+TerrainPadding]=bits(source.padding_);
            words.insert(words.end(),source.words_.begin(),source.words_.end());
            const size_t slots=words.size();
            words[h+SlotsOffset]=uint32_t(slots);words[h+SlotsCount]=uint32_t(kSlotCount);
            words[h+SlotsStride]=uint32_t(kSlotWords);words.resize(slots+kSlotCount*kSlotWords,0u);
            words[h+PhasesOffset]=uint32_t(words.size());words[h+PhasesCount]=uint32_t(kPhaseCount);
            words[h+PhasesStride]=uint32_t(kPhaseWords);
            // Match tex6's binary32 rows/phase. Recombine its split signed
            // patch parts using integer arithmetic, never a large float
            // multiply/add. Order: slot, rotation, scale.
            for(size_t i=0;i<kPhaseCount;++i){
                const auto& row=source.phase_[i*3u];
                const auto& ph=source.phase_[i*3u+1u];
                const auto& patch=source.phase_[i*3u+2u];
                for(float value:row)if(!std::isfinite(value))return {};
                for(size_t j=0;j<2;++j)if(!std::isfinite(ph[j])||ph[j]<0.f||ph[j]>=4.f)return {};
                std::array<int32_t,2> keys{};
                for(size_t j=0;j<2;++j){
                    if(!std::isfinite(patch[j])||!std::isfinite(patch[j+2u])||
                       std::abs(patch[j])>32768.f||std::abs(patch[j+2u])>=65536.f||
                       std::floor(patch[j])!=patch[j]||std::floor(patch[j+2u])!=patch[j+2u])return {};
                    const int64_t n=int64_t(patch[j])*65536+int64_t(patch[j+2u]);
                    if(n<INT32_MIN||n>INT32_MAX)return {};
                    keys[j]=int32_t(n);
                }
                words.insert(words.end(),{bits(row[0]),bits(row[1]),bits(row[2]),bits(row[3]),
                    bits(ph[0]),bits(ph[1]),uint32_t(keys[0]),uint32_t(keys[1])});
            }
            for(size_t i=0;i<kSlotCount;++i){
                const auto& slot=source.slots_[i];const auto& p=slot.profile;
                const size_t at=slots+i*kSlotWords;
                if(palette[i])words[at+SlotRepeatCm]=palette[i]->repeatCm;
                if(!slot.tile&&!slot.grain)continue;
                if(!palette[i]||!macro::validMaterialProfile(p))return {};
                uint32_t flags=(slot.tile?HasHeight:0u)|(slot.grain?HasGrain:0u)|
                               (slot.composite?Composite:0u);
                if(slot.composite&&(!slot.tile||!slot.grain))return {};
                words[at+SlotTileU]=bits(p.tileMetresU);words[at+SlotTileV]=bits(p.tileMetresV);
                words[at+SlotBound]=bits(p.maxDisplacementMetres);words[at+SlotDetail]=p.maxDetail;
                if(slot.tile){
                    const auto& tile=*slot.tile;const auto& rg=publication->rayHeight->rg[i];
                    if(tile.explicitHeight)flags|=AuthoredHeight;
                    words[at+SlotWidth]=tile.width;words[at+SlotHeight]=tile.height;
                    words[at+SlotHeightOffset]=appendBytes(words,rg);words[at+SlotHeightBytes]=uint32_t(rg.size());
                    words[at+SlotSlopeU]=bits(slot.slope[0]);words[at+SlotSlopeV]=bits(slot.slope[1]);
                    if(contrast){
                        flags|=HasContrast;const auto& mips=source.contrast_->slots[i].mips;
                        const size_t table=words.size();
                        words[at+SlotMipOffset]=uint32_t(table);words[at+SlotMipCount]=uint32_t(mips.size());
                        words.resize(table+mips.size()*kMipWords,0u);
                        for(size_t j=0;j<mips.size();++j){
                            const auto& mip=mips[j];const size_t row=table+j*kMipWords;
                            words[row+MipWidth]=mip.width;words[row+MipHeight]=mip.height;
                            words[row+MipDataOffset]=appendBytes(words,*mip.red);
                            words[row+MipByteCount]=uint32_t(mip.red->size());
                        }
                    }
                }
                if(slot.grain){
                    const auto& chart=source.grain_->uniforms.charts[i];
                    words[at+SlotSeed]=macro::appearanceSeed(p.grain.seed,0);
                    words[at+SlotCell]=bits(p.grain.cellMetres);words[at+SlotMinDiameter]=bits(p.grain.minDiameter);
                    words[at+SlotMaxDiameter]=bits(p.grain.maxDiameter);
                    words[at+SlotGrainHeight]=bits(std::min(p.grain.maxHeight,p.maxDisplacementMetres));
                    words[at+SlotAspect]=bits(p.grain.minAspect);words[at+SlotDensity]=bits(p.density);
                    words[at+SlotCellX]=chart.cell[0];words[at+SlotCellZ]=chart.cell[1];
                    words[at+SlotPhaseX]=bits(chart.phase[0]);words[at+SlotPhaseZ]=bits(chart.phase[1]);
                }
                words[at+SlotFlags]=flags;
            }
            for(size_t i=0;i<total;++i)if(terrain[i]){
                const size_t at=i*kTriangleWords;
                if(words[at]!=GiCpuAlphaTriangle::Opaque)return {};
                words[at]=kTerrainTag;words[at+7u]=uint32_t(h);
            }
            if(words.size()!=oldWords+added||!source.current()||
               !source.owner_->ownsMasked(source.view_,*source.mask_))return {};
            // Recheck borrowed live Model receipt state after all copies.
            for(const auto& b:bindings)
                if(!b.model||!b.material||!b.receipt||!b.receipt->current(dev,*b.model,*b.material))return {};
            out.nodes_.resize(1u+(words.size()+3u)/4u);
            out.nodes_[0].meta={kMagic,uint32_t(total),uint32_t(images.size()),uint32_t(words.size())};
            out.nodes_[0].lo.x=std::max(old[0].lo.x,source.padding_);
            for(size_t i=0;i<words.size();++i)out.nodes_[1+i/4u].meta[i%4u]=words[i];
            return out;
        }catch(const std::exception&){return {};}
    }

    bool fixed_=false;
    size_t triangleCount_=0,terrainCount_=0,alphaBytes_=0,modelHeightBytes_=0,terrainHeightBytes_=0,contrastBytes_=0;
    uint32_t terrainDescriptor_=0;
    GiGpuBvh geometry_;
    std::vector<GiGpuBvhNode> nodes_;
};
} // namespace aiverse::render
