#pragma once
// CPU-authored instance snapshot validation, NOT a GPU readback.
// The GPU ICB encodes baseInstance=command ordinal and uses the existing
// 36-float model Inst layout. Compact native receiver owners occupy lod.z.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>

namespace aiverse::gfx {
constexpr uint32_t maxCompactIcbReceiverOwners=32;
constexpr size_t gpuIcbModelInstanceBytes=36u*sizeof(float);
constexpr size_t gpuIcbReceiverOwnerOffset=34u*sizeof(float);
inline uint32_t compactIcbReceiverOwnerMask(const void* data,size_t bytes,uint32_t count) noexcept {
    if(!data||!count||count>maxCompactIcbReceiverOwners||
       bytes!=size_t(count)*gpuIcbModelInstanceBytes)return 0;
    uint32_t mask=0;
    const auto* source=static_cast<const uint8_t*>(data);
    for(uint32_t n=0;n<count;++n){
        float owner=0;
        std::memcpy(&owner,source+size_t(n)*gpuIcbModelInstanceBytes+
            gpuIcbReceiverOwnerOffset,sizeof(owner));
        if(!std::isfinite(owner)||owner<1.f||owner>float(maxCompactIcbReceiverOwners)||
           std::floor(owner)!=owner)return 0;
        const uint32_t bit=uint32_t(1)<<(uint32_t(owner)-1u);
        if(mask&bit)return 0;
        mask|=bit;
    }
    return mask;
}
} // namespace aiverse::gfx
