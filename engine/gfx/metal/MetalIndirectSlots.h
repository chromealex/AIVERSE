#pragma once
#include "../Gfx.h"

namespace aiverse::gfx {
#if defined(__APPLE__)
// Keep CPU-only static-library clients independent of the Metal object file
// and its platform entry point. Only the concrete Metal device implements this.
struct MetalIndirectEncoder {
    virtual bool drawIndirectSlots(BufferHandle,const uint32_t*,size_t) = 0;
    virtual bool drawIndirectInstances(BufferHandle,size_t,size_t,size_t) = 0;
    // Instance data is the same MU0 span just supplied to setUniforms(0).
    // Returning false leaves the indexed batch intact.
    virtual bool drawCookedMeshInstances(uint32_t count,uint32_t first,int32_t base,
        const void* draw,size_t bytes,MeshletRange groups,
        const float* instances,size_t instanceBytes,uint32_t instanceCount) = 0;
protected:
    ~MetalIndirectEncoder() = default;
};

// A rejected run has issued no commands, so callers may retry every slot.
inline bool drawMetalIndirectSlots(Device& device,BufferHandle args,const uint32_t* slots,size_t count) {
    auto* metal=dynamic_cast<MetalIndirectEncoder*>(&device);
    return metal && metal->drawIndirectSlots(args,slots,count);
}
#endif
}
