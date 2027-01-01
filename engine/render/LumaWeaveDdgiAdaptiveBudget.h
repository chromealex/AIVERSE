#pragma once
#include "LumaWeaveDdgiRays.h"
namespace nemi::render::hybrid {
// How many rays a frame can have, from how long the GPU took.
class DdgiBudgetGovernor {
 uint64_t minimum_,maximum_,current_;
 double ema_{};int32_t cool_{};
public:
 DdgiBudgetGovernor(uint64_t minimum,uint64_t maximum);
 uint64_t observe(double gpuMs,double targetMs,bool thermal);
 uint64_t budget()const{return current_;}
};
struct DdgiBudgetRequest {
 uint64_t volume{};
 uint32_t cascade{},probeCount{},raysPerProbe{},maxProbes{},newProbes{};
};
struct DdgiBudgetGrant {uint64_t volume{};uint32_t probes{},raysPerProbe{};};
// At most 256 requests. Each volume gets one probe, another one first in each frame, then new probes and finer cascades take the rest.
std::vector<DdgiBudgetGrant> distributeDdgiBudget(const std::vector<DdgiBudgetRequest>& requests,uint64_t budget,uint32_t frame);
}
