// ALR2 wire format for native continuous/composite MACRO visibility.
// Sorted and fixed-refit ALR2 have explicit Metal/Vulkan checked
// consumers. ALPH stays separate.
// Original GiGpuBvhTri/Node ABI is unchanged.
#pragma once
#include "LumaGpuAlphaPacket.h"
#include "GiGpuCasterStatus.h"
#include "MacroUploadedRelief.h"
#include <array>

namespace nemi::render {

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
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept;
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
            const GiCpuAlphaVisibility& source,std::span<const LumaGpuReliefBinding> bindings);
    // Fixed order: exact retained CPU prefix, then opaque GPU-only
    // override / STRATA / RtDeform reservations (including empty slots).
    // No CPU relief source is ever attached to an unknown GPU vertex.
    static std::optional<LumaGpuReliefFixedTail> buildFixed(const gfx::Device& dev,
            std::span<const GiCpuAlphaTriangle> prefixCoverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,size_t total,
            std::span<const GiGpuBvhTri> prefixGeometry,
            std::span<const LumaGpuReliefBinding> bindings,
            uint64_t sceneToken=0,uint64_t revision=0);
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
            const LumaGpuReliefBinding& b);
    static std::optional<PackedTail> pack(const gfx::Device& dev,
            std::span<const GiCpuAlphaTriangle> coverage,
            std::span<const std::shared_ptr<const GiCpuAlphaImage>> images,
            std::span<const macro::RayReliefSource> sources,
            std::span<const GiGpuBvhTri> geometry,
            std::span<const LumaGpuReliefBinding> bindings);
    GiGpuBvh bvh_;
    std::vector<GiGpuBvhNode> nodes_;
    size_t heightBytes_=0;
};
} // namespace nemi::render
