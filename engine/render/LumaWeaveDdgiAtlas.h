#pragma once
#include <algorithm>
#include <cstdint>
namespace nemi::render::hybrid {
struct DdgiAtlasLayout {
 uint32_t probes{},resolution{},stride{},columns{},rows{},width{},height{};
 uint64_t bytes{};
 bool tile(uint32_t probe,uint32_t& x,uint32_t& y)const;
};
// RGBA16F, one texel border on each side; logical allocation only.
bool planDdgiAtlas(uint32_t probes,uint32_t resolution,uint32_t maxExtent,uint64_t budget,DdgiAtlasLayout& out);
bool validDdgiAtlas(const DdgiAtlasLayout& a);
}
