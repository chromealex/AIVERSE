// CPU-certified immutable native alpha visibility packet. The original
// 48-byte Node and 64-byte Tri ABI and four Vulkan SSBO bindings survive.
// Payload lives in uint4 meta lanes of physical nodes AFTER the logical
// traversal prefix. No arbitrary float-bit storage or extra texture owner.
#pragma once
#include "GiCpuAlphaVisibility.h"
#include "GiGpuBvhValidator.h"
#include <bit>
#include <cstring>

namespace aiverse::render {
class LumaGpuAlphaFixedTail {
public:
    LumaGpuAlphaFixedTail(LumaGpuAlphaFixedTail&&)=default;
    LumaGpuAlphaFixedTail& operator=(LumaGpuAlphaFixedTail&&)=default;
    LumaGpuAlphaFixedTail(const LumaGpuAlphaFixedTail&)=delete;
    size_t prefixCount()const noexcept{return prefixCount_;}
    size_t triangleCount()const noexcept{return triangleCount_;}
    std::span<const GiGpuBvhNode> nodes()const noexcept{return nodes_;}
    // Grain charts were certified against the actual prefix coordinates,
    // not just a count. Recheck exact bytes before GPU refit publication.
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept{
        if(prefix.size()!=prefixCount_)return false;
        for(const auto& entry:grainPrefix_)
            if(entry.first>=prefix.size()||std::memcmp(&entry.second,&prefix[entry.first],sizeof(GiGpuBvhTri)))return false;
        return true;
    }
private:
    friend class LumaGpuAlphaPacket;
    LumaGpuAlphaFixedTail()=default;
    size_t prefixCount_=0,triangleCount_=0;
    std::vector<GiGpuBvhNode> nodes_;
    std::vector<std::pair<uint32_t,GiGpuBvhTri>> grainPrefix_;
};
class LumaGpuAlphaPacket {
public:
    LumaGpuAlphaPacket(LumaGpuAlphaPacket&&)=default;
    LumaGpuAlphaPacket& operator=(LumaGpuAlphaPacket&&)=default;
    LumaGpuAlphaPacket(const LumaGpuAlphaPacket&)=delete;
    LumaGpuAlphaPacket& operator=(const LumaGpuAlphaPacket&)=delete;
    static constexpr uint32_t kMagic=0x414c5048u; // ALPH
    static constexpr size_t kMaxAlphaBytes=16u*1024u*1024u;
    static constexpr size_t kMaxPhysicalNodes=2u*GiGpuBvh::kMaxPagedTriangles+4096u+
        1u+3u*GiGpuBvh::kMaxPagedTriangles+GiCpuAlphaVisibility::kMaxImages*16u+
        kMaxAlphaBytes/16u+2u*GiCpuAlphaVisibility::kMaxGrainTriangles+1u;
    static std::optional<LumaGpuAlphaPacket> build(const GiCpuAlphaVisibility& source){
        // CPU authored continuous/composite relief is NOT a native
        // alpha/grain packet. Until an exact height resource ABI and
        // native trace exist, refuse the entire publication.
        if(!source.reliefSources_.empty()||source.reliefCount_||
           !source.triangleCount()||source.alphaBytes_>kMaxAlphaBytes||
           !giValidateGpuBvh(source.bvh_,GiGpuBvh::kMaxPagedTriangles).valid||
           source.coverage_.size()!=source.bvh_.triangles.size())return {};
        LumaGpuAlphaPacket result;
        result.bvh_=source.bvh_; // owned snapshot; no dangling borrowed packet
        auto tail=packCoverage(source.coverage_,source.images_);
        if(!tail||tail->size()>kMaxPhysicalNodes-source.bvh_.nodes.size())return {};
        result.tail_=std::move(*tail);
        return result;
    }
    // Fixed GPU refit order is exactly CPU prefix, override ranges,
    // cluster reservations (including empty slots), then pose batches.
    static std::optional<LumaGpuAlphaFixedTail> buildFixed(
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,size_t total,
            std::span<const GiGpuBvhTri> prefixGeometry={}){
        if(!total||total>GiGpuBvh::kMaxPagedTriangles||prefixCoverage.size()>total||
           (!prefixGeometry.empty()&&prefixGeometry.size()!=prefixCoverage.size()))return {};
        LumaGpuAlphaFixedTail result;
        for(size_t i=0;i<prefixCoverage.size();++i){
            const auto& c=prefixCoverage[i];
            if(c.image==GiCpuAlphaTriangle::Relief)return {};
            if(c.image!=GiCpuAlphaTriangle::Grain)continue;
            if(result.grainPrefix_.size()>=GiCpuAlphaVisibility::kMaxGrainTriangles||
               prefixGeometry.size()!=prefixCoverage.size()||
               !macro::rayGrainChartValid(prefixGeometry[i],c.uv,c.grain))return {};
            result.grainPrefix_.emplace_back(uint32_t(i),prefixGeometry[i]);
        }
        std::vector<GiCpuAlphaTriangle> all(total);
        std::copy(prefixCoverage.begin(),prefixCoverage.end(),all.begin());
        auto nodes=packCoverage(all,images);
        if(!nodes)return {};
        result.prefixCount_=prefixCoverage.size();result.triangleCount_=total;result.nodes_=std::move(*nodes);
        return result;
    }
    size_t logicalNodes()const noexcept{return bvh_.nodes.size();}
    size_t physicalNodes()const noexcept{return logicalNodes()+tail_.size();}
    size_t triangleCount()const noexcept{return bvh_.triangles.size();}
    uint32_t payloadWord(size_t index)const{return !tail_.empty()&&index<tail_[0].meta[3]?tail_[1+index/4].meta[index%4]:0u;}
private:
    friend class LumaWeavePagedGeometryUpload;
    friend class LumaGpuReliefPacket; // reuse validated legacy sidecar layout for staged ALR2
    friend class LumaGpuTerrainReliefPacket;
    LumaGpuAlphaPacket()=default;
    static std::optional<std::vector<GiGpuBvhNode>> packCoverage(
            std::span<const GiCpuAlphaTriangle> coverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> imageSources){
        const auto bytes=GiCpuAlphaVisibility::validateCoverage(coverage,imageSources);
        if(!bytes||*bytes>kMaxAlphaBytes)return {};
        const auto n=coverage.size(),images=imageSources.size();
        std::vector<uint32_t> words(n*12u+images*4u,0u);
        const auto bits=[](float f){return std::bit_cast<uint32_t>(f);};
        float padding=0.f;
        for(size_t i=0;i<n;++i){
            const auto& c=coverage[i];const size_t at=i*12u;
            words[at]=c.image;
            if(c.image==GiCpuAlphaTriangle::Opaque)continue;
            for(size_t j=0;j<3;++j){
                words[at+1+j*2]=bits(c.uv[j].x);words[at+2+j*2]=bits(c.uv[j].y);
                if(c.image!=GiCpuAlphaTriangle::Grain)words[at+7+j]=bits(c.vertexAlpha[j]);
            }
            if(c.image==GiCpuAlphaTriangle::Grain){
                const auto& g=c.grain.grain;
                words[at+7]=uint32_t(words.size()); // relative descriptor offset
                words.insert(words.end(),{macro::appearanceSeed(g.seed,0),bits(g.cellMetres),
                    bits(g.minDiameter),bits(g.maxDiameter),bits(g.maxHeight),bits(g.minAspect),
                    bits(c.grain.density),0u});
                padding=std::max(padding,macro::rayGrainPadding(c.grain));
            }else{
                words[at+10]=bits(c.baseAlpha);words[at+11]=bits(c.cutoff);
            }
        }
        // Descriptors contain relative WORD offsets, never byte pointers.
        for(size_t i=0;i<images;++i){
            const auto& im=*imageSources[i];const size_t desc=n*12u+i*4u;
            const size_t levels=words.size();
            words[desc]=uint32_t(levels);words[desc+1]=uint32_t(im.levels.size());
            words[desc+2]=uint32_t(im.filter)|(im.repeatU?4u:0u)|(im.repeatV?8u:0u);
            words.resize(levels+im.levels.size()*4u,0u);
            for(size_t j=0;j<im.levels.size();++j){
                const auto& mip=im.levels[j];const size_t at=levels+j*4u;
                words[at]=mip.width;words[at+1]=mip.height;words[at+2]=uint32_t(words.size());
                const size_t start=words.size();words.resize(start+(mip.alpha.size()+3u)/4u,0u);
                for(size_t k=0;k<mip.alpha.size();++k)words[start+k/4u]|=uint32_t(mip.alpha[k])<<(8u*(k%4u));
            }
        }
        const size_t tailCount=1u+(words.size()+3u)/4u;
        if(tailCount>kMaxPhysicalNodes)return {};
        std::vector<GiGpuBvhNode> tail(tailCount);
        tail[0].meta={kMagic,uint32_t(n),uint32_t(images),uint32_t(words.size())};
        tail[0].lo.x=padding; // service record, never a traversed BVH node
        for(size_t i=0;i<words.size();++i)tail[1+i/4u].meta[i%4u]=words[i];
        return tail;
    }
    GiGpuBvh bvh_;
    std::vector<GiGpuBvhNode> tail_;
};
} // namespace aiverse::render
