#pragma once
#include "LumaWeaveDdgiVolume.h"
#include "LumaWeaveDdgiAtlas.h"
namespace nemi::render::hybrid {
struct DdgiCascadePlan { DdgiVolumeDesc volume; DdgiAtlasLayout irradiance,visibility; uint64_t bytes{}; };
bool planDdgiCascades(uint64_t grid,uint64_t firstVolume,const std::array<double,3>& eye,
 std::array<uint32_t,3> dims,double baseSpacing,uint32_t levels,uint32_t irrRes,uint32_t visRes,
 uint32_t maxExtent,uint64_t budget,std::vector<DdgiCascadePlan>& out);
// Grid-local containment and edge fade for later fine/coarse blending.
double ddgiCascadeWeight(const DdgiVolumeDesc& v,const std::array<double,3>& position,double fadeCells);
}
