#pragma once
#include <array>
#include <cstdint>
#include <optional>

namespace nemi::render::hybrid {
struct AtlasLevel {
    uint32_t width{}, height{}, offsetY{}, groupsX{}, groupsY{};
};
struct AtlasLayout {
    std::array<AtlasLevel,15> levels{};
    uint32_t count{}, width{}, height{};
    uint64_t bytes{};
};
// RG32F, explicit ceil-sized levels packed vertically.
// Returns no plan when device dimensions or memory budget cannot admit it.
// engine/fledge/mixed_plan.fdg
std::optional<AtlasLayout> planAtlas(uint32_t w,uint32_t h,
    uint32_t maxTextureSize,uint64_t maxBytes) noexcept;
struct ViewResourceKey {
    uint64_t world{}, camera{}, deviceGeneration{};
    uint32_t width{},height{};
    bool reversedZ{};
    bool operator==(const ViewResourceKey& b) const noexcept {
        return world==b.world && camera==b.camera &&
            deviceGeneration==b.deviceGeneration && width==b.width &&
            height==b.height && reversedZ==b.reversedZ;
    }
};
}
