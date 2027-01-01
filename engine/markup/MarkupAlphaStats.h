#pragma once
// Shared bounded UNORM8 mask diagnostics. A channel's meaning belongs to
// its producer: UI alpha is not the PRISMA reactive mask or an entity ID.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::markup {
inline constexpr std::size_t MaxUiAlphaPixels=2304000;
bool validUiAlphaSize(std::uint32_t w,std::uint32_t h) noexcept;
std::optional<std::vector<std::uint8_t>> decodeUnorm8Channel(
        std::uint32_t w,std::uint32_t h,std::span<const std::uint8_t> rgba,unsigned channel);
inline std::optional<std::vector<std::uint8_t>> decodeUiAlpha(
        std::uint32_t w,std::uint32_t h,std::span<const std::uint8_t> rgba) {
    return decodeUnorm8Channel(w,h,rgba,3);
}
struct Unorm8RegionStats {
    std::uint64_t pixels=0,intermediate=0,saturated=0,sum=0;
    std::uint8_t maxValue=0;
};
// Half-open pixel rectangle. A rejected query returns no partial
// statistics and does not spend the caller's shared work budget.
std::optional<Unorm8RegionStats> inspectUnorm8Region(std::uint32_t w,std::uint32_t h,
        std::span<const std::uint8_t> mask,std::uint32_t x0,std::uint32_t y0,
        std::uint32_t x1,std::uint32_t y1,std::uint64_t& budget) noexcept;
struct UiAlphaStats {
    std::uint64_t pixels=0,partial=0,opaque=0,alphaSum=0;
    std::uint8_t maxAlpha=0;
};
inline std::optional<UiAlphaStats> inspectUiAlpha(std::uint32_t w,std::uint32_t h,
        std::span<const std::uint8_t> alpha,std::uint32_t x0,std::uint32_t y0,
        std::uint32_t x1,std::uint32_t y1,std::uint64_t& budget) noexcept {
    const auto s=inspectUnorm8Region(w,h,alpha,x0,y0,x1,y1,budget);
    if(!s)return {};
    return UiAlphaStats{s->pixels,s->intermediate,s->saturated,s->sum,s->maxValue};
}
} // namespace nemi::markup
