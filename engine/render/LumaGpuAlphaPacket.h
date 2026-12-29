// CPU-certified immutable native alpha visibility packet. The original
// 48-byte Node and 64-byte Tri ABI and four Vulkan SSBO bindings survive.
// Payload lives in uint4 meta lanes of physical nodes AFTER the logical
// traversal prefix. No arbitrary float-bit storage or extra texture owner.
#pragma once
#include "GiCpuAlphaVisibility.h"

namespace nemi::render {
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
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept;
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
    static std::optional<LumaGpuAlphaPacket> build(const GiCpuAlphaVisibility& source);
    // Fixed GPU refit order is exactly CPU prefix, override ranges,
    // cluster reservations (including empty slots), then pose batches.
    static std::optional<LumaGpuAlphaFixedTail> buildFixed(
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,size_t total,
            std::span<const GiGpuBvhTri> prefixGeometry={});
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
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> imageSources);
    GiGpuBvh bvh_;
    std::vector<GiGpuBvhNode> tail_;
};
} // namespace nemi::render
