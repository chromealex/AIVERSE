#pragma once
#include "LumaWeaveHybridAtlas.h"
namespace nemi::render::hybrid {
struct CompactLevel { uint32_t x{},y{},width{},height{}; };
struct CompactAtlas {
    std::array<CompactLevel,15> levels{};
    uint32_t count{},width{},height{};
    uint64_t bytes{};
};
// Base level on top, level 1 below left, remaining levels stacked
// in a column to its right. Narrow images use vertical packing.
std::optional<CompactAtlas> planCompactAtlas(uint32_t w,uint32_t h,
    uint32_t limit,uint64_t budget) noexcept;
}
