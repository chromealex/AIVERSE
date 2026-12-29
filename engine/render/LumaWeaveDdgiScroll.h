#pragma once
#include "LumaWeaveDdgiVolume.h"
namespace nemi::render::hybrid {
struct DdgiScrollPlan {
 std::array<int64_t,3> delta{};
 std::vector<uint32_t> previous; // UINT32_MAX means newly exposed probe
 uint32_t reused{},fresh{};
};
bool planDdgiScroll(const DdgiVolumeDesc& old,const DdgiVolumeDesc& next,uint64_t budget,DdgiScrollPlan& out);
}
