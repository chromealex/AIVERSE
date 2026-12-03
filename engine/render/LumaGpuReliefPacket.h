// ALR2 wire format for native continuous/composite MACRO visibility.
// Sorted and fixed-refit ALR2 have explicit Metal/Vulkan checked
// consumers. ALPH stays separate.
// Original GiGpuBvhTri/Node ABI is unchanged.
#pragma once
#include "LumaGpuAlphaPacket.h"
#include "GiGpuCasterStatus.h"
#include "MacroUploadedRelief.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

namespace aiverse::render {

// Borrowed only for synchronous construction at the actual owner barrier.
// The later native admission must recheck these live material receipts.
// Never retain a raw Model/Material pointer in the GPU-ready byte payload.
struct LumaGpuReliefBinding {
    const Model* model=nullptr;
    const Material* material=nullptr;
    const macro::CheckedUploadedMacroRelief* receipt=nullptr;
};

class LumaGpuReliefFixedTail {
public:
    LumaGpuReliefFixedTail(LumaGpuReliefFixedTail&&)=default;
    LumaGpuReliefFixedTail& operator=(LumaGpuReliefFixedTail&&)=default;
    LumaGpuReliefFixedTail(const LumaGpuReliefFixedTail&)=delete;
    size_t prefixCount()const noexcept{return prefixCount_;}
    size_t triangleCount()const noexcept{return triangleCount_;}
    std::span<const GiGpuBvhNode> nodes()const noexcept{return nodes_;}
    size_t heightBytes()const noexcept{return heightBytes_;}
    uint32_t payloadWord(size_t index)const noexcept{
        return !nodes_.empty()&&index<nodes_[0].meta[3]?nodes_[1+index/4].meta[index%4]:0u;
    }
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept{
        return prefix.size()==prefixCount_&&prefix.size()==prefix_.size()&&
            (prefix.empty()||std::memcmp(prefix.data(),prefix_.data(),prefix.size_bytes())==0);
    }
    // A diagnostic tail built without an explicit scene/revision is
    // inspectable, not encodable. The owner rebuilds a stamped tail from
    // live receipts in the same synchronous publication call.
    bool current(const gfx::Device& dev,uint64_t scene,uint64_t revision)const noexcept{
        return device_==&dev&&stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision);
    }
private:
    friend class LumaGpuReliefPacket;
    LumaGpuReliefFixedTail()=default;
    size_t prefixCount_=0,triangleCount_=0,heightBytes_=0;
    std::vector<GiGpuBvhNode> nodes_;
    std::vector<GiGpuBvhTri> prefix_; // at most 65536 triangles; exact fixed-order CPU receipt
    const gfx::Device* device_=nullptr;
    GiGpuCasterFrameStamp stamp_{};
};

class LumaGpuReliefPacket {
public:
    LumaGpuReliefPacket(LumaGpuReliefPacket&&)=default;
    LumaGpuReliefPacket& operator=(LumaGpuReliefPacket&&)=default;
    LumaGpuReliefPacket(const LumaGpuReliefPacket&)=delete;
    LumaGpuReliefPacket& operator=(const LumaGpuReliefPacket&)=delete;

    static constexpr uint32_t kMagic=0x414c5232u; // ALR2; never ALPH
    static constexpr size_t kDescriptorWords=16;
    static constexpr size_t kMaxImageBytes=LumaGpuAlphaPacket::kMaxAlphaBytes;
    static constexpr size_t kMaxPhysicalNodes=LumaGpuAlphaPacket::kMaxPhysicalNodes;
    // Keep the 12-word triangle and existing alpha/grain descriptor ABI.
    // Relief tag (0xfffffffd), six normalized chart UV words, then a
    // relative descriptor offset at word 7; words 8..11 are reserved zero.
    // One descriptor per source, shared across every referencing triangle:
    enum DescriptorWord : size_t {
        Encoding=0,Width,Height,DataOffset,TileU,TileV,Bound,Mode,
        Seed,Cell,MinDiameter,MaxDiameter,GrainHeight,MinAspect,Density,ByteCount
    };
    static_assert(ByteCount+1==kDescriptorWords);
    // Encoding: 0=R UNORM8, 1=interleaved high/low signed RG16.
    // Mode: 0=continuous, 1=anchored composite. Raw bytes packed low byte
    // first in each uint word, independently of host endianness.
    static std::optional<LumaGpuReliefPacket> build(const gfx::Device& dev,
            const GiCpuAlphaVisibility& source,std::span<const LumaGpuReliefBinding> bindings){
        if(!source.reliefCount_||source.reliefSources_.size()!=bindings.size()||
           source.coverage_.size()!=source.bvh_.triangles.size()||
           !giValidateGpuBvh(source.bvh_,GiGpuBvh::kMaxPagedTriangles).valid)return {};
        auto tail=pack(dev,source.coverage_,source.images_,source.reliefSources_,
                       source.bvh_.triangles,bindings);
        if(!tail||tail->nodes.size()>kMaxPhysicalNodes-source.bvh_.nodes.size())return {};
        LumaGpuReliefPacket result;
        result.bvh_=source.bvh_;
        result.nodes_=std::move(tail->nodes);result.heightBytes_=tail->heightBytes;
        return result;
    }

    // Fixed order: exact retained CPU prefix, then opaque GPU-only
    // override / STRATA / RtDeform reservations (including empty slots).
    // No CPU relief source is ever attached to an unknown GPU vertex.
    static std::optional<LumaGpuReliefFixedTail> buildFixed(const gfx::Device& dev,
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,size_t total,
            std::span<const GiGpuBvhTri> prefixGeometry,
            std::span<const LumaGpuReliefBinding> bindings,
            uint64_t sceneToken=0,uint64_t revision=0){
        const GiGpuCasterFrameStamp stamp{dev.frameSerial(),dev.gpuSubmissionFence(),sceneToken,revision};
        if(bool(sceneToken)!=bool(revision)||(sceneToken&&!stamp.valid())||
           !total||total>GiGpuBvh::kMaxPagedTriangles||
           prefixCoverage.size()>total||prefixGeometry.size()!=prefixCoverage.size()||
           bindings.empty()||bindings.size()>GiCpuAlphaVisibility::kMaxReliefSources)return {};
        std::vector<macro::RayReliefSource> sources;
        sources.reserve(bindings.size());
        for(const auto& b:bindings){
            if(!b.receipt)return {};
            sources.push_back(b.receipt->source);
        }
        // Pack coverage for all physical triangle slots; only the real
        // prefix is inspected and recorded against its exact positions.
        std::vector<GiCpuAlphaTriangle> all(total);
        std::copy(prefixCoverage.begin(),prefixCoverage.end(),all.begin());
        auto tail=pack(dev,all,images,sources,prefixGeometry,bindings);
        if(!tail)return {};
        // Reserve worst-case logical refit topology plus one service node
        // for the Vulkan status mirror. Actual native publication remains
        // separately responsible for its exact logical node count.
        if(tail->nodes.size()>kMaxPhysicalNodes-(2u*total+4096u+1u))return {};
        LumaGpuReliefFixedTail result;
        result.prefixCount_=prefixGeometry.size();result.triangleCount_=total;
        result.nodes_=std::move(tail->nodes);result.heightBytes_=tail->heightBytes;
        result.prefix_.assign(prefixGeometry.begin(),prefixGeometry.end());
        if(stamp.valid()){
            if(!stamp.matches(dev.frameSerial(),dev.gpuSubmissionFence(),sceneToken,revision))return {};
            result.device_=&dev;result.stamp_=stamp;
        }
        return result;
    }
    size_t logicalNodes()const noexcept{return bvh_.nodes.size();}
    size_t physicalNodes()const noexcept{return logicalNodes()+nodes_.size();}
    size_t triangleCount()const noexcept{return bvh_.triangles.size();}
    size_t heightBytes()const noexcept{return heightBytes_;}
    std::span<const GiGpuBvhNode> nodes()const noexcept{return nodes_;} // tail only
    std::span<const GiGpuBvhTri> triangles()const noexcept{return bvh_.triangles;}
    uint32_t payloadWord(size_t index)const noexcept{
        return !nodes_.empty()&&index<nodes_[0].meta[3]?nodes_[1+index/4].meta[index%4]:0u;
    }
private:
    friend class LumaWeavePagedGeometryUpload;
    friend class LumaGpuTerrainReliefPacket; // staged versioned terrain extension
    LumaGpuReliefPacket()=default;
    struct PackedTail {
        std::vector<GiGpuBvhNode> nodes;
        size_t heightBytes=0;
    };
    static bool sourceMatches(const gfx::Device& dev,const macro::RayReliefSource& src,
            const LumaGpuReliefBinding& b){
        if(!b.model||!b.material||!b.receipt||
           !b.receipt->current(dev,*b.model,*b.material)||
           !macro::sameUploadedReliefProfile(src.material,b.receipt->source.material)||
           src.mode!=b.receipt->source.mode||src.tile!=b.receipt->source.tile||
           !macro::validRayReliefSource(src))return false;
        const auto& g=*b.receipt->generation;
        const auto& tile=*src.tile;
        if(tile.width!=g.width||tile.height!=g.height)return false;
        // A public CPU reference tile is not by itself a native proof.
        // Compare every decoded height to the exact retained upload bytes;
        // do not accept even a valid but unrelated authored CPU tile.
        for(size_t i=0;i<tile.heights.size();++i)
            if(tile.heights[i]!=macro::uploadedMacroHeightTexel(g,i,src.material.maxDisplacementMetres))
                return false;
        return true;
    }

    static std::optional<PackedTail> pack(const gfx::Device& dev,
            std::span<const GiCpuAlphaTriangle> coverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const macro::RayReliefSource> sources,
            std::span<const GiGpuBvhTri> geometry,
            std::span<const LumaGpuReliefBinding> bindings){
        if(geometry.size()>coverage.size()||sources.empty()||sources.size()!=bindings.size()||
           sources.size()>GiCpuAlphaVisibility::kMaxReliefSources)return {};
        const auto alphaBytes=GiCpuAlphaVisibility::validateCoverage(coverage,images,sources);
        if(!alphaBytes||*alphaBytes>kMaxImageBytes)return {};
        size_t heightBytes=0,decodedBytes=0;
        for(size_t i=0;i<sources.size();++i){
            if(!sourceMatches(dev,sources[i],bindings[i]))return {};
            const size_t n=bindings[i].receipt->generation->channels.size();
            const size_t decoded=sources[i].tile->heights.size()*(sizeof(float)+sizeof(float3));
            if(n>kMaxImageBytes-*alphaBytes-heightBytes||
               decoded>GiCpuAlphaVisibility::kMaxReliefBytes-decodedBytes||
               decoded>GiCpuAlphaVisibility::kMaxAlphaBytes-*alphaBytes-decodedBytes)return {};
            heightBytes+=n;decodedBytes+=decoded;
        }
        std::vector<uint8_t> used(sources.size(),0);
        std::vector<GiCpuAlphaTriangle> legacy(coverage.begin(),coverage.end());
        float reliefPadding=0.f;
        size_t reliefCount=0;
        for(size_t i=0;i<coverage.size();++i){
            const auto& c=coverage[i];
            if(i>=geometry.size()&&c.image!=GiCpuAlphaTriangle::Opaque)return {};
            if(c.image==GiCpuAlphaTriangle::Grain&&
               !macro::rayGrainChartValid(geometry[i],c.uv,c.grain))return {};
            if(c.image!=GiCpuAlphaTriangle::Relief)continue;
            const auto& src=sources[c.reliefSource];
            if(!macro::rayReliefChartValid(geometry[i],c.uv,src))return {};
            for(const auto& p:{geometry[i].a,geometry[i].b,geometry[i].c})
                if(!macro::rayGrainFinite({p.x,p.y,p.z})||
                   std::max({std::abs(p.x),std::abs(p.y),std::abs(p.z)})>50000000.f)return {};
            used[c.reliefSource]=1;++reliefCount;
            reliefPadding=std::max(reliefPadding,macro::rayReliefPadding(src));
            legacy[i]=GiCpuAlphaTriangle{}; // placeholder only within local serialization
        }
        if(!reliefCount||std::find(used.begin(),used.end(),uint8_t(0))!=used.end())return {};
        // Reuse the exact existing ALPH alpha/grain serializer. The final
        // candidate is a different wire format, with every relief row
        // replaced before it can escape. Existing alpha offsets stay valid.
        auto old=LumaGpuAlphaPacket::packCoverage(legacy,images);
        if(!old||old->empty())return {};
        const size_t oldWords=(*old)[0].meta[3];
        size_t addedWords=sources.size()*kDescriptorWords;
        for(const auto& b:bindings)addedWords+=(b.receipt->generation->channels.size()+3u)/4u;
        if(oldWords>4u*(kMaxPhysicalNodes-1u)||
           addedWords>4u*(kMaxPhysicalNodes-1u)-oldWords)return {};
        std::vector<uint32_t> words(oldWords,0u);
        words.reserve(oldWords+addedWords);
        for(size_t i=0;i<oldWords;++i)words[i]=(*old)[1+i/4u].meta[i%4u];
        const auto bits=[](float f){return std::bit_cast<uint32_t>(f);};
        std::vector<uint32_t> descriptors(sources.size());
        for(size_t i=0;i<sources.size();++i){
            const auto& src=sources[i];const auto& p=src.material;
            const auto& gen=*bindings[i].receipt->generation;
            const size_t at=words.size();descriptors[i]=uint32_t(at);
            words.resize(at+kDescriptorWords,0u);
            words[at+Encoding]=gen.encoding==UploadedMacroHeightEncoding::SignedRG16?1u:0u;
            words[at+Width]=gen.width;words[at+Height]=gen.height;
            words[at+DataOffset]=uint32_t(words.size());
            words[at+TileU]=bits(p.tileMetresU);words[at+TileV]=bits(p.tileMetresV);
            words[at+Bound]=bits(p.maxDisplacementMetres);
            if(src.mode==macro::RayReliefMode::Composite){
                words[at+Mode]=1u;words[at+Seed]=macro::appearanceSeed(p.grain.seed,0);
                words[at+Cell]=bits(p.grain.cellMetres);words[at+MinDiameter]=bits(p.grain.minDiameter);
                words[at+MaxDiameter]=bits(p.grain.maxDiameter);words[at+GrainHeight]=bits(p.grain.maxHeight);
                words[at+MinAspect]=bits(p.grain.minAspect);words[at+Density]=bits(p.density);
            }
            words[at+ByteCount]=uint32_t(gen.channels.size());
            const size_t start=words.size();words.resize(start+(gen.channels.size()+3u)/4u,0u);
            for(size_t j=0;j<gen.channels.size();++j)
                words[start+j/4u]|=uint32_t(gen.channels[j])<<(8u*(j%4u));
        }
        for(size_t i=0;i<coverage.size();++i){
            const auto& c=coverage[i];if(c.image!=GiCpuAlphaTriangle::Relief)continue;
            const size_t at=i*12u;words[at]=GiCpuAlphaTriangle::Relief;
            for(size_t j=0;j<3;++j){
                words[at+1+j*2]=bits(c.uv[j].x);words[at+2+j*2]=bits(c.uv[j].y);
            }
            words[at+7]=descriptors[c.reliefSource];
        }
        if(words.size()!=oldWords+addedWords)return {};
        PackedTail result;result.heightBytes=heightBytes;
        result.nodes.resize(1u+(words.size()+3u)/4u);
        result.nodes[0].meta={kMagic,uint32_t(coverage.size()),uint32_t(images.size()),uint32_t(words.size())};
        result.nodes[0].lo.x=std::max((*old)[0].lo.x,reliefPadding);
        for(size_t i=0;i<words.size();++i)result.nodes[1+i/4u].meta[i%4u]=words[i];
        return result;
    }
    GiGpuBvh bvh_;
    std::vector<GiGpuBvhNode> nodes_;
    size_t heightBytes_=0;
};
} // namespace aiverse::render
