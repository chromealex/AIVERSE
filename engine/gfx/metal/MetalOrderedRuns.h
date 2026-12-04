#pragma once
#include "../Gfx.h"
#include <span>

namespace aiverse::gfx {
// Relative to the first command of a ticket. Nonempty pages execute
// independently. The GPU writes a compact execution range for each.
struct MetalOrderedRange {uint32_t first,count;};
static_assert(sizeof(MetalOrderedRange)==8);
// Optional native extension. Keep static CPU clients independent of the
// Metal object file and its platform entry point.
struct MetalOrderedRuns {
    virtual uint32_t prepareOrderedRuns(BufferHandle,BufferHandle,uint32_t,uint32_t,size_t,std::span<const MetalOrderedRange>) = 0;
    virtual bool drawOrderedRuns(uint32_t,uint32_t,uint32_t) = 0;
protected:
    ~MetalOrderedRuns() = default;
};

inline uint32_t prepareMetalOrderedRuns(Device& device,BufferHandle args,BufferHandle index,
                                        uint32_t firstSlot,uint32_t slotCount,size_t instanceOffset,std::span<const MetalOrderedRange> pages={}) {
#if defined(__APPLE__)
    if (auto* metal=dynamic_cast<MetalOrderedRuns*>(&device))
        return metal->prepareOrderedRuns(args,index,firstSlot,slotCount,instanceOffset,pages);
#else
    (void)device;(void)args;(void)index;(void)firstSlot;(void)slotCount;(void)instanceOffset;(void)pages;
#endif
    return 0;
}
inline bool drawMetalOrderedRuns(Device& device,uint32_t ticket,uint32_t first=0,uint32_t count=UINT32_MAX) {
#if defined(__APPLE__)
    if (auto* metal=dynamic_cast<MetalOrderedRuns*>(&device))
        return metal->drawOrderedRuns(ticket,first,count);
#else
    (void)device;(void)ticket;(void)first;(void)count;
#endif
    return false;
}
}
