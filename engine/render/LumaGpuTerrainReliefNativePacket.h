// Checked synchronous ALR3 candidate, separate from the inspectable wire
// packet. Keep the Luma/refit core independent of terrain renderer headers.
// Only the exact source builder can construct this type. Do not retain it
// past the owner publication barrier: its proof borrows live scene owners.
#pragma once
#include "GiGpuBvh.h"
#include "GiGpuCasterStatus.h"
#include "LumaTerrainReliefWire.h"
#include "../gfx/Gfx.h"
#include <cstring>
#include <functional>
#include <span>

namespace aiverse::render {
class LumaGpuTerrainReliefNativePacket final {
public:
    LumaGpuTerrainReliefNativePacket(LumaGpuTerrainReliefNativePacket&&)=default;
    LumaGpuTerrainReliefNativePacket& operator=(LumaGpuTerrainReliefNativePacket&&)=default;
    LumaGpuTerrainReliefNativePacket(const LumaGpuTerrainReliefNativePacket&)=delete;
    LumaGpuTerrainReliefNativePacket& operator=(const LumaGpuTerrainReliefNativePacket&)=delete;
    bool fixed()const noexcept{return fixed_;}
    size_t triangleCount()const noexcept{return count_;}
    size_t logicalNodes()const noexcept{return geometry_.nodes.size();}
    std::span<const GiGpuBvhTri> triangles()const noexcept{return geometry_.triangles;}
    std::span<const GiGpuBvhNode> nodes()const noexcept{return nodes_;}
    bool matchesPrefix(std::span<const GiGpuBvhTri> prefix)const noexcept{
        return fixed_&&prefix.size()==geometry_.triangles.size()&&
            (prefix.empty()||std::memcmp(prefix.data(),geometry_.triangles.data(),prefix.size_bytes())==0);
    }
    bool current(const gfx::Device& dev,uint64_t scene,uint64_t revision)const noexcept{
        try{
            return device_==&dev&&dev.gpuHealthy()&&
                stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision)&&
                !geometry_.triangles.empty()&&count_>=geometry_.triangles.size()&&
                !nodes_.empty()&&nodes_[0].meta[0]==LumaTerrainReliefWire::kMagic&&
                nodes_[0].meta[1]==count_&&nodes_.size()==1u+(size_t(nodes_[0].meta[3])+3u)/4u&&
                proof_&&proof_();
        }catch(...){return false;}
    }
private:
    friend class LumaGpuTerrainReliefPacket;
    friend class LumaWeavePagedGeometryUpload;
    LumaGpuTerrainReliefNativePacket()=default;
    bool fixed_=false;
    size_t count_=0;
    GiGpuBvh geometry_;
    std::vector<GiGpuBvhNode> nodes_;
    const gfx::Device* device_=nullptr;
    GiGpuCasterFrameStamp stamp_{};
    std::function<bool()> proof_; // synchronous owner/receipt recheck only; never uploaded
};
} // namespace aiverse::render
