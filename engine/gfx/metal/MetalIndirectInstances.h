#pragma once
#include "MetalIndirectSlots.h"

namespace aiverse::gfx {
// Bind the GPU-produced Inst stream to the same slot as the ICB vertex
// permutation. Both ranges belong to one ordered, renderer-owned allocation.
#if defined(__APPLE__)
inline bool drawMetalIndirectInstances(Device& device,BufferHandle h,size_t command,size_t instances,size_t bytes) {
    auto* metal=dynamic_cast<MetalIndirectEncoder*>(&device);
    return metal && metal->drawIndirectInstances(h,command,instances,bytes);
}
#else
inline bool drawMetalIndirectInstances(Device&,BufferHandle,size_t,size_t,size_t){return false;}
#endif
}
