// CPU-certified immutable native alpha visibility packet. The original
// 48-byte Node and 64-byte Tri ABI and four Vulkan SSBO bindings survive.
// Payload lives in uint4 meta lanes of physical nodes AFTER the logical
// traversal prefix. No arbitrary float-bit storage or extra texture owner.
#pragma once
#include "GiCpuAlphaVisibility.h"
#include "GiGpuBvhValidator.h"
#include <bit>

namespace aiverse::render {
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
        kMaxAlphaBytes/16u;
    static std::optional<LumaGpuAlphaPacket> build(const GiCpuAlphaVisibility& source){
        if(!source.triangleCount()||source.alphaBytes_>kMaxAlphaBytes||
           !giValidateGpuBvh(source.bvh_,GiGpuBvh::kMaxPagedTriangles).valid||
           source.coverage_.size()!=source.bvh_.triangles.size())return {};
        LumaGpuAlphaPacket result;
        result.bvh_=source.bvh_; // owned snapshot; no dangling borrowed packet
        const auto n=source.coverage_.size(),images=source.images_.size();
        std::vector<uint32_t> words(n*12u+images*4u,0u);
        const auto bits=[](float f){return std::bit_cast<uint32_t>(f);};
        for(size_t i=0;i<n;++i){
            const auto& c=source.coverage_[i];const size_t at=i*12u;
            words[at]=c.image;
            if(c.image==GiCpuAlphaTriangle::Opaque)continue;
            for(size_t j=0;j<3;++j){
                words[at+1+j*2]=bits(c.uv[j].x);words[at+2+j*2]=bits(c.uv[j].y);
                words[at+7+j]=bits(c.vertexAlpha[j]);
            }
            words[at+10]=bits(c.baseAlpha);words[at+11]=bits(c.cutoff);
        }
        // Descriptors contain relative WORD offsets, never byte pointers.
        for(size_t i=0;i<images;++i){
            const auto& im=*source.images_[i];const size_t desc=n*12u+i*4u;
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
        if(tailCount>kMaxPhysicalNodes-source.bvh_.nodes.size())return {};
        result.tail_.resize(tailCount);
        result.tail_[0].meta={kMagic,uint32_t(n),uint32_t(images),uint32_t(words.size())};
        for(size_t i=0;i<words.size();++i)result.tail_[1+i/4u].meta[i%4u]=words[i];
        return result;
    }
    size_t logicalNodes()const noexcept{return bvh_.nodes.size();}
    size_t physicalNodes()const noexcept{return logicalNodes()+tail_.size();}
    size_t triangleCount()const noexcept{return bvh_.triangles.size();}
    uint32_t payloadWord(size_t index)const{return !tail_.empty()&&index<tail_[0].meta[3]?tail_[1+index/4].meta[index%4]:0u;}
private:
    friend class LumaWeavePagedGeometryUpload;
    LumaGpuAlphaPacket()=default;
    GiGpuBvh bvh_;
    std::vector<GiGpuBvhNode> tail_;
};
} // namespace aiverse::render
