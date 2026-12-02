// Generic checked GPU-deformed primitive packet for the mixed visibility BVH.
// Only the existing RtDeform adapter mints it. No arbitrary host encoder, no
// hardware RT dependency in Luma, no second animation/mesh owner.
#pragma once
#include "GiGpuCasterStatus.h"
#include "GiGpuBvh.h"
#include "../gfx/Gfx.h"
#include <array>
#include <functional>
#include <memory>

namespace aiverse::render {
class RtDeformCasterPrimitive;
inline bool giGpuDeformedCasterBackendSupported(const gfx::Device& dev){
    const auto b=dev.info().backend;
    return b==gfx::Backend::Metal||(b==gfx::Backend::Vulkan&&dev.supportsComputeGeometryRead());
}
inline constexpr size_t kGiGpuDeformedCasterMaxBatches=1024;
inline constexpr size_t kGiGpuDeformedCasterMaxVertices=1048576; // dispatched vertices per candidate

class GiGpuDeformedCasterBatch {
public:
    bool valid()const noexcept{
        return stamp_.valid()&&ownerIdentity_&&captureIdentity_&&triangles_&&vertices_&&
               triangles_<=GiGpuBvh::kMaxPagedTriangles&&vertices_<=kGiGpuDeformedCasterMaxVertices&&
               sources_[0].valid()&&sources_[1].valid()&&sources_[2].valid()&&
               bool(current_)&&bool(ownerUses_)&&bool(encode_);
    }
    uint32_t triangleCount()const noexcept{return triangles_;}
    uint32_t vertexCount()const noexcept{return vertices_;}
    const void* ownerIdentity()const noexcept{return ownerIdentity_;}
    bool sameCapture(const GiGpuDeformedCasterBatch& b)const noexcept{
        return captureIdentity_&&captureIdentity_==b.captureIdentity_;
    }
    const std::array<gfx::BufferHandle,3>& sourceBuffers()const noexcept{return sources_;}
    bool sourceUses(gfx::BufferHandle h)const noexcept{
        return h.valid()&&(h==sources_[0]||h==sources_[1]||h==sources_[2]);
    }
    bool ownerUses(gfx::BufferHandle h)const{
        return h.valid()&&ownerUses_&&ownerUses_(h);
    }
    bool current(const gfx::Device& dev,uint64_t scene,uint64_t revision)const{
        if(!valid()||!giGpuDeformedCasterBackendSupported(dev)||!dev.gpuHealthy()||
           !stamp_.matches(dev.frameSerial(),dev.gpuSubmissionFence(),scene,revision)||
           !current_(dev,scene,revision))return false;
        for(auto h:sources_)if(ownerUses(h))return false;
        return true;
    }
    // Consume this primitive's posed vertices immediately, using the existing
    // producer-owned indexed expansion pipeline. The whole candidate owns
    // status and the inactive triangle destination. No completion bit here.
    bool encodeGpu(gfx::Device& dev,gfx::ComputeHandle expand,uint64_t scene,uint64_t revision,
                     gfx::BufferHandle triangles,gfx::BufferHandle status,
                     uint32_t firstTriangle,uint32_t totalTriangles)const{
        if(!current(dev,scene,revision)||!dev.canUpdateSharedBuffers()||!expand.valid()||
           !triangles.valid()||!status.valid()||triangles==status||
           sourceUses(triangles)||sourceUses(status)||ownerUses(triangles)||ownerUses(status)||
           !totalTriangles||totalTriangles>GiGpuBvh::kMaxPagedTriangles||
           firstTriangle>totalTriangles||triangles_>totalTriangles-firstTriangle)return false;
        return encode_(dev,expand,scene,revision,triangles,status,firstTriangle,totalTriangles);
    }
    bool encodeMetal(gfx::Device& dev,gfx::ComputeHandle expand,uint64_t scene,uint64_t revision,
                     gfx::BufferHandle triangles,gfx::BufferHandle status,
                     uint32_t firstTriangle,uint32_t totalTriangles)const{
        return dev.info().backend==gfx::Backend::Metal&&encodeGpu(dev,expand,scene,revision,
                                      triangles,status,firstTriangle,totalTriangles);
    }
private:
    friend class RtDeformCasterPrimitive;
    GiGpuCasterFrameStamp stamp_{};
    const void* ownerIdentity_=nullptr; // borrowed; host holds it through submission
    std::shared_ptr<const void> captureIdentity_; // copies identify the same captured primitive
    uint32_t triangles_=0,vertices_=0;
    std::array<gfx::BufferHandle,3> sources_{};
    std::function<bool(const gfx::Device&,uint64_t,uint64_t)> current_;
    std::function<bool(gfx::BufferHandle)> ownerUses_;
    std::function<bool(gfx::Device&,gfx::ComputeHandle,uint64_t,uint64_t,
                       gfx::BufferHandle,gfx::BufferHandle,uint32_t,uint32_t)> encode_;
};
} // namespace aiverse::render
