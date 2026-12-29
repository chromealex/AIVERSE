// Which devices can make checked poses. The jobs are looked at in engine/fledge/ray_pose.fdg; Metal and Vulkan look at the
// joints and the places they made before the BVH uses the pose.
#pragma once
#include "RtDeform.h"

namespace nemi::render {
inline bool rtDeformVisibilityBackendSupported(const gfx::Device& dev){
    const auto b=dev.info().backend;
    return dev.supportsCompute()&&(b==gfx::Backend::Metal||
           (b==gfx::Backend::Vulkan&&dev.supportsComputeGeometryRead()));
}
inline bool rtDeformVisibilityBufferFits(const gfx::Device& dev,gfx::BufferHandle h,uint64_t bytes){
    gfx::BufferInfo info{};
    return h.valid()&&bytes&&dev.bufferInfo(h,info)&&bytes<=info.logicalBytes;
}
// Every address and number of a checked job.
bool validateRtDeformVisibilityJob(const gfx::Device& dev, const RtDeformJob& job, std::span<const float> params, uint32_t paletteCount);
} // namespace nemi::render
