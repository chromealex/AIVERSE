#pragma once
// Portable diagnostics for the actual composited UI layer. Alpha is UNORM8,
// never an ECS token, UI element identifier or a claim about final colour.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace aiverse::markup {
inline constexpr std::size_t MaxUiAlphaPixels=2304000;
inline bool validUiAlphaSize(std::uint32_t w,std::uint32_t h) noexcept {
    return w&&h&&w<=MaxUiAlphaPixels/h;
}
inline std::optional<std::vector<std::uint8_t>> decodeUiAlpha(
        std::uint32_t w,std::uint32_t h,std::span<const std::uint8_t> rgba) {
    if(!validUiAlphaSize(w,h)||rgba.size()!=std::size_t(w)*h*4)return {};
    std::vector<std::uint8_t> out(std::size_t(w)*h);
    for(std::size_t i=0;i<out.size();++i)out[i]=rgba[4*i+3];
    return out;
}
struct UiAlphaStats {
    std::uint64_t pixels=0,partial=0,opaque=0,alphaSum=0;
    std::uint8_t maxAlpha=0;
};
// Half-open pixel rectangle. The caller shares a work budget across regions.
// A rejected query returns no partial statistics and does not spend budget.
inline std::optional<UiAlphaStats> inspectUiAlpha(std::uint32_t w,std::uint32_t h,
        std::span<const std::uint8_t> alpha,std::uint32_t x0,std::uint32_t y0,
        std::uint32_t x1,std::uint32_t y1,std::uint64_t& budget) noexcept {
    if(!validUiAlphaSize(w,h)||alpha.size()!=std::size_t(w)*h||
       x0>=x1||y0>=y1||x1>w||y1>h)return {};
    const auto work=std::uint64_t(x1-x0)*(y1-y0);
    if(work>budget)return {};
    budget-=work;
    UiAlphaStats out;out.pixels=work;
    for(auto y=y0;y<y1;++y)for(auto x=x0;x<x1;++x) {
        const auto a=alpha[std::size_t(y)*w+x];
        if(a==255)++out.opaque;
        else if(a)++out.partial;
        out.alphaSum+=a;out.maxAlpha=std::max(out.maxAlpha,a);
    }
    return out;
}
} // namespace aiverse::markup
