// Shared CPU contract for a GPU-produced visibility-only caster packet.
// Encoding is not completion; zero/partial/unknown status never admits rays.
#pragma once
#include <cstdint>

namespace aiverse::render {
inline constexpr uint32_t kGiGpuCasterStatusInvalid=1u;
inline constexpr uint32_t kGiGpuCasterStatusComplete=0x80000000u;
inline constexpr bool giGpuCasterStatusAccepted(uint32_t status)noexcept{
    return status==kGiGpuCasterStatusComplete;
}
struct GiGpuCasterFrameStamp {
    uint64_t frame=0,fence=0,scene=0,revision=0;
    constexpr bool valid()const noexcept{return frame&&fence&&scene&&revision;}
    constexpr bool matches(uint64_t f,uint64_t q,uint64_t s,uint64_t r)const noexcept{
        return valid()&&frame==f&&fence==q&&scene==s&&revision==r;
    }
};
} // namespace aiverse::render
