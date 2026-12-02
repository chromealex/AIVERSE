#pragma once
#include "LumaWeaveDdgiVolume.h"
namespace aiverse::render::hybrid {
struct DdgiProbeEvidence {
 uint32_t hits{},clear{},unknown{};
};
struct DdgiClassification {
 DdgiProbeState state{DdgiProbeState::Uninitialized};
 float confidence{};
};
// Unknown coverage never proves that a probe is inside geometry.
// Inactive is reserved for explicitly excluded probes, not unsigned SDF hits.
inline DdgiClassification classifyDdgiProbe(DdgiProbeEvidence e,bool excluded,float minimumCoverage=.5f){
 if(excluded)return {DdgiProbeState::Inactive,0};
 uint64_t known=uint64_t(e.hits)+e.clear,total=known+e.unknown;
 if(!total||!std::isfinite(minimumCoverage)||minimumCoverage<=0||minimumCoverage>1)return {};
 float coverage=float(double(known)/double(total));
 if(coverage<minimumCoverage)return {DdgiProbeState::Uninitialized,coverage};
 return {DdgiProbeState::Active,coverage};
}
inline bool ddgiProbeNeedsUpdate(DdgiProbeState state,uint32_t frame,uint32_t lastUpdate,uint32_t inactiveRetry){
 if(state!=DdgiProbeState::Inactive)return true;
 return inactiveRetry!=0&&uint32_t(frame-lastUpdate)>=inactiveRetry;
}
}
